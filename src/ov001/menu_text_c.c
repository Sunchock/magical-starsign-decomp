#include "menu.h"

typedef struct MenuTextPos {
    s16 x;
    s16 y;
} MenuTextPos;

typedef struct MenuTextCell {
    u32 glyphId     : 12; /* bits 0..11: glyph index + 1 (0 = empty) */
    u32 color       : 4;  /* bits 12..15 */
    u32 isCtrl      : 1;  /* bit 16 */
    u32 rendered    : 1;  /* bit 17 */
    u32 halfOffsetY : 1;  /* bit 18 */
    u32 lineStart   : 1;  /* bit 19 */
    u32 pad         : 12; /* bits 20..31 */
} MenuTextCell;

typedef struct MenuTextSlotFlags {
    u32 pixelX  : 3;  /* bits 0..2 */
    u32 color   : 4;  /* bits 3..6 */
    u32 tileIdx : 10; /* bits 7..16 */
    u32 bit17   : 1;  /* bit 17 */
    u32 pad     : 14; /* bits 18..31 */
} MenuTextSlotFlags;

typedef struct MenuTextSlot {
    /* 0x00 */ u32 *vramPtr;
    /* 0x04 */ u16 *tilemapPtr;
    /* 0x08 */ u32 tilesA[3][8];
    /* 0x68 */ u32 tilesB[3][8];
    /* 0xC8 */ MenuTextSlotFlags flags;
} MenuTextSlot;

typedef struct MenuTextTileStaging {
    /* 0x00 */ u32 tilesA[3][8];
    /* 0x60 */ u32 tilesB[3][8];
    /* 0xC0 */ u16 baseTileIdx;
    /* 0xC2 */ struct {
        u16 active : 1;
        u16 rest   : 15;
    } flags;
} MenuTextTileStaging;

typedef struct MenuTextQueueEntry {
    /* 0x000 */ u16 *textPtr;
    /* 0x004 */ u16 buf[350];
    /* 0x2C0 */ u32 unk_2C0;
    /* 0x2C4 */ s16 x;
    /* 0x2C6 */ s16 y;
    /* 0x2C8 */ u16 len;
    /* 0x2CA */ struct {
        u16 color : 4;
        u16 align : 2;
        u16 bit6  : 1;
        u16 bit7  : 1;
        u16 bit8  : 1;
        u16 bit9  : 1;
        u16 bit10 : 1;
        u16 pad   : 5;
    } flags;
} MenuTextQueueEntry;

typedef struct MenuTextQueueCtrl {
    /* 0x00 */ MenuTextQueueEntry *entries;
    /* 0x04 */ u16 count;
    /* 0x06 */ u16 unk_06;
} MenuTextQueueCtrl;

typedef struct MenuTextTileMgr {
    /* 0x00000 */ MenuTextCell cells[600];
    /* 0x00960 */ MenuTextSlot slots[350];
    /* 0x12048 */ MenuTextTileStaging staged;
    /* 0x1210C */ u32 unk_1210C;
    /* 0x12110 */ MenuTextCell *lastCell;
    /* 0x12114 */ s16 curX;
    /* 0x12116 */ s16 curY;
    /* 0x12118 */ u8 unk_12118[0x41A8];
    /* 0x162C0 */ MenuTextQueueCtrl *queueCtrl;
    /* 0x162C4 */ u8 unk_162C4[0x599E];
    /* 0x1BC62 */ u16 activeSlotCount;
} MenuTextTileMgr;

typedef struct MenuTextRenderFlagsMain {
    u8 unk_00[0x98];
    u16 unk_98;     /* +0x98 */
    u16 lineHeight; /* +0x9A */
    u8 unk_9C[0x0C];
    struct {
        u16 bit0      : 1;
        u16 mode      : 3;
        u16 hasShadow : 1;
        u16 rest      : 11;
    } flags;        /* +0xA8 */
} MenuTextRenderFlagsMain;

typedef struct MenuTextRenderFlagsSub {
    u8 unk_00[0x14];
    struct {
        u16 bit0      : 1;
        u16 mode      : 3;
        u16 hasShadow : 1;
        u16 rest      : 11;
    } flags;        /* +0x14 */
} MenuTextRenderFlagsSub;

extern MenuTextTileStaging data_ov001_021ffbe0;
extern MenuTextRenderFlagsMain data_ov001_02209758;
extern MenuTextTileStaging data_ov001_0221b84c;
extern MenuTextRenderFlagsSub data_ov001_02225458;

extern s32 HW_Div(s32 numer, s32 denom);
extern s32 HW_DivMod(s32 numer, s32 denom);
extern void Mem_Copy(const void *src, void *dst, u32 size);
extern void Mem_Zero(void *dst, u32 size);
extern void Glyph_ShiftRightPair(u32 *a, u32 *b, u32 shift);
extern void Glyph_Blit4bppMasked(u32 *dst, const u8 *src, s32 colorIdx, u16 count);
extern void Glyph_Blit4bppOr(u32 *dst, const u8 *src, s32 colorIdx, u16 count);

extern u16 MenuText_GetMainGlyphWidth(u16 ch);
extern u16 MenuText_GetSubGlyphWidth(u16 ch);
extern const u32 *MenuText_GetSubGlyphData(u16 glyphIdx);
extern u16 *MenuText_GetSubBg1TilePtr(u16 tileX, u16 tileY);
extern u16 *MenuText_GetMainBg1TilePtr(u16 tileX, u16 tileY);
extern u32 *MenuText_GetSubVramTilePtr(u16 tileX, u16 tileY);
extern u32 *MenuText_GetMainVramTilePtr(u16 tileX, u16 tileY);
extern MenuTextCell *MenuText_GetMainCellPtr(u16 col, u16 row);
extern MenuTextCell *MenuText_GetSubCellPtr(u16 col, u16 row);
extern void MenuText_HandleBgCtrlCode(MenuTextQueueEntry *entry, MenuTextCell **cell, const u16 **text,
                                MenuTextPos *pos, s32 isSub);

void MenuText_DrawSlotMain(MenuTextSlot *slot, u16 glyphIdx);
void MenuText_DrawSlotSub(MenuTextSlot *slot, u16 glyphIdx);
void MenuText_RenderGlyphToSlot(MenuTextSlot *slot, u16 glyphIdx, BOOL hasShadow);
void MenuText_DrawGlyphShadow(MenuTextSlot *slot, const u32 *srcA, const u32 *srcB);
void MenuText_CopyStagedTiles(MenuTextTileStaging *staging, void *dstA, void *dstB, u32 tileIdx);
void MenuText_CalcCellPos(MenuTextTileMgr *mgr, MenuTextCell *cell, MenuTextPos *outPos);

/* Reverse emission order for mwccarm 1.2/sp4 */

void MenuText_PopulateCellsMain(MenuTextTileMgr *mgr) {
    u16 entryIdx = 0;
    MenuTextQueueEntry *entry = mgr->queueCtrl->entries;

    if (mgr->queueCtrl->count == 0) {
        return;
    }
    do {
        MenuTextPos pos;
        MenuTextCell *cell;
        const u16 *text;
        u32 prevCh = 0xFFFF;
        u16 charIdx = 0;

        pos.x = entry->x;
        pos.y = entry->y;
        cell = MenuText_GetSubCellPtr((u16)pos.x, (u16)pos.y);
        text = entry->textPtr;
        if (entry->len != 0) {
            do {
                u16 ch = *text;
                if (ch >= 0xFF00) {
                    cell->glyphId = 0;
                    cell->isCtrl = 1;
                    MenuText_HandleBgCtrlCode(entry, &cell, &text, &pos, 0);
                    prevCh = ch;
                } else {
                    if (cell->glyphId == 0) {
                        mgr->activeSlotCount++;
                    }
                    cell->glyphId = ch + 1;
                    cell->color = entry->flags.color;
                    cell->isCtrl = 0;
                    cell->halfOffsetY = entry->flags.bit6;
                    cell->lineStart = 0;
                    if (entry->flags.bit9 && (charIdx == 0 || prevCh == 0xFF01)) {
                        cell->lineStart = 1;
                    }
                    cell++;
                    prevCh = 0xFFFF;
                }
                charIdx++;
                text++;
            } while (charIdx < entry->len);
        }
        entry++;
        entryIdx++;
    } while (entryIdx < mgr->queueCtrl->count);
}

void MenuText_PopulateCellsSub(MenuTextTileMgr *mgr) {
    u16 entryIdx = 0;
    MenuTextQueueEntry *entry = mgr->queueCtrl->entries;

    if (mgr->queueCtrl->count == 0) {
        return;
    }
    do {
        MenuTextPos pos;
        MenuTextCell *cell;
        const u16 *text;
        u32 prevCh = 0xFFFF;
        u16 charIdx = 0;

        pos.x = entry->x;
        pos.y = entry->y;
        cell = MenuText_GetMainCellPtr((u16)pos.x, (u16)pos.y);
        text = entry->textPtr;
        if (entry->len != 0) {
            do {
                u16 ch = *text;
                if (ch >= 0xFF00) {
                    cell->glyphId = 0;
                    cell->isCtrl = 1;
                    MenuText_HandleBgCtrlCode(entry, &cell, &text, &pos, 1);
                    prevCh = ch;
                } else {
                    if (cell->glyphId == 0) {
                        mgr->activeSlotCount++;
                    }
                    cell->glyphId = ch + 1;
                    cell->color = entry->flags.color;
                    cell->isCtrl = 0;
                    cell->halfOffsetY = entry->flags.bit6;
                    cell->lineStart = 0;
                    if (entry->flags.bit9 && (charIdx == 0 || prevCh == 0xFF01)) {
                        cell->lineStart = 1;
                    }
                    cell++;
                    prevCh = 0xFFFF;
                }
                charIdx++;
                text++;
            } while (charIdx < entry->len);
        }
        entry++;
        entryIdx++;
    } while (entryIdx < mgr->queueCtrl->count);
}

void MenuText_RenderQueuedCellsMain(MenuTextTileMgr *mgr) {
    MenuTextPos pos;
    BOOL first;
    u16 remaining = mgr->activeSlotCount;
    MenuTextCell *cell = mgr->cells;
    MenuTextSlot *slot = mgr->slots;

    if (remaining == 0) {
        return;
    }
    first = TRUE;
    do {
        if (cell->glyphId != 0) {
            if (cell == mgr->lastCell + 1) {
                if (cell->lineStart) {
                    MenuText_CalcCellPos(mgr, cell, &pos);
                } else if (first) {
                    pos.x = mgr->curX;
                    pos.y = mgr->curY;
                }
            } else {
                MenuText_CalcCellPos(mgr, cell, &pos);
            }
            if (!cell->rendered) {
                s16 tileX = pos.x / 8;
                s16 tileY;

                slot->flags.bit17 = 0;
                tileY = pos.y / 8;
                slot->flags.color = cell->color;
                slot->vramPtr = MenuText_GetMainVramTilePtr((u16)tileX, (u16)tileY);
                slot->tilemapPtr = MenuText_GetMainBg1TilePtr((u16)tileX, (u16)tileY);
                slot->flags.tileIdx = tileX + tileY * 0x20;
                slot->flags.pixelX = pos.x & 7;
                MenuText_DrawSlotMain(slot, (u16)(cell->glyphId - 1));
                remaining--;
            }
            cell->rendered = 1;
            pos.x += MenuText_GetSubGlyphWidth((u16)(cell->glyphId - 1));
            mgr->staged.flags.active = 1;
            mgr->staged.baseTileIdx = slot->flags.tileIdx;
            Mem_Copy(slot->tilesA, mgr->staged.tilesA, 0x60);
            Mem_Copy(slot->tilesB, mgr->staged.tilesB, 0x60);
            mgr->lastCell = cell;
            slot++;
            mgr->curX = pos.x;
            mgr->curY = pos.y;
        }
        cell++;
        first = FALSE;
    } while (cell < &mgr->cells[600] && remaining != 0);
}

void MenuText_RenderQueuedCellsSub(MenuTextTileMgr *mgr) {
    MenuTextPos pos;
    BOOL first;
    u16 remaining = mgr->activeSlotCount;
    MenuTextCell *cell = mgr->cells;
    MenuTextSlot *slot = mgr->slots;

    if (remaining == 0) {
        return;
    }
    first = TRUE;
    do {
        if (cell->glyphId != 0) {
            if (cell == mgr->lastCell + 1) {
                if (cell->lineStart) {
                    MenuText_CalcCellPos(mgr, cell, &pos);
                } else if (first) {
                    pos.x = mgr->curX;
                    pos.y = mgr->curY;
                }
            } else {
                MenuText_CalcCellPos(mgr, cell, &pos);
            }
            if (!cell->rendered) {
                s16 tileX = pos.x / 8;
                s16 tileY;

                slot->flags.bit17 = 0;
                tileY = pos.y / 8;
                slot->flags.color = cell->color;
                slot->vramPtr = MenuText_GetSubVramTilePtr((u16)tileX, (u16)tileY);
                slot->tilemapPtr = MenuText_GetSubBg1TilePtr((u16)tileX, (u16)tileY);
                slot->flags.tileIdx = tileX + tileY * 0x20;
                slot->flags.pixelX = pos.x & 7;
                MenuText_DrawSlotSub(slot, (u16)(cell->glyphId - 1));
                remaining--;
            }
            cell->rendered = 1;
            pos.x += MenuText_GetMainGlyphWidth((u16)(cell->glyphId - 1));
            mgr->staged.flags.active = 1;
            mgr->staged.baseTileIdx = slot->flags.tileIdx;
            Mem_Copy(slot->tilesA, mgr->staged.tilesA, 0x60);
            Mem_Copy(slot->tilesB, mgr->staged.tilesB, 0x60);
            mgr->lastCell = cell;
            slot++;
            mgr->curX = pos.x;
            mgr->curY = pos.y;
        }
        cell++;
        first = FALSE;
    } while (cell < &mgr->cells[600] && remaining != 0);
}

void MenuText_WriteSlotTilemapsMain(MenuTextTileMgr *mgr) {
    MenuTextSlot *slot = mgr->slots;
    u16 i = 0;

    if (mgr->activeSlotCount == 0) {
        return;
    }
    do {
        i++;
        slot->tilemapPtr[0] = slot->flags.tileIdx | 0xF000;
        slot->tilemapPtr[1] = (slot->flags.tileIdx + 1) | 0xF000;
        slot->tilemapPtr[2] = (slot->flags.tileIdx + 2) | 0xF000;
        slot->tilemapPtr[0x20] = (slot->flags.tileIdx + 0x20) | 0xF000;
        slot->tilemapPtr[0x21] = (slot->flags.tileIdx + 0x21) | 0xF000;
        slot->tilemapPtr[0x22] = (slot->flags.tileIdx + 0x22) | 0xF000;
        slot++;
    } while (i < mgr->activeSlotCount);
}

void MenuText_WriteSlotTilemapsSub(MenuTextTileMgr *mgr) {
    MenuTextSlot *slot = mgr->slots;
    u16 i = 0;

    if (mgr->activeSlotCount == 0) {
        return;
    }
    do {
        i++;
        slot->tilemapPtr[0] = slot->flags.tileIdx | 0xF000;
        slot->tilemapPtr[1] = (slot->flags.tileIdx + 1) | 0xF000;
        slot->tilemapPtr[2] = (slot->flags.tileIdx + 2) | 0xF000;
        slot->tilemapPtr[0x20] = (slot->flags.tileIdx + 0x20) | 0xF000;
        slot->tilemapPtr[0x21] = (slot->flags.tileIdx + 0x21) | 0xF000;
        slot->tilemapPtr[0x22] = (slot->flags.tileIdx + 0x22) | 0xF000;
        slot++;
    } while (i < mgr->activeSlotCount);
}

void MenuText_DrawSlotMain(MenuTextSlot *slot, u16 glyphIdx) {
    if (data_ov001_02209758.flags.mode != 0) {
        return;
    }
    MenuText_CopyStagedTiles(&data_ov001_021ffbe0, slot->tilesA, slot->tilesB, slot->flags.tileIdx);
    MenuText_RenderGlyphToSlot(slot, glyphIdx, data_ov001_02209758.flags.hasShadow);
}

void MenuText_DrawSlotSub(MenuTextSlot *slot, u16 glyphIdx) {
    if (data_ov001_02225458.flags.mode != 0) {
        return;
    }
    MenuText_CopyStagedTiles(&data_ov001_0221b84c, slot->tilesA, slot->tilesB, slot->flags.tileIdx);
    MenuText_RenderGlyphToSlot(slot, glyphIdx, data_ov001_02225458.flags.hasShadow);
}

void MenuText_RenderGlyphToSlot(MenuTextSlot *slot, u16 glyphIdx, BOOL hasShadow) {
    u32 bufA[6];
    u32 bufB[6];
    const u32 *glyph = MenuText_GetSubGlyphData(glyphIdx);

    bufA[0] = glyph[0];
    bufA[1] = glyph[1];
    bufA[2] = glyph[4];
    bufA[3] = glyph[5];
    bufB[0] = glyph[2];
    bufB[1] = glyph[3];
    bufB[2] = glyph[6];
    bufB[3] = glyph[7];
    Glyph_ShiftRightPair(bufA, bufB, slot->flags.pixelX);
    if (hasShadow && slot->flags.color != 14) {
        MenuText_DrawGlyphShadow(slot, bufA, bufB);
        Glyph_Blit4bppMasked(slot->tilesA[0], (const u8 *)bufA, slot->flags.color, 3);
        Glyph_Blit4bppMasked(slot->tilesB[0], (const u8 *)bufB, slot->flags.color, 3);
        return;
    }
    Glyph_Blit4bppMasked(slot->tilesA[0], (const u8 *)bufA, slot->flags.color, 3);
    Glyph_Blit4bppMasked(slot->tilesB[0], (const u8 *)bufB, slot->flags.color, 3);
}

void MenuText_DrawGlyphShadow(MenuTextSlot *slot, const u32 *srcA, const u32 *srcB) {
    u32 copyA[6];
    u32 copyB[6];
    u32 shadowA[3][8];
    u32 shadowB[3][8];
    u32 *sA;
    u32 *sB;
    u32 *dA;
    u32 *dB;
    u16 i;
    u16 tile;

    Mem_Zero(shadowA, 0x60);
    Mem_Zero(shadowB, 0x60);
    for (i = 0; i < 6; i++) {
        copyA[i] = srcA[i];
        copyB[i] = srcB[i];
    }
    if (slot->flags.color == 9) {
        Glyph_Blit4bppOr(shadowA[0], (const u8 *)copyA, (u16)(slot->flags.color + 1), 3);
        Glyph_Blit4bppOr(shadowB[0], (const u8 *)copyB, (u16)(slot->flags.color + 1), 3);
    } else {
        Glyph_Blit4bppOr(shadowA[0], (const u8 *)copyA, (u16)(slot->flags.color + 2), 3);
        Glyph_Blit4bppOr(shadowB[0], (const u8 *)copyB, (u16)(slot->flags.color + 2), 3);
    }
    sA = shadowA[0];
    sB = shadowB[0];
    dA = &slot->tilesA[1][1];
    dB = &slot->tilesB[1][1];
    i = 0;
    do {
        i++;
        *dA |= *sA >> 28;
        *dB |= *sB >> 28;
        sA++;
        sB++;
        dA++;
        dB++;
    } while (i < 7);
    slot->tilesB[0][0] |= shadowA[0][7] | (shadowA[0][7] << 4);
    slot->tilesB[1][0] |= shadowA[1][7] | (shadowA[1][7] << 4);
    slot->tilesB[1][0] |= shadowA[0][7] >> 28;
    tile = 0;
    do {
        u16 row = 0;

        sA = shadowA[tile];
        sB = shadowB[tile];
        dA = &slot->tilesA[tile][1];
        dB = &slot->tilesB[tile][1];
        do {
            *dA |= *sA | (*sA << 4);
            row++;
            *dB |= *sB | (*sB << 4);
            sA++;
            sB++;
            dA++;
            dB++;
        } while (row < 7);
        tile++;
    } while (tile < 3);
}

void MenuText_CopyStagedTiles(MenuTextTileStaging *staging, void *dstA, void *dstB, u32 tileIdx) {
    u32 base;

    if (!staging->flags.active) {
        return;
    }
    base = staging->baseTileIdx;
    if (base == tileIdx) {
        Mem_Copy(staging->tilesA, dstA, 0x60);
        Mem_Copy(staging->tilesB, dstB, 0x60);
        return;
    }
    if (base + 1 == tileIdx) {
        Mem_Copy(staging->tilesA[1], dstA, 0x40);
        Mem_Copy(staging->tilesB[1], dstB, 0x40);
        return;
    }
    if (base + 2 == tileIdx) {
        Mem_Copy(staging->tilesA[2], dstA, 0x20);
        Mem_Copy(staging->tilesB[2], dstB, 0x20);
        return;
    }
}

void MenuText_CalcCellPos(MenuTextTileMgr *mgr, MenuTextCell *cell, MenuTextPos *outPos) {
    s32 idx = HW_Div((s32)cell - (s32)mgr, 4);

    outPos->x = (s16)(HW_DivMod(idx, 50) * 12);
    outPos->y = (s16)(data_ov001_02209758.lineHeight * HW_Div(idx, 50));
    if (cell->halfOffsetY) {
        outPos->y += 8;
    }
}

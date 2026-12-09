#include "gfx.h"
#include "menu.h"

typedef struct MenuTextPos {
    s16 x;
    s16 y;
} MenuTextPos;

typedef struct Glyph1bppTile {
    u32 row[2];
} Glyph1bppTile;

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
        u16 bit6 : 1;
        u16 bit7 : 1;
        u16 bit8 : 1;
        u16 bit9 : 1;
        u16 bit10 : 1;
        u16 pad : 5;
    } flags;
} MenuTextQueueEntry;

typedef struct MenuTextQueueCtrl {
    MenuTextQueueEntry *entries;
    u16 count;
    u16 unk_06;
} MenuTextQueueCtrl;

typedef struct MenuTextGlyphSlot {
    /* 0x00 */ u32 vramAddr;
    /* 0x04 */ u32 topTiles[16];
    /* 0x44 */ u32 botTiles[16];
    /* 0x84 */ struct {
        u32 glyphCode : 12;
        u32 color : 4;
        u32 bit16 : 1;
        u32 tileIdx : 10;
        u32 cached : 1;
        u32 isCtrl : 1;
        u32 pad : 3;
    } flags84;
    /* 0x88 */ struct {
        u32 glyphCode : 12;
        u32 color : 4;
        u32 tileIdx : 10;
        u32 pad : 6;
    } prev88;
} MenuTextGlyphSlot;

typedef struct MenuTextCtx {
    /* 0x00000 */ u32 bgGrid[600];
    /* 0x00960 */ u8 unk_960[0x117B8];
    /* 0x12118 */ MenuTextGlyphSlot oamSlots[120];
    /* 0x162B8 */ u8 unk_162B8[0x14];
    /* 0x162CC */ MenuTextQueueCtrl *queue;
    /* 0x162D0 */ u8 unk_162D0[0x598A];
    /* 0x1BC5A */ s16 lineStep;
    /* 0x1BC5C */ u32 vramCursor;
    /* 0x1BC60 */ u16 tileCursor;
    /* 0x1BC62 */ u16 unk_1BC62;
    /* 0x1BC64 */ u16 oamGlyphCount;
    /* 0x1BC66 */ u16 maxOamGlyphs;
    /* 0x1BC68 */ struct {
        u16 unk_00 : 5;
        u16 bit5 : 1;
        u16 bit6 : 1;
        u16 bit7 : 1;
        u16 rest : 8;
    } flags_1BC68;
} MenuTextCtx;

typedef struct MenuGlyphRenderState {
    u8 unk_00[0x98];
    u16 unk_98;
    u16 lineHeight;
    u8 unk_9C[0x0C];
    struct {
        u16 bit0 : 1;
        u16 fontMode : 3;
        u16 rest : 12;
    } flags;
} MenuGlyphRenderState;

typedef struct MenuTextLayoutState {
    u8 unk_00[0x20];
    s16 slideOffset;
    u16 unk_22;
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 rest : 14;
    } flags24;
} MenuTextLayoutState;

extern ScreenBuf data_ov001_021dc220;
extern ScreenBuf data_ov001_021e0d3c;
extern MenuGlyphRenderState data_ov001_02209758;
extern MenuTextLayoutState data_ov001_02233258;

extern void Mem_Zero(void *dst, u32 size);
extern void *Gx2d_AllocOam(void *gx, u16 count);
extern void Glyph_Blit4bppMasked(u32 *dst, const u8 *src, s32 colorIdx, u16 count);
extern void Glyph_Blit4bppOr(u32 *dst, const u8 *src, s32 colorIdx, u16 count);
extern u16 GlyphCtrl_GetArgCount(u16 opcode);
extern u16 GlyphStr_ReadCharOrNameSlot(const u16 *str, s32 index);

extern void MenuText_SetFont(MenuTextCtx *ctx, u32 mode);
extern u16 MenuText_GetSubGlyphWidth(u16 ch);
extern const void *MenuText_GetSubGlyphData(u16 ch);
extern u32 *MenuText_GetMainCellPtr(u16 x, u16 y);
extern u32 *MenuText_GetSubCellPtr(u16 x, u16 y);

void MenuText_RenderOamQueueMain(MenuTextCtx *ctx);
void MenuText_RenderOamQueueSub(MenuTextCtx *ctx);
void MenuText_DrawOamGlyphSlot(MenuTextGlyphSlot *slot, u16 ch);
void MenuText_BlitOamGlyph16x16(MenuTextGlyphSlot *slot, u16 ch, s32 drawShadow);
void MenuText_RenderOamGlyphShadow(MenuTextGlyphSlot *slot, const u32 *colA, const u32 *colB);
void MenuText_HandleBgCtrlCode(MenuTextQueueEntry *entry, u32 **pDst, u16 **pStr, MenuTextPos *pos,
                         s32 isMain);
void MenuText_HandleOamCtrlCode(MenuTextQueueEntry *entry, u16 **pStr, MenuTextPos *pos, s16 lineStep);

/* Reverse emission order for mwccarm 1.2/sp4 */

void MenuText_RenderOamQueueMain(MenuTextCtx *ctx) {
    MenuTextGlyphSlot *slot;
    MenuTextQueueEntry *entry;
    u32 vramAddr;
    u16 tileId;
    u16 entryIdx;

    ctx->oamGlyphCount = 0;
    ctx->maxOamGlyphs = 0x50;
    if (ctx->flags_1BC68.bit5 != 0 || ctx->flags_1BC68.bit6 != 0) {
        ctx->maxOamGlyphs += 0x28;
    }

    slot = ctx->oamSlots;
    entry = ctx->queue->entries;
    if (data_ov001_02233258.flags24.bit0 != 0 || data_ov001_02233258.flags24.bit1 != 0) {
        tileId = ctx->tileCursor;
        vramAddr = ctx->vramCursor;
    } else {
        tileId = 0x360;
        vramAddr = 0x0640D800;
    }

    for (entryIdx = 0; entryIdx < ctx->queue->count; entryIdx++, entry++) {
        MenuTextPos pos;
        u16 *str;
        u16 entryLen;
        u16 pal;
        u16 charIdx;

        pos.x = entry->x;
        pos.y = entry->y;
        str = entry->textPtr;
        entryLen = entry->len;

        if (data_ov001_02233258.flags24.bit0 != 0) {
            pos.y += (s16)(0xC0 - data_ov001_02233258.slideOffset);
            if (pos.y >= 0xC0) {
                pos.y = 0xC0;
            }
        } else if (data_ov001_02233258.flags24.bit1 != 0) {
            pos.y -= (s16)(data_ov001_02233258.slideOffset + 0xC0);
            if (pos.y < -0x40) {
                continue;
            }
        }

        pal = (entry->flags.bit10 != 0) ? 0xE : 0xF;

        for (charIdx = 0; charIdx < entryLen; charIdx++, str++) {
            u16 ch = *str;

            if (ch >= 0xFF00) {
                slot->flags84.isCtrl = 1;
                MenuText_HandleOamCtrlCode(entry, &str, &pos, ctx->lineStep);
            } else {
                u16 *oam = (u16 *)Gx2d_AllocOam(&data_ov001_021dc220, 1);
                u16 savedBit0;

                oam[0] = (u16)(pos.y & 0xFF);
                oam[1] = (u16)((pos.x & 0x1FF) | 0x4000);
                oam[2] = (u16)((pal << 12) | (tileId | (entry->flags.align << 10)));

                slot->flags84.glyphCode = ch;
                slot->flags84.color = entry->flags.color;
                slot->flags84.bit16 = entry->flags.bit8;
                slot->flags84.isCtrl = 0;
                slot->flags84.tileIdx = tileId;

                if (ctx->flags_1BC68.bit7 == 0 &&
                    slot->flags84.glyphCode == slot->prev88.glyphCode &&
                    slot->flags84.color == slot->prev88.color &&
                    tileId == slot->prev88.tileIdx) {
                    slot->flags84.cached = 1;
                } else {
                    Mem_Zero(slot->topTiles, 0x40);
                    Mem_Zero(slot->botTiles, 0x40);
                    slot->vramAddr = vramAddr;
                    slot->flags84.cached = 0;
                    MenuText_DrawOamGlyphSlot(slot, ch);
                }

                slot->prev88.glyphCode = slot->flags84.glyphCode;
                slot->prev88.color = slot->flags84.color;
                slot->prev88.tileIdx = slot->flags84.tileIdx;

                ctx->oamGlyphCount++;
                if (ctx->oamGlyphCount >= ctx->maxOamGlyphs) {
                    MenuText_SetFont(ctx, 0);
                    goto done;
                }

                slot++;
                tileId += 2;
                vramAddr += 0x80;

                savedBit0 = data_ov001_02209758.flags.bit0;
                data_ov001_02209758.flags.bit0 = entry->flags.bit7;
                pos.x += MenuText_GetSubGlyphWidth(ch);
                data_ov001_02209758.flags.bit0 = savedBit0;

                if (ctx->oamGlyphCount == 0x50) {
                    if (ctx->flags_1BC68.bit5 != 0) {
                        vramAddr = 0x0640C400;
                        tileId = 0x310;
                    } else if (ctx->flags_1BC68.bit6 != 0) {
                        vramAddr = 0x0640BC00;
                        tileId = 0x2F0;
                    }
                }

                if (tileId >= 0x400) {
                    MenuText_SetFont(ctx, 0);
                    goto done;
                }
            }
        }

        MenuText_SetFont(ctx, 0);
    }

done:
    ctx->vramCursor = vramAddr;
    ctx->tileCursor = tileId;
    ctx->flags_1BC68.bit5 = 0;
    ctx->flags_1BC68.bit6 = 0;
    ctx->flags_1BC68.bit7 = 0;
}

void MenuText_RenderOamQueueSub(MenuTextCtx *ctx) {
    MenuTextGlyphSlot *slot;
    MenuTextQueueEntry *entry;
    u32 vramAddr;
    u16 tileId;
    u16 entryIdx;

    ctx->oamGlyphCount = 0;
    ctx->maxOamGlyphs = 0x50;
    if (ctx->flags_1BC68.bit5 != 0 || ctx->flags_1BC68.bit6 != 0) {
        ctx->maxOamGlyphs += 0x28;
    }

    slot = ctx->oamSlots;
    entry = ctx->queue->entries;
    if (data_ov001_02233258.flags24.bit0 != 0 || data_ov001_02233258.flags24.bit1 != 0) {
        tileId = ctx->tileCursor;
        vramAddr = ctx->vramCursor;
    } else {
        tileId = 0x360;
        vramAddr = 0x0660D800;
    }

    for (entryIdx = 0; entryIdx < ctx->queue->count; entryIdx++, entry++) {
        MenuTextPos pos;
        u16 *str;
        u16 entryLen;
        u16 pal;
        u16 charIdx;

        pos.x = entry->x;
        pos.y = entry->y;
        str = entry->textPtr;
        entryLen = entry->len;

        if (data_ov001_02233258.flags24.bit0 != 0) {
            pos.y += (s16)(0xC0 - data_ov001_02233258.slideOffset);
            if (pos.y >= 0xC0) {
                pos.y = 0xC0;
            }
        } else if (data_ov001_02233258.flags24.bit1 != 0) {
            pos.y -= (s16)(data_ov001_02233258.slideOffset + 0xC0);
            if (pos.y < -0x40) {
                continue;
            }
        }

        pal = (entry->flags.bit10 != 0) ? 0xE : 0xF;

        for (charIdx = 0; charIdx < entryLen; charIdx++, str++) {
            u16 ch = *str;

            if (ch >= 0xFF00) {
                slot->flags84.isCtrl = 1;
                MenuText_HandleOamCtrlCode(entry, &str, &pos, ctx->lineStep);
            } else {
                u16 *oam = (u16 *)Gx2d_AllocOam(&data_ov001_021e0d3c, 1);
                u16 savedBit0;

                oam[0] = (u16)(pos.y & 0xFF);
                oam[1] = (u16)((pos.x & 0x1FF) | 0x4000);
                oam[2] = (u16)((pal << 12) | (tileId | (entry->flags.align << 10)));

                slot->flags84.glyphCode = ch;
                slot->flags84.color = entry->flags.color;
                slot->flags84.bit16 = entry->flags.bit8;
                slot->flags84.isCtrl = 0;
                slot->flags84.tileIdx = tileId;

                if (slot->flags84.glyphCode == slot->prev88.glyphCode &&
                    slot->flags84.color == slot->prev88.color &&
                    tileId == slot->prev88.tileIdx) {
                    slot->flags84.cached = 1;
                } else {
                    Mem_Zero(slot->topTiles, 0x40);
                    Mem_Zero(slot->botTiles, 0x40);
                    slot->vramAddr = vramAddr;
                    slot->flags84.cached = 0;
                    MenuText_DrawOamGlyphSlot(slot, ch);
                }

                slot->prev88.glyphCode = slot->flags84.glyphCode;
                slot->prev88.color = slot->flags84.color;
                slot->prev88.tileIdx = slot->flags84.tileIdx;

                ctx->oamGlyphCount++;
                if (ctx->oamGlyphCount >= ctx->maxOamGlyphs) {
                    MenuText_SetFont(ctx, 0);
                    goto done;
                }

                slot++;
                tileId += 2;
                vramAddr += 0x80;

                savedBit0 = data_ov001_02209758.flags.bit0;
                data_ov001_02209758.flags.bit0 = entry->flags.bit7;
                pos.x += MenuText_GetSubGlyphWidth(ch);
                data_ov001_02209758.flags.bit0 = savedBit0;

                if (ctx->oamGlyphCount == 0x50) {
                    if (ctx->flags_1BC68.bit5 != 0) {
                        vramAddr = 0x0660C400;
                        tileId = 0x310;
                    } else if (ctx->flags_1BC68.bit6 != 0) {
                        vramAddr = 0x0660C000;
                        tileId = 0x300;
                    }
                }

                if (tileId >= 0x400) {
                    MenuText_SetFont(ctx, 0);
                    goto done;
                }
            }
        }

        MenuText_SetFont(ctx, 0);
    }

done:
    ctx->vramCursor = vramAddr;
    ctx->tileCursor = tileId;
    ctx->flags_1BC68.bit5 = 0;
    ctx->flags_1BC68.bit6 = 0;
    ctx->flags_1BC68.bit7 = 0;
}

void MenuText_DrawOamGlyphSlot(MenuTextGlyphSlot *slot, u16 ch) {
    if (data_ov001_02209758.flags.fontMode == 0) {
        MenuText_BlitOamGlyph16x16(slot, ch, slot->flags84.bit16);
    }
}

void MenuText_BlitOamGlyph16x16(MenuTextGlyphSlot *slot, u16 ch, s32 drawShadow) {
    const Glyph1bppTile *glyph = (const Glyph1bppTile *)MenuText_GetSubGlyphData(ch);
    Glyph1bppTile leftCol[3];
    Glyph1bppTile rightCol[3];

    leftCol[0] = glyph[0];
    leftCol[1] = glyph[2];
    rightCol[0] = glyph[1];
    rightCol[1] = glyph[3];

    if (drawShadow != 0) {
        MenuText_RenderOamGlyphShadow(slot, (const u32 *)leftCol, (const u32 *)rightCol);
        Glyph_Blit4bppMasked(slot->topTiles, (const u8 *)leftCol, (u16)slot->flags84.color, 2);
        Glyph_Blit4bppMasked(slot->botTiles, (const u8 *)rightCol, (u16)slot->flags84.color, 2);
        return;
    }

    Glyph_Blit4bppOr(slot->topTiles, (const u8 *)leftCol, (u16)slot->flags84.color, 2);
    Glyph_Blit4bppOr(slot->botTiles, (const u8 *)rightCol, (u16)slot->flags84.color, 2);
}

void MenuText_RenderOamGlyphShadow(MenuTextGlyphSlot *slot, const u32 *colA, const u32 *colB) {
    u32 bufA[6];
    u32 bufB[6];
    u32 tileA[16];
    u32 tileB[16];
    u16 i;
    u16 row;
    u16 col;
    u32 *srcA;
    u32 *srcB;
    u32 *dstA;
    u32 *dstB;

    Mem_Zero(tileA, 0x40);
    Mem_Zero(tileB, 0x40);

    bufA[0] = colA[0];
    bufB[0] = colB[0];
    bufA[1] = colA[1];
    bufB[1] = colB[1];
    bufA[2] = colA[2];
    bufB[2] = colB[2];
    bufA[3] = colA[3];
    bufB[3] = colB[3];
    bufA[4] = colA[4];
    bufB[4] = colB[4];
    bufA[5] = colA[5];
    bufB[5] = colB[5];

    Glyph_Blit4bppOr(tileA, (const u8 *)bufA, (u16)(slot->flags84.color + 2), 2);
    Glyph_Blit4bppOr(tileB, (const u8 *)bufB, (u16)(slot->flags84.color + 2), 2);

    srcA = tileA;
    srcB = tileB;
    dstA = &slot->topTiles[9];
    dstB = &slot->botTiles[9];
    i = 0;
    do {
        i++;
        *dstA |= *srcA >> 28;
        *dstB |= *srcB >> 28;
        srcA++;
        srcB++;
        dstA++;
        dstB++;
    } while (i < 7);

    slot->botTiles[0] |= tileA[7] | (tileA[7] << 4);
    slot->botTiles[8] |= tileA[15] | (tileA[15] << 4);
    slot->botTiles[8] |= tileA[7] >> 28;

    col = 0;
    do {
        u32 off = col * 8 + 1;

        srcA = &tileA[col * 8];
        srcB = &tileB[col * 8];
        dstA = &slot->topTiles[off];
        dstB = &slot->botTiles[off];
        row = 0;
        do {
            *dstA |= *srcA | (*srcA << 4);
            row++;
            *dstB |= *srcB | (*srcB << 4);
            srcA++;
            srcB++;
            dstA++;
            dstB++;
        } while (row < 7);
        col++;
    } while (col < 2);
}

void MenuText_HandleBgCtrlCode(MenuTextQueueEntry *entry, u32 **pDst, u16 **pStr, MenuTextPos *pos,
                         s32 isMain) {
    u16 ch = **pStr;

    if (ch == 0xFF01) {
        pos->x = entry->x;
        pos->y += 1;
        if (isMain != 0) {
            *pDst = MenuText_GetMainCellPtr((u16)pos->x, (u16)pos->y);
        } else {
            *pDst = MenuText_GetSubCellPtr((u16)pos->x, (u16)pos->y);
        }
    } else if (ch == 0xFF05) {
        u16 colorCode = GlyphStr_ReadCharOrNameSlot(*pStr + 1, 0);

        if (colorCode == 1) {
            entry->flags.color = 0xA;
        } else if (colorCode == 2) {
            entry->flags.color = 9;
        } else {
            entry->flags.color = 0xD;
        }
        (*pDst)++;
    }
    *pStr += GlyphCtrl_GetArgCount(ch);
}

void MenuText_HandleOamCtrlCode(MenuTextQueueEntry *entry, u16 **pStr, MenuTextPos *pos, s16 lineStep) {
    u16 ch = **pStr;

    switch (ch) {
    case 0xFF01:
        pos->x = entry->x;
        pos->y += lineStep;
        break;
    case 0xFF02:
    case 0xFF03:
    case 0xFF04:
        break;
    case 0xFF05: {
        u16 colorCode = GlyphStr_ReadCharOrNameSlot(*pStr + 1, 0);

        if (colorCode == 1) {
            entry->flags.color = 0xA;
        } else if (colorCode == 2) {
            entry->flags.color = 9;
        } else {
            entry->flags.color = 0xD;
        }
        break;
    }
    }
    *pStr += GlyphCtrl_GetArgCount(ch);
}

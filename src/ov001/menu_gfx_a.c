#include "gfx.h"
#include "menu.h"

typedef struct MenuSpriteChunk {
    u16 srcOffset;
    u16 tileCount;
} MenuSpriteChunk;

typedef struct MenuSpriteSlot {
    u8 unk_00[0x10];
    u32 vramOffset;          /* +0x10 */
    MenuSpriteChunk *chunks; /* +0x14 */
    u8 unk_18[0x08];
    u16 animId;              /* +0x20 */
    u8 unk_22[0x08];
    u16 chunkCount;          /* +0x2A */
    u8 unk_2C[0x08];
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bank : 2;
        u32 rest : 28;
    } flags34;               /* +0x34 */
} MenuSpriteSlot;

typedef struct MenuSpritePackHdr {
    u32 unk_00    : 14;
    u32 tileCount : 10;
    u32 rest      : 8;
} MenuSpritePackHdr;

typedef struct MenuTextQueueCtrl {
    void *entries;
    u16 count;
    u16 unk_06;
} MenuTextQueueCtrl;

typedef struct MenuTextSlot {
    /* 0x00 */ u32 *vramPtr;
    /* 0x04 */ u16 *tilemapPtr;
    /* 0x08 */ u32 tilesA[3][8];
    /* 0x68 */ u32 tilesB[3][8];
    /* 0xC8 */ struct {
        u32 pixelX  : 3;
        u32 color   : 4;
        u32 tileIdx : 10;
        u32 bit17   : 1;
        u32 pad     : 14;
    } flags;
} MenuTextSlot;

typedef struct MenuTextGlyphSlot {
    /* 0x00 */ u32 vramAddr;
    /* 0x04 */ u32 topTiles[16];
    /* 0x44 */ u32 botTiles[16];
    /* 0x84 */ struct {
        u32 glyphCode : 12;
        u32 color     : 4;
        u32 bit16     : 1;
        u32 tileIdx   : 10;
        u32 cached    : 1;
        u32 isCtrl    : 1;
        u32 pad       : 3;
    } flags84;
    /* 0x88 */ struct {
        u32 glyphCode : 12;
        u32 color     : 4;
        u32 tileIdx   : 10;
        u32 pad       : 6;
    } prev88;
} MenuTextGlyphSlot;

typedef struct MenuTextTileMgr {
    /* 0x00000 */ u32 cells[600];
    /* 0x00960 */ MenuTextSlot slots[350];
    /* 0x12048 */ u8 unk_12048[0xD0];
    /* 0x12118 */ MenuTextGlyphSlot oamSlots[120];
    /* 0x162B8 */ u8 unk_162B8[8];
    /* 0x162C0 */ MenuTextQueueCtrl *altQueuePtr;
    /* 0x162C4 */ u8 unk_162C4[8];
    /* 0x162CC */ MenuTextQueueCtrl *queuePtr;
    /* 0x162D0 */ u8 unk_162D0[0x5992];
    /* 0x1BC62 */ u16 activeSlotCount;
    /* 0x1BC64 */ u16 oamGlyphCount;
} MenuTextTileMgr;

extern u16 data_02072f00[];
extern u8 data_027e0000[];
extern u8 data_ov001_021dd220[];
extern u8 data_ov001_021e1d3c[];

extern void func_02002868(const void *src, void *dst, u32 size);
extern void func_020028ac(const void *src, void *dst, u32 size);
extern u16 func_02014360(s32 enable);
extern u16 func_02014390(s32 enable);
extern void func_0201616c(u32 mask);
extern u32 func_020161b4(u32 mask);
extern void func_020162b8(u32 mask, void (*handler)(void));
extern void func_020178b8(const void *buf, u32 size);
extern u32 func_02018ae0(void);
extern void MenuText_ClearBuffers(MenuTextTileMgr *mgr, u16 flag);
extern MenuSpritePackHdr *MenuObj_GetSpritePackEntry(u16 animId);
extern void MenuObj_LoadNcgSlice(u16 animId, u16 bank, u16 srcOffset, u16 size, u32 dstOffset);

void MenuGfx_CopyTileRows(const void *src, void *dst, u32 cols, u32 rows);
void MenuGfx_DummyVBlankIrqHandler(void);
void MenuGfx_DummyHBlankIrqHandler(void);

static inline u16 MenuGfx_DisableIrq(void) {
    u16 prev = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 0;
    return prev;
}

static inline u16 MenuGfx_EnableIrq(void) {
    u16 prev = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    return prev;
}

/* Reverse emission order for mwccarm 1.2/sp4 */

void MenuGfx_FlushSpriteSlots(MenuSpriteSlot *slots) {
    u16 i = 0;

    do {
        if (slots->flags34.bit0 && slots->chunkCount != 0) {
            MenuSpritePackHdr *hdr = MenuObj_GetSpritePackEntry(slots->animId);
            u16 maxBytes = hdr->tileCount << 5;
            u16 totalBytes = 0;
            u16 j = 0;
            MenuSpriteChunk *chunk = slots->chunks;
            u32 dstOffset = slots->vramOffset;

            for (; j < slots->chunkCount; j++, chunk++) {
                u16 chunkBytes = chunk->tileCount << 5;

                totalBytes += chunkBytes;
                if (totalBytes > maxBytes) {
                    break;
                }
                MenuObj_LoadNcgSlice(slots->animId, slots->flags34.bank, chunk->srcOffset,
                                    chunkBytes, dstOffset);
                dstOffset += chunkBytes;
            }
            slots->chunkCount = 0;
        }
        i++;
        slots++;
    } while (i < 6);
}

void MenuText_FlushBgTilesMain(MenuTextTileMgr *mgr) {
    u16 remaining = mgr->activeSlotCount;
    MenuTextSlot *slot = mgr->slots;

    if (remaining != 0) {
        do {
            if (!slot->flags.bit17) {
                func_020178b8(slot->tilesA, 0x60);
                func_020178b8(slot->tilesB, 0x60);
                func_020028ac(slot->tilesA, slot->vramPtr, 0x60);
                func_020028ac(slot->tilesB, (u8 *)slot->vramPtr + 0x400, 0x60);
                remaining--;
                slot->flags.bit17 = 1;
            }
            slot++;
        } while (slot < &mgr->slots[350] && remaining != 0);
    }
    if (mgr->activeSlotCount != 0) {
        MenuGfx_CopyTileRows(data_ov001_021dd220, (void *)0x0601D000, 0x20, 0x18);
    }
    MenuText_ClearBuffers(mgr, 1);
    mgr->altQueuePtr->count = 0;
}

void MenuText_FlushBgTilesSub(MenuTextTileMgr *mgr) {
    u16 remaining = mgr->activeSlotCount;
    MenuTextSlot *slot = mgr->slots;

    if (remaining != 0) {
        do {
            if (!slot->flags.bit17) {
                func_020178b8(slot->tilesA, 0x60);
                func_020178b8(slot->tilesB, 0x60);
                func_020028ac(slot->tilesA, slot->vramPtr, 0x60);
                func_020028ac(slot->tilesB, (u8 *)slot->vramPtr + 0x400, 0x60);
                remaining--;
                slot->flags.bit17 = 1;
            }
            slot++;
        } while (slot < &mgr->slots[350] && remaining != 0);
    }
    if (mgr->activeSlotCount != 0) {
        MenuGfx_CopyTileRows(data_ov001_021e1d3c, (void *)0x0620E000, 0x20, 0x18);
    }
    MenuText_ClearBuffers(mgr, 1);
    mgr->altQueuePtr->count = 0;
}

void MenuText_FlushOamTilesMain(MenuTextTileMgr *mgr) {
    MenuTextGlyphSlot *slot = mgr->oamSlots;
    u16 remaining = mgr->oamGlyphCount;
    u16 i;

    if (remaining != 0) {
        do {
            if (!slot->flags84.cached && !slot->flags84.isCtrl) {
                func_020178b8(slot->topTiles, 0x40);
                func_020178b8(slot->botTiles, 0x40);
                func_020028ac(slot->topTiles, (void *)slot->vramAddr, 0x40);
                func_020028ac(slot->botTiles, (void *)(slot->vramAddr + 0x40), 0x40);
            }
            remaining--;
            slot++;
        } while (remaining != 0);
    }

    for (i = mgr->oamGlyphCount; i < 0x50; i++) {
        mgr->oamSlots[i].prev88.tileIdx = 0x3FF;
        mgr->oamSlots[i].prev88.color = mgr->oamSlots[i].prev88.tileIdx;
        mgr->oamSlots[i].prev88.glyphCode = mgr->oamSlots[i].prev88.color;
    }

    mgr->queuePtr->count = 0;
    mgr->oamGlyphCount = 0;
}

void MenuText_FlushOamTilesSub(MenuTextTileMgr *mgr) {
    MenuTextGlyphSlot *slot = mgr->oamSlots;
    u16 remaining = mgr->oamGlyphCount;
    u16 i;

    if (remaining != 0) {
        do {
            if (!slot->flags84.cached && !slot->flags84.isCtrl) {
                func_020178b8(slot->topTiles, 0x40);
                func_020178b8(slot->botTiles, 0x40);
                func_020028ac(slot->topTiles, (void *)slot->vramAddr, 0x40);
                func_020028ac(slot->botTiles, (void *)(slot->vramAddr + 0x40), 0x40);
            }
            remaining--;
            slot++;
        } while (remaining != 0);
    }

    for (i = mgr->oamGlyphCount; i < 0x50; i++) {
        mgr->oamSlots[i].prev88.tileIdx = 0x3FF;
        mgr->oamSlots[i].prev88.color = mgr->oamSlots[i].prev88.tileIdx;
        mgr->oamSlots[i].prev88.glyphCode = mgr->oamSlots[i].prev88.color;
    }

    mgr->queuePtr->count = 0;
    mgr->oamGlyphCount = 0;
}

void MenuGfx_FlushMainBgBuffers(void *unused, ScreenBuf *screen) {
    if (screen->unk_4b00 != 0) {
        func_020178b8(screen->bg0, 0x1000);
        func_02002868(screen->bg0, (void *)0x0601C000, 0x1000);
    }
    if (screen->unk_4b04 != 0) {
        func_020178b8(screen->bg1, 0x1000);
        func_02002868(screen->bg1, (void *)0x0601D000, 0x1000);
    }
    if (screen->unk_4b08 != 0) {
        func_020178b8(screen->bg2, 0x1000);
        func_02002868(screen->bg2, (void *)0x0601E000, 0x1000);
    }
    if (screen->unk_4b0c != 0) {
        func_020178b8(screen->bg3, 0x800);
        func_02002868(screen->bg3, (void *)0x0601F000, 0x800);
    }
    screen->unk_4b00 = screen->unk_4b04 = screen->unk_4b08 = screen->unk_4b0c = 0;
}

void MenuGfx_FlushSubBgBuffers(void *unused, ScreenBuf *screen) {
    if (screen->unk_4b00 != 0) {
        func_020178b8(screen->bg0, 0x1000);
        func_02002868(screen->bg0, (void *)0x06207000, 0x1000);
    }
    if (screen->unk_4b04 != 0) {
        func_020178b8(screen->bg1, 0x1000);
        func_02002868(screen->bg1, (void *)0x0620E000, 0x1000);
    }
    if (screen->unk_4b08 != 0) {
        func_020178b8(screen->bg2, 0x1000);
        func_02002868(screen->bg2, (void *)0x0620F000, 0x1000);
    }
    if (screen->unk_4b0c != 0) {
        func_020178b8(screen->bg3, 0x800);
        func_02002868(screen->bg3, (void *)0x06206800, 0x800);
    }
    screen->unk_4b00 = screen->unk_4b04 = screen->unk_4b08 = screen->unk_4b0c = 0;
}

void MenuGfx_CopyTileRows(const void *src, void *dst, u32 cols, u32 rows) {
    const u8 *srcPtr = (const u8 *)src;
    u8 *dstPtr = (u8 *)dst;
    u16 i = 0;
    u32 rowBytes;

    if (rows == 0) {
        return;
    }
    rowBytes = cols << 1;
    do {
        func_020178b8(srcPtr, rowBytes);
        func_02002868(srcPtr, dstPtr, rowBytes);
        i++;
        srcPtr += 0x40;
        dstPtr += 0x40;
    } while (i < rows);
}

void MenuGfx_InitIrqs(void) {
    if (data_02072f00[3] != 0) {
        MenuGfx_DisableIrq();
        func_0201616c(2);
        func_02014390(0);
        *(vu16 *)0x04000004 &= ~0x20;
        MenuGfx_EnableIrq();
        func_02018ae0();
    } else {
        MenuGfx_DisableIrq();
        func_020162b8(1, MenuGfx_DummyVBlankIrqHandler);
        func_020162b8(2, MenuGfx_DummyHBlankIrqHandler);
        func_0201616c(3);
        func_02014360(0);
        func_02014390(0);
        *(vu16 *)0x04000004 &= ~0x20;
        MenuGfx_EnableIrq();
        func_02018ae0();
    }
}

void MenuGfx_TeardownIrqs(void) {
    if (data_02072f00[3] != 0) {
        MenuGfx_DisableIrq();
        func_020162b8(1, MenuGfx_DummyVBlankIrqHandler);
        func_020162b8(2, MenuGfx_DummyHBlankIrqHandler);
        func_0201616c(3);
        func_02014360(0);
        func_02014390(0);
        *(vu16 *)0x04000004 &= ~0x20;
        MenuGfx_EnableIrq();
        func_02018ae0();
    }
}

void MenuGfx_DummyVBlankIrqHandler(void) {
    *(vu32 *)(data_027e0000 + 0x3FF8) |= 1;
}

void MenuGfx_DummyHBlankIrqHandler(void) {
    *(vu32 *)(data_027e0000 + 0x3FF8) |= 2;
}

void MenuGfx_EnableVBlankIrq(void) {
    MenuGfx_DisableIrq();
    func_020161b4(1);
    func_02014360(1);
    MenuGfx_EnableIrq();
}

void MenuGfx_DisableVBlankIrq(void) {
    MenuGfx_DisableIrq();
    func_0201616c(1);
    func_02014360(0);
    MenuGfx_EnableIrq();
}

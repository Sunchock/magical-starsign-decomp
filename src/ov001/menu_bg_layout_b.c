#include "file.h"
#include "menu.h"

typedef struct Rect16 {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
} Rect16;

typedef struct BgTileEntry {
    u16 tile : 10;
    u16 hflip : 1;
    u16 vflip : 1;
    u16 pal : 4;
} BgTileEntry;

typedef struct MenuBgUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00 : 17;
        u32 bit17 : 1;
        u32 bit18 : 1;
        u32 unk_13 : 13;
    } flagsA24; /* +0xA24 */
} MenuBgUiFlags;

typedef struct MenuBgDirtyState {
    u8 unk_00[0xBCC];
    u32 unk_BCC; /* +0xBCC (main BG1 dirty flag) */
    u32 unk_BD0; /* +0xBD0 (main BG2 dirty flag) */
} MenuBgDirtyState;

extern MenuBgDirtyState data_ov001_021e0158;
extern u8 data_ov001_021e0d3c[];
extern MenuBgUiFlags data_ov001_021ed158;
extern MenuState data_ov001_021eda58;
extern MenuLayoutState data_ov001_02233258;

extern void *Heap_Alloc(u32 size);
extern void Heap_Free(void *ptr);
extern void Mem_Copy(const void *src, void *dst, u32 size);
extern void Gx2d_ClearBgRect(u8 *gx, const Rect16 *rect, s32 bg, s32 markDirty);

extern void Menu_LoadCommonEntry(s32 entryIdx, void *dst, s32 size);
extern void Menu_LoadLangEntry(s32 entryIdx, void *dst, s32 size);
extern void AreaMap_LoadCommonEntry(s32 entryIdx, void *dst, s32 size);
extern void AreaMap_LoadLangEntry(s32 entryIdx, void *dst, s32 size);

extern BgTileEntry *Menu_GetMainBg1TilePtr_2(u32 tx, u32 ty);
extern BgTileEntry *Menu_GetMainBg1TilePtr_3(u32 tx, u32 ty);
extern void *Menu_GetMainBg2TilePtr(u32 tx, u32 ty);
extern void Menu_LoadMainBg3LangLayoutOnce(s32 layoutId);

void AreaMap_LoadLangOverlayTilemap(s32 entryIdx);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_SetupSubBg_ClearBg2_3(void) {
    if (data_ov001_021eda58.unk_CC == 0x12) {
        return;
    }
    if (data_ov001_02233258.flags24.bit1 != 0) {
        Rect16 rect;
        rect.x = 0;
        rect.y = 0xC0;
        rect.w = 0x100;
        rect.h = 0x140;
        Gx2d_ClearBgRect(data_ov001_021e0d3c, &rect, 2, 1);
    } else {
        Gx2d_ClearBgRect(data_ov001_021e0d3c, NULL, 2, 1);
    }
    Menu_LoadMainBg3LangLayoutOnce(2);
    data_ov001_021eda58.unk_CC = 0x12;
}

void Menu_SetupSubBg_ClearBg2_2(void) {
    if (data_ov001_021eda58.unk_CC == 0x12) {
        return;
    }
    if (data_ov001_02233258.flags24.bit1 != 0) {
        Rect16 rect;
        rect.x = 0;
        rect.y = 0xC0;
        rect.w = 0x100;
        rect.h = 0x140;
        Gx2d_ClearBgRect(data_ov001_021e0d3c, &rect, 2, 1);
    } else {
        Gx2d_ClearBgRect(data_ov001_021e0d3c, NULL, 2, 1);
    }
    Menu_LoadMainBg3LangLayoutOnce(2);
    data_ov001_021eda58.unk_CC = 0x12;
}

void Menu_SetupSubBg_ClearBg2_1(void) {
    if (data_ov001_021eda58.unk_CC == 0x12) {
        return;
    }
    if (data_ov001_02233258.flags24.bit1 != 0) {
        Rect16 rect;
        rect.x = 0;
        rect.y = 0xC0;
        rect.w = 0x100;
        rect.h = 0x140;
        Gx2d_ClearBgRect(data_ov001_021e0d3c, &rect, 2, 1);
    } else {
        Gx2d_ClearBgRect(data_ov001_021e0d3c, NULL, 2, 1);
    }
    Menu_LoadMainBg3LangLayoutOnce(2);
    data_ov001_021eda58.unk_CC = 0x12;
}

void Menu_SetupSubBg_ClearBg2_0(void) {
    if (data_ov001_021eda58.unk_CC == 0x12) {
        return;
    }
    if (data_ov001_02233258.flags24.bit1 != 0) {
        Rect16 rect;
        rect.x = 0;
        rect.y = 0xC0;
        rect.w = 0x100;
        rect.h = 0x140;
        Gx2d_ClearBgRect(data_ov001_021e0d3c, &rect, 2, 1);
    } else {
        Gx2d_ClearBgRect(data_ov001_021e0d3c, NULL, 2, 1);
    }
    Menu_LoadMainBg3LangLayoutOnce(2);
    data_ov001_021eda58.unk_CC = 0x12;
}

void Menu_LoadLangBg2Tilemap(s32 entryIdx) {
    void *src;
    void *dst;
    void *bgDst;

    if (data_ov001_021eda58.unk_CE == entryIdx) {
        return;
    }
    data_ov001_021eda58.unk_CE = (s16)entryIdx;
    src = Heap_Alloc(0x800);
    dst = Heap_Alloc(0x800);
    Menu_LoadLangEntry(entryIdx, src, -1);
    LZ_Decompress(src, dst);
    bgDst = Menu_GetMainBg2TilePtr(0, 0);
    Mem_Copy(dst, bgDst, 0x800);
    Heap_Free(src);
    Heap_Free(dst);
    data_ov001_021e0158.unk_BD0 = 1;
}

void Menu_LoadLangBg2TilemapRows(s32 entryIdx, s32 startRow, s32 rowCount) {
    void *src;
    void *dst;
    void *srcRow;

    src = Heap_Alloc(0x800);
    dst = Heap_Alloc(0x800);
    Menu_LoadLangEntry(entryIdx, src, -1);
    LZ_Decompress(src, dst);
    srcRow = (u8 *)dst + (startRow << 6);
    Mem_Copy(srcRow, Menu_GetMainBg2TilePtr(0, (u32)startRow), (u32)(rowCount << 6));
    Heap_Free(src);
    Heap_Free(dst);
    data_ov001_021e0158.unk_BD0 = 1;
}

void Menu_LoadCommonBg1Tilemap(s32 entryIdx) {
    void *src;
    BgTileEntry *dst;
    BgTileEntry *srcRow;
    BgTileEntry *dstRow;
    u16 row;
    u16 col;

    if (data_ov001_021eda58.unk_CE == entryIdx) {
        return;
    }
    data_ov001_021eda58.unk_CE = (s16)entryIdx;
    src = Heap_Alloc(0x800);
    dst = (BgTileEntry *)Heap_Alloc(0x800);
    Menu_LoadCommonEntry(entryIdx, src, -1);
    LZ_Decompress(src, dst);
    srcRow = dst;
    dstRow = Menu_GetMainBg1TilePtr_3(0, 0);
    row = 0;
    do {
        col = 0;
        do {
            dstRow[col] = srcRow[col];
            dstRow[col].pal += 0xC;
            col++;
        } while (col < 0x20);
        row++;
        srcRow += 0x20;
        dstRow += 0x20;
    } while (row < 0x20);
    Heap_Free(src);
    Heap_Free(dst);
    data_ov001_021e0158.unk_BCC = 1;
}

void AreaMap_LoadBg1Tilemap(s32 entryIdx) {
    void *src;
    BgTileEntry *dst;
    BgTileEntry *srcRow;
    BgTileEntry *dstRow;
    u16 row;
    u16 col;

    src = Heap_Alloc(0x800);
    dst = (BgTileEntry *)Heap_Alloc(0x800);
    if (data_ov001_021ed158.flagsA24.bit17 != 0) {
        AreaMap_LoadLangEntry(entryIdx, src, -1);
    } else {
        AreaMap_LoadCommonEntry(entryIdx, src, -1);
    }
    LZ_Decompress(src, dst);
    srcRow = dst;
    dstRow = Menu_GetMainBg1TilePtr_2(0, 0);
    row = 0;
    do {
        col = 0;
        do {
            dstRow[col] = srcRow[col];
            dstRow[col].pal += 8;
            col++;
        } while (col < 0x20);
        row++;
        srcRow += 0x20;
        dstRow += 0x20;
    } while (row < 0x20);
    Heap_Free(src);
    Heap_Free(dst);
    if (data_ov001_021ed158.flagsA24.bit18 != 0) {
        AreaMap_LoadLangOverlayTilemap(entryIdx);
    }
    data_ov001_021ed158.flagsA24.bit17 = 0;
    data_ov001_021ed158.flagsA24.bit18 = 0;
    data_ov001_021e0158.unk_BCC = 1;
}

void AreaMap_LoadLangOverlayTilemap(s32 entryIdx) {
    void *src;
    BgTileEntry *dst;
    BgTileEntry *srcRow;
    BgTileEntry *dstRow;
    u16 row;
    u16 col;

    src = Heap_Alloc(0x800);
    dst = (BgTileEntry *)Heap_Alloc(0x800);
    AreaMap_LoadLangEntry(entryIdx, src, -1);
    LZ_Decompress(src, dst);
    srcRow = dst;
    dstRow = Menu_GetMainBg1TilePtr_2(0, 0);
    row = 0;
    do {
        col = 0;
        do {
            if (srcRow[col].tile != 0) {
                dstRow[col] = srcRow[col];
                dstRow[col].tile += 0x280;
                dstRow[col].pal += 8;
            }
            col++;
        } while (col < 0x20);
        row++;
        srcRow += 0x20;
        dstRow += 0x20;
    } while (row < 0x20);
    Heap_Free(src);
    Heap_Free(dst);
}

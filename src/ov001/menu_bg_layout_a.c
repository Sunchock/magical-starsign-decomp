#include "file.h"
#include "gfx.h"
#include "menu.h"

typedef union MenuBgTile {
    u16 raw;
    struct {
        u16 tileData : 12;
        u16 pal : 4;
    } bits;
} MenuBgTile;

typedef struct MenuBgUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00 : 4;
        u32 bit4 : 1;
        u32 bit5 : 1;
        u32 rest : 26;
    } flags_A24;
} MenuBgUiFlags;

typedef struct MenuMainBgDirtyState {
    u8 unk_00[0x6E8];
    u32 bg1Dirty; /* +0x6E8 */
    u32 bg2Dirty; /* +0x6EC */
    u32 bg3Dirty; /* +0x6F0 */
} MenuMainBgDirtyState;

typedef struct MenuSubBgDirtyState {
    u8 unk_00[0xBCC];
    u32 bg1Dirty; /* +0xBCC */
    u32 bg2Dirty; /* +0xBD0 */
    u32 bg3Dirty; /* +0xBD4 */
} MenuSubBgDirtyState;

extern MenuState data_ov001_021eda58;
extern MenuBgUiFlags data_ov001_021ed158;
extern MenuMainBgDirtyState data_ov001_021e5158;
extern MenuSubBgDirtyState data_ov001_021e0158;
extern ScreenBuf data_ov001_021e0d3c;
extern ScreenBuf data_ov001_021dc220;

extern void *Heap_Alloc(u32 size);
extern void Heap_Free(void *ptr);
extern void Mem_Copy(const void *src, void *dst, u32 size);
extern void Mem_Zero(void *dst, u32 size);
extern void *Gx2d_GetBgTilePtr(void *gx, s32 bg, u32 tx, u32 ty);
extern void Menu_LoadLangEntry(s32 entryIdx, void *dst, s32 size);
extern void Menu_LoadCommonEntry(s32 entryIdx, void *dst, s32 size);
extern void *Menu_GetSubBg1TilePtr(u32 tx, u32 ty);
extern void *Menu_GetMainBg1TilePtr_1(u32 tx, u32 ty);
extern void *Menu_GetSubBg1TilePtr_2(u32 tx, u32 ty);
extern void *Menu_GetSubBg2TilePtr(u32 tx, u32 ty);
extern void *Menu_GetMainBg2TilePtr(u32 tx, u32 ty);

static inline void Menu_CopyTilemapWithPal12(const MenuBgTile *src, MenuBgTile *dst) {
    u16 row;
    u16 col;

    row = 0;
    do {
        col = 0;
        do {
            dst[col].raw = src[col].raw;
            dst[col].bits.pal += 0xC;
            col++;
        } while (col < 0x20);
        row++;
        src += 0x20;
        dst += 0x20;
    } while (row < 0x20);
}

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_LoadSubBg1CommonLayout(s32 entryIdx) {
    void *compBuf = Heap_Alloc(0x800);
    void *decompBuf = Heap_Alloc(0x800);
    MenuBgTile *dst;

    Menu_LoadCommonEntry(entryIdx, compBuf, -1);
    LZ_Decompress(compBuf, decompBuf);
    dst = (MenuBgTile *)Menu_GetMainBg1TilePtr_1(0, 0);
    Menu_CopyTilemapWithPal12((const MenuBgTile *)decompBuf, dst);
    Heap_Free(compBuf);
    Heap_Free(decompBuf);
    data_ov001_021e0158.bg1Dirty = 1;
}

void Menu_LoadSubBg3LangLayoutOnce(s32 entryIdx) {
    void *compBuf;
    void *decompBuf;

    if (data_ov001_021ed158.flags_A24.bit4 != 0) {
        return;
    }
    data_ov001_021ed158.flags_A24.bit4 = 1;
    compBuf = Heap_Alloc(0x800);
    decompBuf = Heap_Alloc(0x800);
    Menu_LoadLangEntry(entryIdx, compBuf, -1);
    LZ_Decompress(compBuf, decompBuf);
    Mem_Copy(decompBuf, Gx2d_GetBgTilePtr(&data_ov001_021dc220, 3, 0, 0), 0x800);
    Heap_Free(compBuf);
    Heap_Free(decompBuf);
    data_ov001_021e0158.bg3Dirty = 1;
}

void Menu_LoadMainBg2LangLayoutCached(s32 entryIdx) {
    void *compBuf;
    void *decompBuf;

    if (data_ov001_021eda58.unk_D0 == entryIdx) {
        return;
    }
    data_ov001_021eda58.unk_D0 = (s16)entryIdx;
    compBuf = Heap_Alloc(0x800);
    decompBuf = Heap_Alloc(0x800);
    Menu_LoadLangEntry(entryIdx, compBuf, -1);
    LZ_Decompress(compBuf, decompBuf);
    Mem_Copy(decompBuf, Menu_GetSubBg2TilePtr(0, 0), 0x800);
    Heap_Free(compBuf);
    Heap_Free(decompBuf);
    data_ov001_021e5158.bg2Dirty = 1;
}

void Menu_LoadMainBg1CommonLayoutCached(s32 entryIdx) {
    void *compBuf;
    void *decompBuf;
    MenuBgTile *dst;

    if (data_ov001_021eda58.unk_D0 == entryIdx) {
        return;
    }
    data_ov001_021eda58.unk_D0 = (s16)entryIdx;
    compBuf = Heap_Alloc(0x800);
    decompBuf = Heap_Alloc(0x800);
    Menu_LoadCommonEntry(entryIdx, compBuf, -1);
    LZ_Decompress(compBuf, decompBuf);
    dst = (MenuBgTile *)Menu_GetSubBg1TilePtr_2(0, 0);
    Menu_CopyTilemapWithPal12((const MenuBgTile *)decompBuf, dst);
    Heap_Free(compBuf);
    Heap_Free(decompBuf);
    data_ov001_021e5158.bg1Dirty = 1;
}

void Menu_LoadMainBg1CommonLayout(s32 entryIdx) {
    void *compBuf = Heap_Alloc(0x800);
    void *decompBuf = Heap_Alloc(0x800);
    MenuBgTile *dst;

    Menu_LoadCommonEntry(entryIdx, compBuf, -1);
    LZ_Decompress(compBuf, decompBuf);
    dst = (MenuBgTile *)Menu_GetSubBg1TilePtr(0, 0);
    Menu_CopyTilemapWithPal12((const MenuBgTile *)decompBuf, dst);
    Heap_Free(compBuf);
    Heap_Free(decompBuf);
    data_ov001_021e5158.bg1Dirty = 1;
}

void Menu_LoadMainBg3LangLayoutOnce(s32 entryIdx) {
    void *compBuf;
    void *decompBuf;

    if (data_ov001_021ed158.flags_A24.bit5 != 0) {
        return;
    }
    data_ov001_021ed158.flags_A24.bit5 = 1;
    compBuf = Heap_Alloc(0x800);
    decompBuf = Heap_Alloc(0x800);
    Menu_LoadLangEntry(entryIdx, compBuf, -1);
    LZ_Decompress(compBuf, decompBuf);
    Mem_Copy(decompBuf, Gx2d_GetBgTilePtr(&data_ov001_021e0d3c, 3, 0, 0), 0x800);
    Heap_Free(compBuf);
    Heap_Free(decompBuf);
    data_ov001_021e5158.bg3Dirty = 1;
}

void Menu_ClearSubBg2Layout(void) {
    if (data_ov001_021eda58.unk_CE == 0x2D) {
        return;
    }
    data_ov001_021eda58.unk_CE = 0x2D;
    Mem_Zero(Menu_GetMainBg2TilePtr(0, 0), 0x800);
    data_ov001_021e0158.bg2Dirty = 1;
}

void Menu_ClearMainBg2Layout(void) {
    if (data_ov001_021eda58.unk_D0 == 0x2D) {
        return;
    }
    data_ov001_021eda58.unk_D0 = 0x2D;
    Mem_Zero(Menu_GetSubBg2TilePtr(0, 0), 0x800);
    data_ov001_021e5158.bg2Dirty = 1;
}

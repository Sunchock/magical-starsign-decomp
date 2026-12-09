#include "game_state.h"
#include "gfx.h"
#include "menu.h"

typedef struct MenuGfxState {
    u8 unk_00[0xF4];
    u16 unk_F4;         /* +0xF4 */
} MenuGfxState;

typedef struct MenuGfxPartyCounter {
    u8 unk_00[0xA2];
    u16 count;          /* +0xA2 */
} MenuGfxPartyCounter;

typedef struct MenuGfxUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00 : 17;
        u32 bit17  : 1;
        u32 bit18  : 1;
        u32 unk_13 : 13;
    } flagsA24;         /* +0xA24 */
} MenuGfxUiFlags;

typedef struct MenuGfxDirtyFlags {
    u8 unk_00[0x128];
    union {
        u32 raw;
        struct {
            u32 unk_00 : 24;
            u32 bit24  : 1;
            u32 unk_19 : 7;
        } bits;
    } flags_128;        /* +0x128 */
    u8 unk_12C[0x10];
    union {
        u32 raw;
        struct {
            u32 unk_00 : 13;
            u32 bit13  : 1;
            u32 unk_0E : 18;
        } bits;
    } flags_13C;        /* +0x13C */
} MenuGfxDirtyFlags;

typedef struct MenuGfxSlotCoord {
    u16 unk_00;         /* +0x00 */
    u16 unk_02;         /* +0x02 */
    u16 unk_04;         /* +0x04 */
    u16 unk_06;         /* +0x06 */
    s16 x;              /* +0x08 */
    s16 y;              /* +0x0A */
} MenuGfxSlotCoord;

typedef union MenuGfxBgSlotEntry {
    u16 raw;
    struct {
        u16 palOffset : 4;
        u16 slotIdx   : 4;
        u16 rest      : 8;
    } bits;
} MenuGfxBgSlotEntry;

typedef struct MenuGfxEnemySpriteState {
    u16 spriteId;       /* +0x00 */
    u16 unk_02;         /* +0x02 */
    u16 unk_04;         /* +0x04 */
    u16 unk_06;         /* +0x06 */
    s16 x;              /* +0x08 */
    s16 y;              /* +0x0A */
    u16 unk_0C;         /* +0x0C */
    u16 oamCount;       /* +0x0E */
    void *unk_10;       /* +0x10 */
    void *unk_14;       /* +0x14 */
    void *unk_18;       /* +0x18 */
} MenuGfxEnemySpriteState;

extern MenuGfxEnemySpriteState data_02072f20;

extern const MenuGfxSlotCoord data_ov001_021c5604[];
extern const MenuGfxSlotCoord data_ov001_021c564c[];
extern ScreenBuf data_ov001_021dc220;
extern ScreenBuf data_ov001_021e0d3c;
extern MenuGfxPartyCounter data_ov001_021e5958;
extern MenuGfxBgSlotEntry data_ov001_021e9d98[];
extern MenuGfxUiFlags data_ov001_021ed158;
extern MenuGfxState data_ov001_021eda58;
extern MenuGfxDirtyFlags data_ov001_02233158;
extern u8 data_ov001_0223b48c[];
extern u8 data_ov001_0223b58c[];
extern u8 data_ov001_0223b60c[];
extern u8 data_ov001_0223b7ac[];
extern u8 data_ov001_0223b84c[];
extern u8 data_ov001_0223b88c[];
extern u8 data_ov001_0223ba0c[];
extern u8 data_ov001_0223ef24[];
extern u8 data_ov001_0223fb24[];

extern void Mem_Copy(const void *src, void *dst, u32 size);
extern void func_020028ac(const void *src, void *dst, u32 size);
extern void func_02002f34(ScreenBuf *screen, const void *palSrc, u16 palSlot, u32 size);
extern void func_02004484(void *dst, s32 portraitId);
extern void func_020044f4(void *dst, s32 portraitId);
extern void func_0200455c(void *dst, s32 portraitId);
extern void func_020045cc(void *dst, s32 portraitId);
extern void Heap_Free(void *ptr);
extern void *Heap_Alloc(u32 size);
extern void LZ_Decompress16(const void *src, void *dst);
extern void AreaMap_LoadLangEntry(s32 entryIdx, void *dst, s32 size);
extern void AreaMap_LoadCommonEntry(s32 entryIdx, void *dst, s32 size);
extern void Menu_LoadCommonEntry(s32 entryIdx, void *dst, s32 size);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_UploadSubPartyPortraitGfx(void) {
    const u8 *tiles = data_ov001_0223ef24;
    const u8 *pal = data_ov001_0223fb24;
    u8 *vram = (u8 *)0x0640CC00;
    u16 i = 0;

    if (data_ov001_021e5958.count == 0) {
        return;
    }
    do {
        func_020028ac(tiles, vram, 0x200);
        func_02002f34(&data_ov001_021dc220, pal, (u16)(i + 0x19), 0x20);
        i++;
        tiles += 0x200;
        pal += 0x20;
        vram += 0x200;
    } while (i < data_ov001_021e5958.count);
}

void Menu_UploadSubPartyPortraitPalettes(void) {
    const u8 *pal = data_ov001_0223fb24;
    u16 i = 0;

    if (data_ov001_021e5958.count == 0) {
        return;
    }
    do {
        s32 slot = i + 0x19;
        func_02002f34(&data_ov001_021dc220, pal, (u16)slot, 0x20);
        if (data_ov001_02233158.flags_128.bits.bit24 != 0) {
            Mem_Copy(pal, data_ov001_0223b48c + slot * 0x20, 0x20);
        }
        i++;
        pal += 0x20;
    } while (i < data_ov001_021e5958.count);
}

void Menu_UploadMainPartyPortraitGfx(void) {
    const u8 *tiles = data_ov001_0223ef24;
    const u8 *pal = data_ov001_0223fb24;
    u8 *vram = (u8 *)0x0660CC00;
    u16 i = 0;

    if (data_ov001_021e5958.count == 0) {
        return;
    }
    do {
        func_020028ac(tiles, vram, 0x200);
        func_02002f34(&data_ov001_021e0d3c, pal, (u16)(i + 0x19), 0x20);
        i++;
        tiles += 0x200;
        pal += 0x20;
        vram += 0x200;
    } while (i < data_ov001_021e5958.count);
}

void Menu_UploadMainPartyPortraitPalettes(void) {
    const u8 *pal = data_ov001_0223fb24;
    u16 i = 0;

    if (data_ov001_021e5958.count == 0) {
        return;
    }
    do {
        s32 slot = i + 0x19;
        func_02002f34(&data_ov001_021e0d3c, pal, (u16)slot, 0x20);
        if (data_ov001_02233158.flags_13C.bits.bit13 != 0) {
            Mem_Copy(pal, data_ov001_0223b88c + slot * 0x20, 0x20);
        }
        i++;
        pal += 0x20;
    } while (i < data_ov001_021e5958.count);
}

void Menu_LoadSubSinglePortraitGfx(s32 portraitId) {
    void *tilesBuf = Heap_Alloc(0x800);
    void *palBuf = Heap_Alloc(0x20);

    func_020045cc(tilesBuf, portraitId);
    func_020028ac(tilesBuf, (void *)0x0640CC00, 0x800);
    func_0200455c(palBuf, portraitId);
    func_02002f34(&data_ov001_021dc220, palBuf, 0x19, 0x20);
    if (data_ov001_02233158.flags_128.bits.bit24 != 0) {
        Mem_Copy(palBuf, data_ov001_0223b7ac, 0x20);
    }
    Heap_Free(tilesBuf);
    Heap_Free(palBuf);
}

void Menu_LoadSubBgCommonTileset(s32 presetIdx) {
    void *buf = Heap_Alloc(0x8000);
    u16 baseEntry = (u16)(presetIdx * 3);

    Menu_LoadCommonEntry((u16)baseEntry, buf, -1);
    LZ_Decompress16(buf, (void *)0x06008000);
    Menu_LoadCommonEntry((u16)(baseEntry + 1), buf, 0x60);
    func_02002f34(&data_ov001_021dc220, buf, 0xC, 0x60);
    if (data_ov001_02233158.flags_128.bits.bit24 != 0) {
        Mem_Copy(buf, data_ov001_0223b60c, 0x60);
    }
    Heap_Free(buf);
}

void Menu_LoadMainBgCommonTileset(s32 presetIdx) {
    void *buf = Heap_Alloc(0x8000);
    u16 baseEntry = (u16)(presetIdx * 3);

    Menu_LoadCommonEntry((u16)baseEntry, buf, -1);
    LZ_Decompress16(buf, (void *)0x06208000);
    Menu_LoadCommonEntry((u16)(baseEntry + 1), buf, 0x60);
    func_02002f34(&data_ov001_021e0d3c, buf, 0xC, 0x60);
    if (data_ov001_02233158.flags_13C.bits.bit13 != 0) {
        Mem_Copy(buf, data_ov001_0223ba0c, 0x60);
    }
    Heap_Free(buf);
}

void AreaMap_LoadSubBgTileset(u32 mapId) {
    void *buf;
    u16 baseEntry;
    s32 nextEntry;

    data_ov001_021ed158.flagsA24.bit17 = 0;
    data_ov001_021ed158.flagsA24.bit18 = 0;
    buf = Heap_Alloc(0x8000);
    baseEntry = (u16)(mapId << 2);
    if (g_GameState.flags.bits.language == 2 && mapId == 0xD) {
        AreaMap_LoadLangEntry((u16)baseEntry, buf, -1);
        LZ_Decompress16(buf, (void *)0x06008000);
        nextEntry = baseEntry + 1;
        AreaMap_LoadCommonEntry((u16)nextEntry, buf, 0x80);
        func_02002f34(&data_ov001_021dc220, buf, 8, 0x80);
        AreaMap_LoadLangEntry((u16)nextEntry, buf, 0x40);
        func_02002f34(&data_ov001_021dc220, buf, 8, 0x40);
        data_ov001_021ed158.flagsA24.bit17 = 1;
        if (data_ov001_02233158.flags_128.bits.bit24 != 0) {
            Mem_Copy(buf, data_ov001_0223b58c, 0x80);
        }
        Heap_Free(buf);
        return;
    }

    AreaMap_LoadCommonEntry((u16)baseEntry, buf, -1);
    LZ_Decompress16(buf, (void *)0x06008000);
    nextEntry = baseEntry + 1;
    AreaMap_LoadCommonEntry((u16)nextEntry, buf, 0x80);
    func_02002f34(&data_ov001_021dc220, buf, 8, 0x80);
    if (data_ov001_02233158.flags_128.bits.bit24 != 0) {
        Mem_Copy(buf, data_ov001_0223b58c, 0x80);
    }
    if (g_GameState.flags.bits.language != 0) {
        AreaMap_LoadLangEntry((u16)baseEntry, buf, -1);
        LZ_Decompress16(buf, (void *)0x0600D000);
        data_ov001_021ed158.flagsA24.bit18 = 1;
        AreaMap_LoadLangEntry((u16)nextEntry, buf, 0x40);
        func_02002f34(&data_ov001_021dc220, buf, 8, 0x40);
        if (data_ov001_02233158.flags_128.bits.bit24 != 0) {
            Mem_Copy(buf, data_ov001_0223b58c, 0x40);
        }
    }
    Heap_Free(buf);
}

void Menu_LoadSubBgSlotPortraitGfx(s32 isAlt) {
    void *tilesBuf = Heap_Alloc(0x200);
    void *palBuf = Heap_Alloc(0x20);
    u16 i = 0;

    if (data_ov001_021eda58.unk_F4 != 0) {
        u8 *vram = (u8 *)0x06008200;
        const MenuGfxBgSlotEntry *entry = data_ov001_021e9d98;

        do {
            u16 iconId;

            if (isAlt != 0) {
                iconId = data_ov001_021c564c[entry->bits.slotIdx].unk_02;
            } else if (i == 0) {
                if (g_GameState.flags.bits.heroGender == 0) {
                    iconId = 1;
                } else {
                    iconId = 2;
                }
            } else {
                iconId = data_ov001_021c5604[entry->bits.slotIdx].unk_02;
            }
            func_020044f4(tilesBuf, iconId);
            func_020028ac(tilesBuf, vram, 0x200);
            func_02004484(palBuf, iconId);
            func_02002f34(&data_ov001_021dc220, palBuf, (u16)(entry->bits.palOffset + 8), 0x20);
            i++;
            vram += 0x200;
            entry++;
        } while (i < data_ov001_021eda58.unk_F4);
    }
    Heap_Free(tilesBuf);
    Heap_Free(palBuf);
}

void Menu_LoadMainBgSlotPortraitGfx(s32 isAlt) {
    void *tilesBuf = Heap_Alloc(0x200);
    void *palBuf = Heap_Alloc(0x20);
    u16 i = 0;

    if (data_ov001_021eda58.unk_F4 != 0) {
        u8 *vram = (u8 *)0x06208200;
        const MenuGfxBgSlotEntry *entry = data_ov001_021e9d98;

        do {
            u16 iconId;

            if (isAlt != 0) {
                iconId = data_ov001_021c564c[entry->bits.slotIdx].unk_02;
            } else if (i == 0) {
                if (g_GameState.flags.bits.heroGender == 0) {
                    iconId = 1;
                } else {
                    iconId = 2;
                }
            } else {
                iconId = data_ov001_021c5604[entry->bits.slotIdx].unk_02;
            }
            func_020044f4(tilesBuf, iconId);
            func_020028ac(tilesBuf, vram, 0x200);
            func_02004484(palBuf, iconId);
            func_02002f34(&data_ov001_021e0d3c, palBuf, (u16)(entry->bits.palOffset + 8), 0x20);
            i++;
            vram += 0x200;
            entry++;
        } while (i < data_ov001_021eda58.unk_F4);
    }
    Heap_Free(tilesBuf);
    Heap_Free(palBuf);
}

void Menu_LoadSubObjCommonTileset(s32 idx) {
    void *buf = Heap_Alloc(0x8000);
    u16 baseEntry = (u16)(idx * 2 + 0x30);

    Menu_LoadCommonEntry((u16)baseEntry, buf, -1);
    LZ_Decompress16(buf, (void *)0x06408000);
    Menu_LoadCommonEntry((u16)(baseEntry + 1), buf, 0x20);
    func_02002f34(&data_ov001_021dc220, buf, 0x1E, 0x20);
    if (data_ov001_02233158.flags_128.bits.bit24 != 0) {
        Mem_Copy(buf, data_ov001_0223b84c, 0x20);
    }
    Heap_Free(buf);
}

void Bestiary_UploadSubEnemySpriteGfx(void) {
    func_020028ac(data_02072f20.unk_10, (void *)0x0640BC00, data_02072f20.unk_0C << 5);
    func_02002f34(&data_ov001_021dc220, data_02072f20.unk_14, (u16)(data_02072f20.unk_04 + 0x10), 0x20);
}

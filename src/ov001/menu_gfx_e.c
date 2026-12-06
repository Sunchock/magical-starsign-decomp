#include "character.h"
#include "game_state.h"
#include "gfx.h"
#include "menu.h"

typedef struct MenuSlotCoord {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
    s16 x;
    s16 y;
} MenuSlotCoord;

typedef struct MenuPartyCounter {
    u8 unk_00[0xA2];
    u16 count;
} MenuPartyCounter;

typedef struct MenuGfxDirtyFlags {
    u8 unk_00[0x128];
    union {
        u32 raw;
        struct {
            u32 unk_00 : 24;
            u32 bit24 : 1;
            u32 unk_19 : 7;
        } bits;
    } flags_128; /* +0x128 */
} MenuGfxDirtyFlags;

typedef struct MenuGfxSprite {
    s16 unk_00;
    s16 unk_02;
    u8 unk_04[8];
    u32 unk_0C;
    u8 unk_10[0x0A];
    u16 unk_1A;
    u8 unk_1C[4];
    u16 unk_20;
    u16 unk_22;
    s16 unk_24;
    s16 unk_26;
    u16 unk_28;
    u16 unk_2A;
    u16 unk_2C;
    u16 unk_2E;
    u16 unk_30;
    u16 unk_32;
    union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 bit1 : 1;
            u32 unk_02 : 2;
            u32 bit4 : 1;
            u32 rest : 27;
        } bits;
    } flags34;
} MenuGfxSprite;

typedef union MagicSlotBits {
    u32 raw;
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 unk_02 : 5;
        u32 element : 3;
        u32 rest : 22;
    } bits;
} MagicSlotBits;

extern u16 data_02072f00;
extern const u8 data_ov001_021c54ac[];
extern const MenuSlotCoord data_ov001_021c564c[];
extern ScreenBuf data_ov001_021dc220;
extern MenuPartyCounter data_ov001_021e5958;
extern MenuGfxSprite data_ov001_02225748;
extern MenuGfxDirtyFlags data_ov001_02233158;
extern u8 data_ov001_0223b48c[];
extern u8 data_ov001_0223b66c[];
extern u8 data_ov001_0223b68c[];
extern u8 data_ov001_0223b86c[];
extern u8 data_ov001_0223ef24[];
extern u8 data_ov001_0223fb24[];

extern void Mem_Copy(const void *src, void *dst, u32 size);
extern void func_020028ac(const void *src, void *dst, u32 size);
extern void func_02002f34(ScreenBuf *scr, const void *src, u32 palIdx, u32 size);
extern void func_02004484(void *dst, u16 id);
extern void func_020044f4(void *dst, u16 id);
extern void Heap_Free(void *ptr);
extern void *Heap_Alloc(u32 size);
extern void LZ_Decompress16(const void *src, void *dst);
extern MenuGfxSprite *MenuGfxSprite_GetPtr(s32 idx);
extern Character *Party_GetCharacter(s32 index);
extern void Menu_LoadLangEntry(s32 entryIdx, void *dst, s32 size);
extern void Menu_LoadCommonEntry(s32 entryIdx, void *dst, s32 size);

void Menu_LoadMainObjGfx(void);
void Menu_LoadMainBgGfx(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_InitMagicSlotSprites(void) {
    const MenuSlotCoord *slot = data_ov001_021c564c;
    u16 i = 0;

    do {
        u16 slotIdx = (u16)(slot->unk_00 - 8);
        MenuGfxSprite *spr = MenuGfxSprite_GetPtr(slotIdx);
        MagicSlotBits *magic = (MagicSlotBits *)g_MagicSlots;

        spr->flags34.bits.bit1 = 0;
        spr->flags34.bits.bit0 = spr->flags34.bits.bit1;

        if (magic[slotIdx].bits.bit0 != 0 && magic[slotIdx].bits.bit1 == 0) {
            spr->unk_1A = i;
            spr->flags34.bits.bit0 = 1;
            spr->flags34.bits.bit1 = 0;
            spr->unk_20 = 0x11C;
            spr->unk_2E = 0x2F0;
            spr->unk_22 = 0xE;
            spr->unk_24 = (s16)(magic[slotIdx].bits.element - 1);
            spr->unk_26 = -1;
            spr->unk_0C = 0;
            spr->unk_2C = 0;
            spr->unk_28 = 1;
            spr->unk_30 = 1;
            spr->flags34.bits.bit4 = 0;
            spr->unk_00 = (s16)((slot->x + 0x12) * 0x10);
            spr->unk_02 = (s16)((slot->y + 0x24) * 0x10);
        }

        i++;
        slot++;
    } while (i < 7);

    data_ov001_02225748.unk_1A = 0;
    data_ov001_02225748.flags34.bits.bit0 = 1;
    data_ov001_02225748.flags34.bits.bit1 = 1;
    data_ov001_02225748.unk_24 = 0;
    data_ov001_02225748.unk_2C = 0;
    data_ov001_02225748.unk_00 = 0x80;
    data_ov001_02225748.unk_02 = 0x80;
}

void Menu_LoadAllMainGfx(void) {
    Menu_LoadMainBgGfx();
    Menu_LoadMainObjGfx();
    func_02002f34(&data_ov001_021dc220, data_ov001_021c54ac, 0xF, 0x20);
    func_02002f34(&data_ov001_021dc220, data_ov001_021c54ac, 0x1F, 0x20);
    if (data_ov001_02233158.flags_128.bits.bit24 != 0) {
        Mem_Copy(data_ov001_021c54ac, data_ov001_0223b66c, 0x20);
        Mem_Copy(data_ov001_021c54ac, data_ov001_0223b86c, 0x20);
    }
}

void Menu_LoadMainBgGfx(void) {
    void *buf = Heap_Alloc(0x8000);

    if (data_02072f00 == 2) {
        Menu_LoadLangEntry(0x21, buf, 0x6000);
        func_020028ac(buf, (void *)0x06000000, 0x6000);
        Menu_LoadLangEntry(0x22, buf, 0x100);
        func_02002f34(&data_ov001_021dc220, buf, 0, 0x100);
    } else {
        Menu_LoadLangEntry(0, buf, -1);
        LZ_Decompress16(buf, (void *)0x06000000);
        Menu_LoadLangEntry(1, buf, 0x100);
        func_02002f34(&data_ov001_021dc220, buf, 0, 0x100);
        if (data_ov001_02233158.flags_128.bits.bit24 != 0) {
            Mem_Copy(buf, data_ov001_0223b48c, 0x100);
        }
    }

    Heap_Free(buf);
}

void Menu_LoadMainObjGfx(void) {
    void *buf = Heap_Alloc(0x8000);

    if (data_02072f00 == 2) {
        Menu_LoadLangEntry(0x26, buf, 0x3800);
        func_020028ac(buf, (void *)0x06400000, 0x3800);
        Menu_LoadLangEntry(0x27, buf, 0x120);
        func_02002f34(&data_ov001_021dc220, buf, 0x10, 0x120);
    } else {
        Menu_LoadLangEntry(0x1A, buf, 0x8000);
        func_020028ac(buf, (void *)0x06400000, 0x8000);
        Menu_LoadLangEntry(0x1B, buf, 0x3400);
        func_020028ac(buf, (void *)0x06408000, 0x3400);
        Menu_LoadCommonEntry(0x4C, buf, 0x400);
        func_020028ac(buf, (void *)0x0640B800, 0x400);
        Menu_LoadLangEntry(0x1F, buf, 0x120);
        func_02002f34(&data_ov001_021dc220, buf, 0x10, 0x120);
        if (data_ov001_02233158.flags_128.bits.bit24 != 0) {
            Mem_Copy(buf, data_ov001_0223b68c, 0x120);
        }
    }

    Heap_Free(buf);
}

void Menu_LoadMainObjLangPal1F(void) {
    void *buf = Heap_Alloc(0x8000);

    Menu_LoadLangEntry(0x1F, buf, 0x120);
    func_02002f34(&data_ov001_021dc220, buf, 0x10, 0x120);
    Heap_Free(buf);
}

void Menu_LoadMainObjLangTiles1B(void) {
    void *buf = Heap_Alloc(0x8000);

    Menu_LoadLangEntry(0x1B, buf, 0x3400);
    func_020028ac(buf, (void *)0x06408000, 0x3400);
    Heap_Free(buf);
}

void Menu_LoadMainObjLangTiles1D(void) {
    void *buf = Heap_Alloc(0x8000);

    Menu_LoadLangEntry(0x1D, buf, 0x2800);
    func_020028ac(buf, (void *)0x06408000, 0x2800);
    Heap_Free(buf);
}

void Menu_LoadMainObjLangTiles1E(void) {
    void *buf = Heap_Alloc(0x8000);

    Menu_LoadLangEntry(0x1E, buf, 0x3000);
    func_020028ac(buf, (void *)0x06408000, 0x2E00);
    Heap_Free(buf);
}

void Menu_LoadMainObjCommonTiles4C(void) {
    void *buf = Heap_Alloc(0x8000);

    Menu_LoadCommonEntry(0x4C, buf, 0x400);
    func_020028ac(buf, (void *)0x0640B800, 0x400);
    Heap_Free(buf);
}

void Menu_LoadSinglePartyObjSprite(u16 spriteId) {
    void *tileBuf = Heap_Alloc(0x200);
    void *palBuf = Heap_Alloc(0x20);

    func_020044f4(tileBuf, spriteId);
    func_020028ac(tileBuf, (void *)0x0640CC00, 0x200);
    func_02004484(palBuf, spriteId);
    func_02002f34(&data_ov001_021dc220, palBuf, 0x19, 0x20);
    Heap_Free(tileBuf);
    Heap_Free(palBuf);
}

void Menu_LoadPartyObjSprites(void) {
    u8 *tileBuf = data_ov001_0223ef24;
    u8 *palBuf = data_ov001_0223fb24;
    u8 *vramDst = (u8 *)0x0640CC00;
    u16 i;

    for (i = 0; i < data_ov001_021e5958.count; i++) {
        Character *ch = Party_GetCharacter(i);

        func_020044f4(tileBuf, ch->spriteId);
        func_020028ac(tileBuf, vramDst, 0x200);
        func_02004484(palBuf, ch->spriteId);
        func_02002f34(&data_ov001_021dc220, palBuf, (u16)(i + 0x19), 0x20);
        tileBuf += 0x200;
        palBuf += 0x20;
        vramDst += 0x200;
    }
}

#include "file.h"
#include "gfx.h"
#include "menu.h"
#include "save.h"

#define MENU_AGB_CART_CODE 0x4A564D41 /* "AMVJ" */

typedef struct MenuAnimSprite {
    s16 unk_00;         /* +0x00 */
    s16 unk_02;         /* +0x02 */
    s16 unk_04;         /* +0x04 */
    s16 unk_06;         /* +0x06 */
    s16 unk_08;         /* +0x08 */
    s16 unk_0A;         /* +0x0A */
    u32 unk_0C;         /* +0x0C */
    u32 vramOffset;     /* +0x10 */
    void *chunks;       /* +0x14 */
    u8 unk_18[2];       /* +0x18 */
    u16 unk_1A;         /* +0x1A */
    u8 unk_1C[4];       /* +0x1C */
    u16 animId;         /* +0x20 */
    u16 unk_22;         /* +0x22 */
    u16 unk_24;         /* +0x24 */
    s16 unk_26;         /* +0x26 */
    u16 unk_28;         /* +0x28 */
    u16 chunkCount;     /* +0x2A */
    u16 unk_2C;         /* +0x2C */
    u16 unk_2E;         /* +0x2E */
    u16 unk_30;         /* +0x30 */
    u16 unk_32;         /* +0x32 */
    union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 bit1 : 1;
            u32 bank : 2;
            u32 bit4 : 1;
            u32 rest : 27;
        } bits;
    } flags34;          /* +0x34 */
} MenuAnimSprite;

STATIC_ASSERT(sizeof(MenuAnimSprite) == 0x38, MenuAnimSprite_size);

typedef struct MenuOamCell {
    s8 y;               /* +0x00 */
    s8 x;               /* +0x01 */
    u16 unk_02 : 12;    /* +0x02 */
    u16 size   : 2;
    u16 shape  : 2;
} MenuOamCell;

STATIC_ASSERT(sizeof(MenuOamCell) == 4, MenuOamCell_size);

typedef struct MenuSpritePackEntry {
    u32 unk_00;
    u32 unk_04;
} MenuSpritePackEntry;

STATIC_ASSERT(sizeof(MenuSpritePackEntry) == 8, MenuSpritePackEntry_size);

typedef struct MenuAnimResState {
    u8 unk_00[0x628];
    const void *unk_628;
    const void *unk_62C;
    const void *unk_630;
    const void *unk_634;
    const void *unk_638;
    const void *unk_63C;
    const void *unk_640;
} MenuAnimResState;

typedef struct MenuAnimPackCtx {
    u8 unk_00[0x2B4];
    const u32 *unk_2B4;
} MenuAnimPackCtx;

extern const u32 data_0206eab8[];
extern u16 data_02072f00;

extern const char data_ov001_021c7bcc[];
extern const char data_ov001_021c7be4[];
extern const char data_ov001_021c7bfc[];
extern const char data_ov001_021c7c14[];
extern const char data_ov001_021c7c2c[];
extern const char data_ov001_021c7c44[];
extern const char data_ov001_021c7c5c[];
extern const char data_ov001_021c7c74[];

extern MenuAnimResState data_ov001_02225158;
extern MenuAnimSprite data_ov001_02225470[];
extern MenuAnimSprite data_ov001_022255c0[];
extern u32 data_ov001_0223bc8c[];
extern u32 data_ov001_0223c144[];
extern u32 data_ov001_0223c5fc[];
extern u32 data_ov001_0223cab4[];
extern u32 data_ov001_0223cf6c[];
extern u32 data_ov001_0223d424[];
extern u32 data_ov001_0223d8dc[];
extern u32 data_ov001_0223dd94[];
extern FSFileID data_ov001_0223eec4;
extern FSFileID data_ov001_0223eecc;
extern FSFileID data_ov001_0223eed4;
extern FSFileID data_ov001_0223eedc;
extern FSFileID data_ov001_0223eee4;
extern FSFileID data_ov001_0223eeec;
extern FSFileID data_ov001_0223eef4;
extern FSFileID data_ov001_0223eefc;
extern MenuAnimPackCtx data_ov001_02242158;

extern void Oam_GetDimensions(s32 shape, s32 size, u16 *width, u16 *height);
extern s32 func_0202437c(void);
extern u32 func_0202433c(void);

MenuAnimSprite *MenuPartySprite_GetPtr(s32 idx);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Save_DetectAgbCart(void) {
    data_0207326c.flags.raw &= ~0x0008;
    if (func_0202437c() != 0) {
        if (func_0202433c() == MENU_AGB_CART_CODE) {
            data_0207326c.flags.raw |= 0x0008;
        }
    }
}

void MenuSprite_SetAnimSeq(MenuAnimSprite *sprite, u32 animSeq) {
    if (sprite->unk_24 != animSeq) {
        sprite->unk_24 = (u16)animSeq;
        sprite->unk_26 = -1;
        sprite->unk_2C = 0;
    }
}

void MenuPartySprites_SetAnimSeqAll(u32 animSeq) {
    u16 i = 0;

    do {
        MenuAnimSprite *sprite = MenuPartySprite_GetPtr(i);
        if (sprite->flags34.bits.bit0) {
            MenuSprite_SetAnimSeq(sprite, animSeq);
        }
        i++;
    } while (i < 6);
}

BOOL MenuOam_IsCellOnScreen(const MenuOamCell *cell, s32 x, s32 y) {
    s16 px = (s16)(cell->x + x);
    s16 py = (s16)(cell->y + y);
    u16 w;
    u16 h;

    if (px >= 0x100) {
        return FALSE;
    }
    if (py >= 0xC0) {
        return FALSE;
    }

    Oam_GetDimensions(cell->shape, cell->size, &w, &h);
    if (px + w < 0) {
        return FALSE;
    }
    if (px - w > 0x100) {
        return FALSE;
    }
    if (py + h < 0) {
        return FALSE;
    }
    return py - h <= 0xC0;
}

u16 MenuSprite_FindThresholdIndex(const MenuAnimSprite *sprite, s32 val) {
    u16 i = 0;

    do {
        if (val < sprite->unk_18[i]) {
            return i;
        }
        i++;
    } while (i < 2);

    return 0;
}

MenuAnimSprite *MenuPartySprite_GetPtr(s32 idx) {
    return &data_ov001_02225470[idx];
}

MenuAnimSprite *MenuGfxSprite_GetPtr(s32 idx) {
    return &data_ov001_022255c0[idx];
}

void Vec2s_FixedToScreen(const Vec2s *src, Vec2s *dst) {
    dst->x = src->x >> 4;
    dst->y = src->y >> 4;
}

void MenuObj_OpenArchives(void) {
    File_OpenHandle(data_ov001_021c7c5c, &data_ov001_0223eec4);
    File_ReadHeader(data_ov001_0223eec4, data_ov001_0223bc8c, 0x4B8);

    File_OpenHandle(data_ov001_021c7c44, &data_ov001_0223eecc);
    File_ReadHeader(data_ov001_0223eecc, data_ov001_0223c144, 0x4B8);

    File_OpenHandle(data_ov001_021c7c2c, &data_ov001_0223eed4);
    File_ReadHeader(data_ov001_0223eed4, data_ov001_0223c5fc, 0x4B8);

    File_OpenHandle(data_ov001_021c7c14, &data_ov001_0223eedc);
    File_ReadHeader(data_ov001_0223eedc, data_ov001_0223cab4, 0x4B8);

    File_OpenHandle(data_ov001_021c7bfc, &data_ov001_0223eee4);
    File_ReadHeader(data_ov001_0223eee4, data_ov001_0223cf6c, 0x4B8);

    File_OpenHandle(data_ov001_021c7be4, &data_ov001_0223eeec);
    File_ReadHeader(data_ov001_0223eeec, data_ov001_0223d424, 0x4B8);

    File_OpenHandle(data_ov001_021c7bcc, &data_ov001_0223eef4);
    File_ReadHeader(data_ov001_0223eef4, data_ov001_0223d8dc, 0x4B8);

    File_OpenHandle(data_ov001_021c7c74, &data_ov001_0223eefc);
    File_ReadHeader(data_ov001_0223eefc, data_ov001_0223dd94, 0x4B8);
}

void MenuObj_LoadNcgEntry(s32 entryIdx, s32 bank, void *dst) {
    u32 offset;
    u32 size;

    switch (bank) {
    case 0:
        offset = data_ov001_0223bc8c[entryIdx + 1];
        size = Pack_GetEntrySize(data_ov001_0223bc8c, entryIdx);
        File_ReadIdAtOffset(data_ov001_0223eec4, dst, size, offset);
        return;
    case 1:
        offset = data_ov001_0223c144[entryIdx + 1];
        size = Pack_GetEntrySize(data_ov001_0223c144, entryIdx);
        File_ReadIdAtOffset(data_ov001_0223eec4, dst, size, offset);
        return;
    }
}

void MenuObj_LoadNcgSlice(u16 entryIdx, u16 bank, u16 srcOffset, u16 size, u32 dst) {
    switch (bank) {
    case 0:
        File_ReadIdAtOffset(data_ov001_0223eec4, (void *)dst, size,
                            srcOffset + data_ov001_0223bc8c[entryIdx + 1]);
        return;
    case 1:
        File_ReadIdAtOffset(data_ov001_0223eec4, (void *)dst, size,
                            srcOffset + data_ov001_0223c144[entryIdx + 1]);
        return;
    }
}

void MenuObj_LoadNclEntry(s32 entryIdx, s32 bank, void *dst) {
    u32 offset;
    u32 size;

    switch (bank) {
    case 0:
        offset = data_ov001_0223c5fc[entryIdx + 1];
        size = Pack_GetEntrySize(data_ov001_0223c5fc, entryIdx);
        File_ReadIdAtOffset(data_ov001_0223eed4, dst, size, offset);
        return;
    case 1:
        offset = data_ov001_0223cab4[entryIdx + 1];
        size = Pack_GetEntrySize(data_ov001_0223cab4, entryIdx);
        File_ReadIdAtOffset(data_ov001_0223eedc, dst, size, offset);
        return;
    }
}

void MenuObj_LoadAnmEntry(s32 entryIdx, s32 bank, void *dst) {
    u32 offset;
    u32 size;

    switch (bank) {
    case 0:
        offset = data_ov001_0223cf6c[entryIdx + 1];
        size = Pack_GetEntrySize(data_ov001_0223cf6c, entryIdx);
        File_ReadIdAtOffset(data_ov001_0223eee4, dst, size, offset);
        return;
    case 1:
        offset = data_ov001_0223d424[entryIdx + 1];
        size = Pack_GetEntrySize(data_ov001_0223d424, entryIdx);
        File_ReadIdAtOffset(data_ov001_0223eeec, dst, size, offset);
        return;
    }
}

u32 MenuObj_GetAnmEntrySize(s32 entryIdx, s32 bank) {
    u32 size = 0;

    switch (bank) {
    case 0:
        size = Pack_GetEntrySize(data_ov001_0223cf6c, entryIdx);
        break;
    case 1:
        size = Pack_GetEntrySize(data_ov001_0223d424, entryIdx);
        break;
    }
    return size;
}

MenuSpritePackEntry *MenuObj_GetSpritePackEntry(u16 animId) {
    MenuSpritePackEntry *table = (MenuSpritePackEntry *)Pack_GetEntryPtr(data_0206eab8, 0);
    return &table[animId];
}

void MenuAnim_BindResourceTable(void) {
    if (data_02072f00 == 2) {
        data_ov001_02225158.unk_628 = Pack_GetEntryPtr(data_ov001_02242158.unk_2B4, 5);
        data_ov001_02225158.unk_640 = NULL;
        data_ov001_02225158.unk_63C = NULL;
        data_ov001_02225158.unk_634 = NULL;
        data_ov001_02225158.unk_630 = NULL;
        data_ov001_02225158.unk_62C = NULL;
    } else {
        data_ov001_02225158.unk_628 = Pack_GetEntryPtr(data_ov001_02242158.unk_2B4, 0);
        data_ov001_02225158.unk_62C = Pack_GetEntryPtr(data_ov001_02242158.unk_2B4, 1);
        data_ov001_02225158.unk_630 = Pack_GetEntryPtr(data_ov001_02242158.unk_2B4, 2);
        data_ov001_02225158.unk_634 = Pack_GetEntryPtr(data_ov001_02242158.unk_2B4, 3);
        data_ov001_02225158.unk_638 = Pack_GetEntryPtr(data_ov001_02242158.unk_2B4, 4);
        data_ov001_02225158.unk_63C = NULL;
        data_ov001_02225158.unk_640 = Pack_GetEntryPtr(data_ov001_02242158.unk_2B4, 0xC);
    }
}

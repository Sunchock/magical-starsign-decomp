#include "menu.h"

typedef struct MenuSetupState {
    u8 unk_00[0xC8];
    u16 state;          /* +0xC8 */
    u8 unk_CA[0x0A];
    s16 unk_D4;         /* +0xD4 */
    s16 unk_D6;         /* +0xD6 */
    u8 unk_D8[0x12];
    u16 unk_EA;         /* +0xEA */
} MenuSetupState;

typedef struct MenuPopupDesc {
    s16 unk_00;         /* +0x00 */
    s16 unk_02;         /* +0x02 */
    u16 unk_04;         /* +0x04 */
    u16 unk_06;         /* +0x06 */
    u16 unk_08[4];      /* +0x08 */
    u16 unk_10;         /* +0x10 */
    s16 unk_12;         /* +0x12 */
} MenuPopupDesc;

typedef struct MenuSetupUiFlags {
    u8 unk_00[0x294];
    MenuPopupDesc *unk_294; /* +0x294 */
    u8 unk_298[0x0C];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags_2A4;        /* +0x2A4 */
    u8 unk_2A8[0x77C];
    struct {
        u32 unk_00 : 6;
        u32 bit6   : 1;
        u32 bit7   : 1;
        u32 unk_08 : 6;
        u32 bit14  : 1;
        u32 unk_0F : 17;
    } flags_A24;        /* +0xA24 */
} MenuSetupUiFlags;

typedef struct MenuSetupSelectedState {
    u8 unk_00[0x98];
    s16 unk_98;         /* +0x98 */
    s16 unk_9A;         /* +0x9A */
    u16 unk_9C;         /* +0x9C */
    u16 unk_9E;         /* +0x9E */
    u16 unk_A0;         /* +0xA0 */
    u8 unk_A2[0x0E];
    s16 unk_B0;         /* +0xB0 */
    s16 unk_B2;         /* +0xB2 */
    u16 unk_B4;         /* +0xB4 */
    u16 unk_B6;         /* +0xB6 */
} MenuSetupSelectedState;

typedef struct MenuSetupShopAux {
    u8 unk_00[0x22];
    u16 unk_22;         /* +0x22 */
} MenuSetupShopAux;

typedef struct MenuScrollState {
    s16 unk_00;         /* +0x00 */
    s16 unk_02;         /* +0x02 */
    u16 unk_04;         /* +0x04 */
    u16 unk_06;         /* +0x06 */
    u16 unk_08;         /* +0x08 */
    u16 unk_0A;         /* +0x0A */
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 rest : 14;
    } flags;            /* +0x0C */
} MenuScrollState;

typedef struct MenuScrollPos {
    u8 unk_00[0xFC];
    s16 x;              /* +0xFC */
    s16 y;              /* +0xFE */
} MenuScrollPos;

typedef struct MenuBestiarySpriteState {
    u16 spriteId;       /* +0x00 */
    u16 unk_02;         /* +0x02 */
    u16 unk_04;         /* +0x04 */
    u16 unk_06;         /* +0x06 */
    s16 x;              /* +0x08 */
    s16 y;              /* +0x0A */
    u32 unk_0C;         /* +0x0C */
    void *unk_10;       /* +0x10 */
    void *unk_14;       /* +0x14 */
    void *unk_18;       /* +0x18 */
} MenuBestiarySpriteState;

typedef struct MenuActionParam {
    u16 unk_00;
    u16 count;
    s16 action;
    u16 unk_06;
    u16 scrollOffset;
} MenuActionParam;

extern MenuSetupState data_ov001_021eda58;
extern MenuStateDesc data_ov001_021e59fc[];
extern u16 data_ov001_021edb38[];
extern MenuSetupUiFlags data_ov001_021ed158;
extern MenuSetupShopAux data_ov001_021edb58;
extern MenuSetupSelectedState data_ov001_021ed358;
extern MenuScrollState data_ov001_021e9c58;
extern MenuScrollPos data_ov001_021e9b58;
extern MenuBestiarySpriteState data_02072f20;
extern u8 data_ov001_0223fbe4[];
extern u8 data_ov001_02241be4[];
extern u8 data_ov001_02241c04[];
extern MenuPopupDesc data_ov001_021c5704[];

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_EnterState_ItemOrShopTab(s32 state) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = (u16)state;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
    desc->unk_08 = 0;
    if (state == 0x20) {
        desc->unk_02 = data_ov001_021eda58.unk_EA;
    } else {
        desc->unk_02 = data_ov001_021edb38[data_ov001_021eda58.state - 0x1C];
    }
    data_ov001_021ed158.flags_A24.bit6 = 0;
    data_ov001_021ed158.flags_A24.bit7 = 0;
    data_ov001_021eda58.unk_D4 = -1;
    data_ov001_021eda58.unk_D6 = -1;
}

void Menu_EnterState21(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0x21;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
    data_ov001_021ed158.flags_A24.bit14 = 0;
    data_ov001_021edb58.unk_22 = 0;
}

void Menu_EnterState22(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0x22;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
}

void Menu_EnterState23(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0x23;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
}

void Menu_EnterState24(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0x24;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
    data_ov001_021ed358.unk_9E = 0x4C;
}

void Menu_EnterState25(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0x25;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
}

void Menu_InitScrollbar(u32 totalCount, u32 visibleCount) {
    s32 step;

    if (totalCount <= visibleCount) {
        data_ov001_021e9c58.flags.bit0 = 0;
        return;
    }

    data_ov001_021e9c58.flags.bit0 = 1;
    data_ov001_021e9c58.unk_08 = 0x38;
    data_ov001_021e9c58.unk_0A = 0x80;
    data_ov001_021e9c58.unk_06 = (u16)(totalCount - visibleCount);
    data_ov001_021e9c58.flags.bit1 = 0;
    step = ((s32)(totalCount - visibleCount) * 0x40) /
           (data_ov001_021e9c58.unk_0A - data_ov001_021e9c58.unk_08);
    data_ov001_021e9b58.x = 0xE8;
    data_ov001_021e9b58.y = 0x38;
    data_ov001_021e9c58.unk_04 = (u16)step;
    data_ov001_021e9c58.unk_00 = data_ov001_021e9b58.x;
    data_ov001_021e9c58.unk_02 = data_ov001_021e9b58.y;
}

void Bestiary_InitSpriteState(void) {
    data_02072f20.spriteId = 0;
    data_02072f20.unk_02 = 0x5E0;
    data_02072f20.unk_04 = 0xE;
    data_02072f20.unk_06 = 0;
    data_02072f20.x = 0x2C;
    data_02072f20.y = 0x50;
    data_02072f20.unk_10 = data_ov001_0223fbe4;
    data_02072f20.unk_14 = data_ov001_02241be4;
    data_02072f20.unk_18 = data_ov001_02241c04;
}

void Menu_OpenSubWindow(MenuActionParam *param, s32 b) {
    MenuPopupDesc *desc;

    data_ov001_021ed358.unk_98 = (s16)b;
    data_ov001_021ed158.flags_2A4.bit0 = 1;
    desc = &data_ov001_021c5704[b];
    data_ov001_021ed158.unk_294 = desc;
    data_ov001_021ed358.unk_9C = desc->unk_10;
    data_ov001_021ed358.unk_9A = desc->unk_12;
    data_ov001_021ed358.unk_B0 = desc->unk_00;
    data_ov001_021ed358.unk_B2 = desc->unk_02;
    data_ov001_021ed358.unk_B4 = desc->unk_04;
    data_ov001_021ed358.unk_B6 = desc->unk_06;

    switch ((u16)data_ov001_021ed358.unk_98) {
    case 0:
    case 1:
    case 3:
        data_ov001_021ed358.unk_A0 = param->scrollOffset + param->action;
        break;
    case 2:
    case 4:
    case 5:
    case 6:
        break;
    }
}

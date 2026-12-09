#include "game_state.h"
#include "menu.h"

typedef struct MenuMainState {
    u8 unk_00[0xC8];
    u16 state;          /* +0xC8 */
    u16 subState;       /* +0xCA */
    u16 unk_CC;         /* +0xCC */
    s16 unk_CE;         /* +0xCE */
    u8 unk_D0[0x1E];
    u16 unk_EE;         /* +0xEE */
    u16 unk_F0;         /* +0xF0 */
} MenuMainState;

typedef struct MenuMainUiFlags {
    u8 unk_00[0x2A4];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags2A4;         /* +0x2A4 */
    u8 unk_2A8[0x77C];
    struct {
        u32 unk_00 : 15;
        u32 bit15  : 1;
        u32 unk_10 : 16;
    } flagsA24;         /* +0xA24 */
} MenuMainUiFlags;

typedef struct MenuMainSelectedState {
    u8 unk_00[0x92];
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags92;          /* +0x92 */
    u8 unk_94[4];
    s16 unk_98;         /* +0x98 */
} MenuMainSelectedState;

typedef struct MenuBgDirtyState {
    u8 unk_00[0xBCC];
    u32 unk_BCC;        /* +0xBCC */
} MenuBgDirtyState;

extern MenuMainState data_ov001_021eda58;
extern MenuMainUiFlags data_ov001_021ed158;
extern MenuMainSelectedState data_ov001_021ed358;
extern MenuLayoutState data_ov001_02233258;
extern MenuBgDirtyState data_ov001_021e0158;
extern MenuStateDesc data_ov001_021e59fc[];
extern MenuStateDesc data_ov001_021e5c5c;
extern MenuStateFunc data_ov001_021c79cc[];
extern u8 data_ov001_021dc220[];

extern void *Gx2d_GetBgTilePtr(void *gx, s32 bg, u32 tx, u32 ty);
extern u16 Menu_ClampAddU16(s32 cur, s32 max, u16 delta);
extern void Menu_DrawSubBg2RowSlots(s32 a, s32 b, s32 c, s32 d, u16 e);
extern void Menu_ClearSubBg2UnusedPartySlots(s32 mode);
extern void Menu_ClearSubBg2Layout(void);
extern void Menu_LoadSubBg3LangLayoutOnce(s32 entryIdx);
extern void AreaMap_LoadBg1Tilemap(u16 entryIdx);
extern void Menu_LoadCommonBg1Tilemap(u16 entryIdx);
extern void Menu_LoadLangBg2Tilemap(s32 entryIdx);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_SetupSubBg_PreviewState(u32 state) {
    u16 savedState = data_ov001_021eda58.state;
    u16 savedSubState = data_ov001_021eda58.subState;

    data_ov001_021eda58.state = (u16)state;
    data_ov001_021eda58.subState = 0x15;
    if (state < 0x26) {
        data_ov001_021c79cc[state]();
    }
    data_ov001_021eda58.state = savedState;
    data_ov001_021eda58.subState = savedSubState;
    data_ov001_021eda58.unk_CE = -1;
}

void Menu_SetupSubBg_State00(void) {
    if (data_ov001_021eda58.subState == 0) {
        return;
    }
    Menu_LoadLangBg2Tilemap(4);
    Menu_ClearSubBg2UnusedPartySlots(4);
    Menu_LoadSubBg3LangLayoutOnce(3);
    data_ov001_021eda58.subState = 0;
}

void Menu_SetupSubBg_State01(void) {
    if (data_ov001_021eda58.subState == 0) {
        return;
    }
    Menu_LoadLangBg2Tilemap(0x16);
    Menu_LoadSubBg3LangLayoutOnce(3);
    data_ov001_021eda58.subState = 0;
}

void Menu_SetupSubBg_State02(void) {
    if (data_ov001_021eda58.subState == 2) {
        return;
    }
    if (data_ov001_021ed358.flags92.bit0 != 0) {
        Menu_LoadLangBg2Tilemap(8);
        Menu_DrawSubBg2RowSlots(
            0x80, 8, 0xC, 6,
            Menu_ClampAddU16(data_ov001_021e5c5c.unk_08, data_ov001_021e5c5c.unk_02, 6));
    } else {
        Menu_LoadLangBg2Tilemap(5);
    }
    data_ov001_021eda58.subState = 2;
}

void Menu_SetupSubBg_State03(void) {
    if (data_ov001_021eda58.subState == 3) {
        return;
    }
    Menu_LoadLangBg2Tilemap(0xA);
    data_ov001_021eda58.subState = 3;
}

void Menu_SetupSubBg_InvTabs(void) {
    if (data_ov001_021eda58.subState == 4) {
        return;
    }
    if (data_ov001_021ed358.flags92.bit0 != 0) {
        Menu_LoadLangBg2Tilemap(0xB);
        Menu_ClearSubBg2UnusedPartySlots(0xB);
    } else {
        MenuStateDesc *desc;

        Menu_LoadLangBg2Tilemap(0xA);
        desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
        Menu_DrawSubBg2RowSlots(0x78, 8, 0xC, 6, Menu_ClampAddU16(desc->unk_08, desc->unk_02, 6));
    }
    data_ov001_021eda58.subState = 4;
}

void Menu_SetupSubBg_State0A(void) {
    if (data_ov001_021eda58.subState == 5) {
        return;
    }
    if (data_ov001_02233258.flags24.bit1 != 0) {
        Mem_Zero(Gx2d_GetBgTilePtr(data_ov001_021dc220, 1, 0, 0x28), 0x600);
        data_ov001_021e0158.unk_BCC = 1;
    }
    Menu_ClearSubBg2Layout();
    data_ov001_021eda58.subState = 5;
}

void Menu_SetupSubBg_State0B(void) {
    if (data_ov001_021eda58.subState == 6) {
        return;
    }
    if (data_ov001_021ed158.flags2A4.bit0 != 0) {
        if (data_ov001_021ed358.unk_98 == 6) {
            Menu_LoadLangBg2Tilemap(0xE);
        } else {
            Menu_LoadLangBg2Tilemap(0xD);
        }
    } else {
        u16 idx;

        if (data_ov001_021eda58.unk_EE == 1 && StoryFlag_Get(0x44A) != 0) {
            idx = 0x15;
        } else {
            idx = (u16)(data_ov001_021eda58.unk_EE * 3);
        }
        Menu_LoadCommonBg1Tilemap(idx + 2);
    }
    data_ov001_021eda58.subState = 6;
}

void Menu_SetupSubBg_State0C(void) {
    if (data_ov001_021eda58.subState == 7) {
        return;
    }
    AreaMap_LoadBg1Tilemap((u16)(data_ov001_021eda58.unk_F0 * 4) + 2);
    data_ov001_021eda58.subState = 7;
}

void Menu_SetupSubBg_State0D(void) {
    if (data_ov001_021eda58.subState == 8) {
        return;
    }
    if (data_ov001_021ed158.flagsA24.bit15 == 0) {
        Menu_LoadLangBg2Tilemap(0x14);
    } else {
        Menu_LoadLangBg2Tilemap(0x15);
    }
    data_ov001_021eda58.subState = 8;
}

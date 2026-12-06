#include "menu.h"

typedef struct MenuUiFlags2A4 {
    u32 bit0 : 1;
    u32 rest : 31;
} MenuUiFlags2A4;

typedef struct MenuUiFlagsA24 {
    u32 unk_00     : 10;
    u32 bit10      : 1;
    u32 unk_0B     : 5;
    u32 detailOpen : 1;
    u32 unk_11     : 15;
} MenuUiFlagsA24;

extern MenuState data_ov001_021eda58;
extern MenuUiFlags data_ov001_021ed158;
extern MenuSelectedState data_ov001_021ed358;
extern MenuStateDesc data_ov001_021e59fc[];
extern MenuSubBgField3C data_ov001_021e9d58;

extern void Menu_ClearSubBg2PageArrow(s32 arrowId);
extern void Menu_ClearSubBg2Layout(void);
extern void Menu_LoadSubBg3LangLayoutOnce(s32 entryIdx);
extern void Menu_LoadLangBg2TilemapRows(s32 langId, s32 startIdx, s32 count);
extern void Menu_LoadLangBg2Tilemap(s32 entryIdx);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_SetupSubBg_State0E(void) {
    if (data_ov001_021eda58.subState == 9) {
        return;
    }
    Menu_LoadLangBg2Tilemap(6);
    data_ov001_021eda58.subState = 9;
}

void Menu_SetupSubBg_State0F(void) {
    if (data_ov001_021eda58.subState == 0xA) {
        return;
    }
    Menu_ClearSubBg2Layout();
    data_ov001_021eda58.subState = 0xA;
}

void Menu_SetupSubBg_State10(void) {
    if (data_ov001_021eda58.subState == 0xB) {
        return;
    }
    Menu_ClearSubBg2Layout();
    data_ov001_021eda58.subState = 0xB;
}

void Menu_SetupSubBg_Encyclopedia(void) {
    MenuStateDesc *desc;

    if (data_ov001_021eda58.subState == 0xC) {
        return;
    }
    if (((MenuUiFlags2A4 *)&data_ov001_021ed158.flags_2A4)->bit0 != 0) {
        Menu_LoadLangBg2TilemapRows(0xD, 0xF, 9);
    } else if (((MenuUiFlagsA24 *)&data_ov001_021ed158.flags_A24)->detailOpen == 0) {
        Menu_LoadLangBg2Tilemap(0x11);
    } else {
        desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
        switch (data_ov001_021eda58.state) {
        case 0x11:
            Menu_LoadLangBg2Tilemap(0xF);
            break;
        case 0x14:
            if ((u16)data_ov001_021eda58.unk_FE == 0) {
                Menu_LoadLangBg2Tilemap(0x18);
            } else {
                Menu_LoadLangBg2Tilemap(0x17);
            }
            break;
        default:
            Menu_LoadLangBg2Tilemap(0x10);
            break;
        }
        if ((u16)data_ov001_021eda58.unk_FE == 0) {
            Menu_ClearSubBg2PageArrow(2);
        }
        if ((u16)data_ov001_021eda58.unk_FE == desc->unk_02 - 1) {
            Menu_ClearSubBg2PageArrow(3);
        }
    }
    data_ov001_021eda58.subState = 0xC;
}

void Menu_SetupSubBg_State15(void) {
    if (data_ov001_021eda58.subState == 0xD) {
        return;
    }
    Menu_LoadLangBg2Tilemap((u16)(data_ov001_021e9d58.flags3C.unk_06 + 0x2A));
    data_ov001_021eda58.subState = 0xD;
}

void Menu_SetupSubBg_State16(void) {
    if (data_ov001_021eda58.subState == 0xE) {
        return;
    }
    if (((MenuUiFlagsA24 *)&data_ov001_021ed158.flags_A24)->bit10 != 0) {
        Menu_LoadLangBg2Tilemap(0x13);
    } else {
        Menu_LoadLangBg2Tilemap(0x12);
    }
    data_ov001_021eda58.subState = 0xE;
}

void Menu_SetupSubBg_State17(void) {
    MenuStateDesc *desc;

    if (data_ov001_021eda58.subState == 0xF) {
        return;
    }
    if (((MenuUiFlags2A4 *)&data_ov001_021ed158.flags_2A4)->bit0 != 0) {
        if (((MenuUiFlagsA24 *)&data_ov001_021ed158.flags_A24)->detailOpen == 0 &&
            (u16)data_ov001_021ed358.unk_98 == 6) {
            Menu_LoadLangBg2Tilemap(0xE);
        } else if ((u16)data_ov001_021ed358.unk_98 == 5) {
            Menu_LoadLangBg2TilemapRows(0xD, 0xF, 9);
        } else {
            Menu_LoadLangBg2TilemapRows(0xE, 0xF, 9);
        }
    } else if (((MenuUiFlagsA24 *)&data_ov001_021ed158.flags_A24)->detailOpen == 0) {
        Menu_LoadLangBg2Tilemap(0x11);
    } else {
        desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
        if ((u16)data_ov001_021eda58.unk_FE == 0) {
            Menu_LoadLangBg2Tilemap(0x18);
        } else {
            Menu_LoadLangBg2Tilemap(0x17);
        }
        if ((u16)data_ov001_021eda58.unk_FE == 0) {
            Menu_ClearSubBg2PageArrow(2);
        }
        if ((u16)data_ov001_021eda58.unk_FE == desc->unk_02 - 1) {
            Menu_ClearSubBg2PageArrow(3);
        }
    }
    Menu_LoadSubBg3LangLayoutOnce(3);
    data_ov001_021eda58.subState = 0xF;
}

#include "menu.h"
#include "save.h"

typedef struct MenuStateSetupD {
    u8 unk_00[0xC8];
    u16 state;          /* +0xC8 */
    u16 subState;       /* +0xCA */
    u16 unk_CC;         /* +0xCC */
    s16 unk_CE;         /* +0xCE */
    s16 unk_D0;         /* +0xD0 */
    u16 unk_D2;         /* +0xD2 */
    s16 unk_D4;         /* +0xD4 */
    s16 unk_D6;         /* +0xD6 */
} MenuStateSetupD;

typedef struct MenuUiFlagsSetupD {
    u8 unk_00[0x2A4];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags2A4;         /* +0x2A4 */
    u8 unk_2A8[0x77C];
    struct {
        u32 unk_00 : 6;
        u32 bit6   : 1;
        u32 bit7   : 1;
        u32 rest   : 24;
    } flagsA24;         /* +0xA24 */
} MenuUiFlagsSetupD;

typedef struct MenuSelectedStateSetupD {
    u8 unk_00[0x9E];
    u16 unk_9E;         /* +0x9E */
} MenuSelectedStateSetupD;

typedef struct MenuLaunchCtxSetupD {
    u16 unk_00;         /* +0x00 */
    u16 unk_02;         /* +0x02 */
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 rest : 30;
    } flags4;           /* +0x04 */
    u8 unk_08[0x1C];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags24;          /* +0x24 */
} MenuLaunchCtxSetupD;

typedef struct MenuWorkspaceSetupD {
    MenuStateDesc stateDescs[0x26]; /* +0x0000 */
    u8 unk_0260[0x778E];
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_79EE;                   /* +0x79EE (0x021ed3ea) */
    u8 unk_79F0[0x10];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags_7A00;                   /* +0x7A00 (0x021ed3fc) */
    u16 unk_7A04;                   /* +0x7A04 */
    u16 unk_7A06;                   /* +0x7A06 */
    u16 unk_7A08;                   /* +0x7A08 */
    u16 unk_7A0A;                   /* +0x7A0A */
    u8 unk_7A0C[8];
    u16 unk_7A14;                   /* +0x7A14 */
    u16 unk_7A16;                   /* +0x7A16 */
    u16 unk_7A18;                   /* +0x7A18 */
    u16 unk_7A1A;                   /* +0x7A1A */
    u8 unk_7A1C[0x708];
    u16 state;                      /* +0x8124 (0x021eda58 + 0xC8) */
    u16 subState;                   /* +0x8126 (+0xCA) */
    u16 unk_8128;                   /* +0x8128 (+0xCC) */
    s16 unk_812A;                   /* +0x812A (+0xCE) */
    s16 unk_812C;                   /* +0x812C (+0xD0) */
    u16 unk_812E;                   /* +0x812E (+0xD2) */
    s16 unk_8130;                   /* +0x8130 (+0xD4) */
    s16 unk_8132;                   /* +0x8132 (+0xD6) */
    s16 unk_8134;                   /* +0x8134 (+0xD8) */
    u8 unk_8136[0x14];
    u16 unk_814A;                   /* +0x814A (+0xEE) */
    u16 unk_814C;                   /* +0x814C (+0xF0) */
    u8 unk_814E[0x0C];
    s16 unk_815A;                   /* +0x815A (+0xFE) */
    u16 unk_815C;                   /* +0x815C (+0x100) */
    u16 unk_815E;                   /* +0x815E (+0x102) */
    u8 unk_8160[0x14];
    u16 unk_8174;                   /* +0x8174 (+0x118) */
    u16 unk_8176;                   /* +0x8176 (+0x11A) */
    u8 unk_8178[6];
    u16 unk_817E;                   /* +0x817E (+0x122) */
    struct {
        u32 bit0  : 1;
        u32 bit1  : 1;
        u32 bit2  : 1;
        u32 bit3  : 1;
        u32 bit4  : 1;
        u32 bit5  : 1;
        u32 bit6  : 1;
        u32 bit7  : 1;
        u32 bit8  : 1;
        u32 bit9  : 1;
        u32 bit10 : 1;
        u32 bit11 : 1;
        u32 bit12 : 1;
        u32 bit13 : 1;
        u32 bit14 : 1;
        u32 bit15 : 1;
        u32 bit16 : 1;
        u32 bit17 : 1;
        u32 bit18 : 1;
        u32 rest  : 13;
    } flags_8180;                   /* +0x8180 (+0x124) */
} MenuWorkspaceSetupD;

extern MenuLaunchCtxSetupD data_0218e0c8;
extern u16 data_02072ec0;
extern u16 data_02072f00[];
extern MenuStateSetupD data_ov001_021eda58;
extern MenuUiFlagsSetupD data_ov001_021ed158;
extern MenuSelectedStateSetupD data_ov001_021ed358;
extern MenuStateDesc data_ov001_021e59fc[];
extern MenuStateDesc data_ov001_021c5b40[];

extern void func_02002a1c(void);
extern void func_02002a44(void *input);
extern void func_020060fc(s32 ch, s16 seId);
extern void func_02024e68(void *dst, const void *src, u32 size);
extern void Menu_WaitFramesOrTouch(u32 frames);
extern void Menu_OpenSubWindow(void *param, s32 mode);
extern s32 Save_WriteQuickSlot(s32 slot);
extern void Menu_RebuildItemCategories(void);
extern void Amigo_InitAndBuildList(void);
extern void Menu_InitPartyDisplayOrder(void);
extern void Menu_BuildUnlockedPlanetsList(void);
extern void Bestiary_BuildEntryList(void);
extern void Encyclopedia_BuildOrbsOrItemsList(void);
extern void Encyclopedia_BuildSpellsOrSkillsList(void);
extern void Encyclopedia_BuildCharsList(void);
extern void Shop_BuildItemList(s32 shopId);
extern void ShopCart_Clear(void);

void Menu_RequestExit(s32 exitCode);
void Menu_EnterRootState(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_CheckSoftReset(void *input) {
    switch (data_0218e0c8.unk_00) {
    case 0:
    case 1:
    case 2:
    case 3:
        func_02002a44(input);
        break;
    }
}

void Menu_HandleQuickSave(void) {
    if (data_0218e0c8.flags4.bit1 == 0) {
        return;
    }
    data_ov001_021ed358.unk_9E = 0x30;
    Menu_OpenSubWindow(NULL, 6);
    Menu_WaitFramesOrTouch(1);
    if (Save_WriteQuickSlot(data_0218e0c8.unk_02) != 0) {
        func_020060fc(4, 0xB7);
        data_ov001_021ed158.flags2A4.bit0 = 0;
        Menu_WaitFramesOrTouch(0x3C);
        Menu_RequestExit(5);
        return;
    }
    func_020060fc(4, 0x67);
    if (data_0207326c.lastError == 0) {
        data_ov001_021ed358.unk_9E = 0x48;
        Menu_OpenSubWindow(NULL, 6);
    } else {
        data_ov001_021ed358.unk_9E = 0x49;
        Menu_OpenSubWindow(NULL, 6);
        Menu_WaitFramesOrTouch(1);
        func_02002a1c();
    }
}

void Menu_RequestExit(s32 exitCode) {
    if (exitCode == 2) {
        if (data_02072f00[0] == 4) {
            exitCode = 3;
        } else if (data_02072f00[0] == 5) {
            exitCode = 4;
        }
    }
    data_02072ec0 = (u16)exitCode;
    data_0218e0c8.flags24.bit0 = 1;
}

s32 Menu_CheckInputOverride(void *input) {
    return 0;
}

void Menu_InitWorkspace(MenuWorkspaceSetupD *ws) {
    u16 i;

    ws->flags_8180.bit0 = 0;
    ws->flags_8180.bit1 = 0;
    ws->flags_8180.bit2 = 0;
    ws->flags_8180.bit3 = 0;
    ws->flags_8180.bit4 = 0;
    ws->flags_8180.bit5 = 0;
    ws->flags_8180.bit6 = 0;
    ws->flags_8180.bit7 = 0;
    ws->flags_8180.bit8 = 0;
    ws->flags_8180.bit9 = 0;
    ws->flags_8180.bit10 = 0;
    ws->flags_8180.bit11 = 0;
    ws->flags_8180.bit12 = 0;
    ws->flags_8180.bit13 = 0;
    ws->flags_8180.bit14 = 0;
    ws->flags_8180.bit17 = 0;
    ws->flags_8180.bit18 = 0;
    if (data_0218e0c8.flags4.bit0 != 0) {
        ws->state = 1;
    } else {
        ws->state = 0;
    }
    ws->subState = 0x15;
    ws->unk_8128 = 0x13;
    ws->unk_812A = -1;
    ws->unk_812C = -1;
    ws->unk_8130 = -1;
    ws->unk_8132 = -1;
    ws->unk_8134 = -1;
    ws->flags_8180.bit15 = 0;
    ws->flags_8180.bit16 = 0;
    ws->unk_815A = 0;
    ws->unk_815C = 0;
    ws->unk_815E = 0;
    ws->unk_812E = 0;
    ws->unk_814A = 0;
    ws->unk_814C = 0;
    ws->unk_817E = 0;
    ws->flags_79EE.bit0 = 0;
    ws->flags_7A00.bit0 = 0;
    ws->unk_7A04 = 0;
    ws->unk_7A06 = 0;
    ws->unk_7A08 = 0x100;
    ws->unk_7A0A = 0xC0;
    ws->unk_7A14 = 0x68;
    ws->unk_7A16 = 8;
    ws->unk_7A18 = 0x90;
    ws->unk_7A1A = 0x80;
    i = 0;
    do {
        func_02024e68(&ws->stateDescs[i], &data_ov001_021c5b40[i], sizeof(MenuStateDesc));
        i++;
    } while (i < 0x26);
    Menu_RebuildItemCategories();
    switch (data_02072f00[0]) {
    case 0:
        ws->unk_8174 = 0;
        ws->unk_8176 = 1;
        Amigo_InitAndBuildList();
        Menu_InitPartyDisplayOrder();
        Menu_BuildUnlockedPlanetsList();
        Bestiary_BuildEntryList();
        Encyclopedia_BuildOrbsOrItemsList();
        Encyclopedia_BuildSpellsOrSkillsList();
        Encyclopedia_BuildCharsList();
        break;
    case 1:
        ws->unk_8174 = 0;
        ws->unk_8176 = 1;
        Amigo_InitAndBuildList();
        Menu_InitPartyDisplayOrder();
        Encyclopedia_BuildCharsList();
        break;
    case 2:
        Shop_BuildItemList(data_02072f00[1]);
        ShopCart_Clear();
        break;
    }
}

void Menu_EnterRootStateThunk(void) {
    Menu_EnterRootState();
}

void Menu_EnterRootState(void) {
    MenuStateDesc *desc;

    if (data_0218e0c8.flags4.bit0 != 0) {
        data_ov001_021eda58.state = 1;
    } else {
        data_ov001_021eda58.state = 0;
    }
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
}

void Menu_EnterState02(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 2;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = data_ov001_021eda58.unk_D2;
    data_ov001_021eda58.unk_D4 = -1;
    data_ov001_021ed158.flagsA24.bit6 = 0;
    data_ov001_021ed158.flagsA24.bit7 = 0;
    data_ov001_021eda58.unk_D6 = -1;
}

void Menu_EnterState03(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 3;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
    data_ov001_021eda58.unk_D4 = -1;
    data_ov001_021eda58.unk_D6 = -1;
    data_ov001_021ed158.flagsA24.bit6 = 0;
    data_ov001_021ed158.flagsA24.bit7 = 0;
}

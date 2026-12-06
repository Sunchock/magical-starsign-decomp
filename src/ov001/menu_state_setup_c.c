#include "menu.h"

typedef struct MenuSetupState {
    u8 unk_00[0xC8];
    u16 state;          /* +0xC8 */
    u8 unk_CA[0x0A];
    s16 unk_D4;         /* +0xD4 */
    s16 unk_D6;         /* +0xD6 */
    u8 unk_D8[0x1E];
    u16 unk_F6;         /* +0xF6 */
    u16 unk_F8;         /* +0xF8 */
    u16 unk_FA;         /* +0xFA */
    u16 unk_FC;         /* +0xFC */
    u16 unk_FE;         /* +0xFE */
} MenuSetupState;

typedef struct MenuSetupUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00     : 6;
        u32 bit6       : 1;
        u32 bit7       : 1;
        u32 unk_08     : 8;
        u32 detailOpen : 1;
        u32 unk_11     : 15;
    } flagsA24;         /* +0xA24 */
} MenuSetupUiFlags;

typedef struct MenuSetupDescLineInfo {
    u16 unk_00;         /* +0x00 */
    u16 lineCount;      /* +0x02 */
} MenuSetupDescLineInfo;

typedef struct MenuSetupPartyInfo {
    u8 unk_00[0x78];
    s16 unk_78;         /* +0x78 */
} MenuSetupPartyInfo;

extern MenuSetupState data_ov001_021eda58;
extern MenuStateDesc data_ov001_021e59fc[];
extern MenuSetupUiFlags data_ov001_021ed158;
extern MenuSetupDescLineInfo data_ov001_021edb58;
extern MenuSetupPartyInfo data_ov001_021e5a58;
extern u16 data_ov001_021edb38[];

extern void Bestiary_InitSpriteState(void);
extern void Menu_InitScrollbar(u32 count, u32 visibleRows);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_EnterState_InvTab(u16 state) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = state;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
    desc->unk_08 = 0;
    desc->unk_02 = data_ov001_021edb38[data_ov001_021eda58.state - 4];
    data_ov001_021eda58.unk_D4 = -1;
    data_ov001_021ed158.flagsA24.bit6 = 0;
    data_ov001_021ed158.flagsA24.bit7 = 0;
    data_ov001_021eda58.unk_D6 = -1;
}

void Menu_EnterState0A(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0xA;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
}

void Menu_EnterState0B(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0xB;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
}

void Menu_EnterState0C(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0xC;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
}

void Menu_EnterState0D(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0xD;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
}

void Menu_EnterState0E(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0xE;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = (u16)(data_ov001_021e5a58.unk_78 - 3);
}

void Menu_EnterState0F(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0xF;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
}

void Menu_EnterState10_Encyclopedia(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0x10;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
    data_ov001_021eda58.unk_FE = 0;
    data_ov001_021edb58.unk_00 = 0;
    data_ov001_021ed158.flagsA24.detailOpen = 0;
    data_ov001_021edb58.lineCount = 0;
}

void Menu_EnterState11_Bestiary(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0x11;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
    desc->unk_08 = data_ov001_021eda58.unk_FE;
    desc->unk_02 = data_ov001_021eda58.unk_F6;
    Menu_InitScrollbar(desc->unk_02, 8);
    Bestiary_InitSpriteState();
}

void Menu_EnterState12(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0x12;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
    desc->unk_08 = data_ov001_021eda58.unk_FE;
    desc->unk_02 = data_ov001_021eda58.unk_F8;
    Menu_InitScrollbar(desc->unk_02, 8);
}

void Menu_EnterState13(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0x13;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
    desc->unk_08 = data_ov001_021eda58.unk_FE;
    desc->unk_02 = data_ov001_021eda58.unk_FA;
    Menu_InitScrollbar(desc->unk_02, 8);
}

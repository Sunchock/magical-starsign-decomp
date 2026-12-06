#include "menu.h"

extern MenuState data_ov001_021eda58;
extern MenuSubBgField3C data_ov001_021e9d58;

extern void Menu_LoadSubBg3LangLayoutOnce(s32 entryIdx);
extern void Menu_LoadLangBg2Tilemap(s32 entryIdx);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_SetupSubBg_State18(void) {
    if (data_ov001_021eda58.subState == 0x10) {
        return;
    }
    Menu_LoadLangBg2Tilemap((u16)(data_ov001_021e9d58.flags3C.unk_06 + 0x2A));
    data_ov001_021eda58.subState = 0x10;
}

void Menu_SetupSubBg_State19(void) {
    if (data_ov001_021eda58.subState == 0x11) {
        return;
    }
    Menu_LoadLangBg2Tilemap(0x23);
    Menu_LoadSubBg3LangLayoutOnce(3);
    data_ov001_021eda58.subState = 0x11;
}

void Menu_SetupSubBg_State1A(void) {
    if (data_ov001_021eda58.subState == 0x12) {
        return;
    }
    Menu_LoadLangBg2Tilemap(0x24);
    data_ov001_021eda58.subState = 0x12;
}

void Menu_SetupSubBg_State1B(void) {
    if (data_ov001_021eda58.subState == 0x13) {
        return;
    }
    Menu_LoadLangBg2Tilemap(0x25);
    data_ov001_021eda58.subState = 0x13;
}

void Menu_SetupSubBg_ShopTabs(void) {
    if (data_ov001_021eda58.subState == 0x14) {
        return;
    }
    Menu_LoadLangBg2Tilemap(0x0C);
    data_ov001_021eda58.subState = 0x14;
}

void Menu_SetupSubBg_State22(void) {
    if (data_ov001_021eda58.subState == 0x14) {
        return;
    }
    Menu_LoadLangBg2Tilemap(0x0C);
    Menu_LoadSubBg3LangLayoutOnce(3);
    data_ov001_021eda58.subState = 0x14;
}

void Menu_SetupSubBg_State23(void) {
    if (data_ov001_021eda58.subState == 0x14) {
        return;
    }
    Menu_LoadLangBg2Tilemap(0x0C);
    Menu_LoadSubBg3LangLayoutOnce(3);
    data_ov001_021eda58.subState = 0x14;
}

void Menu_SetupSubBg_State24(void) {
    if (data_ov001_021eda58.subState == 0x14) {
        return;
    }
    Menu_LoadLangBg2Tilemap(0x0C);
    Menu_LoadSubBg3LangLayoutOnce(3);
    data_ov001_021eda58.subState = 0x14;
}

void Menu_SetupSubBg_State25(void) {
    if (data_ov001_021eda58.subState == 0x14) {
        return;
    }
    Menu_LoadLangBg2Tilemap(0x0E);
    Menu_LoadSubBg3LangLayoutOnce(3);
    data_ov001_021eda58.subState = 0x14;
}

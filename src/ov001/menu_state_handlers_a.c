#include "menu.h"

extern MenuState data_ov001_021eda58;
extern MenuLaunchCtx data_0218e0c8;

extern void Menu_ClearMainBg2UnusedPartySlots(s32 mode);
extern void Menu_ClearMainBg2Layout(void);
extern void Menu_LoadMainBg3LangLayoutOnce(s32 layoutId);
extern void Menu_LoadMainBg2LangLayoutCached(s32 layoutId);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_SetupBgStateNoop(void) {
}

void Menu_SetupBgState0B(void) {
    if (data_ov001_021eda58.unk_CC == 0xB) {
        return;
    }
    if (data_0218e0c8.flags4.bit0 != 0) {
        Menu_LoadMainBg2LangLayoutCached(0x16);
    } else {
        Menu_LoadMainBg2LangLayoutCached(4);
        Menu_ClearMainBg2UnusedPartySlots(4);
    }
    data_ov001_021eda58.unk_CC = 0xB;
}

void Menu_SetupBgState0C(void) {
    if (data_ov001_021eda58.unk_CC == 0xC) {
        return;
    }
    Menu_ClearMainBg2Layout();
    data_ov001_021eda58.unk_CC = 0xC;
}

void Menu_SetupBgState0D(void) {
    if (data_ov001_021eda58.unk_CC == 0xD) {
        return;
    }
    Menu_LoadMainBg2LangLayoutCached(0x19);
    data_ov001_021eda58.unk_CC = 0xD;
}

void Menu_SetupBgState10(void) {
    if (data_ov001_021eda58.unk_CC == 0x10) {
        return;
    }
    Menu_LoadMainBg2LangLayoutCached(4);
    Menu_ClearMainBg2UnusedPartySlots(4);
    data_ov001_021eda58.unk_CC = 0x10;
}

void Menu_SetupBgState0E(void) {
    if (data_ov001_021eda58.unk_CC == 0xE) {
        return;
    }
    Menu_ClearMainBg2Layout();
    Menu_LoadMainBg3LangLayoutOnce(2);
    data_ov001_021eda58.unk_CC = 0xE;
}

void Menu_SetupBgState0F(void) {
    if (data_ov001_021eda58.unk_CC == 0xF) {
        return;
    }
    Menu_LoadMainBg2LangLayoutCached(0x19);
    data_ov001_021eda58.unk_CC = 0xF;
}

void Menu_SetupBgState11(void) {
    if (data_ov001_021eda58.unk_CC == 0x11) {
        return;
    }
    Menu_LoadMainBg2LangLayoutCached(0xB);
    Menu_ClearMainBg2UnusedPartySlots(0xB);
    Menu_LoadMainBg3LangLayoutOnce(2);
    data_ov001_021eda58.unk_CC = 0x11;
}

void Menu_SetupBgState12(void) {
    if (data_ov001_021eda58.unk_CC == 0x12) {
        return;
    }
    Menu_LoadMainBg2LangLayoutCached(4);
    Menu_ClearMainBg2UnusedPartySlots(4);
    data_ov001_021eda58.unk_CC = 0x12;
}

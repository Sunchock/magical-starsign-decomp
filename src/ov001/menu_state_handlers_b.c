#include "menu.h"

typedef struct MenuSubBgField3C {
    u8 unk_00[0x3C];
    struct {
        u16 unk_00 : 6;
        u16 unk_06 : 4;
        u16 unk_0A : 6;
    } flags3C;
} MenuSubBgField3C;

extern MenuState data_ov001_021eda58;
extern MenuSubBgField3C data_ov001_021e9d58;

extern void func_ov001_021b140c(s32 entryIdx);
extern void func_ov001_021b196c(s32 entryIdx);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_SetupSubBg_State18(void) {
    if (data_ov001_021eda58.subState == 0x10) {
        return;
    }
    func_ov001_021b196c((u16)(data_ov001_021e9d58.flags3C.unk_06 + 0x2A));
    data_ov001_021eda58.subState = 0x10;
}

void Menu_SetupSubBg_State19(void) {
    if (data_ov001_021eda58.subState == 0x11) {
        return;
    }
    func_ov001_021b196c(0x23);
    func_ov001_021b140c(3);
    data_ov001_021eda58.subState = 0x11;
}

void Menu_SetupSubBg_State1A(void) {
    if (data_ov001_021eda58.subState == 0x12) {
        return;
    }
    func_ov001_021b196c(0x24);
    data_ov001_021eda58.subState = 0x12;
}

void Menu_SetupSubBg_State1B(void) {
    if (data_ov001_021eda58.subState == 0x13) {
        return;
    }
    func_ov001_021b196c(0x25);
    data_ov001_021eda58.subState = 0x13;
}

void Menu_SetupSubBg_ShopTabs(void) {
    if (data_ov001_021eda58.subState == 0x14) {
        return;
    }
    func_ov001_021b196c(0x0C);
    data_ov001_021eda58.subState = 0x14;
}

void Menu_SetupSubBg_State22(void) {
    if (data_ov001_021eda58.subState == 0x14) {
        return;
    }
    func_ov001_021b196c(0x0C);
    func_ov001_021b140c(3);
    data_ov001_021eda58.subState = 0x14;
}

void Menu_SetupSubBg_State23(void) {
    if (data_ov001_021eda58.subState == 0x14) {
        return;
    }
    func_ov001_021b196c(0x0C);
    func_ov001_021b140c(3);
    data_ov001_021eda58.subState = 0x14;
}

void Menu_SetupSubBg_State24(void) {
    if (data_ov001_021eda58.subState == 0x14) {
        return;
    }
    func_ov001_021b196c(0x0C);
    func_ov001_021b140c(3);
    data_ov001_021eda58.subState = 0x14;
}

void Menu_SetupSubBg_State25(void) {
    if (data_ov001_021eda58.subState == 0x14) {
        return;
    }
    func_ov001_021b196c(0x0E);
    func_ov001_021b140c(3);
    data_ov001_021eda58.subState = 0x14;
}

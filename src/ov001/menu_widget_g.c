#include "menu.h"

typedef struct MenuMainBgDirtyState {
    u8 unk_00[0x6E4];
    u32 bg0Dirty; /* +0x6E4 */
    u32 bg1Dirty; /* +0x6E8 */
    u32 bg2Dirty; /* +0x6EC */
    u32 bg3Dirty; /* +0x6F0 */
} MenuMainBgDirtyState;

extern MenuMainBgDirtyState data_ov001_021e5158;

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_MarkMainBg1DirtyState00(MenuStateDesc *desc) {
    (void)desc;
    data_ov001_021e5158.bg1Dirty = 1;
}

void Menu_MarkMainBg1DirtyState01(MenuStateDesc *desc) {
    (void)desc;
    data_ov001_021e5158.bg1Dirty = 1;
}

void Menu_MarkMainBg1DirtyState02(MenuStateDesc *desc) {
    (void)desc;
    data_ov001_021e5158.bg1Dirty = 1;
}

void Menu_MarkMainBg1DirtyState03(MenuStateDesc *desc) {
    (void)desc;
    data_ov001_021e5158.bg1Dirty = 1;
}

void Menu_MarkMainBg1DirtyState04(MenuStateDesc *desc) {
    (void)desc;
    data_ov001_021e5158.bg1Dirty = 1;
}

void Menu_MainBg0State_Noop0A(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop0B(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop0C(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop0D(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop0E(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop0F(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop10(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop11(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop12(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop13(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop14(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop15(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop16(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop17(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop18(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop19(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop21(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop22(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MainBg0State_Noop23(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MarkMainBg1DirtyState24(MenuStateDesc *desc) {
    (void)desc;
    data_ov001_021e5158.bg1Dirty = 1;
}

void Menu_MarkMainBg1DirtyState25(MenuStateDesc *desc) {
    (void)desc;
    data_ov001_021e5158.bg1Dirty = 1;
}

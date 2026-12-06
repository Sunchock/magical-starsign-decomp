#include "menu.h"

typedef struct MenuLaunchCtx {
    u8 unk_00[4];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags4;
} MenuLaunchCtx;

extern MenuState data_ov001_021eda58;
extern MenuLaunchCtx data_0218e0c8;

extern void func_ov001_021b07f4(s32 mode);
extern void func_ov001_021b1050(void);
extern void func_ov001_021b10f8(s32 layoutId);
extern void func_ov001_021b1378(s32 layoutId);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_SetupBgStateNoop(void) {
}

void Menu_SetupBgState0B(void) {
    if (data_ov001_021eda58.unk_CC == 0xB) {
        return;
    }
    if (data_0218e0c8.flags4.bit0 != 0) {
        func_ov001_021b1378(0x16);
    } else {
        func_ov001_021b1378(4);
        func_ov001_021b07f4(4);
    }
    data_ov001_021eda58.unk_CC = 0xB;
}

void Menu_SetupBgState0C(void) {
    if (data_ov001_021eda58.unk_CC == 0xC) {
        return;
    }
    func_ov001_021b1050();
    data_ov001_021eda58.unk_CC = 0xC;
}

void Menu_SetupBgState0D(void) {
    if (data_ov001_021eda58.unk_CC == 0xD) {
        return;
    }
    func_ov001_021b1378(0x19);
    data_ov001_021eda58.unk_CC = 0xD;
}

void Menu_SetupBgState10(void) {
    if (data_ov001_021eda58.unk_CC == 0x10) {
        return;
    }
    func_ov001_021b1378(4);
    func_ov001_021b07f4(4);
    data_ov001_021eda58.unk_CC = 0x10;
}

void Menu_SetupBgState0E(void) {
    if (data_ov001_021eda58.unk_CC == 0xE) {
        return;
    }
    func_ov001_021b1050();
    func_ov001_021b10f8(2);
    data_ov001_021eda58.unk_CC = 0xE;
}

void Menu_SetupBgState0F(void) {
    if (data_ov001_021eda58.unk_CC == 0xF) {
        return;
    }
    func_ov001_021b1378(0x19);
    data_ov001_021eda58.unk_CC = 0xF;
}

void Menu_SetupBgState11(void) {
    if (data_ov001_021eda58.unk_CC == 0x11) {
        return;
    }
    func_ov001_021b1378(0xB);
    func_ov001_021b07f4(0xB);
    func_ov001_021b10f8(2);
    data_ov001_021eda58.unk_CC = 0x11;
}

void Menu_SetupBgState12(void) {
    if (data_ov001_021eda58.unk_CC == 0x12) {
        return;
    }
    func_ov001_021b1378(4);
    func_ov001_021b07f4(4);
    data_ov001_021eda58.unk_CC = 0x12;
}

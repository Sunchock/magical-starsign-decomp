#include "types.h"

extern u8 data_02075520[];

void func_0200dd00(s32 id, s32 bitOffset, BOOL flag);
BOOL func_0200dc40(s32 id, s32 bitOffset);
s32 func_0200dc10(s32 id);

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_0200ddc4(s32 id, s32 flag) {
    func_0200dd00(id, 0, flag == 1 ? TRUE : FALSE);
}

void func_0200dda8(s32 id, s32 flag) {
    func_0200dd00(id, 1, flag == 1 ? TRUE : FALSE);
}

void func_0200dd8c(s32 id, s32 flag) {
    func_0200dd00(id, 2, flag == 1 ? TRUE : FALSE);
}

void func_0200dd00(s32 id, s32 bitOffset, BOOL flag) {
    s32 bit = func_0200dc10(id) * 3 + bitOffset;

    if (flag == TRUE) {
        data_02075520[bit / 8] |= 1 << (bit % 8);
    } else {
        data_02075520[bit / 8] &= ~(1 << (bit % 8));
    }
}

u8 func_0200dcd8(s32 id) {
    return (u8)(func_0200dc40(id, 0) == TRUE ? 1 : 0);
}

u8 func_0200dcb0(s32 id) {
    return (u8)(func_0200dc40(id, 1) == TRUE ? 1 : 0);
}

u8 func_0200dc88(s32 id) {
    return (u8)(func_0200dc40(id, 2) == TRUE ? 1 : 0);
}

BOOL func_0200dc40(s32 id, s32 bitOffset) {
    s32 bit = func_0200dc10(id) * 3 + bitOffset;

    return ((1 << (bit % 8)) & data_02075520[bit / 8]) != 0;
}

s32 func_0200dc10(s32 id) {
    switch (id) {
    case 0x86:
        return 0x84;
    case 0x8C:
        return 0x87;
    case 0x130:
        return 0x109;
    }
    return id;
}

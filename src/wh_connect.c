#include "types.h"
#include "wireless.h"

extern void (*data_0218e154)(const char *, ...);
extern u32 data_0218e158;
extern u32 data_0218e168;
extern u32 data_0218e16c;
extern u32 data_0218e178;
extern u32 data_0218e180;
extern u8 data_0218e1e0[];
extern u8 data_0218e220[];
extern char data_02060a24[];
extern char data_02060a3c[];
extern char data_02060a54[];

extern BOOL func_020085c8(void);
extern BOOL func_020086e4(void);
extern BOOL func_02009318(void);
extern void func_020178b8(const void *addr, u32 size);
extern void func_020178dc(void);
extern u16 func_02022020(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL Wh_ParentConnect(s32 mode, u16 ggid, u16 tgid) {
    u8 *param;

    if (data_0218e168 != 1) {
        OS_Terminate();
    }

    data_0218e180 = 0x200;
    data_0218e158 = 0xE0;
    if (data_0218e154 != NULL) {
        data_0218e154(data_02060a24);
    }
    if (data_0218e154 != NULL) {
        data_0218e154(data_02060a3c, data_0218e158);
    }

    data_0218e178 = (u32)mode;
    func_02009388(3);

    param = data_0218e1e0;
    *(u16 *)(param + 0x0C) = ggid;
    *(u16 *)(param + 0x32) = tgid;
    *(u16 *)(param + 0x18) = func_02022020();
    *(u16 *)(param + 0x0E) = 1;
    *(u16 *)(param + 0x34) = 0xC4;
    *(u16 *)(param + 0x36) = 0x20;
    *(u16 *)(param + 0x10) = 5;
    *(u16 *)(param + 0x16) = 0;
    *(u16 *)(param + 0x12) = 0;
    *(u16 *)(param + 0x14) = (u16)(mode == 2);

    if (mode == 0 || mode == 2 || mode == 4) {
        return func_02009318();
    }

    if (data_0218e154 != NULL) {
        data_0218e154(data_02060a54, mode);
    }
    return FALSE;
}

BOOL Wh_ChildConnect(s32 mode, const void *bssDesc) {
    if (data_0218e168 != 1) {
        OS_Terminate();
    }

    data_0218e180 = 0x200;
    data_0218e158 = 0x40;
    if (data_0218e154 != NULL) {
        data_0218e154(data_02060a24);
    }
    if (data_0218e154 != NULL) {
        data_0218e154(data_02060a3c, data_0218e158);
    }

    data_0218e178 = (u32)mode;
    func_02009388(3);

    if (mode == 1 || mode == 3 || mode == 5) {
        MI_CpuCopy8(bssDesc, data_0218e220, 0xC0);
        func_020178b8(data_0218e220, 0xC0);
        func_020178dc();

        if (data_0218e16c != 0) {
            return func_020086e4();
        }
        return func_020085c8();
    }

    if (data_0218e154 != NULL) {
        data_0218e154(data_02060a54, mode);
    }
    return FALSE;
}

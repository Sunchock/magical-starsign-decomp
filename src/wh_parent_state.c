#include "types.h"
#include "wireless.h"

extern u16 data_0218e148;
extern void (*data_0218e154)(const char *, ...);
extern u32 data_0218e158;
extern u32 data_0218e168;
extern u32 data_0218e178;
extern BOOL (*data_0218e17c)(WhCallbackArg *);
extern u32 data_0218e180;
extern u8 data_0218e2e0[];
extern u8 data_0218e3c0[];
extern u8 data_0218efe0[];
extern char data_02060afc[];
extern char data_02060cd0[];
extern char data_02060cf8[];
extern char data_02060d24[];

extern BOOL func_02008da8(void);
extern s32 func_02022424(void (*cb)(void *), u16 aid);
extern s32 func_02022f2c(void (*cb)(void *), void *recvBuf, u16 recvSize, void *sendBuf, u16 sendSize, u32 freq);
extern s32 func_02023bf0(void *buf, u32 port, u32, u32, u32);

void Wh_StateInStartParentMP(WhCallbackArg *arg);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Wh_StateInStartParent(WhCallbackArg *arg) {
    u16 aidBit;
    u16 state;
    s32 res;

    if (arg->errcode != 0) {
        func_02009364(arg->errcode);
        func_02009388(9);
        return;
    }

    state = *(u16 *)((u8 *)arg + 8);
    aidBit = (u16)(1 << *(u16 *)((u8 *)arg + 0x10));
    if (state < 8) {
        if (state > 6) {
            if (data_0218e154 != NULL) {
                data_0218e154(data_02060cf8, *(u16 *)((u8 *)arg + 0x10));
            }
            if (data_0218e17c != NULL && !data_0218e17c(arg)) {
                res = func_02022424(NULL, *(u16 *)((u8 *)arg + 0x10));
                if (res != 2) {
                    func_02009364((u32)res);
                    func_02009388(9);
                }
                return;
            }
            data_0218e148 |= aidBit;
            return;
        }
        if (state < 3) {
            if (state == 0) {
                if (!Wh_StartParentMP()) {
                    func_02009388(9);
                }
                return;
            }
            if (state == 2) {
                return;
            }
        }
    } else if (state == 9) {
        if (data_0218e154 != NULL) {
            data_0218e154(data_02060d24, *(u16 *)((u8 *)arg + 0x10));
        }
        data_0218e148 &= ~aidBit;
        return;
    }

    if (data_0218e154 != NULL) {
        data_0218e154(data_02060afc, state);
    }
}

BOOL Wh_StartParentMP(void) {
    s32 res;

    if (data_0218e168 == 4 || data_0218e168 == 5 || data_0218e168 == 6) {
        return TRUE;
    }
    func_02009388(4);
    res = func_02022f2c((void (*)(void *))Wh_StateInStartParentMP, data_0218e3c0, (u16)data_0218e180, data_0218e2e0, (u16)data_0218e158, 1);
    if (res != 2) {
        func_02009364((u32)res);
        return FALSE;
    }
    return TRUE;
}

void Wh_StateInStartParentMP(WhCallbackArg *arg) {
    s32 res;

    if (arg->errcode != 0) {
        func_02009364(arg->errcode);
        func_02009388(9);
        return;
    }

    switch (*(u16 *)((u8 *)arg + 4)) {
    case 10:
        if (data_0218e178 == 2) {
            if (data_0218e168 == 4) {
                if (!func_02008da8()) {
                    if (data_0218e154 != NULL) {
                        data_0218e154(data_02060cd0);
                    }
                    func_02009388(9);
                }
                return;
            }
            if (data_0218e168 == 6) {
                return;
            }
        } else if (data_0218e178 == 4) {
            res = func_02023bf0(data_0218efe0, 13, 0x3F, 0x20, 1);
            if (res != 0) {
                func_02009364((u32)res);
                func_02009388(9);
                return;
            }
            func_02009388(5);
            return;
        }
        func_02009388(4);
        return;
    case 0x0B:
        return;
    case 0x0C:
    case 0x0D:
    default:
        if (data_0218e154 != NULL) {
            data_0218e154(data_02060afc, *(u16 *)((u8 *)arg + 4));
        }
        break;
    }
}

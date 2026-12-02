#include "types.h"

typedef struct WhCallbackArg {
    u16 apiid;
    u16 errcode;
} WhCallbackArg;

extern void (*data_0218e154)(const char *, ...);
extern u8 data_0218e7c0[];
extern char data_02060c94[];
extern char data_02060cb0[];

extern void func_02009388(s32 state);
extern void func_02009364(u32 err);
extern void func_020076e8(void);
extern s32 func_020228d0(void (*cb)(void *));
extern s32 func_02022d24(void (*cb)(void *));
extern s32 func_02023e6c(void *buf);
extern s32 func_02023e78(void *buf, u32 port);

BOOL func_02008cf8(void);
void func_02008c98(WhCallbackArg *arg);
BOOL func_02008c64(void);
void func_02008c34(WhCallbackArg *arg);

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL func_02008da8(void) {
    s32 res;

    func_02009388(6);
    res = func_02023e78(data_0218e7c0, 13);
    if (res == 0) {
        return TRUE;
    }
    func_02009364((u32)res);
    return FALSE;
}

BOOL func_02008d34(void) {
    s32 res = func_02023e6c(data_0218e7c0);

    if (res != 0) {
        func_02009364((u32)res);
        return FALSE;
    }
    if (!func_02008cf8()) {
        if (data_0218e154 != NULL) {
            data_0218e154(data_02060cb0);
        }
        func_020076e8();
        return FALSE;
    }
    return TRUE;
}

BOOL func_02008cf8(void) {
    s32 res;

    func_02009388(3);
    res = func_02022d24((void (*)(void *))func_02008c98);
    if (res == 2) {
        return TRUE;
    }
    func_02009364((u32)res);
    return FALSE;
}

void func_02008c98(WhCallbackArg *arg) {
    if (arg->errcode != 0) {
        func_02009364(arg->errcode);
        func_020076e8();
        return;
    }
    if (!func_02008c64()) {
        if (data_0218e154 != NULL) {
            data_0218e154(data_02060c94);
        }
        func_020076e8();
    }
}

BOOL func_02008c64(void) {
    s32 res = func_020228d0((void (*)(void *))func_02008c34);

    if (res == 2) {
        return TRUE;
    }
    func_02009364((u32)res);
    return FALSE;
}

void func_02008c34(WhCallbackArg *arg) {
    if (arg->errcode != 0) {
        func_02009364(arg->errcode);
        return;
    }
    func_02009388(1);
}

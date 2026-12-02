#include "types.h"

typedef struct WhCallbackArg {
    u16 apiid;
    u16 errcode;
} WhCallbackArg;

extern u16 data_0218e14c;
extern void (*data_0218e154)(const char *, ...);
extern u32 data_0218e168;
extern u32 (*data_0218e16c)(void *keyBuf, void *bssDesc);
extern u8 data_0218e1a0[];
extern u8 data_0218e220[];
extern char data_02060bb0[];
extern char data_02060be0[];

extern void func_02009388(s32 state);
extern void func_02009364(u32 err);
extern BOOL func_020085c8(void);
extern s32 func_02022608(void (*cb)(void *));
extern s32 func_02023fec(void (*cb)(void *), u32 mode, void *keyBuf);

void func_02008750(WhCallbackArg *arg);
BOOL func_020086e4(void);
void func_0200867c(WhCallbackArg *arg);

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL func_02008838(void) {
    if (data_0218e168 != 2) {
        return FALSE;
    }
    func_02009388(3);
    return TRUE;
}

BOOL func_02008804(void) {
    s32 res = func_02022608((void (*)(void *))func_02008750);

    if (res == 2) {
        return TRUE;
    }
    func_02009364((u32)res);
    return FALSE;
}

void func_02008750(WhCallbackArg *arg) {
    if (arg->errcode != 0) {
        func_02009364(arg->errcode);
        return;
    }
    func_02009388(1);
    if (!data_0218e14c) {
        return;
    }
    if (data_0218e16c != NULL) {
        if (!func_020086e4()) {
            func_02009388(9);
        }
    } else {
        if (!func_020085c8()) {
            if (data_0218e154 != NULL) {
                data_0218e154(data_02060be0);
            }
            func_02009388(9);
        }
    }
}

BOOL func_020086e4(void) {
    u32 mode;
    s32 res;

    func_02009388(3);
    mode = data_0218e16c(data_0218e1a0, data_0218e220);
    res = func_02023fec((void (*)(void *))func_0200867c, mode, data_0218e1a0);
    if (res == 2) {
        return TRUE;
    }
    func_02009364((u32)res);
    func_02009388(9);
    return FALSE;
}

void func_0200867c(WhCallbackArg *arg) {
    if (arg->errcode != 0) {
        func_02009364(arg->errcode);
        func_02009388(9);
        return;
    }
    if (!func_020085c8()) {
        if (data_0218e154 != NULL) {
            data_0218e154(data_02060bb0);
        }
        func_02009388(9);
    }
}

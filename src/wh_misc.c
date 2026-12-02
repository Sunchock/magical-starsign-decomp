#include "types.h"

typedef struct WhCallbackArg {
    u16 apiid;
    u16 errcode;
} WhCallbackArg;

extern u16 data_0218e138;
extern u16 data_0218e148;
extern void (*data_0218e154)(const char *, ...);
extern u32 data_0218e164;
extern s32 data_0218e168;
extern u32 (*data_0218e174)(void *keyBuf, void *param);
extern u8 data_0218e1a0[];
extern u8 data_0218e1e0[];
extern const char *data_02060914[];
extern const char *data_0206093c[];
extern char data_020605ec[];
extern char data_02060d50[];
extern char data_02060d58[];

extern void func_02008fdc(void *arg);
extern s32 func_02022918(void (*cb)(void *));
extern s32 func_02023fec(void (*cb)(void *), u32 mode, void *keyBuf);
extern s32 func_020229e8(void (*cb)(void *), void *param);

void func_02009388(s32 state);
void func_02009364(u32 err);
void func_0200929c(WhCallbackArg *arg);
BOOL func_02009230(void);
void func_020091e8(WhCallbackArg *arg);
BOOL func_02009174(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

const char *func_020093f8(u32 idx) {
    if (idx < 0x17) {
        return data_0206093c[idx];
    }
    return data_020605ec;
}

void func_02009388(s32 state) {
    if (data_0218e154 != NULL) {
        data_0218e154(data_02060d50, data_02060914[data_0218e168]);
    }
    data_0218e168 = state;
    if (data_0218e154 != NULL) {
        data_0218e154(data_02060d58, data_02060914[state]);
    }
}

void func_02009364(u32 err) {
    if (data_0218e168 == 9 || data_0218e168 == 10) {
        return;
    }
    data_0218e164 = err;
}

BOOL func_02009318(void) {
    s32 res;

    func_02009388(3);
    res = func_020229e8((void (*)(void *))func_0200929c, data_0218e1e0);
    if (res == 2) {
        return TRUE;
    }
    func_02009364((u32)res);
    func_02009388(9);
    return FALSE;
}

void func_0200929c(WhCallbackArg *arg) {
    if (arg->errcode != 0) {
        func_02009364(arg->errcode);
        func_02009388(9);
        return;
    }
    if (data_0218e174 != NULL) {
        if (!func_02009230()) {
            func_02009388(9);
        }
    } else {
        if (!func_02009174()) {
            func_02009388(9);
        }
    }
}

BOOL func_02009230(void) {
    u32 mode;
    s32 res;

    func_02009388(3);
    mode = data_0218e174(data_0218e1a0, data_0218e1e0);
    res = func_02023fec((void (*)(void *))func_020091e8, mode, data_0218e1a0);
    if (res == 2) {
        return TRUE;
    }
    func_02009364((u32)res);
    func_02009388(9);
    return FALSE;
}

void func_020091e8(WhCallbackArg *arg) {
    if (arg->errcode != 0) {
        func_02009364(arg->errcode);
        func_02009388(9);
        return;
    }
    if (!func_02009174()) {
        func_02009388(9);
    }
}

BOOL func_02009174(void) {
    s32 res;

    if (data_0218e168 == 4 || data_0218e168 == 5 || data_0218e168 == 6) {
        return TRUE;
    }
    res = func_02022918((void (*)(void *))func_02008fdc);
    if (res != 2) {
        func_02009364((u32)res);
        return FALSE;
    }
    data_0218e138 = 0;
    data_0218e148 = 1;
    return TRUE;
}

#include "types.h"

typedef struct WhCallbackArg {
    u16 apiid;
    u16 errcode;
} WhCallbackArg;

typedef struct WhChildParam {
    void *unk_00;
    u16 unk_04;
    u16 pad_06;
    void *unk_08;
} WhChildParam;

extern u16 data_0218e148;
extern u32 data_0218e154;
extern u32 data_0218e164;
extern u32 data_0218e168;
extern WhChildParam data_0218e1e0;
extern u8 data_0218e7c0[];

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 cpsr);
extern void func_02009388(s32 state);
extern void func_02009364(u32 err);
extern void func_020076e8(void);
extern void func_020075a8(void);
extern s32 func_02022b38(void (*cb)(void *));
extern s32 func_02022424(void (*cb)(void *), u32 arg);
extern s32 func_02022d24(void (*cb)(void *));
extern s32 func_02023e6c(void *buf);
extern s32 func_02023e78(void *buf, u32 port);

BOOL func_02008158(void);
void func_02008114(WhCallbackArg *arg);
BOOL func_020080d0(void);
void func_020080a0(WhCallbackArg *arg);
void func_02008030(WhCallbackArg *arg);

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL func_020081fc(void) {
    if (data_0218e168 == 6) {
        return TRUE;
    }
    if (data_0218e168 != 4) {
        return FALSE;
    }
    func_02009388(6);
    {
        s32 res = func_02023e78(data_0218e7c0, 13);
        if (res == 0) {
            return TRUE;
        }
        func_02009364((u32)res);
        return FALSE;
    }
}

BOOL func_02008194(void) {
    s32 res;

    if (data_0218e168 != 6) {
        return FALSE;
    }
    func_02009388(3);
    res = func_02023e6c(data_0218e7c0);
    if (res != 0) {
        func_02009364((u32)res);
        return FALSE;
    }
    return func_02008158() != 0;
}

BOOL func_02008158(void) {
    s32 res;

    func_02009388(3);
    res = func_02022d24((void (*)(void *))func_02008114);
    if (res == 2) {
        return TRUE;
    }
    func_02009364((u32)res);
    return FALSE;
}

void func_02008114(WhCallbackArg *arg) {
    if (arg->errcode != 0) {
        func_02009364(arg->errcode);
        func_020075a8();
        return;
    }
    if (!func_020080d0()) {
        func_02009388(9);
    }
}

BOOL func_020080d0(void) {
    s32 res;

    func_02009388(3);
    res = func_02022424((void (*)(void *))func_020080a0, 0);
    if (res == 2) {
        return TRUE;
    }
    func_02009364((u32)res);
    func_020076e8();
    return FALSE;
}

void func_020080a0(WhCallbackArg *arg) {
    if (arg->errcode != 0) {
        func_02009364(arg->errcode);
        return;
    }
    func_02009388(1);
}

BOOL func_02008064(void) {
    s32 res;

    func_02009388(3);
    res = func_02022b38((void (*)(void *))func_02008030);
    if (res == 2) {
        return TRUE;
    }
    func_02009364((u32)res);
    return FALSE;
}

void func_02008030(WhCallbackArg *arg) {
    if (arg->errcode != 0) {
        func_02009388(9);
        func_02009364(arg->errcode);
        return;
    }
    func_02009388(1);
}

void func_02007ffc(WhCallbackArg *arg) {
    if (arg->errcode != 0) {
        func_02009388(10);
        return;
    }
    func_02009388(0);
}

void func_02007fec(void *ptr) {
    data_0218e1e0.unk_08 = ptr;
}

void func_02007fd8(void *ptr, u16 val) {
    data_0218e1e0.unk_00 = ptr;
    data_0218e1e0.unk_04 = val;
}

void func_02007fb8(u32 val) {
    u32 cpsr = OS_DisableInterrupts();
    data_0218e154 = val;
    OS_RestoreInterrupts(cpsr);
}

u16 func_02007fa8(void) {
    return data_0218e148;
}

u32 func_02007f98(void) {
    return data_0218e168;
}

u32 func_02007f88(void) {
    return data_0218e164;
}

void func_02007f84(void) {
}

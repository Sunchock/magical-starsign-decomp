#include "types.h"

typedef struct WhCallbackArg {
    u16 apiid;
    u16 errcode;
} WhCallbackArg;

typedef struct WhChildParam {
    void *unk_00;
    u16 unk_04;
} WhChildParam;

extern u16 data_0218e138;
extern u16 data_0218e148;
extern u32 data_0218e158;
extern u32 data_0218e15c;
extern u32 data_0218e164;
extern u32 data_0218e17c;
extern u32 data_0218e180;
extern WhChildParam data_0218e1e0;
extern u8 data_0218f800[];

extern void OS_Terminate(void);
extern void func_02009388(s32 state);
extern void func_02009364(u32 err);
extern s32 func_020223d8(void (*cb)(void *));
extern s32 func_02022b78(void *buf, void (*cb)(void *), u32 dmaNo);

void func_02007af8(WhCallbackArg *arg);
BOOL func_02007aa8(void);
void func_02007a48(WhCallbackArg *arg);

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL func_02007b24(void) {
    data_0218e180 = 0;
    data_0218e158 = 0;
    data_0218e15c = 0;
    data_0218e138 = 0;
    data_0218e148 = 1;
    data_0218e164 = 0;
    data_0218e1e0.unk_00 = NULL;
    data_0218e1e0.unk_04 = 0;
    data_0218e17c = 0;
    if (!func_02007aa8()) {
        return FALSE;
    }
    return TRUE;
}

void func_02007af8(WhCallbackArg *arg) {
    if (arg->errcode == 8) {
        func_02009388(9);
        OS_Terminate();
    }
}

BOOL func_02007aa8(void) {
    s32 res;

    func_02009388(3);
    res = func_02022b78(data_0218f800, (void (*)(void *))func_02007a48, 2);
    if (res == 2) {
        return TRUE;
    }
    func_02009364((u32)res);
    func_02009388(10);
    return FALSE;
}

void func_02007a48(WhCallbackArg *arg) {
    s32 res;

    if (arg->errcode != 0) {
        func_02009364(arg->errcode);
        func_02009388(10);
        return;
    }
    res = func_020223d8((void (*)(void *))func_02007af8);
    if (res != 0) {
        func_02009364((u32)res);
        func_02009388(10);
        return;
    }
    func_02009388(1);
}

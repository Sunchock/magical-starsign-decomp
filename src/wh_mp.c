#include "types.h"

extern void (*data_0218e154)(const char *, ...);
extern u8 data_0218e5c0[];
extern u8 data_0218efe0[];
extern char data_020609d0[];
extern char data_020609f8[];

extern BOOL func_02008064(void);
extern void func_02009388(s32 state);
extern void func_02009364(u32 err);
extern s32 func_020237fc(void *a, u16 aid, void *b);
extern void *func_02023158(void *a, void *b, u16 aid);

/* Reverse emission order for mwccarm 1.2/sp4 */

void *func_020077b4(u16 aid) {
    return func_02023158(data_0218efe0, data_0218e5c0, aid);
}

BOOL func_02007710(u16 aid) {
    s32 res = func_020237fc(data_0218efe0, aid, data_0218e5c0);

    if (res == 7) {
        if (data_0218e154 != NULL) {
            data_0218e154(data_020609d0);
        }
        func_02009364((u32)res);
        return FALSE;
    }
    if (res == 5) {
        if (data_0218e154 != NULL) {
            data_0218e154(data_020609f8);
        }
        func_02009364((u32)res);
        return FALSE;
    }
    if (res == 0) {
        return TRUE;
    }
    func_02009364((u32)res);
    return FALSE;
}

void func_020076e8(void) {
    if (!func_02008064()) {
        func_02009388(10);
    }
}

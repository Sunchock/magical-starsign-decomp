#include "types.h"

typedef struct WxcCbArg3 {
    u16 apiid;
    u16 errcode;
} WxcCbArg3;

extern BOOL func_02009e18(const WxcCbArg3 *arg);
extern BOOL func_02009e7c(u32 apiid, s32 err);
extern void func_0200b044(void *work, u32 apiid, s32 err);

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL func_0200b000(void *work, u32 apiid, s32 err) {
    BOOL ok = func_02009e7c(apiid, err);

    if (!ok) {
        func_0200b044(work, apiid, err);
    }
    return ok;
}

BOOL func_0200afcc(void *work, const WxcCbArg3 *arg) {
    BOOL ok = func_02009e18(arg);

    if (!ok) {
        func_0200b044(work, arg->apiid, arg->errcode);
    }
    return ok;
}

#include "types.h"
#include "wireless.h"

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL func_0200b000(void *work, u32 apiid, s32 err) {
    BOOL ok = func_02009e7c((void *)apiid, err);

    if (!ok) {
        func_0200b044(work, apiid, err);
    }
    return ok;
}

BOOL func_0200afcc(WxcDriverWork *work, const WxcCbArg *arg) {
    BOOL ok = func_02009e18(arg);

    if (!ok) {
        func_0200b044(work, arg->apiid, arg->errcode);
    }
    return ok;
}

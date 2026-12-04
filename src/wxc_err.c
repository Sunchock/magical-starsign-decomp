#include "types.h"
#include "wireless.h"

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL func_0200b000(void *work, u32 apiid, s32 err) {
    BOOL ok = func_02009e7c((void *)apiid, err);

    if (!ok) {
        Wxc_HandleWmError(work, apiid, err);
    }
    return ok;
}

BOOL func_0200afcc(WxcDriverWork *work, const WxcCbArg *arg) {
    BOOL ok = Wxc_IsIgnorableError(arg);

    if (!ok) {
        Wxc_HandleWmError(work, arg->apiid, arg->errcode);
    }
    return ok;
}

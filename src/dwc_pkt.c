#include "types.h"
#include "wireless.h"

extern u8 data_02190720[];

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_0200bdac(void *unused, WxcPacketOut *out) {
    (void)unused;
    func_02019420(0, data_02190720, 4);
    out->ptr = data_02190720;
    out->size = 4;
}

BOOL func_0200bd70(void *unused, const WxcBssDesc *desc) {
    BOOL res = FALSE;
    (void)unused;

    if (desc->gameInfoLength >= (u32)((u8 *)&desc->tgid - (u8 *)&desc->ggid) + 4 &&
        desc->userGameInfoLength >= 4) {
        if ((desc->flags & 0x80000000U) == 0) {
            res = TRUE;
        }
    }
    return res;
}

BOOL func_0200bd20(const WxcProtocolCtx *ctx, s32 idx) {
    WxcWorkBuf *work = (WxcWorkBuf *)ctx->curReg->impl->work;

    if (idx < work->baseIdx) {
        return TRUE;
    }
    if (idx >= work->baseIdx + 32) {
        return FALSE;
    }
    return (work->bitmask & (1 << (idx % 32))) != 0;
}

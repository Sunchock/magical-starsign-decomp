#include "types.h"
#include "wireless.h"

/* Reverse emission order for mwccarm 1.2/sp4 */

s32 func_0200b298(WxcProtocolCtx *ctx, void *arg) {
    return ctx->curReg->impl->fn_04(ctx, arg);
}

s32 func_0200b23c(WxcProtocolCtx *ctx, const void *bssDesc) {
    u32 ggid = *(const u32 *)((const u8 *)bssDesc + 0x44);
    s32 res = 0;

    if (ggid != 0) {
        WxcProtocolReg *reg = Wxc_FindProtocolReg(ctx, NULL, ggid, TRUE);
        if (reg != NULL) {
            res = reg->impl->fn_08(ctx, (void *)bssDesc);
            if (res != 0) {
                ctx->curReg = reg;
            }
        }
    }
    return res;
}

s32 func_0200b21c(WxcProtocolCtx *ctx, void *arg) {
    return ctx->curReg->impl->fn_0c(ctx, arg);
}

s32 func_0200b1d0(WxcProtocolCtx *ctx, void *arg) {
    s32 res = ctx->curReg->impl->fn_10(ctx, arg);

    if (res != 0) {
        if (ctx->curReg->callback != NULL) {
            ctx->curReg->callback(5, &ctx->unk_10);
        }
    }
    return res;
}

void func_0200b1cc(void) {
}

void func_0200b1c8(void) {
}

void func_0200b1b8(WxcProtocolCtx *ctx, u32 a, u32 b, u32 c) {
    ctx->unk_04 = a;
    ctx->unk_08 = b;
    ctx->unk_0c = c;
}

void func_0200b1a0(WxcProtocolCtx *ctx, u32 a, u32 b, u32 c, u32 d) {
    ctx->unk_10 = a;
    ctx->unk_14 = b;
    ctx->curReg = (WxcProtocolReg *)c;
    ctx->regs[0].unk_00 = d;
}

void func_0200b17c(WxcDriverWork *work) {
    if (work->state == 1) {
        work->state = work->targetState;
    }
    func_02009e94(work, 0);
}

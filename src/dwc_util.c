#include "types.h"

typedef struct WxcBeaconTable {
    s32 col;
    s32 row;
    s32 startRow;
    s32 disabled;
    s32 grid[4][4];
} WxcBeaconTable;

typedef struct WxcProtocolImpl {
    char name[4];
    s32 (*fn_04)(void *ctx, void *arg);
    s32 (*fn_08)(void *ctx, void *arg);
    s32 (*fn_0c)(void *ctx, void *arg);
    s32 (*fn_10)(void *ctx, void *arg);
    s32 (*fn_14)(void *ctx, s32 a, s32 b);
    s32 (*fn_18)(void *ctx, s32 a, s32 b, s32 c, s32 d);
    u32 unk_1c;
    void *work;
    struct WxcProtocolImpl *next;
} WxcProtocolImpl;

typedef struct WxcProtocolReg {
    u32 unk_00;
    u32 ggid;
    void (*callback)(s32 event, void *arg);
    WxcProtocolImpl *impl;
    u8 pad_10[0x20];
} WxcProtocolReg;

typedef struct WxcProtocolCtx {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1c;
    WxcProtocolReg *curReg;
    WxcProtocolReg regs[16];
} WxcProtocolCtx;

typedef struct WxcDriverWork {
    u8 pad_00[0x50F0];
    u32 state;
    u32 nextState;
} WxcDriverWork;

typedef struct WxcWorkInner {
    u8 pad_00[0x58C];
    u32 field_58c;
} WxcWorkInner;

extern void func_02009e94(void *work, s32 arg);
extern WxcProtocolReg *func_0200b2b8(WxcProtocolCtx *ctx, WxcProtocolReg *cur, u32 ggid, BOOL match);

/* Reverse emission order for mwccarm 1.2/sp4 */

s32 func_0200b298(WxcProtocolCtx *ctx, void *arg) {
    return ctx->curReg->impl->fn_04(ctx, arg);
}

s32 func_0200b23c(WxcProtocolCtx *ctx, const void *bssDesc) {
    u32 ggid = *(const u32 *)((const u8 *)bssDesc + 0x44);
    s32 res = 0;

    if (ggid != 0) {
        WxcProtocolReg *reg = func_0200b2b8(ctx, NULL, ggid, TRUE);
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
        work->state = work->nextState;
    }
    func_02009e94(work, 0);
}

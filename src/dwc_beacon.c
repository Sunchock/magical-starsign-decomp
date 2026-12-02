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

typedef struct WxcWorkInner {
    u8 pad_00[0x58C];
    u32 field_58c;
} WxcWorkInner;

extern WxcProtocolImpl *data_02190710;
extern s32 data_0205b6ac[4][4];

extern u64 func_020184b8(void);
extern void func_02019454(u8 val, void *dst, u32 size);
extern void func_02019468(const void *src, void *dst, u32 size);

/* Reverse emission order for mwccarm 1.2/sp4 */

u32 func_0200b514(const WxcProtocolCtx *ctx) {
    return ((WxcWorkInner *)ctx->curReg->impl->work)->field_58c;
}

void func_0200b4c8(WxcBeaconTable *tbl) {
    tbl->col = (s32)(func_020184b8() & 3);
    tbl->row = (s32)((func_020184b8() >> 2) & 3);
    tbl->startRow = 0;
    tbl->disabled = 0;
    func_02019468(data_0205b6ac, tbl->grid, 0x40);
}

BOOL func_0200b430(WxcBeaconTable *tbl) {
    tbl->col++;
    if (tbl->col >= 4) {
        tbl->col = 0;
        tbl->row++;
        if (tbl->row >= 4) {
            tbl->row = 0;
        }
        if (tbl->row == tbl->startRow) {
            tbl->startRow = (s32)(func_020184b8() & 3);
            tbl->row = tbl->startRow;
        }
    }
    if (tbl->grid[tbl->row][tbl->col] != 0 && tbl->disabled == 0) {
        return TRUE;
    }
    return FALSE;
}

void func_0200b414(WxcProtocolCtx *ctx) {
    ctx->curReg = NULL;
    func_02019454(0, ctx, 4);
}

void func_0200b3c8(WxcProtocolImpl *impl) {
    WxcProtocolImpl *cur = data_02190710;

    if (cur == NULL) {
        data_02190710 = impl;
        impl->next = NULL;
        return;
    }
    for (;;) {
        if (cur == impl) {
            return;
        }
        if (cur->next == NULL) {
            cur->next = impl;
            impl->next = NULL;
            return;
        }
        cur = cur->next;
    }
}

WxcProtocolImpl *func_0200b370(const char *name) {
    WxcProtocolImpl *cur = data_02190710;

    while (cur != NULL) {
        if (name[0] == cur->name[0] &&
            name[1] == cur->name[1] &&
            name[2] == cur->name[2]) {
            break;
        }
        cur = cur->next;
    }
    return cur;
}

s32 func_0200b350(WxcProtocolCtx *ctx, s32 a, s32 b) {
    return ctx->curReg->impl->fn_14(ctx, a, b);
}

s32 func_0200b328(WxcProtocolCtx *ctx, s32 a, s32 b, s32 c, s32 d) {
    return ctx->curReg->impl->fn_18(ctx, a, b, c, d);
}

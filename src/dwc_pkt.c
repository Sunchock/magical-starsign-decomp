#include "types.h"

typedef struct WxcBlockBuf {
    u16 unk_00;
    u16 unk_02;
    u8 data[0x1FC];
} WxcBlockBuf;

typedef struct WxcWorkBuf {
    u8 unk_00;
    u8 state;
    u8 pad_02[2];
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u32 unk_10;
    WxcBlockBuf buf0;
    WxcBlockBuf buf1;
    u32 unk_414;
    u32 bitmask;
    s32 baseIdx;
} WxcWorkBuf;

typedef struct WxcProtoImpl2 {
    u8 pad_00[0x20];
    void *work;
} WxcProtoImpl2;

typedef struct WxcProtoReg2 {
    u8 pad_00[0x0C];
    WxcProtoImpl2 *impl;
} WxcProtoReg2;

typedef struct WxcProtoCtx2 {
    u8 pad_00[0x20];
    WxcProtoReg2 *curReg;
} WxcProtoCtx2;

typedef struct WxcPacketOut {
    void *ptr;
    u16 size;
} WxcPacketOut;

typedef struct WxcBssDesc {
    u8 pad_00[0x3C];
    u16 gameInfoLength;
    u16 pad_3E;
    u32 ggid;
    u32 tgid;
    u8 pad_48[2];
    u8 userGameInfoLength;
    u8 pad_4B[5];
    u32 flags;
} WxcBssDesc;

extern u8 data_02190720[];

extern void func_02019420(u8 val, void *dst, u32 size);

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

BOOL func_0200bd20(const WxcProtoCtx2 *ctx, s32 idx) {
    WxcWorkBuf *work = (WxcWorkBuf *)ctx->curReg->impl->work;

    if (idx < work->baseIdx) {
        return TRUE;
    }
    if (idx >= work->baseIdx + 32) {
        return FALSE;
    }
    return (work->bitmask & (1 << (idx % 32))) != 0;
}

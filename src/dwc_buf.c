#include "types.h"

typedef struct WxcBlockBuf {
    u16 unk_00;
    u16 unk_02;
    u8 data[0x1FC];
} WxcBlockBuf;

typedef struct WxcWorkBuf {
    u8 pad_00[0x418];
    u32 bitmask;
    s32 baseIdx;
} WxcWorkBuf;

typedef struct WxcWorkProto2 {
    u8 pad_00[0x170];
    u32 unk_170;
} WxcWorkProto2;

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

extern u8 data_02190724[];
extern u8 data_02060d5c[];

extern void MI_CpuFill8(void *dest, u8 data, u32 size);
extern void func_0200b9d4(void *a, void *b);
extern void func_0200b3c8(void *impl);

/* Reverse emission order for mwccarm 1.2/sp4 */

u32 func_0200be80(const WxcProtoCtx2 *ctx) {
    return ((WxcWorkProto2 *)ctx->curReg->impl->work)->unk_170;
}

void func_0200be6c(void) {
    func_0200b3c8(data_02060d5c);
}

void func_0200be58(void *arg) {
    func_0200b9d4(arg, data_02190724);
}

void func_0200be48(WxcWorkBuf *work) {
    work->bitmask = 0;
    work->baseIdx = 0;
}

void func_0200be24(WxcBlockBuf *buf) {
    buf->unk_02 = 0xFFFE;
    buf->unk_00 = 0;
    MI_CpuFill8(buf->data, 0, sizeof(buf->data));
}

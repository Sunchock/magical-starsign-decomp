#include "types.h"
#include "wireless.h"

extern u8 data_02190724[];
extern u8 data_02060d5c[];

extern void MI_CpuFill8(void *dest, u8 data, u32 size);

/* Reverse emission order for mwccarm 1.2/sp4 */

u32 func_0200be80(const WxcProtocolCtx *ctx) {
    return ((WxcWorkProto2 *)ctx->curReg->impl->work)->unk_170;
}

void func_0200be6c(void) {
    func_0200b3c8((WxcProtocolImpl *)data_02060d5c);
}

void func_0200be58(void *arg) {
    WxcProto_UnpackBlock(arg, data_02190724);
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

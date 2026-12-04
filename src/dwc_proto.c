#include "types.h"
#include "wireless.h"

typedef struct WxcPacket {
    void *ptr;
    u16 size;
    u16 pad_06;
} WxcPacket;

extern char data_02060d84[];
extern char data_02060d90[];

extern BOOL func_02009518(void);
extern void WxcProto_ResetWorkBuf(WxcWorkBuf *work);
extern void func_0200be58(void *arg, const char *str);
extern BOOL func_0200bd20(const WxcProtocolCtx *ctx, s32 idx);
extern void func_02019454(u8 data, void *dest, u32 size);
extern void MI_CpuCopy8(const void *src, void *dest, u32 size);
extern u16 func_02024760(void *data, u32 size);

u16 WxcProto_FindNextUnsentBlock(const WxcProtocolCtx *ctx);
void WxcProto_PackBlock(const WxcBlockBuf *src, u8 *dst);
void WxcProto_FillBlockData(const WxcProtocolCtx *ctx, s32 idx, WxcBlockBuf *dst, const WxcWorkBuf *unused);
BOOL WxcProto_MarkBlockReceived(const WxcProtocolCtx *ctx, s32 idx);
void WxcProto_StoreBlockData(const WxcProtocolCtx *ctx, const WxcBlockBuf *src, WxcWorkBuf *work);

/* Reverse emission order for mwccarm 1.2/sp4 */

u16 WxcProto_FindNextUnsentBlock(const WxcProtocolCtx *ctx) {
    WxcWorkBuf *work = (WxcWorkBuf *)ctx->curReg->impl->work;
    s32 idx;

    if (work->baseIdx >= work->numBlocks) {
        return 0xFFFF;
    }
    idx = work->curIdx;
    while (1) {
        idx++;
        if (idx >= work->numBlocks || idx >= work->baseIdx + 32) {
            idx = work->baseIdx;
        }
        if (!func_0200bd20(ctx, idx)) {
            work->curIdx = idx;
            return (u16)idx;
        }
        if (idx == work->curIdx) {
            return 0xFFFF;
        }
    }
}

void WxcProto_PackBlock(const WxcBlockBuf *src, u8 *dst) {
    s32 i = 0;

    *dst++ = (u8)(src->unk_00 >> 8);
    *dst++ = (u8)src->unk_00;
    *dst++ = (u8)(src->unk_02 >> 8);
    *dst++ = (u8)src->unk_02;
    do {
        *dst++ = src->data[i];
        i++;
    } while (i < 0x1FC);
}

void WxcProto_FillBlockData(const WxcProtocolCtx *ctx, s32 idx, WxcBlockBuf *dst, const WxcWorkBuf *unused) {
    WxcWorkBuf *work = (WxcWorkBuf *)ctx->curReg->impl->work;
    const u8 *src;
    u8 *dstData;
    s32 blockSize;

    dst->unk_02 = (u16)idx;
    if (idx == 0xFFFF) {
        return;
    }
    if (idx == 0xFFFE) {
        return;
    }
    if (idx == 0xFFFD) {
        return;
    }
    blockSize = work->blockSendSize;
    src = (const u8 *)unused->unk_08 + idx * blockSize;
    dstData = dst->data;
    if (idx == work->numBlocks - 1) {
        s32 rem = (s32)work->sendSize % blockSize;
        if (rem != 0) {
            MI_CpuCopy8(src, dstData, (u32)rem);
        } else {
            MI_CpuCopy8(src, dstData, (u32)blockSize);
        }
    } else {
        MI_CpuCopy8(src, dstData, (u32)blockSize);
    }
}

void WxcProto_BuildSendPacket(const WxcProtocolCtx *ctx, WxcPacket *pkt) {
    WxcWorkBuf *work = (WxcWorkBuf *)ctx->curReg->impl->work;

    if (func_02009518()) {
        u8 *ptr = (u8 *)pkt->ptr;
        s32 idx;

        if (work->unk_0c == 1) {
            if (work->unk_04 != 0) {
                work->buf0.unk_00 = 0xFFFF;
            } else {
                work->buf0.unk_00 = 0xFFFD;
            }
        } else {
            work->buf0.unk_00 = WxcProto_FindNextUnsentBlock(ctx);
            if (work->buf0.unk_00 == 0xFFFF) {
                work->unk_0c = 1;
            }
        }
        idx = (work->unk_08 == 0) ? (s32)work->buf1.unk_00 : 0xFFFE;
        WxcProto_FillBlockData(ctx, idx, &work->buf0, (const WxcWorkBuf *)&work->sendSize);
        WxcProto_PackBlock(&work->buf0, ptr);
        pkt->size = (u16)((work->blockSendSize + 5) & ~1);
        return;
    }

    if (work->unk_0c == 1) {
        if (work->unk_04 != 0) {
            work->buf0.unk_00 = 0xFFFF;
        } else {
            work->buf0.unk_00 = 0xFFFD;
        }
    } else {
        work->buf0.unk_00 = WxcProto_FindNextUnsentBlock(ctx);
        if (work->buf0.unk_00 == 0xFFFF) {
            work->unk_0c = 1;
        }
    }
    WxcProto_FillBlockData(ctx, work->buf1.unk_00, &work->buf0, (const WxcWorkBuf *)&work->sendSize);
    WxcProto_PackBlock(&work->buf0, (u8 *)pkt->ptr);
    pkt->size = (u16)((work->blockSendSize + 5) & ~1);
}

void WxcProto_UnpackBlock(void *srcPtr, void *dstPtr) {
    const u8 *src = (const u8 *)srcPtr;
    WxcBlockBuf *dst = (WxcBlockBuf *)dstPtr;
    s32 i;

    dst->unk_00 = (u16)(*src++ << 8);
    dst->unk_00 += *src++;
    dst->unk_02 = (u16)(*src++ << 8);
    dst->unk_02 += *src++;
    i = 0;
    do {
        dst->data[i] = *src++;
        i++;
    } while (i < 0x1FC);
}

BOOL WxcProto_MarkBlockReceived(const WxcProtocolCtx *ctx, s32 idx) {
    WxcWorkBuf *work = (WxcWorkBuf *)ctx->curReg->impl->work;
    u32 mask;

    if (idx < work->baseIdx) {
        return FALSE;
    }
    if (idx >= work->baseIdx + 32) {
        return FALSE;
    }
    mask = 1U << (idx % 32);
    if ((work->bitmask & mask) != 0) {
        return FALSE;
    }
    work->bitmask |= mask;
    while ((work->bitmask & (1U << (work->baseIdx % 32))) != 0) {
        work->bitmask &= ~(1U << (work->baseIdx++ % 32));
    }
    return TRUE;
}

void WxcProto_StoreBlockData(const WxcProtocolCtx *ctx, const WxcBlockBuf *src, WxcWorkBuf *work) {
    WxcWorkBuf *w = (WxcWorkBuf *)ctx->curReg->impl->work;
    const u8 *data = src->data;
    u16 idx = src->unk_02;
    u8 *dst;

    if (work->recvData == NULL) {
        return;
    }
    dst = (u8 *)work->recvData + idx * 0x1FC;
    if ((s32)idx == w->numBlocks - 1) {
        u16 recvSize = w->blockRecvSize;
        s32 rem = (s32)w->sendSize % (s32)recvSize;
        if (rem != 0) {
            MI_CpuCopy8(data, dst, (u32)rem);
        } else {
            MI_CpuCopy8(data, dst, recvSize);
        }
    } else {
        MI_CpuCopy8(data, dst, w->blockRecvSize);
    }
}

BOOL WxcProto_OnRecvPacket(const WxcProtocolCtx *ctx, const WxcPacket *pkt) {
    WxcWorkBuf *work = (WxcWorkBuf *)ctx->curReg->impl->work;

    if (func_02009518()) {
        func_0200be58(pkt->ptr, data_02060d84);
        if (pkt->ptr == NULL || pkt->size == 0) {
            return FALSE;
        }
        WxcProto_UnpackBlock(pkt->ptr, &work->buf1);
        if (work->buf1.unk_00 == 0xFFFD) {
            work->field_58c = 0;
            return TRUE;
        }
        if (work->unk_04 == 1) {
            if (work->unk_0c == 0) {
                if ((s32)work->buf1.unk_02 < work->numBlocks &&
                    WxcProto_MarkBlockReceived(ctx, work->buf1.unk_02) == TRUE) {
                    WxcProto_StoreBlockData(ctx, &work->buf1, work);
                }
            } else {
                if (work->buf1.unk_00 == 0xFFFF) {
                    work->unk_08 = 1;
                }
                if (work->unk_08 == 1) {
                    s32 cnt = (s32)work->unk_10;
                    if (cnt < 6) {
                        work->unk_10 = (u32)(cnt + 1);
                        return FALSE;
                    }
                    work->unk_04 = 0;
                    return TRUE;
                }
            }
        }
        return FALSE;
    }

    func_0200be58(pkt->ptr, data_02060d90);
    if (pkt->ptr == NULL || pkt->size == 0) {
        return FALSE;
    }
    WxcProto_UnpackBlock(pkt->ptr, &work->buf1);
    if (work->buf1.unk_00 == 0xFFFD) {
        work->field_58c = 0;
        return TRUE;
    }
    if (work->unk_04 == 1) {
        if (pkt->size < 0x200) {
            return FALSE;
        }
        if (work->unk_0c == 0) {
            if ((s32)work->buf1.unk_02 < work->numBlocks &&
                WxcProto_MarkBlockReceived(ctx, work->buf1.unk_02) == TRUE) {
                WxcProto_StoreBlockData(ctx, &work->buf1, work);
            }
        } else {
            if (work->buf1.unk_00 == 0xFFFF) {
                work->unk_08 = 1;
            }
            if (work->unk_08 == 1) {
                work->unk_04 = 0;
                return TRUE;
            }
        }
    }
    return FALSE;
}

void WxcProto_InitBlockSizes(const WxcProtocolCtx *ctx, s16 sendSize, s16 recvSize) {
    WxcWorkBuf *work = (WxcWorkBuf *)ctx->curReg->impl->work;

    work->blockSendSize = (u16)(sendSize - 4);
    work->blockRecvSize = (u16)(recvSize - 4);
    func_02019454(0, work->unk_42c, 0x158);
    work->numBlocks = 0;
    work->sendSize = 0;
    work->sendData = NULL;
    work->field_58c = 1;
}

BOOL WxcProto_StartTransfer(WxcProtocolCtx *ctx, void *arg1, u32 arg2, void *recvData, u32 recvSize) {
    WxcWorkBuf *work = (WxcWorkBuf *)ctx->curReg->impl->work;

    WxcProto_ResetWorkBuf(work);
    ctx->unk_00 = (u32)arg1;
    ctx->unk_04 = (u16)arg2;
    *(u16 *)&ctx->unk_0c = func_02024760(arg1, arg2);
    ctx->unk_10 = (u32)recvData;
    ctx->unk_18 = (u16)recvSize;
    func_02019454(0, work->unk_42c, 0x158);
    work->numBlocks = (s32)((recvSize % 0x1FC != 0) + (recvSize / 0x1FC));
    work->sendSize = arg2;
    work->sendData = arg1;
    work->recvData = recvData;
    return TRUE;
}

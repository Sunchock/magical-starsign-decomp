#include "types.h"
#include "wireless.h"

typedef struct WxcPacket2 {
    void *ptr;
    u16 size;
    u16 pad_06;
} WxcPacket2;

extern void func_02019454(u8 data, void *dest, u32 size);
extern void MI_CpuCopy8(const void *src, void *dest, u32 size);
extern u16 func_02024760(void *data, u32 size);

void WxcProto2_ReceiveBlock(WxcProtocolCtx *ctx, s32 blockIdx, const void *data);

/* Reverse emission order for mwccarm 1.2/sp4 */

void WxcProto2_BuildSendPacket(const WxcProtocolCtx *ctx, WxcPacket2 *pkt) {
    WxcWorkProto2 *work = (WxcWorkProto2 *)ctx->curReg->impl->work;
    u16 *hdr = (u16 *)pkt->ptr;
    u16 a = *(u16 *)&work->unk_00;
    u16 b = work->reqBlock;
    u16 c = *(u16 *)&work->unk_04;
    u16 d = work->ackBlock;

    hdr[0] = a;
    hdr[1] = b;
    hdr[2] = c;
    hdr[3] = d;
    if (work->unk_04 == work->unk_00) {
        u8 *payload = (u8 *)pkt->ptr + 8;
        switch (work->unk_05) {
        case 1:
            *(u16 *)payload = (u16)ctx->unk_04;
            *(u16 *)(payload + 2) = *(u16 *)&ctx->unk_0c;
            break;
        case 2: {
            u32 blockSize = work->unk_168;
            u32 rem = ctx->unk_04 - work->ackBlock * blockSize;
            if (rem > blockSize) {
                rem = blockSize;
            }
            MI_CpuCopy8((const u8 *)ctx->unk_00 + work->ackBlock * blockSize, payload, rem);
            break;
        }
        }
    }
    pkt->size = (u16)((work->unk_168 + 9) & ~1);
}

void WxcProto2_ReceiveBlock(WxcProtocolCtx *ctx, s32 blockIdx, const void *data) {
    WxcWorkProto2 *work = (WxcWorkProto2 *)ctx->curReg->impl->work;
    u32 bit;
    u32 *word;
    u32 blockSize;
    u32 copySize;
    s32 nextBlock;
    s32 maxBlock;
    s32 i;
    s32 n;

    if ((u32)blockIdx >= work->unk_08) {
        return;
    }
    bit = 1U << (blockIdx & 0x1F);
    word = &work->bitmask[blockIdx >> 5];
    if ((*word & bit) != 0) {
        return;
    }
    blockSize = work->unk_16a;
    copySize = ctx->unk_14 - blockIdx * blockSize;
    if (copySize > blockSize) {
        copySize = blockSize;
    }
    if (ctx->unk_10 != 0) {
        MI_CpuCopy8(data, (u8 *)ctx->unk_10 + blockIdx * blockSize, copySize);
    }
    *word |= bit;
    work->unk_0c--;
    if (work->unk_0c == 0) {
        work->state = 4;
        return;
    }
    nextBlock = work->recentBlocks[0];
    maxBlock = nextBlock;
    if ((u32)maxBlock >= work->unk_08) {
        maxBlock = (s32)(work->unk_08 - 1);
    }
    while (1) {
        do {
            nextBlock++;
            if ((u32)nextBlock >= work->unk_08) {
                nextBlock = 0;
            }
            if (nextBlock == maxBlock) {
                nextBlock = work->recentBlocks[1];
                goto done;
            }
        } while ((work->bitmask[nextBlock >> 5] & (1U << (nextBlock & 0x1F))) != 0);
        for (i = 0; i < 2; i++) {
            if (nextBlock == work->recentBlocks[i]) {
                break;
            }
        }
        if (i >= 2) {
            break;
        }
    }
done:
    n = 2;
    for (i = n - 1; i > 0; i--) {
        work->recentBlocks[i] = work->recentBlocks[i - 1];
    }
    work->recentBlocks[0] = (u16)nextBlock;
    work->reqBlock = work->recentBlocks[0];
}

BOOL WxcProto2_OnRecvPacket(WxcProtocolCtx *ctx, const WxcPacket2 *pkt) {
    const u8 *buf = (const u8 *)pkt->ptr;
    WxcWorkProto2 *work = (WxcWorkProto2 *)ctx->curReg->impl->work;
    BOOL done = FALSE;

    if (pkt->size >= work->unk_16a) {
        if (buf[0] == work->unk_00) {
            u16 a = *(const u16 *)buf;
            u16 b = *(const u16 *)(buf + 2);
            *(u16 *)&work->unk_04 = a;
            work->ackBlock = b;
        }
        if (buf[4] == work->unk_00) {
            switch (buf[5]) {
            case 1: {
                const u8 *p = (const u8 *)pkt->ptr + 8;
                ctx->unk_14 = *(const u16 *)p;
                *(u16 *)&ctx->unk_1c = *(const u16 *)(p + 2);
                work->unk_08 = (u16)((ctx->unk_14 + work->unk_16a - 1) / work->unk_16a);
                work->unk_0c = work->unk_08;
                work->reqBlock = 0;
                work->state = (work->unk_08 == 0) ? 4 : 2;
                break;
            }
            case 2:
                WxcProto2_ReceiveBlock(ctx, *(const u16 *)(buf + 6), buf + 8);
                break;
            case 5:
                work->unk_170 = 0;
                break;
            }
        }
        if (buf[4] == work->unk_00 && buf[5] == 4 && work->unk_05 == 4) {
            work->unk_00++;
            work->state = 5;
            done = TRUE;
        }
    }
    return done;
}

void WxcProto2_InitBlockSizes(WxcProtocolCtx *ctx, s16 sendSize, s16 recvSize) {
    WxcWorkProto2 *work = (WxcWorkProto2 *)ctx->curReg->impl->work;

    ctx->unk_00 = 0;
    ctx->unk_04 = 0;
    *(u16 *)&ctx->unk_0c = 0;
    ctx->unk_10 = 0;
    ctx->unk_14 = 0;
    ctx->unk_18 = 0;
    work->unk_168 = (u16)(sendSize - 8);
    work->unk_16a = (u16)(recvSize - 8);
    work->unk_00 = 0;
    work->unk_08 = 0;
    work->state = 5;
    work->unk_04 = 0;
    work->unk_05 = 0;
    func_02019454(0, work->bitmask, sizeof(work->bitmask));
    work->unk_170 = 1;
}

BOOL WxcProto2_StartTransfer(WxcProtocolCtx *ctx, void *sendData, u32 sendSize, void *recvData, u32 recvSize) {
    WxcWorkProto2 *work = (WxcWorkProto2 *)ctx->curReg->impl->work;

    if (work->state == 5) {
        work->state = 1;
        ctx->unk_00 = (u32)sendData;
        ctx->unk_04 = (u16)sendSize;
        *(u16 *)&ctx->unk_0c = func_02024760(sendData, sendSize);
        ctx->unk_10 = (u32)recvData;
        ctx->unk_18 = (u16)recvSize;
        func_02019454(0, work->bitmask, sizeof(work->bitmask));
        return TRUE;
    }
    return FALSE;
}

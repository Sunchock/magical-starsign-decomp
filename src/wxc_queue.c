#include "types.h"

typedef struct WxcCbArg {
    u16 apiid;
    u16 errcode;
    u16 state;
} WxcCbArg;

typedef struct WxcParentParam {
    u8 pad_00[0x0E];
    u16 unk_0e;
    u8 pad_10[8];
    u16 unk_18;
    u8 pad_1a[0x18];
    u16 unk_32;
} WxcParentParam;

typedef struct WxcDriverWork2 {
    u8 pad_00[0x50E0];
    u16 dmaNo;
    u16 pad_50e2;
    u16 unk_50e4;
    u16 pad_50e6;
    u16 unk_50e8;
    u16 unk_50ea;
    u32 unk_50ec;
    u32 state;
    u32 targetState;
    void *callback;
    WxcParentParam *parentParam;
} WxcDriverWork2;

extern WxcDriverWork2 *data_0219070c;

extern u32 func_02018ae0(void);
extern void func_02021f04(void);
extern void OS_RestoreInterrupts(u32 cpsr);
extern void func_02019454(u8 val, void *dst, u32 size);
extern void func_0200acdc(WxcDriverWork2 *work, s32 state, void *arg);

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_02009ed4(WxcDriverWork2 *work, WxcParentParam *pp, void *cb, u16 dmaNo) {
    u32 cpsr = func_02018ae0();
    func_02021f04();
    OS_RestoreInterrupts(cpsr);

    data_0219070c = work;
    func_02019454(0, work, 0x5640);
    work->unk_50e4 = 0;
    work->unk_50ec = 1;
    work->callback = cb;
    work->dmaNo = dmaNo;
    work->unk_50e8 = 0x220;
    work->unk_50ea = 0x3DC0;
    work->state = 0;
    work->parentParam = pp;
    work->parentParam->unk_0e = 1;
    work->parentParam->unk_18 = 0x5A;
    work->parentParam->unk_32 = 1;
}

void func_02009e94(WxcDriverWork2 *work, u32 target) {
    work->targetState = target;
    if (work->state == 1) {
        return;
    }
    if (work->state == work->targetState) {
        return;
    }
    func_0200acdc(work, (s32)work->state, NULL);
}

BOOL func_02009e7c(void *unused, s32 err) {
    BOOL ok = TRUE;
    (void)unused;
    if (err != 0 && err != 2) {
        ok = FALSE;
    }
    return ok;
}

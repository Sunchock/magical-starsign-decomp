#include "types.h"
#include "wireless.h"

extern WxcDriverWork *data_0219070c;

extern u32 func_02018ae0(void);
extern void func_02021f04(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_02009ed4(WxcDriverWork *work, WxcParentParam *pp, void *cb, u16 dmaNo) {
    u32 cpsr = func_02018ae0();
    func_02021f04();
    OS_RestoreInterrupts(cpsr);

    data_0219070c = work;
    func_02019454(0, work, 0x5640);
    work->unk_50e4 = 0;
    work->busy = 1;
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

void func_02009e94(WxcDriverWork *work, u32 target) {
    work->targetState = target;
    if (work->state == 1) {
        return;
    }
    if (work->state == work->targetState) {
        return;
    }
    Wxc_TransitionState(work, (s32)work->state, NULL);
}

BOOL func_02009e7c(void *unused, s32 err) {
    BOOL ok = TRUE;
    (void)unused;
    if (err != 0 && err != 2) {
        ok = FALSE;
    }
    return ok;
}

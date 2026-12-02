#include "types.h"

typedef struct WxcCbArg2 {
    u16 apiid;
    u16 errcode;
} WxcCbArg2;

typedef struct WxcDriverWork3 {
    u8 pad_00[0x50E6];
    u16 pending;
    u8 pad_50e8[4];
    u32 busy;
    u32 state;
    u32 targetState;
} WxcDriverWork3;

extern WxcDriverWork3 *data_0219070c;

extern BOOL func_0200afcc(WxcDriverWork3 *work, void *arg);
extern void func_0200af00(WxcDriverWork3 *work);

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_0200ac9c(void *arg) {
    WxcDriverWork3 *work = data_0219070c;

    func_0200afcc(work, arg);
    work->busy = 0;
    if (work->pending != 0) {
        func_0200af00(work);
    }
}

void func_0200ac74(const WxcCbArg2 *arg) {
    WxcDriverWork3 *work = data_0219070c;

    if (arg->errcode == 8) {
        work->targetState = 6;
        work->state = 6;
    }
}

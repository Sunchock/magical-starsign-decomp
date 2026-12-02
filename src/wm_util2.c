#include "types.h"

typedef struct WmStateCb {
    u8 pad_00[8];
    u32 status;
} WmStateCb;

typedef struct WmStateArg {
    u16 apiid;
    u16 errcode;
    u16 state;
} WmStateArg;

extern WmStateCb data_021531ac;

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_02006d34(const char *fmt, ...) {
    (void)fmt;
}

void func_02006d18(const WmStateArg *arg) {
    if (arg->state == 0x10) {
        data_021531ac.status = 2;
    }
}

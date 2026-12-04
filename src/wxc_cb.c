#include "types.h"
#include "wireless.h"

extern WxcDriverWork *data_0219070c;

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_0200ac9c(const WxcCbArg *arg) {
    WxcDriverWork *work = data_0219070c;

    func_0200afcc(work, arg);
    work->busy = 0;
    if (work->pending != 0) {
        Wxc_SendMpData(work);
    }
}

void func_0200ac74(const WxcCbArg *arg) {
    WxcDriverWork *work = data_0219070c;

    if (arg->errcode == 8) {
        work->targetState = 6;
        work->state = 6;
    }
}

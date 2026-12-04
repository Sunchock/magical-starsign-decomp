#include "types.h"
#include "wireless.h"

extern u32 data_02190700;
extern WxcMainWork *data_02190704;

static inline void Wxc_SetState(u32 state) {
    u32 cpsr = OS_DisableInterrupts();
    data_02190700 = state;
    if (data_02190704->callback != NULL) {
        data_02190704->callback((s32)state, NULL);
    }
    OS_RestoreInterrupts(cpsr);
}

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_020095ec(void) {
    u32 cpsr = OS_DisableInterrupts();

    if (func_0200953c() == 2) {
        func_02009e94((WxcDriverWork *)data_02190704->driverWork, 3);
        Wxc_SetState(3);
    }
    OS_RestoreInterrupts(cpsr);
}

void func_0200954c(void) {
    u32 cpsr = OS_DisableInterrupts();

    switch (func_0200953c()) {
    case 0:
    case 1:
        break;
    case 2:
    case 3:
        Wxc_SetState(1);
        if (Wxc_GetConnectedAidBitmap() == 0) {
            func_02009e94((WxcDriverWork *)data_02190704->driverWork, 0);
        }
        break;
    }
    OS_RestoreInterrupts(cpsr);
}

u32 func_0200953c(void) {
    return data_02190700;
}

BOOL func_02009518(void) {
    return data_02190704->mode == 4;
}

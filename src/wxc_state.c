#include "types.h"
#include "wireless.h"

typedef struct WxcMpSendArg {
    void *buf;
    u16 size;
    u16 bitmap;
} WxcMpSendArg;

extern void Wxc_StateDisable(s16 *arg);
extern void Wxc_StatePowerOff(s16 *arg);
extern void Wxc_StatePowerOn(s16 *arg);
extern void Wxc_StateEnable(s16 *arg);
extern void func_0200ac9c(void *arg);
extern s32 func_02022db0(void (*cb)(void *), u32 seqNo, void *buf, u16 size, u16 bitmap, u32 port, u32 prio);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Wxc_SendMpData(WxcDriverWork *work) {
    u8 *base = (u8 *)work;
    WxcMpSendArg sendArg;
    u32 maxSize;

    if (*(s32 *)(base + 0x50EC) != 0) {
        return;
    }

    if (*(u16 *)(base + 0x50E4) == 0) {
        maxSize = *(u16 *)(*(u8 **)(base + 0x50FC) + 0x34);
    } else {
        maxSize = *(u16 *)(base + 0x5100 + 0x6E);
    }

    sendArg.bitmap = *(u16 *)(base + 0x50E6);
    sendArg.buf = base + 0x4EE0;
    sendArg.size = (u16)maxSize;

    if (*(void (**)(s32, WxcMpSendArg *))(base + 0x50F8) != NULL) {
        (*(void (**)(s32, WxcMpSendArg *))(base + 0x50F8))(7, &sendArg);
    }

    if (sendArg.size <= maxSize) {
        s32 res = func_02022db0((void (*)(void *))func_0200ac9c, 0, sendArg.buf, sendArg.size, sendArg.bitmap, 4, 2);
        *(s32 *)(base + 0x50EC) = func_0200b000(work, 0x0F, res);
    }
}

void Wxc_TransitionState(WxcDriverWork *work, s32 state, void *arg) {
    u8 *base = (u8 *)work;
    s32 prevState;

    *(s32 *)(base + 0x50F0) = state;
    prevState = *(s32 *)(base + 0x50F4);

    if (prevState == state) {
        switch (state) {
        case 0:
            if (*(void (**)(s32, s32))(base + 0x50F8) != NULL) {
                (*(void (**)(s32, s32))(base + 0x50F8))(0, 0);
            }
            return;
        case 1:
            return;
        case 2:
            if (*(void (**)(s32, s32))(base + 0x50F8) != NULL) {
                (*(void (**)(s32, s32))(base + 0x50F8))(2, 0);
            }
            return;
        case 3:
            if (*(void (**)(s32, s32))(base + 0x50F8) != NULL) {
                (*(void (**)(s32, s32))(base + 0x50F8))(1, 0);
            }
            return;
        case 4:
            *(u32 *)(base + 0x50EC) = 0;
            if (*(void (**)(s32))(base + 0x50F8) != NULL) {
                (*(void (**)(s32))(base + 0x50F8))(3);
            }
            return;
        case 5:
            *(u32 *)(base + 0x50EC) = 0;
            if (*(void (**)(s32))(base + 0x50F8) != NULL) {
                (*(void (**)(s32))(base + 0x50F8))(4);
            }
            *(u16 *)(base + 0x50E6) |= 1;
            if (*(void (**)(s32, void *))(base + 0x50F8) != NULL) {
                (*(void (**)(s32, void *))(base + 0x50F8))(9, arg);
            }
            Wxc_SendMpData(work);
            return;
        default:
            return;
        }
    }

    switch (state) {
    case 0:
        Wxc_StateEnable(NULL);
        return;
    case 1:
        break;
    case 2:
        switch (prevState) {
        case 0:
            Wxc_StateDisable(NULL);
            return;
        case 1:
        case 2:
            break;
        case 3:
        case 4:
        case 5:
            Wxc_StatePowerOn(NULL);
            return;
        }
        break;
    case 3:
        switch (prevState) {
        case 0:
        case 2:
            Wxc_StatePowerOff(NULL);
            return;
        case 1:
        case 3:
            break;
        case 4:
            *(u32 *)(base + 0x5100) = 1;
            if (*(s32 *)(base + 0x5100) != 0) {
                Wxc_StateMeasureChannel(NULL);
            }
            return;
        case 5:
            Wxc_StateScan(NULL);
            return;
        }
        break;
    case 4:
    case 5:
        Wxc_StateDisconnect(NULL);
        break;
    }
}

#include "types.h"
#include "wireless.h"

extern u8 *data_0219070c;

extern void func_0200ac74(void *arg);
extern s32 func_02021c68(void);
extern s32 func_02021ed0(void *buf, u16 dmaNo);
extern s32 func_020222f8(u32 type, void (*cb)(void *), u32 arg);
extern s32 func_020223d8(void (*cb)(void *));
extern s32 func_02022be0(void (*cb)(void *));
extern s32 func_02022c28(void (*cb)(void *));
extern s32 func_02022c70(void (*cb)(void *));
extern s32 func_02022cb8(void (*cb)(void *));

/* Reverse emission order for mwccarm 1.2/sp4 */

void Wxc_PortCallback(u8 *arg) {
    u8 *work = data_0219070c;
    u16 cmd;

    if (!func_0200afcc((WxcDriverWork *)work, (const WxcCbArg *)arg)) {
        return;
    }

    cmd = *(u16 *)(arg + 4);
    if (cmd < 0x16) {
        if (cmd > 0x14) {
            struct {
                u32 unk_00;
                u16 unk_04;
                u16 aidBit;
            } evt;
            evt.aidBit = (u16)(1 << *(u16 *)(arg + 0x12));
            evt.unk_04 = *(u16 *)(arg + 0x10);
            evt.unk_00 = *(u32 *)(arg + 0x0C);
            if (*(void (**)(s32, void *))(work + 0x50F8) != NULL) {
                (*(void (**)(s32, void *))(work + 0x50F8))(8, &evt);
            }
            return;
        }
        if (cmd > 9 || cmd < 7 || cmd == 7 || cmd != 9) {
            return;
        }
    } else if (cmd != 0x1A) {
        return;
    }

    *(u16 *)(work + 0x50E6) &= (u16)~(1 << *(u16 *)(arg + 0x12));
    if (*(void (**)(s32, u32))(work + 0x50F8) != NULL) {
        (*(void (**)(s32, u32))(work + 0x50F8))(10, (u32)(1 << *(u16 *)(arg + 0x12)));
    }
}

void Wxc_StateEnable(s16 *arg) {
    u8 *work = data_0219070c;
    s32 res;

    if (arg != NULL && !func_0200afcc((WxcDriverWork *)work, (const WxcCbArg *)arg)) {
        return;
    }

    if (arg == NULL) {
        *(u32 *)(work + 0x5100) = 1;
        *(u32 *)(work + 0x50F0) = 1;
        res = func_02021ed0(work, *(u16 *)(work + 0x50E0));
        func_0200b000((WxcDriverWork *)work, 0, res);
        res = func_02022cb8((void (*)(void *))Wxc_StateEnable);
        func_0200b000((WxcDriverWork *)work, 3, res);
        return;
    }

    if (*arg == 3) {
        res = func_020223d8((void (*)(void *))func_0200ac74);
        if (!func_0200b000((WxcDriverWork *)work, 0x80, res)) {
            return;
        }
        res = func_020222f8(4, (void (*)(void *))Wxc_PortCallback, 0);
        if (func_0200b000((WxcDriverWork *)work, 0x81, res)) {
            Wxc_TransitionState((WxcDriverWork *)work, 2, NULL);
        }
    }
}

void Wxc_StatePowerOn(s16 *arg) {
    u8 *work = data_0219070c;

    if (arg != NULL && !func_0200afcc((WxcDriverWork *)work, (const WxcCbArg *)arg)) {
        return;
    }

    if (arg == NULL) {
        s32 res;
        *(u32 *)(work + 0x50F0) = 1;
        res = func_02022c28((void (*)(void *))Wxc_StatePowerOn);
        func_0200b000((WxcDriverWork *)work, 5, res);
        return;
    }

    if (*arg == 5) {
        Wxc_TransitionState((WxcDriverWork *)work, 3, NULL);
    }
}

void Wxc_StatePowerOff(s16 *arg) {
    u8 *work = data_0219070c;

    if (arg != NULL && !func_0200afcc((WxcDriverWork *)work, (const WxcCbArg *)arg)) {
        return;
    }

    if (arg == NULL) {
        s32 res;
        *(u32 *)(work + 0x50F0) = 1;
        res = func_02022be0((void (*)(void *))Wxc_StatePowerOff);
        func_0200b000((WxcDriverWork *)work, 6, res);
        return;
    }

    if (*arg == 6) {
        Wxc_TransitionState((WxcDriverWork *)work, 2, NULL);
    }
}

void Wxc_StateDisable(s16 *arg) {
    u8 *work = data_0219070c;

    if (arg != NULL && !func_0200afcc((WxcDriverWork *)work, (const WxcCbArg *)arg)) {
        return;
    }

    if (arg == NULL) {
        s32 res;
        *(u32 *)(work + 0x50F0) = 1;
        res = func_02022c70((void (*)(void *))Wxc_StateDisable);
        func_0200b000((WxcDriverWork *)work, 4, res);
        return;
    }

    if (*arg == 4) {
        s32 res = func_02021c68();
        if (func_0200b000((WxcDriverWork *)work, 2, res)) {
            data_0219070c = NULL;
            Wxc_TransitionState((WxcDriverWork *)work, 0, NULL);
        }
    }
}

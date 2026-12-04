#include "types.h"
#include "wireless.h"

extern u16 data_02190708;
extern u8 *data_0219070c;

extern void MI_CpuFill8(void *dst, u8 val, u32 size);
extern u16 Wxc_PickNextChannel(u16 channel);
extern void func_0200b17c(void *work);
extern void func_02017880(void *addr, u32 size);
extern u16 func_02021f04(void);
extern u32 func_0202216c(void);
extern s32 func_0202252c(void (*cb)(void *), void *bssDesc, void *ssid, u32 powerSave, u16 authMode);
extern s32 func_02022608(void (*cb)(void *));
extern s32 func_02022650(void (*cb)(void *), void *param);
extern s32 func_02022918(void (*cb)(void *));
extern s32 func_020229e8(void (*cb)(void *), void *param);
extern s32 func_02022b38(void (*cb)(void *));
extern s32 func_02022f2c(void (*cb)(void *), void *recvBuf, u16 recvSize, void *sendBuf, u16 sendSize, u32 freq);
extern s32 func_02023ea4(void (*cb)(void *), u32 a, u32 b, u16 ch, u32 measureTime);

void Wxc_StateChildConnect(u16 *arg);
void Wxc_StateParentConnect(u16 *arg);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Wxc_StateDisconnect(u16 *arg) {
    u8 *work = data_0219070c;

    if (arg != NULL && !func_0200afcc((WxcDriverWork *)work, (const WxcCbArg *)arg)) {
        return;
    }

    if (arg == NULL) {
        s32 res;
        *(u32 *)(work + 0x50F0) = 1;
        res = func_02022b38((void (*)(void *))Wxc_StateDisconnect);
        func_0200b000((WxcDriverWork *)work, 1, res);
        return;
    }

    if (*arg == 1) {
        *(u16 *)(work + 0x50E4) = 0;
        Wxc_TransitionState((WxcDriverWork *)work, 3, NULL);
    }
}

void Wxc_ParentConnectCallback(u8 *arg) {
    u16 state = *(u16 *)(arg + 8);
    u8 *work = data_0219070c;

    if (state == 0) {
        Wxc_StateParentConnect(NULL);
        return;
    }
    if (*(u16 *)(arg + 2) != 0) {
        return;
    }

    switch (state) {
    case 7: {
        u16 prev = *(u16 *)(work + 0x50E6);
        *(u16 *)(work + 0x50E6) = (u16)(prev | (1 << *(u16 *)(arg + 0x10)));
        if (*(void (**)(s32))(work + 0x50F8) != NULL) {
            (*(void (**)(s32))(work + 0x50F8))(9);
        }
        if (prev == 0) {
            Wxc_SendMpData((WxcDriverWork *)work);
        }
        return;
    }
    case 2:
        if (*(void (**)(s32, u32))(work + 0x50F8) != NULL) {
            (*(void (**)(s32, u32))(work + 0x50F8))(5, *(u32 *)(work + 0x50FC));
        }
        return;
    case 8:
    case 9:
    case 0x1A:
        return;
    }
}

void Wxc_StateParentConnect(u16 *arg) {
    u8 *work = data_0219070c;
    s32 res;

    if (arg != NULL && !func_0200afcc((WxcDriverWork *)work, (const WxcCbArg *)arg)) {
        return;
    }

    if (arg == NULL) {
        *(u32 *)(work + 0x50F0) = 1;
        *(u16 *)(*(u8 **)(work + 0x50FC) + 0x32) = *(u16 *)(work + 0x50E2);
        *(u16 *)(*(u8 **)(work + 0x50FC) + 0x0C) = func_02021f04();
        res = func_020229e8((void (*)(void *))Wxc_StateParentConnect, *(void **)(work + 0x50FC));
        func_0200b000((WxcDriverWork *)work, 7, res);
        return;
    }

    if (*arg == 7) {
        res = func_02022918((void (*)(void *))Wxc_ParentConnectCallback);
        func_0200b000((WxcDriverWork *)work, 8, res);
    } else if (*arg == 8) {
        *(u16 *)(work + 0x50E4) = 0;
        *(u16 *)(work + 0x50E6) = 0;
        res = func_02022f2c((void (*)(void *))Wxc_StateParentConnect, work + 0x1120, *(u16 *)(work + 0x50EA), work + 0xF00,
                            *(u16 *)(work + 0x50E8), (u16)(*(u16 *)(*(u8 **)(work + 0x50FC) + 0x16) == 0));
        func_0200b000((WxcDriverWork *)work, 0x0E, res);
    } else if (*arg == 0x0E) {
        if (arg[2] == 10) {
            Wxc_TransitionState((WxcDriverWork *)work, 4, NULL);
        }
    }
}

void Wxc_ChildConnectCallback(u8 *arg) {
    u8 *work = data_0219070c;

    if (!func_0200afcc((WxcDriverWork *)work, (const WxcCbArg *)arg)) {
        return;
    }

    switch (*(u16 *)(arg + 8)) {
    case 6:
    case 8:
        return;
    case 7:
        if (*(u32 *)(work + 0x50F0) != 5) {
            Wxc_StateChildConnect((u16 *)arg);
        }
        return;
    case 9:
    case 0x1A:
        if (*(u32 *)(work + 0x50F0) != 1) {
            *(u32 *)(work + 0x50F4) = 4;
            Wxc_StateDisconnect(NULL);
            return;
        }
        *(u32 *)(work + 0x50F4) = 3;
        return;
    default:
        func_0200b17c(work);
        return;
    }
}

void Wxc_StateChildConnect(u16 *arg) {
    u8 *work = data_0219070c;
    s32 res;

    if (arg != NULL && !func_0200afcc((WxcDriverWork *)work, (const WxcCbArg *)arg)) {
        return;
    }

    if (arg == NULL) {
        *(u32 *)(work + 0x50F0) = 1;
        res = func_0202252c((void (*)(void *))Wxc_ChildConnectCallback, work + 0x5120, NULL, 1, 0);
        func_0200b000((WxcDriverWork *)work, 0x0C, res);
        return;
    }

    if (*arg == 0x0C) {
        *(u16 *)(work + 0x50E4) = arg[5];
        res = func_02022f2c((void (*)(void *))Wxc_StateChildConnect, work + 0x1120, *(u16 *)(work + 0x50EA), work + 0xF00,
                            *(u16 *)(work + 0x50E8), (u16)(*(u16 *)(*(u8 **)(work + 0x50FC) + 0x16) == 0));
        func_0200b000((WxcDriverWork *)work, 0x0E, res);
    } else if (*arg == 0x0E) {
        if (arg[2] == 10) {
            Wxc_TransitionState((WxcDriverWork *)work, 5, arg);
        }
    }
}

void Wxc_StateMeasureChannel(u8 *arg) {
    u8 *work = data_0219070c;
    u16 ch = 0;

    if (arg == NULL) {
        *(u32 *)(work + 0x50F0) = 1;
        *(u16 *)(work + 0x50E2) = 0;
        *(s32 *)(work + 0x5104) = 0x65;
    } else {
        if (!func_0200afcc((WxcDriverWork *)work, (const WxcCbArg *)arg)) {
            *(u32 *)(work + 0x5100) = 0;
        } else {
            u32 bitmap;
            u32 topBit = 0;
            u32 tmp;
            ch = *(u16 *)(arg + 8);
            if (*(u16 *)(arg + 10) < *(s32 *)(work + 0x5104)) {
                *(s32 *)(work + 0x5104) = *(u16 *)(arg + 10);
                *(u16 *)(work + 0x50E2) = ch;
            }
            bitmap = func_0202216c();
            topBit = (u32)(32 - __clz(bitmap));
            if (ch == topBit) {
                *(u32 *)(work + 0x5100) = 0;
                Wxc_StateParentConnect(NULL);
                return;
            }
        }
    }

    if (*(u32 *)(work + 0x5100) != 0) {
        u16 nextCh = Wxc_PickNextChannel(ch);
        s32 res = func_02023ea4((void (*)(void *))Wxc_StateMeasureChannel, 3, 0x11, nextCh, 0x1E);
        func_0200b000((WxcDriverWork *)work, 0x1E, res);
    }
}

void Wxc_StateScan(u16 *arg) {
    u8 *work = data_0219070c;
    s32 res;

    if (arg != NULL && !func_0200afcc((WxcDriverWork *)work, (const WxcCbArg *)arg)) {
        return;
    }

    if (arg == NULL) {
        u16 bitmap;
        u16 lowBit;

        *(u32 *)(work + 0x50F0) = 1;
        *(u32 *)(work + 0x5108) = 0;
        *(void **)(work + 0x55E0) = work + 0x51E0;
        *(u16 *)(work + 0x55E4) = 0x400;
        bitmap = (u16)func_0202216c();
        data_02190708 = bitmap;
        lowBit = (u16)(bitmap & -bitmap);
        *(u16 *)(work + 0x55E6) = lowBit;
        data_02190708 ^= lowBit;
        *(u16 *)(work + 0x55E8) = 0x6E;
        MI_CpuFill8(work + 0x55EA, 0xFF, 6);
        *(u16 *)(work + 0x55F0) = 1;
        *(u16 *)(work + 0x55F2) = 0;
        MI_CpuFill8(work + 0x55F4, 0xFF, 0x20);
        res = func_02022650((void (*)(void *))Wxc_StateScan, work + 0x55E0);
        func_0200b000((WxcDriverWork *)work, 0x26, res);
        return;
    }

    if (*arg == 0x26) {
        if (arg[4] == 5) {
            func_02017880(work + 0x51E0, 0x400);
            *(u32 *)(work + 0x5108) = (u16)arg[7];
        }
        res = func_02022608((void (*)(void *))Wxc_StateScan);
        func_0200b000((WxcDriverWork *)work, 0x0B, res);
        return;
    }

    if (*arg != 0x0B) {
        return;
    }

    {
        s32 found = 0;
        if (*(u32 *)(work + 0x50F4) == 5) {
            s32 i;
            u16 *desc = (u16 *)(work + 0x51E0);
            for (i = 0; i < *(s32 *)(work + 0x5108); i++) {
                u16 len = *desc;
                if ((u32)len * 2 > 0x47) {
                    found = 0;
                    if (*(s32 (**)(s32, u16 *))(work + 0x50F8) != NULL) {
                        found = (*(s32 (**)(s32, u16 *))(work + 0x50F8))(6, desc);
                    }
                    if (found != 0) {
                        MI_CpuCopy8(desc, work + 0x5120, 0xC0);
                        break;
                    }
                }
                desc = (u16 *)((u8 *)desc + (((u32)len * 2 + 3) & ~3));
            }
            if (found == 0) {
                u16 lowBit = (u16)(data_02190708 & -data_02190708);
                if (lowBit != 0) {
                    *(u32 *)(work + 0x5108) = 0;
                    *(u16 *)(work + 0x55E6) = lowBit;
                    data_02190708 ^= lowBit;
                    res = func_02022650((void (*)(void *))Wxc_StateScan, work + 0x55E0);
                    func_0200b000((WxcDriverWork *)work, 0x26, res);
                    return;
                }
            }
        }
        if (found != 0) {
            Wxc_StateChildConnect(NULL);
            return;
        }
        if (*(u32 *)(work + 0x50F4) == 5) {
            *(u32 *)(work + 0x50F4) = 3;
        }
        Wxc_TransitionState((WxcDriverWork *)work, 3, NULL);
    }
}

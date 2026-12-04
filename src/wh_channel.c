#include "types.h"
#include "wireless.h"

extern u16 data_0218e13c;
extern u16 data_0218e140;
extern u16 data_0218e144;
extern void (*data_0218e154)(const char *, ...);
extern s32 data_0218e170;
extern char data_02060a88[];

extern void func_02018d64(u16 *out);
extern u32 func_0202216c(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL Wh_StartMeasureChannel(void) {
    u16 buf[3];
    s32 seed;
    u16 res;

    func_02018d64(buf);
    data_0218e170 = (s32)(buf[0] + *(vu32 *)0x027FFC3C + buf[1] + buf[2]);
    data_0218e170 = data_0218e170 * 0x10DCD + 0x3039;
    data_0218e144 = 0;
    data_0218e13c = 0x65;
    func_02009388(3);

    res = Wh_MeasureNextChannel(1);
    if (res == 0x18) {
        func_02009364(0x18);
        func_02009388(9);
        return FALSE;
    }
    if (res != 2) {
        func_02009364(res);
        func_02009388(9);
        return FALSE;
    }
    return TRUE;
}

u16 Wh_MeasureNextChannel(u16 channel) {
    u32 bitmap = func_0202216c();

    if (bitmap == 0x8000) {
        func_02009364(3);
        func_02009388(9);
        return 3;
    }
    if (bitmap == 0) {
        func_02009364(0x16);
        func_02009388(9);
        return 0x18;
    }

    while (((1 << (channel - 1)) & bitmap) == 0) {
        channel++;
        if (channel > 0x10) {
            return 0x18;
        }
    }
    return func_02007d04((void (*)(void *))Wh_MeasureChannelCallback, channel);
}

void Wh_MeasureChannelCallback(WhMeasureCbArg *arg) {
    u16 bratio;
    u16 channel;
    u16 res;

    if (arg->errcode != 0) {
        func_02009364(arg->errcode);
        func_02009388(9);
        return;
    }

    if (data_0218e154 != NULL) {
        data_0218e154(data_02060a88, arg->channel, arg->ccaBusyRatio);
    }

    channel = arg->channel;
    if (data_0218e13c > arg->ccaBusyRatio) {
        data_0218e13c = arg->ccaBusyRatio;
        data_0218e140 = (u16)(1 << (channel - 1));
    } else if (data_0218e13c == arg->ccaBusyRatio) {
        data_0218e140 |= 1 << (channel - 1);
    }

    res = Wh_MeasureNextChannel((u16)(channel + 1));
    if (res == 0x18) {
        func_02009388(7);
        return;
    }
    if (res != 2) {
        func_02009388(9);
    }
}

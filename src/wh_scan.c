#include "types.h"

typedef struct WhMeasureCbArg {
    u16 apiid;
    u16 errcode;
    u16 state;
    u16 pad_06;
    u16 channel;
    u16 ccaBusyRatio;
} WhMeasureCbArg;

typedef struct WhMacAddr {
    u16 w[3];
} WhMacAddr;

extern u16 data_0218e13c;
extern u16 data_0218e140;
extern u16 data_0218e144;
extern void (*data_0218e154)(const char *, ...);
extern u32 data_0218e168;
extern u32 data_0218e170;
extern char data_02060a70[];
extern char data_02060a88[];

extern void OS_Terminate(void);
extern void OS_GetMacAddress(void *mac);
extern void func_02018d64(void *mac);
extern u16 func_0202216c(void);
extern s32 func_02023ea4(void (*cb)(void *), u16 ccaMode, u16 edThreshold, u16 channel, u16 measureTime);
extern void func_02009388(s32 state);
extern void func_02009364(u32 err);

u16 func_02007e0c(u16 channel);
void func_02007d2c(WhMeasureCbArg *arg);
s32 func_02007d04(void (*cb)(void *), u16 channel);
s16 func_02007bb0(u16 bitmap);

/* Reverse emission order for mwccarm 1.2/sp4 */

s32 func_02007d04(void (*cb)(void *), u16 channel) {
    return func_02023ea4(cb, 3, 17, channel, 30);
}

u16 func_02007c8c(void) {
    if (data_0218e168 != 7) {
        OS_Terminate();
    }
    func_02009388(1);
    data_0218e144 = (u16)func_02007bb0(data_0218e140);
    if (data_0218e154 != NULL) {
        data_0218e154(data_02060a70, data_0218e144);
    }
    return data_0218e144;
}

s16 func_02007bb0(u16 bitmap) {
    s16 i;
    s16 last = 0;
    u16 count = 0;
    u16 pick;

    for (i = 0; i < 16; i++) {
        if (bitmap & (1 << i)) {
            last = (s16)(i + 1);
            count++;
        }
    }
    if (count <= 1) {
        return last;
    }
    data_0218e170 = data_0218e170 * 0x10DCD + 0x3039;
    pick = (u16)((count * (data_0218e170 & 0xFF)) >> 8);
    for (i = 0; i < 16; i++) {
        if (bitmap & 1) {
            if (pick == 0) {
                return (s16)(i + 1);
            }
            pick--;
        }
        bitmap >>= 1;
    }
    return 0;
}

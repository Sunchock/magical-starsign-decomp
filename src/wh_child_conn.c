#include "types.h"
#include "wireless.h"

typedef struct WhScanCbArg {
    u16 apiid;
    u16 errcode;
    u16 unk_04;
    u16 unk_06;
    u16 state;
    u8 bssid[6];
    u8 pad_10[0x26];
    u16 gameInfoLength;
    u16 pad_38;
    u16 pad_3a;
    u32 ggid;
    u8 pad_40[3];
    u8 flags;
} WhScanCbArg;

typedef struct WhScanParam {
    void *scanBuf;
    volatile u16 channel;
    u16 maxChannelTime;
    u16 bssid[3];
} WhScanParam;

extern void (*data_0218e154)(const char *, ...);
extern u16 data_0218e14c;
extern u16 data_0218e150;
extern void (*data_0218e160)(void *);
extern u32 data_0218e168;
extern u32 data_0218e184;
extern WhScanParam data_0218e1c0;
extern u8 data_0218e1e0[];
extern u8 data_0218e220[];

extern char data_02060c08[];
extern char data_02060c40[];
extern char data_02060c58[];
extern char data_02060c70[];
extern char data_02060c84[];

extern void OS_Terminate(void);
extern void func_02017880(void *dst, u32 size);
extern u16 func_02021f7c(void);
extern u16 func_0202216c(void);
extern s32 func_020227d0(void (*cb)(void *), WhScanParam *param, void *buf);
extern BOOL func_02024824(void *buf);
extern BOOL func_02008804(void);

BOOL func_02008aa0(void);
void func_02008870(WhScanCbArg *arg);

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL func_02008b98(void (*cb)(void *), u16 *bssid, u16 channel) {
    if (data_0218e168 == 4) {
        OS_Terminate();
    }
    func_02009388(2);
    data_0218e160 = cb;
    data_0218e150 = channel;
    data_0218e1c0.channel = 0;
    data_0218e14c = 0;
    data_0218e1c0.bssid[2] = bssid[2];
    data_0218e1c0.bssid[1] = bssid[1];
    data_0218e1c0.bssid[0] = bssid[0];
    if (!func_02008aa0()) {
        func_02009388(9);
        return FALSE;
    }
    return TRUE;
}

BOOL func_02008aa0(void) {
    u16 allowed;
    s32 res;

    if (data_0218e168 != 2) {
        OS_Terminate();
    }
    allowed = func_0202216c();
    if (allowed == 0x8000) {
        func_02009364(3);
        return FALSE;
    }
    if (allowed == 0) {
        func_02009364(22);
        return FALSE;
    }
    if (data_0218e150 == 0) {
        do {
            data_0218e1c0.channel++;
            if (data_0218e1c0.channel > 16) {
                data_0218e1c0.channel = 1;
            }
        } while ((allowed & (1 << (data_0218e1c0.channel - 1))) == 0);
    } else {
        data_0218e1c0.channel = data_0218e150;
    }
    data_0218e1c0.maxChannelTime = func_02021f7c();
    data_0218e1c0.scanBuf = data_0218e220;
    res = func_020227d0((void (*)(void *))func_02008870, &data_0218e1c0, data_0218e220);
    if (res != 2) {
        func_02009364((u32)res);
        return FALSE;
    }
    return TRUE;
}

void func_02008870(WhScanCbArg *arg) {
    if (arg->errcode != 0) {
        func_02009364(arg->errcode);
        func_02009388(9);
        return;
    }
    if (data_0218e168 != 2) {
        if (!func_02008804()) {
            func_02009388(9);
        }
        return;
    }
    if (arg->state == 3) {
        return;
    }
    if (arg->state != 4 && arg->state == 5) {
        if (data_0218e154 != NULL) {
            data_0218e154(data_02060c08,
                          arg->bssid[0], arg->bssid[1], arg->bssid[2],
                          arg->bssid[3], arg->bssid[4], arg->bssid[5]);
        }
        func_02017880(data_0218e220, 0xc0);
        if (data_0218e184 != 0 && func_02024824(data_0218e220)) {
            if (data_0218e154 != NULL) {
                data_0218e154(data_02060c40);
            }
            if (data_0218e160 != NULL) {
                data_0218e160(data_0218e220);
            }
        } else if (arg->gameInfoLength < 8 || arg->ggid != *(u32 *)(data_0218e1e0 + 8)) {
            if (data_0218e154 != NULL) {
                data_0218e154(data_02060c58);
            }
        } else if ((arg->flags & 3) != 1) {
            if (data_0218e154 != NULL) {
                data_0218e154(data_02060c70);
            }
        } else {
            if (data_0218e154 != NULL) {
                data_0218e154(data_02060c84);
            }
            if (data_0218e160 != NULL) {
                data_0218e160(data_0218e220);
            }
            if (data_0218e14c != 0) {
                if (!func_02008804()) {
                    func_02009388(9);
                }
                return;
            }
        }
    }
    if (!func_02008aa0()) {
        func_02009388(9);
    }
}

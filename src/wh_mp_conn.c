#include "types.h"
#include "wireless.h"

typedef struct WhMpCbArg {
    u16 apiid;
    u16 errcode;
    u16 state;
} WhMpCbArg;

typedef struct WhConnectCbArg {
    u16 apiid;
    u16 errcode;
    u16 unk_04;
    u16 unk_06;
    u16 state;
    u16 aid;
} WhConnectCbArg;

extern u16 data_0218e138;
extern void (*data_0218e154)(const char *, ...);
extern u32 data_0218e158;
extern u32 data_0218e168;
extern void *data_0218e16c;
extern u32 data_0218e178;
extern u32 data_0218e180;
extern u8 data_0218e220[];
extern u8 data_0218e2e0[];
extern u8 data_0218e3c0[];
extern u8 data_0218efe0[];

extern char data_02060aa0[];
extern char data_02060ac8[];
extern char data_02060afc[];
extern char data_02060b1c[];
extern char data_02060b30[];
extern char data_02060b50[];
extern char data_02060b6c[];
extern char data_02060b84[];

extern s32 func_020075a8(void);
extern s32 func_020081fc(void);
extern u32 func_020093f8(void);
extern s32 func_0202252c(void (*cb)(void *), void *bssDesc, u32, u32, u16);
extern s32 func_02022f2c(void (*cb)(void *), void *, u16, void *, u16, u32);
extern s32 func_02023bf0(void *, u32, u32, u32, u32);

void func_02008464(WhConnectCbArg *arg);
BOOL func_020083ec(void);
void func_02008268(WhMpCbArg *arg);

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL func_020085c8(void) {
    s32 res;

    if (data_0218e168 - 4 <= 2) {
        if (data_0218e154 != NULL) {
            data_0218e154(data_02060b84);
        }
        return TRUE;
    }
    func_02009388(3);
    res = func_0202252c((void (*)(void *))func_02008464, data_0218e220, 0, 1, (u16)(data_0218e16c != NULL));
    if (res != 2) {
        func_02009364((u32)res);
        return FALSE;
    }
    return TRUE;
}

void func_02008464(WhConnectCbArg *arg) {
    if (arg->errcode != 0) {
        func_02009364(arg->errcode);
        if (arg->errcode == 12) {
            func_02009388(9);
        } else if (arg->errcode == 11) {
            func_02009388(9);
        } else if (arg->errcode == 1) {
            func_02009388(8);
        } else {
            func_02009388(9);
        }
        return;
    }
    if (arg->state == 8) {
        return;
    } else if (arg->state == 7) {
        if (data_0218e154 != NULL) {
            data_0218e154(data_02060b1c);
        }
        func_02009388(4);
        if (!func_020083ec()) {
            if (data_0218e154 != NULL) {
                data_0218e154(data_02060b30);
            }
            func_02009388(3);
            return;
        }
        data_0218e138 = arg->aid;
        return;
    } else if (arg->state == 6) {
        return;
    } else if (arg->state == 9) {
        if (data_0218e154 != NULL) {
            data_0218e154(data_02060b50);
        }
        func_02009364(20);
        func_02009388(9);
        return;
    } else {
        if (data_0218e154 != NULL) {
            data_0218e154(data_02060b6c, arg->state, func_020093f8());
        }
        func_02009388(9);
    }
}

BOOL func_020083ec(void) {
    s32 res = func_02022f2c((void (*)(void *))func_02008268, data_0218e3c0, (u16)data_0218e180, data_0218e2e0, (u16)data_0218e158, 1);

    if (res != 2) {
        func_02009364((u32)res);
        return FALSE;
    }
    return TRUE;
}

void func_02008268(WhMpCbArg *arg) {
    s32 res;
    u16 state;

    if (arg->errcode != 0) {
        if (arg->errcode == 15) {
            return;
        }
        if (arg->errcode == 9) {
            return;
        }
        if (arg->errcode == 13) {
            return;
        }
        func_02009364(arg->errcode);
        func_020076e8();
        return;
    }
    state = arg->state;
    switch (state) {
    case 10:
        if (data_0218e178 == 3) {
            if (data_0218e168 == 6) {
                return;
            }
            if (data_0218e168 == 4) {
                if (func_020081fc() != 0) {
                    return;
                }
                if (data_0218e154 != NULL) {
                    data_0218e154(data_02060aa0);
                }
                func_020075a8();
                return;
            }
        } else if (data_0218e178 == 5) {
            res = func_02023bf0(data_0218efe0, 13, 0x3f, 0x20, 1);
            if (res != 0) {
                func_02009364((u32)res);
                func_020075a8();
                return;
            }
            if (data_0218e154 != NULL) {
                data_0218e154(data_02060ac8);
            }
            func_02009388(5);
            return;
        }
        func_02009388(4);
        break;
    case 12:
        break;
    case 13:
        break;
    case 11:
    default:
        if (data_0218e154 != NULL) {
            data_0218e154(data_02060afc);
        }
        break;
    }
}

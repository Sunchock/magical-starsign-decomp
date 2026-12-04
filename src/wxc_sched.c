#include "types.h"
#include "wireless.h"

extern u32 data_02190700;
extern u8 *data_02190704;

extern void func_02009ed4(void *a, void *b, void *c, u32 d);
extern void func_0200b1c8(void *ctx, u16 aid);
extern void func_0200b1cc(void *ctx, u16 bitmap);
extern void func_0200b1d0(void *ctx);
extern void func_0200b21c(void *ctx);
extern s32 func_0200b23c(void *ctx, u32 arg);
extern void func_0200b298(void *ctx, void *arg);
extern void func_0200b328(void *ctx, void *a, u32 b, void *c, u32 d);
extern void func_0200b350(void *ctx, u16 a, u16 b);
extern void func_0200b414(void *ctx);
extern BOOL func_0200b430(void *ctx);
extern void func_0200b4c8(void *ctx);
extern void func_02018d64(u16 *out);
extern u32 func_0202216c(void);

void Wxc_SelectNextProtocol(void);
s32 Wxc_DriverCommand(s32 cmd, u32 arg);

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL Wxc_IsIgnorableError(const WxcCbArg *arg) {
    u16 apiid = arg->apiid;
    BOOL ret = (arg->errcode == 0);

    if (ret) {
        if (apiid == 0x80) {
            ret = TRUE;
        } else if (apiid == 0x0E) {
            if (arg->state == 10) {
                ret = TRUE;
            }
        }
    } else if (apiid == 0x0E) {
        if (arg->errcode == 9 || arg->errcode == 13 || arg->errcode == 15) {
            ret = TRUE;
        }
    }
    return ret;
}

u16 Wxc_PickNextChannel(u16 channel) {
    u32 bitmap = func_0202216c();

    if (bitmap == 0) {
        OS_Terminate();
    } else if (bitmap == 0x8000) {
        OS_Terminate();
    } else {
        s32 ch = channel + 1;
        while ((bitmap & (1 << (ch - 1))) == 0) {
            ch++;
            if (ch > 0x10) {
                ch = 1;
            }
        }
        return (u16)ch;
    }
    return channel;
}

void Wxc_SelectNextProtocol(void) {
    WxcProtocolReg *reg = Wxc_FindProtocolReg((WxcProtocolCtx *)(data_02190704 + 0x5760),
                                              *(WxcProtocolReg **)(data_02190704 + 0x5780), 0, FALSE);

    if (reg == NULL) {
        reg = Wxc_FindProtocolReg((WxcProtocolCtx *)(data_02190704 + 0x5760), NULL, 0, TRUE);
    }
    *(WxcProtocolReg **)(data_02190704 + 0x5780) = reg;
    *(u32 *)(data_02190704 + 0xE8) = *(u32 *)((u8 *)reg + 4);
}

s32 Wxc_DriverCommand(s32 cmd, u32 arg) {
    s32 ret = 0;

    switch (cmd) {
    case 0: {
        u8 *work = data_02190704;
        u32 intr;
        *(u32 *)(work + 0xD8) = 0;
        intr = OS_DisableInterrupts();
        data_02190700 = 0;
        if (*(void (**)(s32, void *))(data_02190704 + 4) != NULL) {
            (*(void (**)(s32, void *))(data_02190704 + 4))(0, work);
        }
        OS_RestoreInterrupts(intr);
        break;
    }
    case 1:
        if (func_0200953c() == 3) {
            if (*(u32 *)(data_02190704 + 0xD8) == 0) {
                if (!func_0200b430(data_02190704 + 8)) {
                    func_02009e94((WxcDriverWork *)(data_02190704 + 0x120), 5);
                } else {
                    Wxc_SelectNextProtocol();
                    func_0200b298(data_02190704 + 0x5760, data_02190704 + 0xE0);
                    func_02009e94((WxcDriverWork *)(data_02190704 + 0x120), 4);
                }
            } else {
                func_02009e94((WxcDriverWork *)(data_02190704 + 0x120), 2);
            }
        } else {
            func_02009e94((WxcDriverWork *)(data_02190704 + 0x120), 0);
        }
        break;
    case 2: {
        u32 intr;
        *(u32 *)(data_02190704 + 0xD8) = 0;
        intr = OS_DisableInterrupts();
        data_02190700 = 2;
        if (*(void (**)(s32, void *))(data_02190704 + 4) != NULL) {
            (*(void (**)(s32, void *))(data_02190704 + 4))(2, NULL);
        }
        OS_RestoreInterrupts(intr);
        break;
    }
    case 3:
    case 4: {
        u16 aid;
        u8 *entry;
        if (func_0200953c() == 3) {
            if (*(u32 *)(data_02190704 + 0xD8) != 0) {
                func_02009e94((WxcDriverWork *)(data_02190704 + 0x120), 2);
            }
        } else {
            func_02009e94((WxcDriverWork *)(data_02190704 + 0x120), 0);
        }
        *(u8 *)(data_02190704 + 0xDC) = 0;
        aid = *(u16 *)(data_02190704 + 0x5204);
        entry = data_02190704 + 0x58 + aid * 8;
        *(u16 *)entry = aid;
        func_02018d64((u16 *)(entry + 2));
        break;
    }
    case 5:
        if (*(u32 *)(data_02190704 + 0xD8) == 0 && func_0200953c() == 3) {
            func_0200b298(data_02190704 + 0x5760, data_02190704 + 0xE0);
            if (*(u16 *)(data_02190704 + 0x5206) == 0) {
                (*(u8 *)(data_02190704 + 0xDC))++;
                if (*(u8 *)(data_02190704 + 0xDC) > 10) {
                    *(u8 *)(data_02190704 + 0xDC) = 0;
                    if (!func_0200b430(data_02190704 + 8)) {
                        func_02009e94((WxcDriverWork *)(data_02190704 + 0x120), 5);
                    }
                }
            }
        }
        break;
    case 6: {
        s32 res[2];
        res[1] = (s32)arg;
        res[0] = func_0200b23c(data_02190704 + 0x5760, arg);
        (*(void (**)(s32, s32 *))(data_02190704 + 4))(6, res);
        ret = res[0];
        if (res[0] != 0) {
            *(u32 *)(data_02190704 + 0xE8) = *(u32 *)(*(u8 **)(data_02190704 + 0x5780) + 4);
        }
        break;
    }
    case 7:
        func_0200b21c(data_02190704 + 0x5760);
        break;
    case 8: {
        u8 *reg;
        func_0200b1d0(data_02190704 + 0x5760);
        reg = *(u8 **)(data_02190704 + 0x5780);
        if ((*(s32 (**)(void *))(*(u8 **)(reg + 0x0C) + 0x1C))(data_02190704 + 0x5760) == 0) {
            func_02009e94((WxcDriverWork *)(data_02190704 + 0x120), 3);
        }
        break;
    }
    case 9: {
        u8 *reg = *(u8 **)(data_02190704 + 0x5780);
        BOOL isChild = func_02009518();
        u16 sendSize;
        u16 recvSize;
        u16 aid;
        BOOL active;
        u16 *entry;

        if (!isChild) {
            sendSize = *(u16 *)(data_02190704 + 0x528C);
            recvSize = *(u16 *)(data_02190704 + 0x528E);
            aid = 0;
        } else {
            sendSize = *(u16 *)(data_02190704 + 0x114);
            recvSize = *(u16 *)(data_02190704 + 0x116);
            aid = *(u16 *)((u8 *)arg + 0x10);
        }

        entry = (u16 *)(data_02190704 + 0x58 + aid * 8);
        active = (*(u32 *)(data_02190704 + 0xD8) == 0 && func_0200953c() == 3 && reg != NULL);

        entry[0] = aid;
        if (!isChild) {
            u8 *src = data_02190704 + 0x5240;
            entry[1] = *(u16 *)(src + 4);
            entry[2] = *(u16 *)(src + 6);
            entry[3] = *(u16 *)(src + 8);
        } else {
            entry[1] = *(u16 *)((u8 *)arg + 10);
            entry[2] = *(u16 *)((u8 *)arg + 0x0C);
            entry[3] = *(u16 *)((u8 *)arg + 0x0E);
        }

        func_0200b350(data_02190704 + 0x5760, sendSize, recvSize);
        if (active && *(void **)(reg + 0x10) != NULL && *(void **)(reg + 0x20) != NULL) {
            func_0200b328(data_02190704 + 0x5760, *(void **)(reg + 0x10), *(u32 *)(reg + 0x14),
                          *(void **)(reg + 0x20), *(u32 *)(reg + 0x24));
        }
        func_0200b1cc(data_02190704 + 0x5760, (u16)(1 << aid));
        if (active) {
            (*(void (**)(s32, u16 *))(data_02190704 + 4))(4, entry);
        }
        break;
    }
    case 10:
        func_0200b1c8(data_02190704 + 0x5760, (u16)arg);
        if (Wxc_GetConnectedAidBitmap() == 0 &&
            (func_0200953c() == 3 || func_0200953c() == 1 || *(u32 *)(data_02190704 + 0x5780) == 0)) {
            *(u8 *)(data_02190704 + 0xDC) = 0;
            func_02009e94((WxcDriverWork *)(data_02190704 + 0x120), 3);
        }
        break;
    default:
        OS_Terminate();
        break;
    }
    return ret;
}

void Wxc_InitDriver(u8 *workBuf, void *cb, u32 allocArg) {
    u32 intr = OS_DisableInterrupts();

    if (func_0200953c() == 0) {
        u32 intr2;
        if (((u32)workBuf & 0x1F) != 0) {
            OS_Terminate();
        }
        data_02190704 = workBuf;
        func_02019454(0, workBuf, 0x5A84);
        *(u32 *)data_02190704 = allocArg;
        *(void **)(data_02190704 + 4) = cb;
        func_0200b4c8(data_02190704 + 8);
        func_0200b414(data_02190704 + 0x5760);
        *(u16 *)(data_02190704 + 0xF0) = 1;
        *(u16 *)(data_02190704 + 0x114) = 0x200;
        *(u16 *)(data_02190704 + 0x116) = 0x200;
        *(u16 *)(data_02190704 + 0xF6) = 1;
        func_02009ed4(data_02190704 + 0x120, data_02190704 + 0xE0, Wxc_DriverCommand, *(u32 *)data_02190704);
        intr2 = OS_DisableInterrupts();
        data_02190700 = 2;
        if (*(void (**)(s32, void *))(data_02190704 + 4) != NULL) {
            (*(void (**)(s32, void *))(data_02190704 + 4))(2, NULL);
        }
        OS_RestoreInterrupts(intr2);
    }
    OS_RestoreInterrupts(intr);
}

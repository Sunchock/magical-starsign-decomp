#ifndef MAGICAL_STARSIGN_WIRELESS_H
#define MAGICAL_STARSIGN_WIRELESS_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* WH (Wireless Helper) */
typedef struct WhCallbackArg {
    u16 apiid;
    u16 errcode;
} WhCallbackArg;

typedef struct WhMeasureCbArg {
    u16 apiid;
    u16 errcode;
    u16 state;
    u16 pad_06;
    u16 channel;
    u16 ccaBusyRatio;
} WhMeasureCbArg;

typedef struct WhChildParam {
    void *unk_00;
    u16 unk_04;
    u16 pad_06;
    void *unk_08;
} WhChildParam;

typedef struct WhMacAddr {
    u16 w[3];
} WhMacAddr;

/* WXC / DWC */
typedef struct WxcCbArg {
    u16 apiid;
    u16 errcode;
    u16 state;
} WxcCbArg;

typedef struct WxcParentParam {
    u8 pad_00[0x0E];
    u16 unk_0e;
    u8 pad_10[8];
    u16 unk_18;
    u8 pad_1a[0x18];
    u16 unk_32;
} WxcParentParam;

typedef struct WxcDriverWork {
    u8 pad_00[0x50E0];
    u16 dmaNo;
    u16 pad_50e2;
    u16 unk_50e4;
    u16 pending;
    u16 unk_50e8;
    u16 unk_50ea;
    u32 busy;
    u32 state;
    u32 targetState;
    void *callback;
    WxcParentParam *parentParam;
} WxcDriverWork;

typedef struct WxcMainWork {
    u32 unk_00;
    void (*callback)(s32 state, void *arg);
    u8 pad_08[0x118];
    u8 driverWork[0x50E4];
    u16 aid;
    u16 bitmap;
    u8 pad_5208[8];
    u32 mode;
} WxcMainWork;

typedef struct WxcBeaconTable {
    s32 col;
    s32 row;
    s32 startRow;
    s32 disabled;
    s32 grid[4][4];
} WxcBeaconTable;

typedef struct WxcProtocolImpl {
    char name[4];
    s32 (*fn_04)(void *ctx, void *arg);
    s32 (*fn_08)(void *ctx, void *arg);
    s32 (*fn_0c)(void *ctx, void *arg);
    s32 (*fn_10)(void *ctx, void *arg);
    s32 (*fn_14)(void *ctx, s32 a, s32 b);
    s32 (*fn_18)(void *ctx, s32 a, s32 b, s32 c, s32 d);
    u32 unk_1c;
    void *work;
    struct WxcProtocolImpl *next;
} WxcProtocolImpl;

typedef struct WxcProtocolReg {
    u32 unk_00;
    u32 ggid;
    void (*callback)(s32 event, void *arg);
    WxcProtocolImpl *impl;
    u8 pad_10[0x20];
} WxcProtocolReg;

typedef struct WxcProtocolCtx {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1c;
    WxcProtocolReg *curReg;
    WxcProtocolReg regs[16];
} WxcProtocolCtx;

typedef struct WxcWorkInner {
    u8 pad_00[0x58C];
    u32 field_58c;
} WxcWorkInner;

typedef struct WxcBlockBuf {
    u16 unk_00;
    u16 unk_02;
    u8 data[0x1FC];
} WxcBlockBuf;

typedef struct WxcWorkBuf {
    void *recvData;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u32 unk_10;
    WxcBlockBuf buf0;
    WxcBlockBuf buf1;
    s32 curIdx;
    u32 bitmask;
    s32 baseIdx;
    u32 sendSize;
    s32 numBlocks;
    void *sendData;
    u8 unk_42c[0x158];
    u16 blockSendSize;
    u16 blockRecvSize;
    u32 unk_588;
    u32 field_58c;
} WxcWorkBuf;

typedef struct WxcWorkProto2 {
    u8 unk_00;
    u8 state;
    u16 reqBlock;
    u8 unk_04;
    u8 unk_05;
    u16 ackBlock;
    u32 unk_08;
    u32 unk_0c;
    u32 bitmask[0x158 / 4];
    u16 unk_168;
    u16 unk_16a;
    u16 recentBlocks[2];
    u32 unk_170;
} WxcWorkProto2;

typedef struct WxcPacketOut {
    void *ptr;
    u16 size;
} WxcPacketOut;

typedef struct WxcBssDesc {
    u8 pad_00[0x3C];
    u16 gameInfoLength;
    u16 pad_3E;
    u32 ggid;
    u32 tgid;
    u8 pad_48[2];
    u8 userGameInfoLength;
    u8 pad_4B[5];
    u32 flags;
} WxcBssDesc;

/* WH functions */
void func_020076e8(void);
s16 func_02007bb0(u16 bitmap);
u16 func_02007c8c(void);
s32 func_02007d04(void (*cb)(void *), u16 channel);
void Wh_MeasureChannelCallback(WhMeasureCbArg *arg);
u16 Wh_MeasureNextChannel(u16 channel);
BOOL Wh_StartMeasureChannel(void);
void func_02007fd8(void *ptr, u16 val);
void func_02007fec(void *ptr);
void func_02007ffc(WhCallbackArg *arg);
BOOL func_02008064(void);
void func_02009364(u32 err);
void func_02009388(s32 state);

/* WXC / DWC functions */
u16 Wxc_GetConnectedAidBitmap(void);
u32 func_0200953c(void);
BOOL Wxc_IsIgnorableError(const WxcCbArg *arg);
BOOL func_02009e7c(void *unused, s32 err);
void func_02009e94(WxcDriverWork *work, u32 target);
void Wxc_TransitionState(WxcDriverWork *work, s32 state, void *arg);
void Wxc_SendMpData(WxcDriverWork *work);
BOOL func_0200afcc(WxcDriverWork *work, const WxcCbArg *arg);
void Wxc_HandleWmError(void *work, u32 apiid, s32 err);
WxcProtocolReg *Wxc_FindProtocolReg(WxcProtocolCtx *ctx, WxcProtocolReg *cur, u32 ggid, BOOL match);
void func_0200b3c8(WxcProtocolImpl *impl);
void WxcProto_UnpackBlock(void *a, void *b);

/* SDK / NitroSystem helpers */
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 cpsr);
void OS_Terminate(void);
void func_02019420(u8 val, void *dst, u32 size);
void func_02019454(u8 val, void *dst, u32 size);
void func_02019468(const void *src, void *dst, u32 size);

#ifdef __cplusplus
}
#endif

#endif /* MAGICAL_STARSIGN_WIRELESS_H */

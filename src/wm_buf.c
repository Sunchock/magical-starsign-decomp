#include "types.h"

typedef struct WmVec2s {
    s16 x;
    s16 y;
} WmVec2s;

typedef struct WmPlayerPos {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u16 unk_08;
    u16 unk_0A;
    s16 unk_0C;
} WmPlayerPos;

typedef struct WmCommState {
    u8 pad_00[0x14];
    u32 unk_14;
    u8 pad_18[0x0E];
    union {
        u16 raw;
        struct {
            u16 active : 1;
            u16 bit1 : 1;
            u16 rest : 14;
        } bits;
    } flags;
} WmCommState;

typedef struct WmSendHeader {
    union {
        u32 raw;
        struct {
            u32 low3 : 3;
            u32 aid : 2;
            u32 rest : 27;
        } bits;
    } header;
    u8 payload[0x18];
} WmSendHeader;

typedef struct WmSendPayload {
    u8 type;
    u8 subType;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u16 unk_0A;
    u16 unk_0C;
    s16 unk_0E;
    u32 unk_10;
    union {
        u16 raw;
        struct {
            u16 low3 : 3;
            u16 rest : 13;
        } bits;
    } unk_14;
    u16 pad_16;
} WmSendPayload;

typedef struct WmRecvSlot {
    u8 data[0x20];
} WmRecvSlot;

extern WmPlayerPos data_02153184;
extern WmCommState data_021531ac;
extern WmSendHeader data_02153260;
extern WmRecvSlot data_02153460[];

extern void Mem_Zero(void *dst, u32 size);
extern void Mem_Copy(const void *src, void *dst, u32 size);
extern BOOL StoryFlag_Get(s32 flag);
extern void StoryFlag_Set(s32 flag, BOOL val);
extern u16 func_020220c4(void);
extern void func_02001624(void);
extern void func_02010588(s32 arg);
extern void func_02006f60(void);
extern u16 func_0200731c(void);

void func_02006660(void *dst, u8 subType, u16 val);
WmSendHeader *func_02006588(void);
WmRecvSlot *func_02006594(u32 idx);

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_02006618(u16 a, u16 b, u16 c, const WmVec2s *v0, const WmVec2s *v1) {
    data_02153184.unk_08 = a;
    data_02153184.unk_0A = b;
    data_02153184.unk_0C = (s16)c;
    data_02153184.x0 = v0->x;
    data_02153184.y0 = v0->y;
    data_02153184.x1 = v1->x;
    data_02153184.y1 = v1->y;
}

void func_020065e0(void) {
    if (!data_021531ac.flags.bits.active) {
        return;
    }
    func_02001624();
    func_02010588(0);
}

s16 func_020065a4(void) {
    if (!data_021531ac.flags.bits.active) {
        return -1;
    }
    return (s16)func_020220c4();
}

WmRecvSlot *func_02006594(u32 idx) {
    return &data_02153460[idx];
}

WmSendHeader *func_02006588(void) {
    return &data_02153260;
}

void *func_02006560(u32 idx) {
    if (idx >= 6) {
        return NULL;
    }
    return (u8 *)func_02006594(idx) + 4;
}

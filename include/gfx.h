#ifndef MAGICAL_STARSIGN_GFX_H
#define MAGICAL_STARSIGN_GFX_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Vec2s {
    s16 x;
    s16 y;
} Vec2s;

typedef struct Mtx2x2 {
    u16 pa;
    u16 pb;
    u16 pc;
    u16 pd;
} Mtx2x2;

typedef struct TouchState {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0a;
    u16 unk_0c;
    u16 unk_0e;
    u16 unk_10;
    u16 unk_12;
    u16 unk_14;
    union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 bit1 : 1;
            u16 bit2 : 1;
            u16 bit3 : 1;
            u16 bit4 : 1;
            u16 rest : 11;
        } bits;
    } flags;
} TouchState;

typedef struct PadState {
    u16 trig;
    u16 held;
    u16 repeatTimer;
    u16 unk_06;
    u16 pendingTrig;
    u16 prevHeld;
    u16 repeatCount;
    union {
        u16 raw;
        struct {
            u16 repeatFired : 1;
            u16 rest : 15;
        } bits;
    } flags;
} PadState;

typedef struct ScreenBuf {
    u8 bg0[0x1000];
    u8 bg1[0x1000];
    u8 bg2[0x1000];
    u8 bg3[0x1000];
    u8 oam[0x700];
    u16 pal[0x200];
    u32 unk_4b00;
    u32 unk_4b04;
    u32 unk_4b08;
    u32 unk_4b0c;
    u16 unk_4b10;
    u16 unk_4b12;
    u16 r;
    u16 g;
    u16 b;
} ScreenBuf;

typedef struct Gx2dState {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 pad_06;
    u32 dispCnt;
    u32 bgCnt[4];
    u16 bgHofs[4];
    u16 bgVofs[4];
    u16 unk_2c;
    u16 unk_2e;
    u16 unk_30;
    u16 unk_32;
    u16 unk_34;
    u16 unk_36;
    u16 unk_38;
    u16 unk_3a;
    u16 unk_3c;
    u16 unk_3e;
    u16 unk_40;
    u16 bg2pa;
    u16 bg2pb;
    u16 bg2pc;
    u16 bg2pd;
    u16 bg3pa;
    u16 bg3pb;
    u16 bg3pc;
    u16 bg3pd;
    u16 pad_52;
    u32 bg2x;
    u32 bg2y;
    u32 bg3x;
    u32 bg3y;
} Gx2dState;

typedef struct BgAnimObj {
    void *ptr_00;
    void *ptr_04;
    void *ptr_08;
    s16 field_0c;
    s16 field_0e;
    u16 field_10;
    u16 field_12;
    u16 field_14;
    u16 field_16;
    u16 field_18;
    u16 field_1a;
    u16 type_1c;
    union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 bit1 : 1;
            u16 bits2_3 : 2;
            u16 bit4 : 1;
            u16 bits5_9 : 5;
            u16 bits10_14 : 5;
            u16 bit15 : 1;
        } bits;
    } flags_1e;
} BgAnimObj;

/* Math / HW divider / trig */
s32 func_02005170(s32 num, s32 den);
s32 func_020051d4(s32 num, s32 den);
s16 func_0200525c(u32 angle);
s16 func_02005278(u32 angle);

/* Shared SDK / DMA / memory helpers */
void func_020028d4(void *dst, u32 size);
void func_020178b8(const void *buf, u32 size);
void func_020194cc(const void *src, void *dst, u32 size);

#ifdef __cplusplus
}
#endif

#endif /* MAGICAL_STARSIGN_GFX_H */

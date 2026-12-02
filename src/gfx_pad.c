#include "types.h"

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

extern BOOL func_0201e710(void *param);
extern void func_0201e5c8(void *param);
extern void func_020194cc(const void *src, void *dst, u32 size);
extern void func_020028d4(void *dst, u32 size);

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_02002f34(ScreenBuf *scr, const void *src, u32 palIdx, u32 size) {
    func_020194cc(src, (u8 *)scr->pal + (palIdx << 5), size);
}

void func_02002f04(PadState *pad, u16 val) {
    pad->flags.bits.repeatFired = 0;
    pad->trig = 0;
    pad->held = 0;
    pad->repeatTimer = 0;
    pad->unk_06 = val;
    pad->pendingTrig = 0;
    pad->prevHeld = 0;
    pad->repeatCount = 0;
}

void func_02002da8(PadState *pad) {
    u16 keys;

    if ((*(vu16 *)0x027FFFA8 & 0x8000) >> 15) {
        pad->flags.bits.repeatFired = 0;
        pad->trig = 0;
        pad->held = 0;
        pad->repeatTimer = 0;
        pad->repeatCount = 0;
        return;
    }
    keys = (u16)(((*(vu16 *)0x04000130 | *(vu16 *)0x027FFFA8) ^ 0x2FFF) & 0x2FFF);
    pad->flags.bits.repeatFired = 1;
    if (keys == 0) {
        pad->flags.bits.repeatFired = 0;
        pad->repeatTimer = 0;
        pad->repeatCount = 0;
    } else if (pad->repeatTimer == 0) {
        pad->repeatTimer = 10;
    } else {
        pad->repeatTimer--;
        if (pad->repeatTimer == 0) {
            pad->repeatTimer = 6;
        } else {
            pad->flags.bits.repeatFired = 0;
        }
    }
    if (pad->flags.bits.repeatFired) {
        if (pad->held == pad->prevHeld) {
            pad->repeatCount++;
        } else {
            pad->repeatCount = 0;
        }
        pad->prevHeld = pad->held;
    }
    pad->trig = (u16)(keys & (keys ^ pad->held));
    pad->held = keys;
    if (!pad->flags.bits.repeatFired) {
        pad->pendingTrig |= pad->trig;
    } else {
        pad->trig |= pad->pendingTrig;
        pad->pendingTrig = 0;
    }
}

void func_02002d04(TouchState *tp) {
    u16 calibrate[4];

    if (func_0201e710(calibrate)) {
        func_0201e5c8(calibrate);
        tp->flags.bits.bit4 = 1;
    } else {
        tp->flags.bits.bit4 = 0;
    }
    tp->flags.bits.bit0 = 0;
    tp->flags.bits.bit1 = 0;
    tp->flags.bits.bit2 = 0;
    tp->flags.bits.bit3 = 0;
    tp->unk_10 = 0;
    tp->unk_12 = 0;
    tp->unk_14 = 0;
    tp->unk_00 = 0;
    tp->unk_02 = 0;
    tp->unk_04 = 0;
    tp->unk_06 = 0;
    tp->unk_08 = 0;
    tp->unk_0a = 0;
    tp->unk_0c = 0;
    tp->unk_0e = 0;
}

void func_02002d00(void) {
}

void func_02002cfc(void) {
}

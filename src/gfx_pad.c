#include "gfx.h"
#include "types.h"

extern BOOL func_0201e710(void *param);
extern void func_0201e5c8(void *param);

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

#include "types.h"

typedef struct TouchCtrlState {
    /* 0x00 */ u16 rawX;
    /* 0x02 */ u16 rawY;
    /* 0x04 */ u16 touch;
    /* 0x06 */ u16 validity;
    /* 0x08 */ s16 curX;
    /* 0x0A */ s16 curY;
    /* 0x0C */ s16 prevX;
    /* 0x0E */ s16 prevY;
    /* 0x10 */ u16 repeatTimer;
    /* 0x12 */ u16 dragFrames;
    /* 0x14 */ u16 releaseFrames;
    /* 0x16 */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 bit1 : 1;
            u16 bit2 : 1;
            u16 bit3 : 1;
            u16 rest : 12;
        } bits;
    } flags;
} TouchCtrlState;

extern void func_0201e450(TouchCtrlState *tp);
extern void func_0201e528(void);
extern s32 func_02024b2c(s32 x);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Touch_UpdateState(TouchCtrlState *tp) {
    if (((s32)(*(vu16 *)0x027FFFA8 & 0x8000) >> 15) != 0) {
        tp->flags.bits.bit0 = 0;
        tp->flags.bits.bit1 = 0;
        tp->flags.bits.bit2 = 0;
        tp->flags.bits.bit3 = 0;
        tp->repeatTimer = 0;
        tp->dragFrames = 0;
        tp->releaseFrames = 0;
    }

    func_0201e528();
    func_0201e450(tp);
    tp->flags.bits.bit2 = 0;
    tp->flags.bits.bit0 = 1;

    if (tp->validity != 0) {
        tp->touch = 0;
    }

    if (tp->touch != 0) {
        tp->prevX = tp->curX;
        tp->prevY = tp->curY;
        tp->curX = tp->rawX;
        tp->curY = tp->rawY;

        if (tp->releaseFrames >= 1) {
            tp->flags.bits.bit1 = 1;
        }
        if (tp->releaseFrames != 0) {
            tp->dragFrames++;
            if (func_02024b2c((s32)tp->curX - (s32)tp->prevX) > 2 ||
                func_02024b2c((s32)tp->curY - (s32)tp->prevY) > 2) {
                if (tp->dragFrames >= 2) {
                    tp->dragFrames = 8;
                } else {
                    tp->touch = 0;
                    tp->dragFrames = 0;
                }
            }
        }
        if (tp->dragFrames >= 8) {
            tp->flags.bits.bit2 = 1;
            tp->dragFrames = 0;
            tp->releaseFrames = 0;
        }
        if (tp->repeatTimer == 0) {
            tp->repeatTimer = 0x14;
        } else {
            tp->repeatTimer--;
            if (tp->repeatTimer == 0) {
                tp->repeatTimer = 0x0C;
            } else {
                tp->flags.bits.bit0 = 0;
            }
        }
    } else {
        tp->flags.bits.bit0 = 0;
        if (tp->flags.bits.bit1) {
            tp->flags.bits.bit1 = 0;
            tp->repeatTimer = 0x14;
        }
        tp->releaseFrames++;
        if (tp->dragFrames != 0) {
            tp->flags.bits.bit2 = 1;
        }
        tp->dragFrames = 0;
    }

    if (tp->flags.bits.bit1) {
        tp->flags.bits.bit3 = 0;
    }
}

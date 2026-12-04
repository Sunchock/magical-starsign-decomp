#include "types.h"

typedef union PalAnimFlags {
    u16 raw;
    struct {
        u16 unk_00 : 1;
        u16 dir : 1;
        u16 rotMode : 2;
        u16 pingPong : 1;
        u16 palIdx : 5;
        u16 unk_0a : 6;
    } bits;
} PalAnimFlags;

typedef struct PalAnimState {
    u16 *srcPal;
    u16 *dstPal;
    u32 unk_08;
    s16 step;
    s16 prevStep;
    u16 speed;
    u16 timer;
    u16 maxTimer;
    u8 pad_16[8];
    PalAnimFlags flags;
} PalAnimState;

extern s32 HW_DivMod(s32 numer, s32 denom);

void PalAnim_RotateRange(const u16 *src, u16 *dst, s32 palIdx, s32 offset, u16 start, u16 end);
void PalAnim_FadeRange(const u16 *src, u16 *dst, s32 delta, s32 palIdx, u16 start, u16 count);

/* Reverse emission order for mwccarm 1.2/sp4 */

void PalAnim_StepRotate(PalAnimState *state, s32 start, s32 end) {
    if (state->step != state->prevStep) {
        PalAnim_RotateRange(state->srcPal, state->dstPal, state->flags.bits.palIdx, state->step, (u16)start, (u16)end);
    }
    state->timer++;
    if (state->timer < state->speed) {
        return;
    }
    state->timer = 0;
    state->prevStep = state->step;
    switch (state->flags.bits.rotMode) {
    case 0:
        state->step++;
        if (state->step > end - start) {
            if (state->flags.bits.pingPong != 0) {
                state->flags.bits.rotMode = 2;
                state->step = (s16)(end - start);
            } else {
                state->step = 0;
            }
        }
        break;
    case 1:
        if (state->step == 0) {
            state->step = (s16)(end - start);
        } else {
            state->step--;
        }
        break;
    case 2:
        if (state->step == 0) {
            state->flags.bits.rotMode = 0;
            state->step = 1;
        } else {
            state->step--;
        }
        break;
    }
}

void PalAnim_StepFade(PalAnimState *state, u16 start, u16 end) {
    if (state->step != state->prevStep) {
        PalAnim_FadeRange(state->srcPal, state->dstPal, state->step, state->flags.bits.palIdx, start, (u16)(end - start + 1));
    }
    state->timer++;
    if (HW_DivMod(state->timer, state->speed) == 0) {
        if (state->timer >= state->maxTimer) {
            state->flags.bits.dir ^= 1;
            state->timer = 0;
            state->prevStep = state->step;
        }
        if (state->flags.bits.dir != 0) {
            state->step--;
        } else {
            state->step++;
        }
    }
}

void PalAnim_RotateRange(const u16 *src, u16 *dst, s32 palIdx, s32 offset, u16 start, u16 end) {
    u16 buf[18];
    u16 idx = (u16)(offset + start);
    u16 i;

    dst += palIdx * 16;
    i = start;
    if (start <= end) {
        do {
            if (idx > end) {
                idx = start;
            }
            buf[i] = src[idx];
            idx++;
            i++;
        } while (i <= end);
    }
    if (start <= end) {
        i = start;
        do {
            dst[i] = buf[i];
            i++;
        } while (i <= end);
    }
}

void PalAnim_FadeRange(const u16 *src, u16 *dst, s32 delta, s32 palIdx, u16 start, u16 count) {
    u16 i = 0;
    u16 *d = dst + palIdx * 16 + start;
    const u16 *s = src + start;

    if (count == 0) {
        return;
    }
    do {
        u16 col = *s;
        u16 r;
        u16 g = (col >> 5) & 0x1F;
        u16 b = (col >> 10) & 0x1F;

        if (delta <= 0) {
            s32 rv = (col & 0x1F) + delta;
            s32 gv = g + delta;
            s32 bv = b + delta;
            if (rv < 0) rv = 0;
            if (gv < 0) gv = 0;
            if (bv < 0) bv = 0;
            r = (u16)rv;
            g = (u16)gv;
            b = (u16)bv;
        } else {
            s32 rv = (col & 0x1F) + delta;
            s32 gv = g + delta;
            s32 bv = b + delta;
            if (rv > 0x1F) rv = 0x1F;
            if (gv > 0x1F) gv = 0x1F;
            if (bv > 0x1F) bv = 0x1F;
            r = (u16)rv;
            g = (u16)gv;
            b = (u16)bv;
        }
        *d = (u16)(r | (g << 5) | (b << 10));
        i++;
        s++;
        d++;
    } while (i < count);
}

void PalAnim_CopyRange(const u16 *src, u16 *dst, s32 palIdx, u16 start, u16 end) {
    dst += palIdx * 16;
    if (start <= end) {
        do {
            dst[start] = src[start];
            start++;
        } while (start <= end);
    }
}

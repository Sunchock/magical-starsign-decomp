#include "types.h"

typedef union Rgb555Color {
    u16 raw;
    struct {
        u16 r : 5;
        u16 g : 5;
        u16 b : 5;
        u16 x : 1;
    } bits;
} Rgb555Color;

typedef struct PalFadeState {
    const Rgb555Color *src;
    u8 unk_04[0x0E];
    u16 timer;
    u16 duration;
    u8 unk_16[6];
    u16 mode;
    u16 done   : 1;
    u16 unk_1E : 15;
} PalFadeState;

extern s32 Math_LerpAlt(s32 a, s32 b, s32 t, s32 tMax);
extern void Pal_FadeToBlack16(Rgb555Color *dst, const Rgb555Color *src, s32 fadeStep);
extern void Pal_FadeFromBlack16(Rgb555Color *dst, const Rgb555Color *src, s32 fadeStep);

extern Rgb555Color data_ov001_021e0920[];
extern Rgb555Color data_ov001_021e543c[];

/* Reverse emission order for mwccarm 1.2/sp4 */

void Pal_StepFadeSlotB(PalFadeState *state, u16 startPal, s32 count) {
    s32 step;
    s32 endPal;

    if (state->done != 0) {
        return;
    }

    step = Math_LerpAlt(0, 0x1F, (u16)(state->duration - state->timer), state->duration);
    endPal = startPal + count;
    for (; (s32)startPal < endPal; startPal++) {
        Rgb555Color *dst = &data_ov001_021e0920[startPal * 16];
        const Rgb555Color *src = &state->src[startPal * 16];
        switch (state->mode) {
        case 0:
            Pal_FadeFromBlack16(dst, src, (u16)step);
            break;
        case 1:
            Pal_FadeToBlack16(dst, src, (u16)step);
            break;
        }
    }

    if (state->timer == 0) {
        state->done = 1;
    } else {
        state->timer--;
    }
}

void Pal_StepFadeSlotA(PalFadeState *state, u16 startPal, s32 count) {
    s32 step;
    s32 endPal;

    if (state->done != 0) {
        return;
    }

    step = Math_LerpAlt(0, 0x1F, (u16)(state->duration - state->timer), state->duration);
    endPal = startPal + count;
    for (; (s32)startPal < endPal; startPal++) {
        Rgb555Color *dst = &data_ov001_021e543c[startPal * 16];
        const Rgb555Color *src = &state->src[startPal * 16];
        switch (state->mode) {
        case 0:
            Pal_FadeFromBlack16(dst, src, (u16)step);
            break;
        case 1:
            Pal_FadeToBlack16(dst, src, (u16)step);
            break;
        }
    }

    if (state->timer == 0) {
        state->done = 1;
    } else {
        state->timer--;
    }
}

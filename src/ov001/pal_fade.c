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

/* Reverse emission order for mwccarm 1.2/sp4 */

void Pal_FadeFromBlack16(Rgb555Color *dst, const Rgb555Color *src, s32 fadeStep) {
    u16 i;

    for (i = 0; i < 16; i++, dst++, src++) {
        if (fadeStep == 0x1F) {
            dst->bits.r = src->bits.r;
            dst->bits.g = src->bits.g;
            dst->bits.b = src->bits.b;
        } else {
            dst->bits.r = (fadeStep * src->bits.r) >> 5;
            dst->bits.g = (fadeStep * src->bits.g) >> 5;
            dst->bits.b = (fadeStep * src->bits.b) >> 5;
        }
    }
}

void Pal_FadeToBlack16(Rgb555Color *dst, const Rgb555Color *src, s32 fadeStep) {
    u16 i;
    s32 scale;

    scale = 0x1F - fadeStep;
    for (i = 0; i < 16; i++, dst++, src++) {
        if (fadeStep == 0x1F) {
            dst->bits.r = 0;
            dst->bits.g = 0;
            dst->bits.b = 0;
        } else {
            dst->bits.r = (scale * src->bits.r) >> 5;
            dst->bits.g = (scale * src->bits.g) >> 5;
            dst->bits.b = (scale * src->bits.b) >> 5;
        }
    }
}

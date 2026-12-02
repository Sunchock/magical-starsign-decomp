#include "types.h"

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

extern s32 func_02024b2c(s32 x);
extern s16 func_02005278(u32 angle);
extern s16 func_0200525c(u32 angle);
extern s32 func_020051d4(s32 num, s32 den);

s16 func_020053f0(s32 a, s32 b);
s16 func_020053cc(s32 x);

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL func_02005400(Mtx2x2 *mtx, u16 sx, u16 sy, u32 angle) {
    u16 sinVal;
    u16 cosVal;
    s16 ssx;
    s16 ssy;

    if (sx == 0 || sy == 0) {
        mtx->pa = mtx->pb = mtx->pc = mtx->pd = 0;
        return FALSE;
    }
    sinVal = (u16)func_02005278(angle);
    cosVal = (u16)func_0200525c(angle);
    ssx = (s16)sx;
    mtx->pa = func_020053f0((s16)cosVal, func_020053cc(ssx));
    mtx->pb = func_020053f0((s16)sinVal, func_020053cc(ssx));
    ssy = (s16)sy;
    mtx->pc = func_020053f0((s16)-(s32)sinVal, func_020053cc(ssy));
    mtx->pd = func_020053f0((s16)cosVal, func_020053cc(ssy));
    return TRUE;
}

s16 func_020053f0(s32 a, s32 b) {
    return (s16)((a * b) >> 8);
}

s16 func_020053cc(s32 x) {
    return (s16)func_020051d4(0x10000, x);
}

u32 func_02005384(s32 dx, s32 dy) {
    s32 ax = func_02024b2c(dx);
    s32 ay = func_02024b2c(dy);
    u32 maxV;
    u32 minV;
    u32 t;

    if (ax >= ay) {
        maxV = (u32)ax;
        minV = (u32)ay;
    } else {
        maxV = (u32)ay;
        minV = (u32)ax;
    }
    t = minV + (minV >> 1);
    return (maxV - (maxV >> 5) - (maxV >> 7)) + (t >> 2) + (t >> 6);
}

void func_02005360(const Vec2s *a, const Vec2s *b, Vec2s *out) {
    out->x = (s16)(a->x - b->x);
    out->y = (s16)(a->y - b->y);
}

s32 func_02005340(const Vec2s *a, const Vec2s *b) {
    return a->x * b->y - a->y * b->x;
}

s32 func_02005310(s32 a, s32 b, s32 t, s32 tMax) {
    if (tMax == 0) {
        return a;
    }
    return func_020051d4((tMax - t) * a + b * t, tMax);
}

s32 func_020052e0(s32 a, s32 b, s32 t, s32 tMax) {
    if (tMax == 0) {
        return a;
    }
    return func_020051d4((tMax - t) * a + b * t, tMax);
}

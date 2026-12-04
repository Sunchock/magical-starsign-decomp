#include "gfx.h"
#include "types.h"

extern s32 func_02024b2c(s32 x);

s16 Math_MulQ8(s32 a, s32 b);
s16 Math_InvQ8(s32 x);

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL Mtx2x2_SetInvScaleRot(Mtx2x2 *mtx, u16 sx, u16 sy, u32 angle) {
    u16 sinVal;
    u16 cosVal;
    s16 ssx;
    s16 ssy;

    if (sx == 0 || sy == 0) {
        mtx->pa = mtx->pb = mtx->pc = mtx->pd = 0;
        return FALSE;
    }
    sinVal = (u16)Math_Sin256(angle);
    cosVal = (u16)Math_Cos256(angle);
    ssx = (s16)sx;
    mtx->pa = Math_MulQ8((s16)cosVal, Math_InvQ8(ssx));
    mtx->pb = Math_MulQ8((s16)sinVal, Math_InvQ8(ssx));
    ssy = (s16)sy;
    mtx->pc = Math_MulQ8((s16)-(s32)sinVal, Math_InvQ8(ssy));
    mtx->pd = Math_MulQ8((s16)cosVal, Math_InvQ8(ssy));
    return TRUE;
}

s16 Math_MulQ8(s32 a, s32 b) {
    return (s16)((a * b) >> 8);
}

s16 Math_InvQ8(s32 x) {
    return (s16)HW_Div(0x10000, x);
}

u32 Math_ApproxDist(s32 dx, s32 dy) {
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

void Vec2s_Sub(const Vec2s *a, const Vec2s *b, Vec2s *out) {
    out->x = (s16)(a->x - b->x);
    out->y = (s16)(a->y - b->y);
}

s32 Vec2s_Cross(const Vec2s *a, const Vec2s *b) {
    return a->x * b->y - a->y * b->x;
}

s32 Math_Lerp(s32 a, s32 b, s32 t, s32 tMax) {
    if (tMax == 0) {
        return a;
    }
    return HW_Div((tMax - t) * a + b * t, tMax);
}

s32 Math_LerpAlt(s32 a, s32 b, s32 t, s32 tMax) {
    if (tMax == 0) {
        return a;
    }
    return HW_Div((tMax - t) * a + b * t, tMax);
}

void Math_LerpVec2(const Vec2s *a, const Vec2s *b, Vec2s *out, s32 t, s32 tMax) {
    out->x = (s16)Math_Lerp(a->x, b->x, t, tMax);
    out->y = (s16)Math_Lerp(a->y, b->y, t, tMax);
}

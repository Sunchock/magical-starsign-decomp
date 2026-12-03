#include "types.h"

typedef struct LcgState {
    u32 seed;
    u32 mul;
    u32 add;
} LcgState;

extern u16 data_020a26b4;
extern LcgState data_020a26bc;
extern s16 data_020318f0[];

extern u16 FX_Atan2Idx(s32 y, s32 x);

/* Reverse emission order for mwccarm 1.2/sp4 */

s16 Math_Sin256(u32 angle) {
    return data_020318f0[angle & 0xFF];
}

s16 Math_Cos256(u32 angle) {
    return data_020318f0[(angle & 0xFF) + 0x40];
}

s16 Math_Atan2(s32 y, s32 x) {
    return (s16)FX_Atan2Idx(y << 12, x << 12);
}

s32 HW_Div(s32 num, s32 den) {
    if (den == 0) {
        return 0;
    }
    *(vu16 *)0x04000280 = 0;
    *(vs32 *)0x04000290 = num;
    *(volatile u64 *)0x04000298 = (u32)den;
    while (*(vu16 *)0x04000280 & 0x8000) {
    }
    return *(vs32 *)0x040002A0;
}

s32 HW_DivMod(s32 num, s32 den) {
    if (den == 0) {
        return 0;
    }
    *(vu16 *)0x04000280 = 0;
    *(vs32 *)0x04000290 = num;
    *(volatile u64 *)0x04000298 = (u32)den;
    while (*(vu16 *)0x04000280 & 0x8000) {
    }
    return *(vs32 *)0x040002A8;
}

u32 HW_Sqrt(u32 val) {
    if (val == 0) {
        return 0;
    }
    *(vu16 *)0x040002B0 = 0;
    *(vu32 *)0x040002B8 = val;
    while (*(vu16 *)0x040002B0 & 0x8000) {
    }
    return *(vu32 *)0x040002B4;
}

u16 LCG_Next(void) {
    u32 next;

    if (data_020a26b4 == 0) {
        data_020a26bc.seed = *(vu32 *)0x027FFC3C;
        data_020a26bc.mul = 0x5D588B65;
        data_020a26bc.add = 0x269EC3;
        data_020a26b4 = 1;
    }
    next = data_020a26bc.mul * data_020a26bc.seed + data_020a26bc.add;
    data_020a26bc.seed = next;
    return (u16)(next >> 16);
}

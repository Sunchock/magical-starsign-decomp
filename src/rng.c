#include "game_state.h"

#define MT_N 624
#define MT_M 397
#define MT_UPPER_MASK 0x80000000UL
#define MT_LOWER_MASK 0x7FFFFFFFUL
#define MT_TEMPERING_MASK_B 0x9D2C5680UL
#define MT_TEMPERING_MASK_C 0xEFC60000UL

#ifdef __cplusplus
extern "C" {
#endif
extern u32 g_RngMag01[2];
extern s32 g_RngIndex;
extern u32 g_RngState[MT_N];
#ifdef __cplusplus
}
#endif

void RNG_Seed(u32 seed) {
    u16 i;

    for (i = 0; i < MT_N; i++) {
        g_RngState[i] = seed & 0xFFFF0000;
        seed = 69069 * seed + 1;
        g_RngState[i] |= (seed & 0xFFFF0000) >> 16;
        seed = 69069 * seed + 1;
    }
    g_RngIndex = MT_N;
}

u32 RNG_Next(void) {
    u32 y;

    if (g_RngIndex >= MT_N) {
        s32 kk;

        if (g_RngIndex == MT_N + 1) {
            RNG_Seed(4357);
        }

        for (kk = 0; kk < MT_N - MT_M; kk++) {
            y = (g_RngState[kk] & MT_UPPER_MASK) | (g_RngState[kk + 1] & MT_LOWER_MASK);
            g_RngState[kk] = g_RngState[kk + MT_M] ^ (y >> 1) ^ g_RngMag01[y & 1];
        }
        for (; kk < MT_N - 1; kk++) {
            y = (g_RngState[kk] & MT_UPPER_MASK) | (g_RngState[kk + 1] & MT_LOWER_MASK);
            g_RngState[kk] = g_RngState[kk + (MT_M - MT_N)] ^ (y >> 1) ^ g_RngMag01[y & 1];
        }
        y = (g_RngState[MT_N - 1] & MT_UPPER_MASK) | (g_RngState[0] & MT_LOWER_MASK);
        g_RngState[MT_N - 1] = g_RngState[MT_M - 1] ^ (y >> 1) ^ g_RngMag01[y & 1];

        g_RngIndex = 0;
    }

    y = g_RngState[g_RngIndex++];
    y ^= (y >> 11);
    y ^= (y << 7) & MT_TEMPERING_MASK_B;
    y ^= (y << 15) & MT_TEMPERING_MASK_C;
    y ^= (y >> 18);

    return y & 0x7FFFFFFF;
}

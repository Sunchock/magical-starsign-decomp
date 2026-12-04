#include "types.h"

extern u32 data_02063054[];

/* Reverse emission order for mwccarm 1.2/sp4 */

void Glyph_Blit4bppOr(u32 *dst, const u8 *src, s32 colorIdx, u16 count) {
    u32 *lut = &data_02063054[colorIdx * 0x100];
    u16 i = 0;

    if (count == 0) {
        return;
    }
    do {
        u16 row = 0;
        do {
            *dst |= lut[*src];
            row++;
            src++;
            dst++;
        } while (row < 8);
        i++;
    } while (i < count);
}

void Glyph_Blit4bppMasked(u32 *dst, const u8 *src, s32 colorIdx, u16 count) {
    u32 *lut = &data_02063054[colorIdx * 0x100];
    u32 *maskLut = &data_02063054[0xF00];
    u16 i = 0;

    if (count == 0) {
        return;
    }
    do {
        u16 row = 0;
        do {
            u8 px = *src;
            row++;
            *dst &= ~maskLut[px];
            *dst |= lut[px];
            src++;
            dst++;
        } while (row < 8);
        i++;
    } while (i < count);
}

void Glyph_ShiftRightPair(u32 *a, u32 *b, u32 shift) {
    u8 bufA[24];
    u8 bufB[24];
    const u8 *srcA;
    const u8 *srcB;
    u8 *dstA;
    u8 *dstB;
    u32 lshift;
    u16 i;

    for (i = 0; i < 8; i++) {
        bufA[i] = ((const u8 *)a)[i] >> shift;
        bufB[i] = ((const u8 *)b)[i] >> shift;
    }
    lshift = 8 - shift;
    dstA = bufA + 8;
    dstB = bufB + 8;
    for (i = 0; i < 8; i++) {
        dstA[i] = (u8)(((const u8 *)a)[i] << lshift);
        dstB[i] = (u8)(((const u8 *)b)[i] << lshift);
    }
    srcA = (const u8 *)a + 8;
    srcB = (const u8 *)b + 8;
    for (i = 0; i < 8; i++) {
        dstA[i] |= srcA[i] >> shift;
        dstB[i] |= srcB[i] >> shift;
    }
    dstA = bufA + 16;
    dstB = bufB + 16;
    for (i = 0; i < 8; i++) {
        dstA[i] = (u8)(srcA[i] << lshift);
        dstB[i] = (u8)(srcB[i] << lshift);
    }
    a[0] = *(u32 *)&bufA[0];
    b[0] = *(u32 *)&bufB[0];
    a[1] = *(u32 *)&bufA[4];
    b[1] = *(u32 *)&bufB[4];
    a[2] = *(u32 *)&bufA[8];
    b[2] = *(u32 *)&bufB[8];
    a[3] = *(u32 *)&bufA[12];
    b[3] = *(u32 *)&bufB[12];
    a[4] = *(u32 *)&bufA[16];
    b[4] = *(u32 *)&bufB[16];
    a[5] = *(u32 *)&bufA[20];
    b[5] = *(u32 *)&bufB[20];
}

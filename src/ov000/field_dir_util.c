/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"

typedef struct FieldDirEntry {
    u16 keyMask;   /* +0x00 */
    s16 dx;        /* +0x02 */
    s16 dy;        /* +0x04 */
    u16 isDiag;    /* +0x06 */
    u16 opposite;  /* +0x08 */
    u16 turnLeft;  /* +0x0A */
    u16 turnRight; /* +0x0C */
} FieldDirEntry;

extern FieldDirEntry data_ov000_021f7a94[];
extern u8 data_ov000_021f7a96[];
extern u8 data_ov000_021f7a98[];
extern u8 data_ov000_021f7a9a[];
extern u8 data_ov000_021f7a9c[];
extern u8 data_ov000_021f7a9e[];
extern u8 data_ov000_021f7aa0[];
extern FieldDirEntry data_ov000_021f7b14[];
extern u16 data_ov000_021f8dd8[];
extern u16 data_ov000_021f8de4[];

extern u16 LCG_Next(void);

/* 0x021cdbbc */
u16 Field_DirFromKeys(u32 keys) {
    u32 dpad;
    u32 face;
    u16 dir;

    if ((keys & 0x0CF3) == 0) {
        return 0;
    }

    dpad = keys & 0xF0;
    face = keys & 0x0C03;

    for (dir = 1; dir < 9; dir++) {
        if (dpad == data_ov000_021f7a94[dir].keyMask) {
            return dir;
        }
        if (face == data_ov000_021f7b14[dir].keyMask) {
            return dir;
        }
    }

    return 0;
}

/* 0x021cdb90 */
void Field_DirGetDelta(s32 dir, s16 *outDx, s16 *outDy) {
    *outDx = *(s16 *)(data_ov000_021f7a96 + dir * sizeof(FieldDirEntry));
    *outDy = *(s16 *)(data_ov000_021f7a98 + dir * sizeof(FieldDirEntry));
}

/* 0x021cdb78 */
u16 Field_DirIsDiagonal(s32 dir) {
    return *(u16 *)(data_ov000_021f7a9a + dir * sizeof(FieldDirEntry));
}

/* 0x021cdb64 */
u16 func_ov000_021cdb64(s32 idx) {
    return data_ov000_021f8de4[idx];
}

/* 0x021cdb50 */
u16 func_ov000_021cdb50(s32 idx) {
    return data_ov000_021f8dd8[idx];
}

/* 0x021cdb38 */
u16 Field_DirGetOpposite(s32 dir) {
    return *(u16 *)(data_ov000_021f7a9c + dir * sizeof(FieldDirEntry));
}

/* 0x021cdae8 */
u16 Field_DirGetPerpendicular(s32 dir, s32 side) {
    if (side < 0) {
        side = (s16)(LCG_Next() & 1);
    }
    if (side == 0) {
        return *(u16 *)(data_ov000_021f7a9e + dir * sizeof(FieldDirEntry));
    }
    return *(u16 *)(data_ov000_021f7aa0 + dir * sizeof(FieldDirEntry));
}

/* 0x021cdabc */
u16 Field_DirRotateCW90(u16 dir) {
    u16 next;

    if (dir == 0) {
        return dir;
    }
    next = dir + 2;
    if (next >= 9) {
        next = dir - 6;
    }
    return next;
}

/* 0x021cda90 */
u16 Field_DirRotateCCW90(u16 dir) {
    if (dir == 0) {
        return dir;
    }
    if (dir <= 2) {
        return 8 - (2 - dir);
    }
    return dir - 2;
}

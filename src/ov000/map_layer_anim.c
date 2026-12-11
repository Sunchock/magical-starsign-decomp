/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "gfx.h"

typedef struct Ov000GfxBlendBits {
    union {
        u32 raw;
        struct {
            u32 bits0_23 : 24;
            u32 bits24_25 : 2;
            u32 bit26 : 1;
            u32 rest : 5;
        } bits;
    };
} Ov000GfxBlendBits;

typedef struct Ov000GfxScrollFlags {
    union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 bit1 : 1;
            u32 rest : 30;
        } bits;
    };
} Ov000GfxScrollFlags;

typedef struct Ov000GfxState {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ Ov000GfxBlendBits flags_08;
    /* 0x0C */ Ov000GfxScrollFlags flags_0C;
    /* 0x10 */ u8 unk_10[0x0C];
    /* 0x1C */ Ov000GfxBlendBits flags_1C;
    /* 0x20 */ Ov000GfxScrollFlags flags_20;
} Ov000GfxState;

typedef struct MapSlotInfo {
    union {
        u16 raw;
        struct {
            u16 pagesXMinus1 : 3;
            u16 pagesYMinus1 : 3;
            u16 wrapX : 3;
            u16 wrapY : 3;
            u16 rest : 4;
        } bits;
    } dims;
    u16 unk_02;
} MapSlotInfo;

typedef struct BgLayerAnim {
    /* 0x00 */ u8 unk_00[0x04];
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ u8 unk_08[0x04];
    /* 0x0C */ s16 shakeX;
    /* 0x0E */ s16 shakeY;
    /* 0x10 */ u8 unk_10[0x08];
    /* 0x18 */ u16 scrollTimer;
    /* 0x1A */ u16 interpTimer;
    /* 0x1C */ s16 velX;
    /* 0x1E */ s16 velY;
    /* 0x20 */ s16 targetX;
    /* 0x22 */ s16 targetY;
    /* 0x24 */ s16 startX;
    /* 0x26 */ s16 startY;
    /* 0x28 */ s16 interpTargetX;
    /* 0x2A */ s16 interpTargetY;
    /* 0x2C */ s16 interpStartX;
    /* 0x2E */ s16 interpStartY;
    /* 0x30 */ s16 interpCounter;
    /* 0x32 */ u8 unk_32[0x04];
    /* 0x36 */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 bit1 : 1;
            u16 bit2 : 1;
            u16 bit3 : 1;
            u16 bit4 : 1;
            u16 rest : 11;
        } bits;
    } flags_36;
} BgLayerAnim; /* size 0x38 */

typedef struct Ov000FrameCounterState {
    /* 0x000 */ u8 unk_000[0xEFC];
    /* 0xEFC */ u32 frameCounter;
} Ov000FrameCounterState;

typedef struct Ov000PosPair {
    s16 x;
    s16 y;
} Ov000PosPair;

extern Ov000GfxState data_02153660;
extern MapSlotInfo data_02153670[];
extern MapSlotInfo data_02153684[];
extern BgLayerAnim data_0217d6fc[3];
extern BgLayerAnim data_0217d7a4[3];
extern Ov000FrameCounterState data_02184660;
extern vu16 data_ov000_02200360[];
extern u8 data_ov000_021f84a0[];
extern u8 data_ov000_021f84a8[];
extern u8 data_ov000_021f84b0[];
extern u8 data_ov000_021f84c0[];

extern s32 Math_LerpAlt(s32 a, s32 b, s32 t, s32 tMax);
extern u16 MapSlotBankA_GetPixelWidth(u16 slot);
extern u16 MapSlotBankA_GetPixelHeight(u16 slot);
extern u16 MapSlotBankB_GetPixelWidth(u16 slot);
extern u16 MapSlotBankB_GetPixelHeight(u16 slot);

extern void func_ov000_021ab56c(void);
extern void func_ov000_021ab6b8(void);
extern void MapLayerBankB_GetScrollPos(u16 layer, Ov000PosPair *outPos);
extern void MapLayerBankA_GetScrollPos(u16 layer, Ov000PosPair *outPos);
extern void MapLayerBankB_SetScrollClamped(u16 layer, Ov000PosPair *pos);
extern void MapLayerBankA_SetScrollClamped(u16 layer, Ov000PosPair *pos);
extern void func_ov000_021cdb90(u16 angle, s16 *outX, s16 *outY);

void MapLayerBankA_SetShakeOffset(u16 layer, u16 period, u16 ampX, u16 ampY);
void MapLayerBankB_SetShakeOffset(u16 layer, u16 period, u16 ampX, u16 ampY);

/* 0x021bb3d8 */
void MapLayerBankA_SetAllShakeOffsets(u16 period, u16 ampX, u16 ampY) {
    u16 i = 0;

    do {
        if (i != 0 || data_02153660.flags_08.bits.bit26) {
            MapLayerBankA_SetShakeOffset(i, period, ampX, ampY);
        }
    } while (++i < 3);
}

/* 0x021bb378 */
void MapLayerBankB_SetAllShakeOffsets(u16 period, u16 ampX, u16 ampY) {
    u16 i = 0;

    do {
        if (i != 0 || data_02153660.flags_1C.bits.bit26) {
            MapLayerBankB_SetShakeOffset(i, period, ampX, ampY);
        }
    } while (++i < 3);
}

/* 0x021bb304 */
void MapLayerBankA_SetShakeOffset(u16 layer, u16 period, u16 ampX, u16 ampY) {
    s16 x;
    s16 y;

    if (((data_02184660.frameCounter / period) & 1) == 0) {
        x = -ampX;
        y = -ampY;
    } else {
        x = ampX;
        y = ampY;
    }
    data_0217d6fc[layer].shakeX = x;
    data_0217d6fc[layer].shakeY = y;
}

/* 0x021bb290 */
void MapLayerBankB_SetShakeOffset(u16 layer, u16 period, u16 ampX, u16 ampY) {
    s16 x;
    s16 y;

    if (((data_02184660.frameCounter / period) & 1) == 0) {
        x = -ampX;
        y = -ampY;
    } else {
        x = ampX;
        y = ampY;
    }
    data_0217d7a4[layer].shakeX = x;
    data_0217d7a4[layer].shakeY = y;
}

/* 0x021bb1d8 */
void MapLayer_UpdateBlendPingPong(u16 duration, u16 counter, u16 startVal, u16 endVal) {
    u16 t;
    u16 val;

    if (startVal == endVal) {
        data_ov000_02200360[0x20] = startVal;
        data_ov000_02200360[0x1F] = data_ov000_02200360[0x20];
        return;
    }

    t = HW_DivMod(counter, duration + 1);
    if ((data_02184660.frameCounter / duration) & 1) {
        val = Math_LerpAlt(startVal, endVal, t, duration);
    } else {
        val = Math_LerpAlt(endVal, startVal, t, duration);
    }
    data_ov000_02200360[0x20] = val;
    data_ov000_02200360[0x1F] = data_ov000_02200360[0x20];
}

/* 0x021bb160 */
void MapLayerBankA_StartDirectionalScroll(u16 layer, u16 angle, u16 speedIdx, u16 mult) {
    BgLayerAnim *anim = &data_0217d6fc[layer];

    if (anim->scrollTimer == 0) {
        u8 dur = data_ov000_021f84b0[speedIdx];
        u8 step = data_ov000_021f84a8[speedIdx];
        s16 dx;
        s16 dy;

        anim->scrollTimer = dur * mult;
        func_ov000_021cdb90(angle, &dx, &dy);
        anim->velX = dx * step;
        anim->velY = dy * step;
    }
}

/* 0x021bb0e8 */
void MapLayerBankB_StartDirectionalScroll(u16 layer, u16 angle, u16 speedIdx, u16 mult) {
    BgLayerAnim *anim = &data_0217d7a4[layer];

    if (anim->scrollTimer == 0) {
        u8 dur = data_ov000_021f84a0[speedIdx];
        u8 step = data_ov000_021f84c0[speedIdx];
        s16 dx;
        s16 dy;

        anim->scrollTimer = dur * mult;
        func_ov000_021cdb90(angle, &dx, &dy);
        anim->velX = dx * step;
        anim->velY = dy * step;
    }
}

/* 0x021baf90 */
void MapLayerBankA_StartScrollInterpAbs(u16 layer, u16 duration, Ov000PosPair *targetPos) {
    MapSlotInfo *slot = &data_02153670[layer];
    BgLayerAnim *anim = &data_0217d6fc[layer];
    Ov000PosPair curPos;
    u16 dim;
    u16 div;

    if (slot->dims.bits.wrapX == 1 || slot->dims.bits.wrapY == 1 ||
        slot->dims.bits.wrapX == 3 || slot->dims.bits.wrapY == 3) {
        return;
    }

    MapLayerBankA_GetScrollPos(layer, &curPos);
    if (data_02153660.flags_0C.bits.bit0) {
        dim = MapSlotBankA_GetPixelWidth(layer);
        div = HW_Div(curPos.x, dim);
        targetPos->x = dim * div + targetPos->x;
    }
    if (data_02153660.flags_0C.bits.bit1) {
        dim = MapSlotBankA_GetPixelHeight(layer);
        div = HW_Div(curPos.y, dim);
        targetPos->y = dim * div + targetPos->y;
    }
    if (duration == 0) {
        duration++;
    }

    anim->flags_36.bits.bit3 = 1;
    anim->scrollTimer = duration;
    anim->interpCounter = 0;
    anim->targetX = targetPos->x << 4;
    anim->targetY = targetPos->y << 4;
    anim->startX = anim->x;
    anim->startY = anim->y;
}

/* 0x021bae38 */
void MapLayerBankB_StartScrollInterpAbs(u16 layer, u16 duration, Ov000PosPair *targetPos) {
    MapSlotInfo *slot = &data_02153684[layer];
    BgLayerAnim *anim = &data_0217d7a4[layer];
    Ov000PosPair curPos;
    u16 dim;
    u16 div;

    if (slot->dims.bits.wrapX == 1 || slot->dims.bits.wrapY == 1 ||
        slot->dims.bits.wrapX == 3 || slot->dims.bits.wrapY == 3) {
        return;
    }

    MapLayerBankB_GetScrollPos(layer, &curPos);
    if (data_02153660.flags_20.bits.bit0) {
        dim = MapSlotBankB_GetPixelWidth(layer);
        div = HW_Div(curPos.x, dim);
        targetPos->x = dim * div + targetPos->x;
    }
    if (data_02153660.flags_20.bits.bit1) {
        dim = MapSlotBankB_GetPixelHeight(layer);
        div = HW_Div(curPos.y, dim);
        targetPos->y = dim * div + targetPos->y;
    }
    if (duration == 0) {
        duration++;
    }

    anim->flags_36.bits.bit3 = 1;
    anim->scrollTimer = duration;
    anim->interpCounter = 0;
    anim->targetX = targetPos->x << 4;
    anim->targetY = targetPos->y << 4;
    anim->startX = anim->x;
    anim->startY = anim->y;
}

/* 0x021bad38 */
void MapLayerBankA_StartScrollInterpRel(u16 layer, u16 duration, Ov000PosPair *deltaPos) {
    BgLayerAnim *anim = &data_0217d6fc[layer];

    if (duration == 0) {
        Ov000PosPair pos;

        MapLayerBankA_GetScrollPos(layer, &pos);
        pos.x += deltaPos->x;
        pos.y += deltaPos->y;
        MapLayerBankA_SetScrollClamped(layer, &pos);
        func_ov000_021ab6b8();
    }

    anim->flags_36.bits.bit4 = 1;
    anim->interpTimer = duration;
    anim->interpCounter = 0;
    if (anim->flags_36.bits.bit3) {
        anim->interpStartX = 0;
        anim->interpStartY = 0;
        anim->interpTargetX = deltaPos->x << 4;
        anim->interpTargetY = deltaPos->y << 4;
    } else {
        anim->interpStartX = anim->x;
        anim->interpStartY = anim->y;
        anim->interpTargetX = deltaPos->x << 4;
        anim->interpTargetY = deltaPos->y << 4;
        anim->interpTargetX += anim->x;
        anim->interpTargetY += anim->y;
    }
}

/* 0x021bac38 */
void MapLayerBankB_StartScrollInterpRel(u16 layer, u16 duration, Ov000PosPair *deltaPos) {
    BgLayerAnim *anim = &data_0217d7a4[layer];

    if (duration == 0) {
        Ov000PosPair pos;

        MapLayerBankB_GetScrollPos(layer, &pos);
        pos.x += deltaPos->x;
        pos.y += deltaPos->y;
        MapLayerBankB_SetScrollClamped(layer, &pos);
        func_ov000_021ab56c();
    }

    anim->flags_36.bits.bit4 = 1;
    anim->interpTimer = duration;
    anim->interpCounter = 0;
    if (anim->flags_36.bits.bit3) {
        anim->interpStartX = 0;
        anim->interpStartY = 0;
        anim->interpTargetX = deltaPos->x << 4;
        anim->interpTargetY = deltaPos->y << 4;
    } else {
        anim->interpStartX = anim->x;
        anim->interpStartY = anim->y;
        anim->interpTargetX = deltaPos->x << 4;
        anim->interpTargetY = deltaPos->y << 4;
        anim->interpTargetX += anim->x;
        anim->interpTargetY += anim->y;
    }
}

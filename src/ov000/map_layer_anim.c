/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "field_dialog.h"
#include "gfx.h"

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

extern BgLayerAnim g_BgLayerBankA[3];
extern BgLayerAnim g_BgLayerBankB[3];
extern Ov000FrameCounterState g_GameFrameState;
extern vu16 g_FieldHdmaWork[];
extern u8 data_ov000_021f84a0[];
extern u8 data_ov000_021f84a8[];
extern u8 data_ov000_021f84b0[];
extern u8 data_ov000_021f84c0[];

extern u16 MapSlotBankA_GetPixelWidth(u16 slot);
extern u16 MapSlotBankA_GetPixelHeight(u16 slot);
extern u16 MapSlotBankB_GetPixelWidth(u16 slot);
extern u16 MapSlotBankB_GetPixelHeight(u16 slot);

extern void func_ov000_021ab56c(void);
extern void func_ov000_021ab6b8(void);
extern void MapLayerBankB_GetScrollPos(u16 layer, Vec2s *outPos);
extern void MapLayerBankA_GetScrollPos(u16 layer, Vec2s *outPos);
extern void MapLayerBankB_SetScrollClamped(u16 layer, Vec2s *pos);
extern void MapLayerBankA_SetScrollClamped(u16 layer, Vec2s *pos);
extern void Field_DirGetDelta(u16 angle, s16 *outX, s16 *outY);

void MapLayerBankA_SetShakeOffset(u16 layer, u16 period, u16 ampX, u16 ampY);
void MapLayerBankB_SetShakeOffset(u16 layer, u16 period, u16 ampX, u16 ampY);

/* 0x021bb3d8 */
void MapLayerBankA_SetAllShakeOffsets(u16 period, u16 ampX, u16 ampY) {
    u16 i = 0;

    do {
        if (i != 0 || g_FieldGfxState.flags_08.bits.bit26) {
            MapLayerBankA_SetShakeOffset(i, period, ampX, ampY);
        }
    } while (++i < 3);
}

/* 0x021bb378 */
void MapLayerBankB_SetAllShakeOffsets(u16 period, u16 ampX, u16 ampY) {
    u16 i = 0;

    do {
        if (i != 0 || g_FieldGfxState.flags_1C.bits.bit26) {
            MapLayerBankB_SetShakeOffset(i, period, ampX, ampY);
        }
    } while (++i < 3);
}

/* 0x021bb304 */
void MapLayerBankA_SetShakeOffset(u16 layer, u16 period, u16 ampX, u16 ampY) {
    s16 x;
    s16 y;

    if (((g_GameFrameState.frameCounter / period) & 1) == 0) {
        x = -ampX;
        y = -ampY;
    } else {
        x = ampX;
        y = ampY;
    }
    g_BgLayerBankA[layer].shakeX = x;
    g_BgLayerBankA[layer].shakeY = y;
}

/* 0x021bb290 */
void MapLayerBankB_SetShakeOffset(u16 layer, u16 period, u16 ampX, u16 ampY) {
    s16 x;
    s16 y;

    if (((g_GameFrameState.frameCounter / period) & 1) == 0) {
        x = -ampX;
        y = -ampY;
    } else {
        x = ampX;
        y = ampY;
    }
    g_BgLayerBankB[layer].shakeX = x;
    g_BgLayerBankB[layer].shakeY = y;
}

/* 0x021bb1d8 */
void MapLayer_UpdateBlendPingPong(u16 duration, u16 counter, u16 startVal, u16 endVal) {
    u16 t;
    u16 val;

    if (startVal == endVal) {
        g_FieldHdmaWork[0x20] = startVal;
        g_FieldHdmaWork[0x1F] = g_FieldHdmaWork[0x20];
        return;
    }

    t = HW_DivMod(counter, duration + 1);
    if ((g_GameFrameState.frameCounter / duration) & 1) {
        val = Math_LerpAlt(startVal, endVal, t, duration);
    } else {
        val = Math_LerpAlt(endVal, startVal, t, duration);
    }
    g_FieldHdmaWork[0x20] = val;
    g_FieldHdmaWork[0x1F] = g_FieldHdmaWork[0x20];
}

/* 0x021bb160 */
void MapLayerBankA_StartDirectionalScroll(u16 layer, u16 angle, u16 speedIdx, u16 mult) {
    BgLayerAnim *anim = &g_BgLayerBankA[layer];

    if (anim->scrollTimer == 0) {
        u8 dur = data_ov000_021f84b0[speedIdx];
        u8 step = data_ov000_021f84a8[speedIdx];
        s16 dx;
        s16 dy;

        anim->scrollTimer = dur * mult;
        Field_DirGetDelta(angle, &dx, &dy);
        anim->velX = dx * step;
        anim->velY = dy * step;
    }
}

/* 0x021bb0e8 */
void MapLayerBankB_StartDirectionalScroll(u16 layer, u16 angle, u16 speedIdx, u16 mult) {
    BgLayerAnim *anim = &g_BgLayerBankB[layer];

    if (anim->scrollTimer == 0) {
        u8 dur = data_ov000_021f84a0[speedIdx];
        u8 step = data_ov000_021f84c0[speedIdx];
        s16 dx;
        s16 dy;

        anim->scrollTimer = dur * mult;
        Field_DirGetDelta(angle, &dx, &dy);
        anim->velX = dx * step;
        anim->velY = dy * step;
    }
}

/* 0x021baf90 */
void MapLayerBankA_StartScrollInterpAbs(u16 layer, u16 duration, Vec2s *targetPos) {
    MapSlotInfo *slot = &g_MapSlotBankA[layer];
    BgLayerAnim *anim = &g_BgLayerBankA[layer];
    Vec2s curPos;
    u16 dim;
    u16 div;

    if (slot->dims.bits.scrollModeX == 1 || slot->dims.bits.scrollModeY == 1 ||
        slot->dims.bits.scrollModeX == 3 || slot->dims.bits.scrollModeY == 3) {
        return;
    }

    MapLayerBankA_GetScrollPos(layer, &curPos);
    if (g_FieldGfxState.flags_0C.bits.bit0) {
        dim = MapSlotBankA_GetPixelWidth(layer);
        div = HW_Div(curPos.x, dim);
        targetPos->x = dim * div + targetPos->x;
    }
    if (g_FieldGfxState.flags_0C.bits.bit1) {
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
void MapLayerBankB_StartScrollInterpAbs(u16 layer, u16 duration, Vec2s *targetPos) {
    MapSlotInfo *slot = &g_MapSlotBankB[layer];
    BgLayerAnim *anim = &g_BgLayerBankB[layer];
    Vec2s curPos;
    u16 dim;
    u16 div;

    if (slot->dims.bits.scrollModeX == 1 || slot->dims.bits.scrollModeY == 1 ||
        slot->dims.bits.scrollModeX == 3 || slot->dims.bits.scrollModeY == 3) {
        return;
    }

    MapLayerBankB_GetScrollPos(layer, &curPos);
    if (g_FieldGfxState.flags_20.bits.bit0) {
        dim = MapSlotBankB_GetPixelWidth(layer);
        div = HW_Div(curPos.x, dim);
        targetPos->x = dim * div + targetPos->x;
    }
    if (g_FieldGfxState.flags_20.bits.bit1) {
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
void MapLayerBankA_StartScrollInterpRel(u16 layer, u16 duration, Vec2s *deltaPos) {
    BgLayerAnim *anim = &g_BgLayerBankA[layer];

    if (duration == 0) {
        Vec2s pos;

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
void MapLayerBankB_StartScrollInterpRel(u16 layer, u16 duration, Vec2s *deltaPos) {
    BgLayerAnim *anim = &g_BgLayerBankB[layer];

    if (duration == 0) {
        Vec2s pos;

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

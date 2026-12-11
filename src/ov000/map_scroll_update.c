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

typedef struct Ov000GfxState {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 mode : 4;
            u32 unk_4 : 20;
            u32 bits24_25 : 2;
            u32 bits26_27 : 2;
            u32 bit28 : 1;
            u32 bit29 : 1;
            u32 rest : 2;
        } bits;
    } flags_00;
    /* 0x04 */ u32 flags_04;
    /* 0x08 */ Ov000GfxBlendBits flags_08;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ Ov000GfxBlendBits flags_1C;
} Ov000GfxState;

typedef struct MapSlotInfo {
    /* 0x00 */ union {
        u16 raw;
        struct {
            u16 pagesXMinus1 : 3;
            u16 pagesYMinus1 : 3;
            u16 modeX : 3;
            u16 modeY : 3;
            u16 rest : 4;
        } bits;
    } dims;
    /* 0x02 */ s8 speedX;
    /* 0x03 */ s8 speedY;
} MapSlotInfo;

typedef struct BgScrollLayer {
    /* 0x00 */ s16 tileX;
    /* 0x02 */ s16 tileY;
    /* 0x04 */ Vec2s pos;
    /* 0x08 */ s16 tileOffsetX;
    /* 0x0A */ s16 tileOffsetY;
    /* 0x0C */ u8 unk_0C[0x0C];
    /* 0x18 */ u16 lerpDurationX;
    /* 0x1A */ u16 lerpDurationY;
    /* 0x1C */ s16 stepX;
    /* 0x1E */ s16 stepY;
    /* 0x20 */ Vec2s lerpEnd;
    /* 0x24 */ Vec2s lerpStart;
    /* 0x28 */ Vec2s shakeEnd;
    /* 0x2C */ Vec2s shakeStart;
    /* 0x30 */ u16 lerpTimerX;
    /* 0x32 */ u16 lerpTimerY;
    /* 0x34 */ s16 deltaY;
    /* 0x36 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 bit4 : 1;
        u16 bit5 : 1;
        u16 bit6 : 1;
        u16 rest : 9;
    } flags_36;
} BgScrollLayer;

typedef struct Ov000Unk217F660 {
    /* 0x000 */ u8 unk_00[0xF8];
    /* 0x0F8 */ s16 unk_F8;
    /* 0x0FA */ s16 unk_FA;
    /* 0x0FC */ s16 unk_FC;
    /* 0x0FE */ s16 unk_FE;
    /* 0x100 */ u8 unk_100[0x2C];
    /* 0x12C */ struct {
        u32 bit0 : 1;
        u32 bits1_4 : 4;
        u32 bit5 : 1;
        u32 bit6 : 1;
        u32 bits7_10 : 4;
        u32 bit11 : 1;
        u32 rest : 20;
    } flags_12C;
} Ov000Unk217F660;

typedef struct Ov000Unk2209A60 {
    /* 0x00 */ u8 unk_00[0xC6];
    /* 0xC6 */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_C6;
} Ov000Unk2209A60;

typedef struct Ov000Unk2209B60 {
    /* 0x00 */ u8 unk_00[0x4C];
    /* 0x4C */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_4C;
} Ov000Unk2209B60;

extern Ov000GfxState data_02153660;
extern MapSlotInfo data_02153670[];
extern MapSlotInfo data_02153684[];
extern BgScrollLayer data_0217d6fc[];
extern BgScrollLayer data_0217d7a4[];
extern Ov000Unk217F660 data_0217f660;
extern s32 data_ov000_021ff33c;
extern Ov000Unk2209A60 data_ov000_02209a60;
extern Ov000Unk2209B60 data_ov000_02209b60;

extern void Math_LerpVec2(const Vec2s *a, const Vec2s *b, Vec2s *out, s32 t, s32 tMax);
extern u16 MapSlotBankA_GetPixelWidth(u16 slot);
extern u16 MapSlotBankA_GetPixelHeight(u16 slot);
extern u16 MapSlotBankB_GetPixelWidth(u16 slot);
extern u16 MapSlotBankB_GetPixelHeight(u16 slot);
extern s32 func_ov000_021b81d8(s32 coord, s32 layer, s32 tileMode);
extern s32 func_ov000_021b82b0(s32 coord, s32 layer, s32 tileMode);
extern s32 func_ov000_021b8388(s32 coord, s32 layer, s32 tileMode);
extern s32 func_ov000_021b8460(s32 coord, s32 layer, s32 tileMode);
extern void func_ov000_021aa81c(u16 layer, u16 tileX, u16 tileY, s32 dir);
extern void func_ov000_021aa4bc(u16 layer, u16 tileX, u16 tileY, s32 dir);

void MapScroll_UpdateAllLayers(void);
void MapScroll_UpdateLayerPosition(MapSlotInfo *slot, BgScrollLayer *layer, u16 layerIdx, s32 bank);
void MapScroll_StepLayerTilesAndTimers(BgScrollLayer *layer, u16 layerIdx, s32 bank);
s32 MapScroll_CalcAxisDelta(s32 mode, s32 speed, s32 axis, s32 offset, s16 step, s32 bank);
s32 MapScroll_CalcMode3Delta(s32 speed, s32 axis, s32 offset, s32 step);

/* 0x021bbd20 */
void MapScroll_UpdateAllLayers(void) {
    MapSlotInfo *slotA = data_02153670;
    MapSlotInfo *slotB = data_02153684;
    BgScrollLayer *layerA = data_0217d6fc;
    BgScrollLayer *layerB = data_0217d7a4;
    u16 i = 0;

    do {
        layerA->flags_36.bit5 = 0;
        layerA->flags_36.bit6 = 0;
        layerB->flags_36.bit5 = 0;
        layerB->flags_36.bit6 = 0;
        if (i != 0 || data_02153660.flags_08.bits.bit26) {
            data_0217f660.flags_12C.bit11 = 0;
            MapScroll_UpdateLayerPosition(slotA, layerA, i, 0);
            MapScroll_StepLayerTilesAndTimers(layerA, i, 0);
        }
        if (data_0217f660.flags_12C.bit0 && (i != 0 || data_02153660.flags_1C.bits.bit26)) {
            data_0217f660.flags_12C.bit11 = 1;
            MapScroll_UpdateLayerPosition(slotB, layerB, i, 1);
            MapScroll_StepLayerTilesAndTimers(layerB, i, 1);
            data_0217f660.flags_12C.bit11 = 0;
        }
        i++;
        slotA++;
        slotB++;
        layerA++;
        layerB++;
    } while (i < 3);

    data_0217f660.unk_F8 = 0;
    data_0217f660.unk_FA = 0;
    data_0217f660.unk_FC = 0;
    data_0217f660.unk_FE = 0;
}

/* 0x021bb818 */
void MapScroll_UpdateLayerPosition(MapSlotInfo *slot, BgScrollLayer *layer, u16 layerIdx, s32 bank) {
    u32 width;
    u32 height;
    s32 oldX;
    s32 oldY;
    s32 dx;
    s32 dy;
    s16 deltaX;
    s16 deltaY;
    Vec2s tmp;

    if (data_ov000_02209a60.flags_C6.bit0) {
        return;
    }
    if (data_ov000_02209b60.flags_4C.bit0) {
        return;
    }

    if (bank != 0) {
        width = MapSlotBankB_GetPixelWidth(layerIdx);
        height = MapSlotBankB_GetPixelHeight(layerIdx);
    } else {
        width = MapSlotBankA_GetPixelWidth(layerIdx);
        height = MapSlotBankA_GetPixelHeight(layerIdx);
    }

    oldX = layer->pos.x;
    oldY = layer->pos.y;

    if (layer->flags_36.bit3) {
        Math_LerpVec2(&layer->lerpStart, &layer->lerpEnd, &layer->pos, layer->lerpTimerX, layer->lerpDurationX);
    } else {
        if (bank != 0 && data_02153660.flags_00.bits.bits24_25 == 2) {
            dx = MapScroll_CalcAxisDelta(slot->dims.bits.modeX, slot->speedX, 0, data_0217f660.unk_FC, layer->stepX, bank);
            dy = MapScroll_CalcAxisDelta(slot->dims.bits.modeY, slot->speedY, 1, data_0217f660.unk_FE, layer->stepY, bank);
        } else {
            dx = MapScroll_CalcAxisDelta(slot->dims.bits.modeX, slot->speedX, 0, data_0217f660.unk_F8, layer->stepX, bank);
            dy = MapScroll_CalcAxisDelta(slot->dims.bits.modeY, slot->speedY, 1, data_0217f660.unk_FA, layer->stepY, bank);
        }
        layer->pos.x += dx;
        layer->pos.y += dy;
    }

    if (layer->flags_36.bit4) {
        if (layer->flags_36.bit3) {
            Math_LerpVec2(&layer->shakeStart, &layer->shakeEnd, &tmp, layer->lerpTimerY, layer->lerpDurationY);
            layer->pos.x += tmp.x;
            layer->pos.y += tmp.y;
        } else {
            Math_LerpVec2(&layer->shakeStart, &layer->shakeEnd, &layer->pos, layer->lerpTimerY, layer->lerpDurationY);
        }
    }

    if (slot->dims.bits.modeX != 3 && !layer->flags_36.bit4) {
        if (bank != 0) {
            layer->pos.x = func_ov000_021b82b0(layer->pos.x, (s16)layerIdx, 1);
        } else {
            layer->pos.x = func_ov000_021b8460(layer->pos.x, (s16)layerIdx, 1);
        }
        if (data_ov000_021ff33c != 0) {
            if (dx < 0) {
                deltaX = -(s16)((width - (layer->pos.x >> 4)) + (oldX >> 4));
            } else {
                deltaX = (width - (oldX >> 4)) + (layer->pos.x >> 4);
            }
        } else {
            deltaX = (layer->pos.x >> 4) - (oldX >> 4);
        }
    } else {
        if (width > 0x100 && oldX < 0 && layer->pos.x > 0) {
            deltaX = (-layer->pos.x >> 4) - (oldX >> 4);
        } else if (width > 0x100 && oldX > 0 && layer->pos.x < 0) {
            deltaX = (layer->pos.x >> 4) - (-oldX >> 4);
        } else {
            deltaX = (layer->pos.x >> 4) - (oldX >> 4);
        }
    }

    if (slot->dims.bits.modeY != 3 && !layer->flags_36.bit4) {
        if (bank != 0) {
            layer->pos.y = func_ov000_021b81d8(layer->pos.y, (s16)layerIdx, 1);
        } else {
            layer->pos.y = func_ov000_021b8388(layer->pos.y, (s16)layerIdx, 1);
        }
        if (data_ov000_021ff33c != 0) {
            if (dy < 0) {
                deltaY = -(s16)((height - (layer->pos.y >> 4)) + (oldY >> 4));
            } else {
                deltaY = (height - (oldY >> 4)) + (layer->pos.y >> 4);
            }
        } else {
            deltaY = (layer->pos.y >> 4) - (oldY >> 4);
        }
    } else {
        if (height > 0xC0 && oldY < 0 && layer->pos.y > 0) {
            deltaY = (-layer->pos.y >> 4) - (oldY >> 4);
        } else if (height > 0xC0 && oldY > 0 && layer->pos.y < 0) {
            deltaY = (layer->pos.y >> 4) - (-oldY >> 4);
        } else {
            deltaY = (layer->pos.y >> 4) - (oldY >> 4);
        }
    }

    layer->tileOffsetX += deltaX;
    layer->tileOffsetY += deltaY;
    layer->deltaY = deltaY;
}

/* 0x021bb570 */
void MapScroll_StepLayerTilesAndTimers(BgScrollLayer *layer, u16 layerIdx, s32 bank) {
    u16 tilesX;
    u16 tilesY;

    if (bank != 0) {
        tilesX = MapSlotBankB_GetPixelWidth(layerIdx) >> 4;
        tilesY = MapSlotBankB_GetPixelHeight(layerIdx) >> 4;
    } else {
        tilesX = MapSlotBankA_GetPixelWidth(layerIdx) >> 4;
        tilesY = MapSlotBankA_GetPixelHeight(layerIdx) >> 4;
    }

    if (layer->tileOffsetY < 0) {
        if (layer->tileY == 0) {
            layer->tileY = tilesY - 1;
        } else {
            layer->tileY--;
        }
        if (bank != 0) {
            func_ov000_021aa4bc(layerIdx, layer->tileX, layer->tileY, 5);
        } else {
            func_ov000_021aa81c(layerIdx, layer->tileX, layer->tileY, 5);
        }
    } else if (layer->tileOffsetY >= 16) {
        if (layer->tileY == tilesY - 1) {
            layer->tileY = 0;
        } else {
            layer->tileY++;
        }
        if (bank != 0) {
            func_ov000_021aa4bc(layerIdx, layer->tileX, layer->tileY, 1);
        } else {
            func_ov000_021aa81c(layerIdx, layer->tileX, layer->tileY, 1);
        }
    }

    if (layer->tileOffsetX < 0) {
        if (layer->tileX == 0) {
            layer->tileX = tilesX - 1;
        } else {
            layer->tileX--;
        }
        if (bank != 0) {
            func_ov000_021aa4bc(layerIdx, layer->tileX, layer->tileY, 3);
        } else {
            func_ov000_021aa81c(layerIdx, layer->tileX, layer->tileY, 3);
        }
    } else if (layer->tileOffsetX >= 16) {
        if (layer->tileX == tilesX - 1) {
            layer->tileX = 0;
        } else {
            layer->tileX++;
        }
        if (bank != 0) {
            func_ov000_021aa4bc(layerIdx, layer->tileX, layer->tileY, 7);
        } else {
            func_ov000_021aa81c(layerIdx, layer->tileX, layer->tileY, 7);
        }
    }

    if (!layer->flags_36.bit5) {
        layer->tileOffsetX &= 0xF;
    }
    if (!layer->flags_36.bit6) {
        layer->tileOffsetY &= 0xF;
    }

    if (layer->flags_36.bit3) {
        layer->lerpTimerX++;
        if (layer->lerpTimerX > layer->lerpDurationX) {
            layer->flags_36.bit3 = 0;
            layer->lerpDurationX = 0;
        }
    } else if (layer->lerpDurationX != 0) {
        layer->lerpDurationX--;
        if (layer->lerpDurationX == 0) {
            layer->stepX = 0;
            layer->stepY = 0;
        }
    }

    if (layer->flags_36.bit4) {
        layer->lerpTimerY++;
        if (layer->lerpTimerY > layer->lerpDurationY) {
            layer->flags_36.bit4 = 0;
            layer->lerpDurationY = 0;
        }
    }
}

/* 0x021bb4b8 */
s32 MapScroll_CalcAxisDelta(s32 mode, s32 speed, s32 axis, s32 offset, s16 step, s32 bank) {
    s32 result = 0;

    switch (mode) {
    case 0:
        result = (s16)(offset + step);
        break;
    case 1:
        break;
    case 2:
        result = (s16)((speed * (offset + step)) >> 4);
        break;
    case 3:
        if (bank != 0) {
            if (data_0217f660.flags_12C.bit6) {
                speed = 0;
            }
        } else {
            if (data_0217f660.flags_12C.bit5) {
                speed = 0;
            }
        }
        return MapScroll_CalcMode3Delta(speed, axis, offset, step);
    }
    return result;
}

/* 0x021bb438 */
s32 MapScroll_CalcMode3Delta(s32 speed, s32 axis, s32 offset, s32 step) {
    s32 delta = (s16)(offset + step);
    s32 result;

    if (delta == 0) {
        result = speed;
    } else {
        result = delta;
        if (axis == 0) {
            if (offset < 0) {
                result = (s16)(delta + (speed + 0x10));
            } else if (offset > 0) {
                result = (s16)(delta + (speed - 0x10));
            }
        } else {
            if (offset < 0) {
                result = (s16)(delta + (speed + 0x10));
            } else if (offset > 0) {
                result = (s16)(delta + (speed - 0x10));
            }
        }
    }
    return result;
}

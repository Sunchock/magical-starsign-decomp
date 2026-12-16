#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000CollisionLayerState {
    /* 0x00 */ u8 unk_00[0x90];
    /* 0x90 */ u32 *unk_90;
    /* 0x94 */ u32 *unk_94;
} Ov000CollisionLayerState;

typedef struct Ov000TriggerLayerState {
    /* 0x00 */ u8 unk_00[0x98];
    /* 0x98 */ u16 *unk_98;
} Ov000TriggerLayerState;

typedef struct Ov000CollisionTile {
    u32 unk_0_18 : 19;
    u32 bits19_21 : 3;
    u32 bits22_24 : 3;
    u32 unk_25_28 : 4;
    u32 bit29 : 1;
    u32 unk_30_31 : 2;
} Ov000CollisionTile;

typedef struct Ov000Actor {
    /* 0x00 */ u8 unk_00[0xA8];
    /* 0xA8 */ struct {
        u32 unk_0_27 : 28;
        u32 bits28_29 : 2;
        u32 unk_30_31 : 2;
    } flags_A8;
} Ov000Actor;

extern u16 *data_02153698[];
extern u16 *data_021536a4[];
extern Ov000CollisionLayerState data_0215f660;
extern u16 *data_0215f6b8[];
extern u16 *data_0215f6c4[];
extern Ov000TriggerLayerState data_02177660;
extern u16 data_ov000_021ff32c;
extern u16 data_ov000_021ff330;
extern u16 data_ov000_021ff334;
extern u32 data_ov000_021ff338;

extern void *MapTrigger_FindEventAtPoint(u16 arg0, u16 x, u16 y, u16 *outIdx);
extern u16 Field_GetLightDarkPhase(void);
extern u16 func_ov000_021b8538(void);
extern u16 func_ov000_021b8560(void);
extern s32 MapSlotBankB_GetPixelHeight(s32 layer);
extern s32 MapSlotBankB_GetPixelWidth(s32 layer);
extern s32 MapSlotBankA_GetPixelHeight(s32 layer);
extern s32 MapSlotBankA_GetPixelWidth(s32 layer);

u16 *Map_GetBgMetatilePtr(s32 layer, s32 x, s32 y);
u16 *Map_GetBgSubTilePtr(s32 layer, s32 x, s32 y);
u32 *Map_GetCollisionTilePtr(s32 x, s32 y);
u16 *Map_GetTriggerTilePtr(s32 x, s32 y);
BOOL Map_TestCollisionFlags(u16 unused, u32 mask, const Vec2s *pos);
BOOL Map_CheckDirectionalMove(u16 unused, const Vec2s *pos, const Vec2s *delta);
u16 Map_GetTileSlopeDir(u16 unused, const Vec2s *pos);
u16 func_ov000_021b77fc(u16 unused, const Vec2s *pos);
u32 func_ov000_021b77a0(u16 unused, const Vec2s *pos);
BOOL func_ov000_021b777c(Ov000Actor *actor, u32 unused, const Vec2s *pos);
BOOL Map_CheckActorBlocked(Ov000Actor *actor, u32 unused, const Vec2s *pos);

/* Reverse emission order for mwccarm 1.2/sp4 */

u16 Map_GetEffectiveLightDarkPhase(void) {
    if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
        return Field_GetLightDarkPhase();
    }
    if (g_FieldMapState.mapId == 0x1F) {
        return Field_GetLightDarkPhase();
    }
    return 0;
}

BOOL Map_CheckSpecialPhaseUnlock(s32 arg0) {
    switch (g_FieldMapState.mapId) {
    case 0x96:
        if (arg0 == 2) {
            if (g_FieldCtrlState.flags_12C.bits.bit12) {
                return TRUE;
            }
            if (StoryFlag_Get(0x467) != 0) {
                g_FieldCtrlState.flags_12C.bits.bit12 = 1;
                return TRUE;
            }
        }
        break;
    case 0x9D:
        if (arg0 == 2) {
            if (g_FieldCtrlState.flags_12C.bits.bit12) {
                return TRUE;
            }
            if (StoryFlag_Get(0x466) != 0) {
                g_FieldCtrlState.flags_12C.bits.bit12 = 1;
                return TRUE;
            }
        }
        break;
    }
    return FALSE;
}

u16 *Map_GetBgMetatilePtr(s32 layer, s32 x, s32 y) {
    u16 width;
    u16 height;
    u16 *base;

    if (g_FieldCtrlState.flags_12C.bits.bit11) {
        width = MapSlotBankB_GetPixelWidth(layer) >> 4;
        height = MapSlotBankB_GetPixelHeight(layer) >> 4;
    } else {
        width = MapSlotBankA_GetPixelWidth(layer) >> 4;
        height = MapSlotBankA_GetPixelHeight(layer) >> 4;
    }

    if (x < 0 || x >= width || y < 0 || y >= height) {
        return &data_ov000_021ff334;
    }

    if (g_FieldCtrlState.flags_12C.bits.bit11) {
        if (g_FieldGfxState.flags_00.bits.bits24_25 == 2) {
            base = data_021536a4[layer];
        } else {
            base = data_02153698[layer];
        }
    } else {
        base = data_02153698[layer];
    }

    if (base == NULL) {
        return &data_ov000_021ff334;
    }
    return (u16 *)((u8 *)base + (width * (y * 2) + x * 2));
}

u16 *Map_GetBgSubTilePtr(s32 layer, s32 x, s32 y) {
    u16 width;
    u16 height;
    u16 *base;

    if (g_FieldCtrlState.flags_12C.bits.bit11) {
        width = MapSlotBankB_GetPixelWidth(layer) >> 3;
        height = MapSlotBankB_GetPixelHeight(layer) >> 3;
    } else {
        width = MapSlotBankA_GetPixelWidth(layer) >> 3;
        height = MapSlotBankA_GetPixelHeight(layer) >> 3;
    }

    if (x < 0 || x >= width || y < 0 || y >= height) {
        return &data_ov000_021ff32c;
    }

    if (g_FieldCtrlState.flags_12C.bits.bit11) {
        if (g_FieldGfxState.flags_00.bits.bits24_25 == 2) {
            base = data_0215f6c4[layer];
        } else {
            base = data_0215f6b8[layer];
        }
    } else {
        base = data_0215f6b8[layer];
    }

    if (base == NULL) {
        return &data_ov000_021ff32c;
    }
    return (u16 *)((u8 *)base + (width * (y * 2) + x * 2));
}

u32 *Map_GetCollisionTilePtr(s32 x, s32 y) {
    u16 layer;
    u16 width;
    u16 height;
    u32 *base;

    if (g_FieldCtrlState.flags_12C.bits.bit11) {
        layer = func_ov000_021b8538();
        width = MapSlotBankB_GetPixelWidth(layer) >> 4;
        height = MapSlotBankB_GetPixelHeight(layer) >> 4;
    } else {
        layer = func_ov000_021b8560();
        width = MapSlotBankA_GetPixelWidth(layer) >> 4;
        height = MapSlotBankA_GetPixelHeight(layer) >> 4;
    }

    if (x < 0 || x >= width || y < 0 || y >= height) {
        return &data_ov000_021ff338;
    }

    if (g_FieldCtrlState.flags_12C.bits.bit11) {
        if (g_FieldGfxState.flags_00.bits.bits24_25 == 2) {
            base = data_0215f660.unk_94;
        } else {
            base = data_0215f660.unk_90;
        }
    } else {
        base = data_0215f660.unk_90;
    }

    return (u32 *)((u8 *)base + (width * (y * 4) + x * 4));
}

u16 *Map_GetTriggerTilePtr(s32 x, s32 y) {
    u16 layer;
    u16 width;
    u16 height;

    if (g_FieldCtrlState.flags_12C.bits.bit11) {
        layer = func_ov000_021b8538();
        width = MapSlotBankB_GetPixelWidth(layer) >> 4;
        height = MapSlotBankB_GetPixelHeight(layer) >> 4;
    } else {
        layer = func_ov000_021b8560();
        width = MapSlotBankA_GetPixelWidth(layer) >> 4;
        height = MapSlotBankA_GetPixelHeight(layer) >> 4;
    }

    if (x < 0 || x >= width || y < 0 || y >= height) {
        return &data_ov000_021ff330;
    }

    return (u16 *)((u8 *)data_02177660.unk_98 + (width * (y * 2) + x * 2));
}

BOOL Map_TestCollisionFlags(u16 unused, u32 mask, const Vec2s *pos) {
    (void)unused;
    if (g_FieldGfxState.flags_04.bits.bit0 & g_FieldGfxState.flags_04.bits.bit1) {
        u32 tile = *Map_GetCollisionTilePtr(pos->x >> 4, pos->y >> 4);
        return (tile & mask) != 0;
    }
    return FALSE;
}

BOOL Map_CheckDirectionalMove(u16 unused, const Vec2s *pos, const Vec2s *delta) {
    u16 dir = Map_GetTileSlopeDir(unused, pos);

    if (dir == 0) {
        return FALSE;
    }
    switch (dir) {
    case 1:
        if (delta->x == 0 && delta->y > 0) {
            return TRUE;
        }
        break;
    case 2:
        if (delta->x == 0 && delta->y < 0) {
            return TRUE;
        }
        break;
    case 3:
        if (delta->x > 0 && delta->y == 0) {
            return TRUE;
        }
        break;
    case 4:
        if (delta->x < 0 && delta->y == 0) {
            return TRUE;
        }
        break;
    }
    return FALSE;
}

u16 Map_GetTileSlopeDir(u16 unused, const Vec2s *pos) {
    (void)unused;
    if (!(g_FieldGfxState.flags_04.bits.bit0 & g_FieldGfxState.flags_04.bits.bit1)) {
        return 0;
    }
    return ((Ov000CollisionTile *)Map_GetCollisionTilePtr(pos->x >> 4, pos->y >> 4))->bits19_21;
}

u16 func_ov000_021b77fc(u16 unused, const Vec2s *pos) {
    Ov000CollisionTile *tile;
    u32 val;

    (void)unused;
    if (g_FieldGfxState.flags_04.bits.bit0 & g_FieldGfxState.flags_04.bits.bit1) {
        tile = (Ov000CollisionTile *)Map_GetCollisionTilePtr(pos->x >> 4, pos->y >> 4);
        if (tile->bits19_21 != 0) {
            val = tile->bits22_24;
            if (val == 0) {
                return 1;
            }
            return val << 1;
        }
    }
    return 1;
}

u32 func_ov000_021b77a0(u16 unused, const Vec2s *pos) {
    (void)unused;
    if (!(g_FieldGfxState.flags_04.bits.bit0 & g_FieldGfxState.flags_04.bits.bit1)) {
        return 0;
    }
    return ((Ov000CollisionTile *)Map_GetCollisionTilePtr(pos->x >> 4, pos->y >> 4))->bit29;
}

BOOL func_ov000_021b777c(Ov000Actor *actor, u32 unused, const Vec2s *pos) {
    (void)unused;
    return Map_TestCollisionFlags(actor->flags_A8.bits28_29, 9, pos);
}

BOOL Map_CheckActorBlocked(Ov000Actor *actor, u32 unused, const Vec2s *pos) {
    u16 outIdx;

    (void)unused;
    if (MapTrigger_FindEventAtPoint(actor->flags_A8.bits28_29, (u16)pos->x, (u16)pos->y, &outIdx) != NULL) {
        return TRUE;
    }
    return Map_TestCollisionFlags(actor->flags_A8.bits28_29, 5, pos);
}

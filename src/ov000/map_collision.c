#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000GfxState {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 mode : 4;
            u32 unk_4_23 : 20;
            u32 bits24_25 : 2;
            u32 unk_26_31 : 6;
        } bits;
    } flags_00;
    /* 0x04 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 rest : 14;
    } flags_04;
} Ov000GfxState;

typedef struct Ov000CollisionLayerState {
    /* 0x00 */ u8 unk_00[0x90];
    /* 0x90 */ u32 *unk_90;
    /* 0x94 */ u32 *unk_94;
} Ov000CollisionLayerState;

typedef struct Ov000TriggerLayerState {
    /* 0x00 */ u8 unk_00[0x98];
    /* 0x98 */ u16 *unk_98;
} Ov000TriggerLayerState;

typedef struct Ov000Unk217F660 {
    /* 0x000 */ u8 unk_00[0x12C];
    /* 0x12C */ union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 unk_1_10 : 10;
            u32 bit11 : 1;
            u32 bit12 : 1;
            u32 rest : 19;
        } bits;
    } flags_12C;
} Ov000Unk217F660;

typedef struct Ov000Unk217F760 {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u16 mapId;
} Ov000Unk217F760;

typedef struct Ov000CollisionTile {
    u32 unk_0_18 : 19;
    u32 bits19_21 : 3;
    u32 bits22_24 : 3;
    u32 unk_25_28 : 4;
    u32 bit29 : 1;
    u32 unk_30_31 : 2;
} Ov000CollisionTile;

typedef struct Ov000PosPair {
    s16 x;
    s16 y;
} Ov000PosPair;

typedef struct Ov000Actor {
    /* 0x00 */ u8 unk_00[0xA8];
    /* 0xA8 */ struct {
        u32 unk_0_27 : 28;
        u32 bits28_29 : 2;
        u32 unk_30_31 : 2;
    } flags_A8;
} Ov000Actor;

extern Ov000GfxState data_02153660;
extern u16 *data_02153698[];
extern u16 *data_021536a4[];
extern Ov000CollisionLayerState data_0215f660;
extern u16 *data_0215f6b8[];
extern u16 *data_0215f6c4[];
extern Ov000TriggerLayerState data_02177660;
extern Ov000Unk217F660 data_0217f660;
extern Ov000Unk217F760 data_0217f760;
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
BOOL Map_TestCollisionFlags(u16 unused, u32 mask, const Ov000PosPair *pos);
BOOL Map_CheckDirectionalMove(u16 unused, const Ov000PosPair *pos, const Ov000PosPair *delta);
u16 Map_GetTileSlopeDir(u16 unused, const Ov000PosPair *pos);
u16 func_ov000_021b77fc(u16 unused, const Ov000PosPair *pos);
u32 func_ov000_021b77a0(u16 unused, const Ov000PosPair *pos);
BOOL func_ov000_021b777c(Ov000Actor *actor, u32 unused, const Ov000PosPair *pos);
BOOL Map_CheckActorBlocked(Ov000Actor *actor, u32 unused, const Ov000PosPair *pos);

/* Reverse emission order for mwccarm 1.2/sp4 */

u16 Map_GetEffectiveLightDarkPhase(void) {
    if (data_0217f660.flags_12C.bits.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
        return Field_GetLightDarkPhase();
    }
    if (data_0217f760.mapId == 0x1F) {
        return Field_GetLightDarkPhase();
    }
    return 0;
}

BOOL Map_CheckSpecialPhaseUnlock(s32 arg0) {
    switch (data_0217f760.mapId) {
    case 0x96:
        if (arg0 == 2) {
            if (data_0217f660.flags_12C.bits.bit12) {
                return TRUE;
            }
            if (StoryFlag_Get(0x467) != 0) {
                data_0217f660.flags_12C.bits.bit12 = 1;
                return TRUE;
            }
        }
        break;
    case 0x9D:
        if (arg0 == 2) {
            if (data_0217f660.flags_12C.bits.bit12) {
                return TRUE;
            }
            if (StoryFlag_Get(0x466) != 0) {
                data_0217f660.flags_12C.bits.bit12 = 1;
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

    if (data_0217f660.flags_12C.bits.bit11) {
        width = MapSlotBankB_GetPixelWidth(layer) >> 4;
        height = MapSlotBankB_GetPixelHeight(layer) >> 4;
    } else {
        width = MapSlotBankA_GetPixelWidth(layer) >> 4;
        height = MapSlotBankA_GetPixelHeight(layer) >> 4;
    }

    if (x < 0 || x >= width || y < 0 || y >= height) {
        return &data_ov000_021ff334;
    }

    if (data_0217f660.flags_12C.bits.bit11) {
        if (data_02153660.flags_00.bits.bits24_25 == 2) {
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

    if (data_0217f660.flags_12C.bits.bit11) {
        width = MapSlotBankB_GetPixelWidth(layer) >> 3;
        height = MapSlotBankB_GetPixelHeight(layer) >> 3;
    } else {
        width = MapSlotBankA_GetPixelWidth(layer) >> 3;
        height = MapSlotBankA_GetPixelHeight(layer) >> 3;
    }

    if (x < 0 || x >= width || y < 0 || y >= height) {
        return &data_ov000_021ff32c;
    }

    if (data_0217f660.flags_12C.bits.bit11) {
        if (data_02153660.flags_00.bits.bits24_25 == 2) {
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

    if (data_0217f660.flags_12C.bits.bit11) {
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

    if (data_0217f660.flags_12C.bits.bit11) {
        if (data_02153660.flags_00.bits.bits24_25 == 2) {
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

    if (data_0217f660.flags_12C.bits.bit11) {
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

BOOL Map_TestCollisionFlags(u16 unused, u32 mask, const Ov000PosPair *pos) {
    (void)unused;
    if (data_02153660.flags_04.bit0 & data_02153660.flags_04.bit1) {
        u32 tile = *Map_GetCollisionTilePtr(pos->x >> 4, pos->y >> 4);
        return (tile & mask) != 0;
    }
    return FALSE;
}

BOOL Map_CheckDirectionalMove(u16 unused, const Ov000PosPair *pos, const Ov000PosPair *delta) {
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

u16 Map_GetTileSlopeDir(u16 unused, const Ov000PosPair *pos) {
    (void)unused;
    if (!(data_02153660.flags_04.bit0 & data_02153660.flags_04.bit1)) {
        return 0;
    }
    return ((Ov000CollisionTile *)Map_GetCollisionTilePtr(pos->x >> 4, pos->y >> 4))->bits19_21;
}

u16 func_ov000_021b77fc(u16 unused, const Ov000PosPair *pos) {
    Ov000CollisionTile *tile;
    u32 val;

    (void)unused;
    if (data_02153660.flags_04.bit0 & data_02153660.flags_04.bit1) {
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

u32 func_ov000_021b77a0(u16 unused, const Ov000PosPair *pos) {
    (void)unused;
    if (!(data_02153660.flags_04.bit0 & data_02153660.flags_04.bit1)) {
        return 0;
    }
    return ((Ov000CollisionTile *)Map_GetCollisionTilePtr(pos->x >> 4, pos->y >> 4))->bit29;
}

BOOL func_ov000_021b777c(Ov000Actor *actor, u32 unused, const Ov000PosPair *pos) {
    (void)unused;
    return Map_TestCollisionFlags(actor->flags_A8.bits28_29, 9, pos);
}

BOOL Map_CheckActorBlocked(Ov000Actor *actor, u32 unused, const Ov000PosPair *pos) {
    u16 outIdx;

    (void)unused;
    if (MapTrigger_FindEventAtPoint(actor->flags_A8.bits28_29, (u16)pos->x, (u16)pos->y, &outIdx) != NULL) {
        return TRUE;
    }
    return Map_TestCollisionFlags(actor->flags_A8.bits28_29, 5, pos);
}

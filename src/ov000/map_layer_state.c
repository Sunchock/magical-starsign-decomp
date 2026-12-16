/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "field_dialog.h"
#include "gfx.h"

typedef struct BgLayerState {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u8 unk_08[0x08];
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u16 unk_16;
    /* 0x18 */ u8 unk_18[0x1E];
    /* 0x36 */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 bit1 : 1;
            u16 bit2 : 1;
            u16 rest : 13;
        } bits;
    } flags_36;
} BgLayerState;

typedef struct BgLayerFlagsEntry {
    /* 0x00 */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 bit1 : 1;
            u16 bit2 : 1;
            u16 rest : 13;
        } bits;
    } flags;
    /* 0x02 */ u8 unk_02[0x36];
} BgLayerFlagsEntry;

typedef struct BgLayerRect {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ u16 w;
    /* 0x06 */ u16 h;
} BgLayerRect;

extern BgLayerState g_BgLayerBankA[];
extern BgLayerFlagsEntry g_BgLayerBankAFlags[];
extern BgLayerState g_BgLayerBankB[];
extern BgLayerFlagsEntry g_BgLayerBankBFlags[];
extern Vec2s data_0217d872;
extern Vec2s data_0217d876;

extern void *func_ov000_021e8194(s32 index);
extern void func_ov000_021e7fcc(void *actor, Vec2s *outPos);

void MapLayerBankB_GetScrollPos(u16 layer, Vec2s *outPos);
void MapLayerBankA_GetScrollPos(u16 layer, Vec2s *outPos);
void MapLayerBankA_GetActiveScrollPos(Vec2s *outPos);
void MapSlotBankB_SetLayerScrollParams(s32 layer, s32 subSlot, u16 val, u8 byteVal);
void MapSlotBankA_SetLayerScrollParams(s32 layer, s32 subSlot, u16 val, u8 byteVal);

/* 0x021b8d3c */
void MapLayerBankA_SetEnabled(s32 layer, s32 enable) {
    if (enable != 0) {
        if (layer == 0) {
            if (g_FieldGfxState.flags_08.bits.bit26) {
                g_BgLayerBankAFlags[layer].flags.bits.bit0 = 1;
            }
        } else {
            g_BgLayerBankAFlags[layer].flags.bits.bit0 = 1;
        }
    } else {
        g_BgLayerBankAFlags[layer].flags.bits.bit0 = 0;
    }

    if (g_BgLayerBankAFlags[layer].flags.bits.bit0) {
        g_BgLayerBankAFlags[layer].flags.bits.bit1 = g_MapSlotBankA[layer].dims.bits.bit13;
        g_BgLayerBankAFlags[layer].flags.bits.bit2 = g_MapSlotBankA[layer].dims.bits.bit12;
    } else {
        g_BgLayerBankAFlags[layer].flags.bits.bit1 = 0;
        g_BgLayerBankAFlags[layer].flags.bits.bit2 = 0;
    }
}

/* 0x021b8c38 */
void MapLayerBankB_SetEnabled(s32 layer, s32 enable) {
    if (enable != 0) {
        if (layer == 0) {
            if (g_FieldGfxState.flags_1C.bits.bit26) {
                g_BgLayerBankBFlags[layer].flags.bits.bit0 = 1;
            }
        } else {
            g_BgLayerBankBFlags[layer].flags.bits.bit0 = 1;
        }
    } else {
        g_BgLayerBankBFlags[layer].flags.bits.bit0 = 0;
    }

    if (g_BgLayerBankBFlags[layer].flags.bits.bit0) {
        g_BgLayerBankBFlags[layer].flags.bits.bit1 = g_MapSlotBankB[layer].dims.bits.bit13;
        g_BgLayerBankBFlags[layer].flags.bits.bit2 = g_MapSlotBankB[layer].dims.bits.bit12;
    } else {
        g_BgLayerBankBFlags[layer].flags.bits.bit1 = 0;
        g_BgLayerBankBFlags[layer].flags.bits.bit2 = 0;
    }
}

/* 0x021b8bf0 */
void MapSlotBankA_SetAllLayerScrollParams(s32 subSlot, u16 val, u8 byteVal) {
    u16 i = 0;

    do {
        MapSlotBankA_SetLayerScrollParams(i, subSlot, val, byteVal);
        i++;
    } while (i < 3);
}

/* 0x021b8ba8 */
void MapSlotBankB_SetAllLayerScrollParams(s32 subSlot, u16 val, u8 byteVal) {
    u16 i = 0;

    do {
        MapSlotBankB_SetLayerScrollParams(i, subSlot, val, byteVal);
        i++;
    } while (i < 3);
}

/* 0x021b8b34 */
void MapSlotBankA_SetLayerScrollParams(s32 layer, s32 subSlot, u16 val, u8 byteVal) {
    switch (subSlot) {
    case 0:
        g_MapSlotBankA[layer].dims.bits.scrollModeX = val;
        g_MapSlotBankA[layer].speedX = byteVal;
        break;
    case 1:
        g_MapSlotBankA[layer].dims.bits.scrollModeY = val;
        g_MapSlotBankA[layer].speedY = byteVal;
        break;
    }
}

/* 0x021b8ac0 */
void MapSlotBankB_SetLayerScrollParams(s32 layer, s32 subSlot, u16 val, u8 byteVal) {
    switch (subSlot) {
    case 0:
        g_MapSlotBankB[layer].dims.bits.scrollModeX = val;
        g_MapSlotBankB[layer].speedX = byteVal;
        break;
    case 1:
        g_MapSlotBankB[layer].dims.bits.scrollModeY = val;
        g_MapSlotBankB[layer].speedY = byteVal;
        break;
    }
}

/* 0x021b8a30 */
void Field_PrepareMainWarp(u16 mapId, u16 arg1, u16 posX, u16 posY, u16 dir, u16 arg5, u16 arg6) {
    void *actor = func_ov000_021e8194(0);
    u16 prevMapId;

    g_FieldFadeState.unk_06 = mapId;
    prevMapId = g_FieldMapState.mapId;
    g_FieldTransitionState.unk_EC = arg1;
    g_FieldTransitionState.unk_EE = dir;
    g_FieldTransitionState.unk_F0 = arg5;
    g_FieldTransitionState.unk_F2 = arg6;
    g_FieldTransitionState.unk_F8 = 10;
    g_FieldFadeState.unk_0A = posX;
    g_FieldFadeState.unk_0C = posY;
    g_FieldFadeState.unk_0E = prevMapId;
    g_FieldFadeState.unk_10 = -1;
    func_ov000_021e7fcc(actor, &data_0217d872);
    MapLayerBankA_GetActiveScrollPos(&data_0217d876);
}

/* 0x021b89c8 */
void Field_PrepareSubWarp(u16 mapId, u16 arg1, u16 posX, u16 posY, u16 dir, u16 arg5, u16 arg6) {
    func_ov000_021e8194(0);
    g_FieldFadeState.unk_08 = mapId;
    g_FieldTransitionState.unk_EC = arg1;
    g_FieldTransitionState.unk_EE = dir;
    g_FieldTransitionState.unk_F0 = arg5;
    g_FieldTransitionState.unk_F2 = arg6;
    g_FieldTransitionState.unk_F8 = 10;
    g_FieldFadeState.unk_0A = posX;
    g_FieldFadeState.unk_0C = posY;
}

/* 0x021b899c */
void MapLayerBankA_GetActiveScrollPos(Vec2s *outPos) {
    MapLayerBankA_GetScrollPos(g_FieldGfxState.flags_08.bits.activeSlot, outPos);
}

/* 0x021b8970 */
void MapLayerBankB_GetActiveScrollPos(Vec2s *outPos) {
    MapLayerBankB_GetScrollPos(g_FieldGfxState.flags_1C.bits.activeSlot, outPos);
}

/* 0x021b893c */
void MapLayerBankA_GetScrollPos(u16 layer, Vec2s *outPos) {
    outPos->x = g_BgLayerBankA[layer].unk_04 >> 4;
    outPos->y = g_BgLayerBankA[layer].unk_06 >> 4;
}

/* 0x021b8908 */
void MapLayerBankB_GetScrollPos(u16 layer, Vec2s *outPos) {
    outPos->x = g_BgLayerBankB[layer].unk_04 >> 4;
    outPos->y = g_BgLayerBankB[layer].unk_06 >> 4;
}

/* 0x021b88dc */
void MapLayerBankA_GetOffset(u16 layer, Vec2s *outPos) {
    outPos->x = g_BgLayerBankA[layer].unk_00;
    outPos->y = g_BgLayerBankA[layer].unk_02;
}

/* 0x021b88b0 */
void MapLayerBankB_GetOffset(u16 layer, Vec2s *outPos) {
    outPos->x = g_BgLayerBankB[layer].unk_00;
    outPos->y = g_BgLayerBankB[layer].unk_02;
}

/* 0x021b8814 */
void MapLayerBankA_GetActiveBounds(BgLayerRect *out) {
    out->x = g_BgLayerBankA[g_FieldGfxState.flags_08.bits.activeSlot].unk_10;
    out->y = g_BgLayerBankA[g_FieldGfxState.flags_08.bits.activeSlot].unk_12;
    out->w = g_BgLayerBankA[g_FieldGfxState.flags_08.bits.activeSlot].unk_14;
    out->h = g_BgLayerBankA[g_FieldGfxState.flags_08.bits.activeSlot].unk_16;
}

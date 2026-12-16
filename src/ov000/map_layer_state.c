/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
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

typedef struct Ov000FieldTransition217D760 {
    /* 0x00 */ u8 unk_00[0xEC];
    /* 0xEC */ u16 unk_EC;
    /* 0xEE */ u16 unk_EE;
    /* 0xF0 */ u16 unk_F0;
    /* 0xF2 */ u16 unk_F2;
    /* 0xF4 */ u8 unk_F4[0x04];
    /* 0xF8 */ u16 unk_F8;
} Ov000FieldTransition217D760;

extern BgLayerState data_0217d6fc[];
extern BgLayerFlagsEntry data_0217d732[];
extern BgLayerState data_0217d7a4[];
extern BgLayerFlagsEntry data_0217d7da[];
extern Ov000FieldTransition217D760 data_0217d760;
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
                data_0217d732[layer].flags.bits.bit0 = 1;
            }
        } else {
            data_0217d732[layer].flags.bits.bit0 = 1;
        }
    } else {
        data_0217d732[layer].flags.bits.bit0 = 0;
    }

    if (data_0217d732[layer].flags.bits.bit0) {
        data_0217d732[layer].flags.bits.bit1 = g_MapSlotBankA[layer].dims.bits.bit13;
        data_0217d732[layer].flags.bits.bit2 = g_MapSlotBankA[layer].dims.bits.bit12;
    } else {
        data_0217d732[layer].flags.bits.bit1 = 0;
        data_0217d732[layer].flags.bits.bit2 = 0;
    }
}

/* 0x021b8c38 */
void MapLayerBankB_SetEnabled(s32 layer, s32 enable) {
    if (enable != 0) {
        if (layer == 0) {
            if (g_FieldGfxState.flags_1C.bits.bit26) {
                data_0217d7da[layer].flags.bits.bit0 = 1;
            }
        } else {
            data_0217d7da[layer].flags.bits.bit0 = 1;
        }
    } else {
        data_0217d7da[layer].flags.bits.bit0 = 0;
    }

    if (data_0217d7da[layer].flags.bits.bit0) {
        data_0217d7da[layer].flags.bits.bit1 = g_MapSlotBankB[layer].dims.bits.bit13;
        data_0217d7da[layer].flags.bits.bit2 = g_MapSlotBankB[layer].dims.bits.bit12;
    } else {
        data_0217d7da[layer].flags.bits.bit1 = 0;
        data_0217d7da[layer].flags.bits.bit2 = 0;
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
    data_0217d760.unk_EC = arg1;
    data_0217d760.unk_EE = dir;
    data_0217d760.unk_F0 = arg5;
    data_0217d760.unk_F2 = arg6;
    data_0217d760.unk_F8 = 10;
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
    data_0217d760.unk_EC = arg1;
    data_0217d760.unk_EE = dir;
    data_0217d760.unk_F0 = arg5;
    data_0217d760.unk_F2 = arg6;
    data_0217d760.unk_F8 = 10;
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
    outPos->x = data_0217d6fc[layer].unk_04 >> 4;
    outPos->y = data_0217d6fc[layer].unk_06 >> 4;
}

/* 0x021b8908 */
void MapLayerBankB_GetScrollPos(u16 layer, Vec2s *outPos) {
    outPos->x = data_0217d7a4[layer].unk_04 >> 4;
    outPos->y = data_0217d7a4[layer].unk_06 >> 4;
}

/* 0x021b88dc */
void MapLayerBankA_GetOffset(u16 layer, Vec2s *outPos) {
    outPos->x = data_0217d6fc[layer].unk_00;
    outPos->y = data_0217d6fc[layer].unk_02;
}

/* 0x021b88b0 */
void MapLayerBankB_GetOffset(u16 layer, Vec2s *outPos) {
    outPos->x = data_0217d7a4[layer].unk_00;
    outPos->y = data_0217d7a4[layer].unk_02;
}

/* 0x021b8814 */
void MapLayerBankA_GetActiveBounds(BgLayerRect *out) {
    out->x = data_0217d6fc[g_FieldGfxState.flags_08.bits.activeSlot].unk_10;
    out->y = data_0217d6fc[g_FieldGfxState.flags_08.bits.activeSlot].unk_12;
    out->w = data_0217d6fc[g_FieldGfxState.flags_08.bits.activeSlot].unk_14;
    out->h = data_0217d6fc[g_FieldGfxState.flags_08.bits.activeSlot].unk_16;
}

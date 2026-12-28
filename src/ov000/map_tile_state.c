/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field_core.h"
#include "field_map.h"
#include "script.h"
#include "game_state.h"

extern s32 data_ov000_021ff33c;

extern s32 Map_GetPlanetId(u16 mapId);
extern u16 MapSlotBankB_GetPixelHeight(u16 layer);
extern u16 MapSlotBankB_GetPixelWidth(u16 layer);
extern u16 MapSlotBankA_GetPixelHeight(u16 layer);
extern u16 MapSlotBankA_GetPixelWidth(u16 layer);
extern u16 MapSlotBankB_GetActivePixelHeight(void);
extern u16 MapSlotBankB_GetActivePixelWidth(void);
extern u16 MapSlotBankA_GetActivePixelHeight(void);
extern u16 MapSlotBankA_GetActivePixelWidth(void);

s32 func_ov000_021b8460(s32 coord, s32 layer, s32 tileMode) {
    u16 limit;

    data_ov000_021ff33c = 0;
    if (layer == -1) {
        limit = MapSlotBankA_GetActivePixelWidth();
    } else {
        limit = MapSlotBankA_GetPixelWidth((u16)layer);
    }
    if (tileMode != 0) {
        limit = (u16)(limit << 4);
    }
    if (coord < 0) {
        if (g_FieldGfxState.flags_0C.bits.bit0) {
            data_ov000_021ff33c = 1;
            coord = (s16)(limit + coord);
        } else {
            coord = 0;
        }
    } else if (coord > limit) {
        if (g_FieldGfxState.flags_0C.bits.bit0) {
            data_ov000_021ff33c = 1;
            coord = (s16)(coord - limit);
        } else {
            coord = (s16)(limit - 1);
        }
    }
    return coord;
}

s32 func_ov000_021b8388(s32 coord, s32 layer, s32 tileMode) {
    u16 limit;

    data_ov000_021ff33c = 0;
    if (layer == -1) {
        limit = MapSlotBankA_GetActivePixelHeight();
    } else {
        limit = MapSlotBankA_GetPixelHeight((u16)layer);
    }
    if (tileMode != 0) {
        limit = (u16)(limit << 4);
    }
    if (coord < 0) {
        if (g_FieldGfxState.flags_0C.bits.bit1) {
            data_ov000_021ff33c = 1;
            coord = (s16)(limit + coord);
        } else {
            coord = 0;
        }
    } else if (coord > limit) {
        if (g_FieldGfxState.flags_0C.bits.bit1) {
            data_ov000_021ff33c = 1;
            coord = (s16)(coord - limit);
        } else {
            coord = (s16)(limit - 1);
        }
    }
    return coord;
}

s32 func_ov000_021b82b0(s32 coord, s32 layer, s32 tileMode) {
    u16 limit;

    data_ov000_021ff33c = 0;
    if (layer == -1) {
        limit = MapSlotBankB_GetActivePixelWidth();
    } else {
        limit = MapSlotBankB_GetPixelWidth((u16)layer);
    }
    if (tileMode != 0) {
        limit = (u16)(limit << 4);
    }
    if (coord < 0) {
        if (g_FieldGfxState.flags_20.bits.bit0) {
            data_ov000_021ff33c = 1;
            coord = (s16)(limit + coord);
        } else {
            coord = 0;
        }
    } else if (coord > limit) {
        if (g_FieldGfxState.flags_20.bits.bit0) {
            data_ov000_021ff33c = 1;
            coord = (s16)(coord - limit);
        } else {
            coord = (s16)(limit - 1);
        }
    }
    return coord;
}

s32 func_ov000_021b81d8(s32 coord, s32 layer, s32 tileMode) {
    u16 limit;

    data_ov000_021ff33c = 0;
    if (layer == -1) {
        limit = MapSlotBankB_GetActivePixelHeight();
    } else {
        limit = MapSlotBankB_GetPixelHeight((u16)layer);
    }
    if (tileMode != 0) {
        limit = (u16)(limit << 4);
    }
    if (coord < 0) {
        if (g_FieldGfxState.flags_20.bits.bit1) {
            data_ov000_021ff33c = 1;
            coord = (s16)(limit + coord);
        } else {
            coord = 0;
        }
    } else if (coord > limit) {
        if (g_FieldGfxState.flags_20.bits.bit1) {
            data_ov000_021ff33c = 1;
            coord = (s16)(coord - limit);
        } else {
            coord = (s16)(limit - 1);
        }
    }
    return coord;
}

void Field_UpdateLightDarkTimer(void) {
    if (g_FieldGfxState.flags_00.bits.bit29) {
        return;
    }
    if (g_FieldState.flags_CB0.bits.bit0) {
        return;
    }
    if (Map_GetPlanetId(g_FieldMapState.mapId) == 99) {
        return;
    }
    if (!g_GameState.flags.bits.unk_9) {
        g_GameState.lightDarkCounter++;
        if (g_GameState.lightDarkCounter >= 0x2A30) {
            g_GameState.flags.bits.unk_9 = 1;
        }
    }
}

void Field_ApplyLightDarkTransition(void) {
    g_FieldWorkState.flags_910.bits.bit2 = 0;
    g_FieldWorkState.flags_910.bits.bit0 = g_FieldWorkState.flags_910.bits.bit2;
    if (!g_GameState.flags.bits.unk_9) {
        if (g_FieldState.flags_CB0.bits.bit0) {
            if (StoryFlag_Get(0x46C) != 0) {
                StoryFlag_Set(0x46C, 0);
            }
        }
        return;
    }
    if (g_FieldState.flags_CB0.bits.bit0) {
        if (g_FieldEventState.unk_90 == 5) {
            g_FieldWorkState.flags_910.bits.bit0 = 1;
        } else if (StoryFlag_Get(0x46C) != 0) {
            g_FieldWorkState.flags_910.bits.bit0 = 1;
            StoryFlag_Set(0x46C, 0);
        }
    } else {
        g_FieldWorkState.flags_910.bits.bit2 = 1;
        g_FieldWorkState.flags_910.bits.bit0 = g_FieldWorkState.flags_910.bits.bit2;
    }
    g_GameState.flags.bits.unk_9 = 0;
    g_GameState.flags.bits.lightDarkPhase = !g_GameState.flags.bits.lightDarkPhase;
    if (g_FieldState.flags_CB0.bits.bit0) {
        g_GameState.lightDarkCounter = 0;
    }
}

void Field_SetLightDarkPhase(u16 phase, u16 apply) {
    if (apply != 0) {
        g_GameState.flags.bits.unk_9 = 0;
        g_GameState.flags.bits.lightDarkPhase = phase;
        g_GameState.lightDarkCounter = 0;
        return;
    }
    if (g_GameState.flags.bits.lightDarkPhase == phase) {
        if (g_FieldMapState.mapId == 0x1F) {
            g_GameState.flags.bits.unk_9 = 0;
        }
        return;
    }
    g_GameState.flags.bits.unk_9 = 1;
    g_GameState.flags.bits.lightDarkPhase = !phase;
}

u16 Field_GetLightDarkPhase(void) {
    return g_GameState.flags.bits.lightDarkPhase;
}

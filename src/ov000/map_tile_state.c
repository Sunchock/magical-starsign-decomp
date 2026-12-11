/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef union Ov000GfxFlags00 {
    u32 raw;
    struct {
        u32 mode : 4;
        u32 unk_4_28 : 25;
        u32 bit29 : 1;
        u32 rest : 2;
    } bits;
} Ov000GfxFlags00;

typedef struct Ov000GfxFlags0C {
    u32 bit0 : 1;
    u32 bit1 : 1;
    u32 rest : 30;
} Ov000GfxFlags0C;

typedef struct Ov000GfxFlags20 {
    u32 bit0 : 1;
    u32 bit1 : 1;
    u32 rest : 30;
} Ov000GfxFlags20;

typedef struct Ov000GfxState {
    /* 0x00 */ Ov000GfxFlags00 flags_00;
    /* 0x04 */ u8 unk_04[0x08];
    /* 0x0C */ Ov000GfxFlags0C flags_0C;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ Ov000GfxFlags20 flags_20;
} Ov000GfxState;

typedef struct Ov000FieldFlagsCB0 {
    u32 bit0 : 1;
    u32 rest : 31;
} Ov000FieldFlagsCB0;

typedef struct Ov000Unk217F760 {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u16 mapId;
} Ov000Unk217F760;

typedef struct Ov000Unk2182260 {
    /* 0x00 */ u8 unk_00[0x90];
    /* 0x90 */ u16 unk_90;
} Ov000Unk2182260;

typedef struct Ov000WorkState {
    /* 0x000 */ u8 unk_00[0x910];
    /* 0x910 */ struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bit2 : 1;
        u32 rest : 29;
    } flags_910;
} Ov000WorkState;

extern Ov000GfxState data_02153660;
extern Ov000Unk217F760 data_0217f760;
extern s32 data_ov000_021ff33c;
extern Ov000WorkState data_ov000_02385360;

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
        if (data_02153660.flags_0C.bit0) {
            data_ov000_021ff33c = 1;
            coord = (s16)(limit + coord);
        } else {
            coord = 0;
        }
    } else if (coord > limit) {
        if (data_02153660.flags_0C.bit0) {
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
        if (data_02153660.flags_0C.bit1) {
            data_ov000_021ff33c = 1;
            coord = (s16)(limit + coord);
        } else {
            coord = 0;
        }
    } else if (coord > limit) {
        if (data_02153660.flags_0C.bit1) {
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
        if (data_02153660.flags_20.bit0) {
            data_ov000_021ff33c = 1;
            coord = (s16)(limit + coord);
        } else {
            coord = 0;
        }
    } else if (coord > limit) {
        if (data_02153660.flags_20.bit0) {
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
        if (data_02153660.flags_20.bit1) {
            data_ov000_021ff33c = 1;
            coord = (s16)(limit + coord);
        } else {
            coord = 0;
        }
    } else if (coord > limit) {
        if (data_02153660.flags_20.bit1) {
            data_ov000_021ff33c = 1;
            coord = (s16)(coord - limit);
        } else {
            coord = (s16)(limit - 1);
        }
    }
    return coord;
}

void Field_UpdateLightDarkTimer(void) {
    if (data_02153660.flags_00.bits.bit29) {
        return;
    }
    if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bit0) {
        return;
    }
    if (Map_GetPlanetId(data_0217f760.mapId) == 99) {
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
    data_ov000_02385360.flags_910.bit2 = 0;
    data_ov000_02385360.flags_910.bit0 = data_ov000_02385360.flags_910.bit2;
    if (!g_GameState.flags.bits.unk_9) {
        if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bit0) {
            if (StoryFlag_Get(0x46C) != 0) {
                StoryFlag_Set(0x46C, 0);
            }
        }
        return;
    }
    if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bit0) {
        if (((Ov000Unk2182260 *)data_02182260)->unk_90 == 5) {
            data_ov000_02385360.flags_910.bit0 = 1;
        } else if (StoryFlag_Get(0x46C) != 0) {
            data_ov000_02385360.flags_910.bit0 = 1;
            StoryFlag_Set(0x46C, 0);
        }
    } else {
        data_ov000_02385360.flags_910.bit2 = 1;
        data_ov000_02385360.flags_910.bit0 = data_ov000_02385360.flags_910.bit2;
    }
    g_GameState.flags.bits.unk_9 = 0;
    g_GameState.flags.bits.lightDarkPhase = !g_GameState.flags.bits.lightDarkPhase;
    if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bit0) {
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
        if (data_0217f760.mapId == 0x1F) {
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

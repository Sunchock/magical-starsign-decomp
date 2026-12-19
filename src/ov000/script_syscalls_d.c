/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "field_dialog.h"
#include "gfx.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000CamPos {
    s16 x;
    s16 y;
} Ov000CamPos;

typedef struct Ov000ActorCam {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ u16 unk_64;
} Ov000ActorCam;

extern vu16 g_FieldHdmaWork[];

extern void MapLayerBankB_GetActiveScrollPos(Ov000CamPos *outPos);
extern void MapLayerBankA_GetActiveScrollPos(Ov000CamPos *outPos);
extern void MapLayerBankB_DisableAutoScroll(void);
extern void MapLayerBankA_DisableAutoScroll(void);
extern void MapLayerBankB_EnableAutoScroll(s16 arg0, u16 arg1, u16 arg2, u16 arg3);
extern void MapLayerBankA_EnableAutoScroll(s16 arg0, u16 arg1, u16 arg2, u16 arg3);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void Field_EventSetSubPalFade(u16 arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4);
extern void Field_EventSetMainPalFade(u16 arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4);
extern void FieldParticle_SpawnEmitter(u16 arg0, u16 arg1, Ov000CamPos *pos);
extern void func_ov000_021d7900(u16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void func_ov000_021d7ca4(u16 arg0);
extern void func_ov000_021d7d28(u16 arg0);
extern Ov000ActorCam *func_ov000_021e7fe8(s32 index);
extern Ov000ActorCam *func_ov000_021e80b4(s32 index);

s32 func_ov000_021be9d4(void);
s32 func_ov000_021be824(s32 *args);
s32 func_ov000_021be7b4(void);
s32 ScriptSys_SetCameraOffset(s32 *args);
s32 ScriptSys_SetCameraTargetActor(s32 *args);
s32 ScriptSys_FadeBlendAlpha(s32 *args);
s32 ScriptSys_SetBlendControl(s32 *args);
s32 ScriptSys_SetBlendAlpha(s32 *args);
void ScriptSys_SetBlendBrightness(s32 *args);
s32 func_ov000_021bde74(s32 *args);
s32 func_ov000_021bddc4(s32 *args);
s32 func_ov000_021bdd34(s32 *args);

s32 func_ov000_021be9d4(void) {
    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        g_FieldState.flags_CB0.raw &= ~0x200000;
    } else {
        g_FieldState.flags_CB0.raw &= ~0x100000;
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            g_FieldState.flags_CB0.raw &= ~0x200000;
        }
    }
    return 0;
}

s32 func_ov000_021be824(s32 *args) {
    s32 arg3 = func_ov000_021bbe8c(args, 3);
    u16 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg2 >= 10) {
        if (arg2 >= 30) {
            arg2 -= 30;
            g_FieldCtrlState.flags_12C.bits.bit7 = 0;
            g_FieldCtrlState.flags_12C.bits.bit8 = 1;
        } else if (arg2 >= 20) {
            arg2 -= 20;
            g_FieldCtrlState.flags_12C.bits.bit7 = 1;
            g_FieldCtrlState.flags_12C.bits.bit8 = 0;
        } else {
            arg2 -= 10;
            g_FieldCtrlState.flags_12C.bits.bit7 = 1;
            g_FieldCtrlState.flags_12C.bits.bit8 = 1;
        }
    } else {
        g_FieldCtrlState.flags_12C.bits.bit7 = 0;
        g_FieldCtrlState.flags_12C.bits.bit8 = 0;
    }

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        if (arg2 < 3) {
            MapLayerBankB_EnableAutoScroll((s16)arg3, arg2, arg1, arg0);
        }
    } else {
        if (arg2 < 3) {
            MapLayerBankA_EnableAutoScroll((s16)arg3, arg2, arg1, arg0);
            if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
                MapLayerBankB_EnableAutoScroll((s16)arg3, arg2, arg1, arg0);
            }
        }
    }
    return 0;
}

s32 func_ov000_021be7b4(void) {
    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        MapLayerBankB_DisableAutoScroll();
    } else {
        MapLayerBankA_DisableAutoScroll();
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            MapLayerBankB_DisableAutoScroll();
        }
    }
    return 0;
}

s32 ScriptSys_SetCameraOffset(s32 *args) {
    Ov000CamPos pos;
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    s16 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        MapLayerBankB_GetActiveScrollPos(&pos);
    } else if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
        MapLayerBankB_GetActiveScrollPos(&pos);
    } else {
        MapLayerBankA_GetActiveScrollPos(&pos);
    }
    g_FieldTransitionState.unk_FC = arg1 - pos.x;
    g_FieldTransitionState.unk_FE = arg0 - pos.y;
    g_FieldFadeState.flags_1A.bits.bit6 = 1;
    return 0;
}

s32 ScriptSys_SetCameraTargetActor(s32 *args) {
    s32 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000ActorCam *actor;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        actor = func_ov000_021e7fe8(arg0);
        if (actor == NULL) {
            return 0;
        }
    } else {
        actor = func_ov000_021e80b4(arg0);
        if (actor == NULL) {
            return 0;
        }
    }
    g_FieldTransitionState.unk_F4 = actor->unk_64;
    g_FieldFadeState.flags_1A.bits.bit6 = 0;
    return 0;
}

s32 ScriptSys_FadeBlendAlpha(s32 *args) {
    s32 val3;
    s32 val2;
    s32 val1;
    s32 val0;
    u16 arg4 = func_ov000_021bbe8c(args, 4);
    s16 arg3 = func_ov000_021bbe8c(args, 3);
    s16 arg2 = func_ov000_021bbe8c(args, 2);
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    s16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg3 == -1) {
        if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
            val3 = g_FieldGfxState.flags_1C.bits.eva;
        } else {
            val3 = g_FieldGfxState.flags_08.bits.eva;
        }
    } else {
        val3 = (s16)((arg3 >= 0x10) ? 0x10 : arg3);
    }

    if (arg2 == -1) {
        if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
            val2 = g_FieldGfxState.flags_1C.bits.evb;
        } else {
            val2 = g_FieldGfxState.flags_08.bits.evb;
        }
    } else {
        val2 = (s16)((arg2 >= 0x10) ? 0x10 : arg2);
    }

    if (arg1 == -1) {
        if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
            val1 = g_FieldGfxState.flags_1C.bits.eva;
        } else {
            val1 = g_FieldGfxState.flags_08.bits.eva;
        }
    } else {
        val1 = (s16)((arg1 >= 0x10) ? 0x10 : arg1);
    }

    if (arg0 == -1) {
        if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
            val0 = g_FieldGfxState.flags_1C.bits.evb;
        } else {
            val0 = g_FieldGfxState.flags_08.bits.evb;
        }
    } else {
        val0 = (s16)((arg0 >= 0x10) ? 0x10 : arg0);
    }

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        Field_EventSetSubPalFade(arg4, (u16)val3, (u16)val2, (u16)val1, (u16)val0);
    } else {
        u16 a3 = val3;
        u16 a2 = val2;
        u16 a1 = val1;
        u16 a0 = val0;
        Field_EventSetMainPalFade(arg4, a3, a2, a1, a0);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            Field_EventSetSubPalFade(arg4, a3, a2, a1, a0);
        }
    }
    return 0;
}

s32 ScriptSys_SetBlendControl(s32 *args) {
    s16 arg2 = func_ov000_021bbe8c(args, 2);
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    s16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg2 == -1) {
        if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
            arg2 = g_FieldGfxState.flags_1C.bits.mode << 6;
        } else {
            arg2 = g_FieldGfxState.flags_08.bits.mode << 6;
        }
    } else {
        arg2 &= 3;
    }

    if (arg1 == -1) {
        if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
            arg1 = (g_FieldGfxState.flags_1C.bits.b16 << 1) |
                   (g_FieldGfxState.flags_1C.bits.b17 << 2) |
                   (g_FieldGfxState.flags_1C.bits.b18 << 3) |
                   (g_FieldGfxState.flags_1C.bits.b19 << 4);
        } else {
            arg1 = (g_FieldGfxState.flags_08.bits.b16 << 1) |
                   (g_FieldGfxState.flags_08.bits.b17 << 2) |
                   (g_FieldGfxState.flags_08.bits.b18 << 3) |
                   (g_FieldGfxState.flags_08.bits.b19 << 4);
        }
    } else if (arg1 != -2) {
        arg1 &= 0x3F;
    }

    if (arg0 == -1) {
        if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
            arg0 = (g_FieldGfxState.flags_1C.bits.b20 << 9) |
                   (g_FieldGfxState.flags_1C.bits.b21 << 10) |
                   (g_FieldGfxState.flags_1C.bits.b22 << 11) |
                   (g_FieldGfxState.flags_1C.bits.b23 << 12);
        } else {
            arg0 = (g_FieldGfxState.flags_08.bits.b20 << 9) |
                   (g_FieldGfxState.flags_08.bits.b21 << 10) |
                   (g_FieldGfxState.flags_08.bits.b22 << 11) |
                   (g_FieldGfxState.flags_08.bits.b23 << 12);
        }
    } else {
        arg0 &= 0x3F;
    }

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        g_FieldCtrlState.unk_F2 = arg1 | (arg2 << 6) | (arg0 << 8);
        g_FieldHdmaWork[0x32] = g_FieldCtrlState.unk_F2;
    } else {
        g_FieldCtrlState.unk_EC = arg1 | (arg2 << 6) | (arg0 << 8);
        g_FieldHdmaWork[0] = g_FieldCtrlState.unk_EC;
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            g_FieldCtrlState.unk_F2 = g_FieldHdmaWork[0];
            g_FieldHdmaWork[0x32] = g_FieldCtrlState.unk_F2;
        }
    }
    return 0;
}

s32 ScriptSys_SetBlendAlpha(s32 *args) {
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    s16 arg0 = func_ov000_021bbe8c(args, 0);
    s32 val1;
    s32 val0;

    if (arg1 == -1) {
        if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
            val1 = g_FieldGfxState.flags_1C.bits.eva;
        } else {
            val1 = g_FieldGfxState.flags_08.bits.eva;
        }
    } else {
        val1 = (s16)((arg1 >= 0x10) ? 0x10 : arg1);
    }

    if (arg0 == -1) {
        if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
            val0 = g_FieldGfxState.flags_1C.bits.evb;
        } else {
            val0 = g_FieldGfxState.flags_08.bits.evb;
        }
    } else {
        val0 = (s16)((arg0 >= 0x10) ? 0x10 : arg0);
    }

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        g_FieldCtrlState.unk_F4 = val1 | (val0 << 8);
        g_FieldHdmaWork[0x33] = g_FieldCtrlState.unk_F4;
    } else {
        g_FieldCtrlState.unk_EE = val1 | (val0 << 8);
        g_FieldHdmaWork[1] = g_FieldCtrlState.unk_EE;
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            g_FieldCtrlState.unk_F4 = g_FieldHdmaWork[1];
            g_FieldHdmaWork[0x33] = g_FieldCtrlState.unk_F4;
        }
    }
    return 0;
}

void ScriptSys_SetBlendBrightness(s32 *args) {
    s32 val;
    s16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg0 == -1) {
        if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
            val = g_FieldGfxState.flags_1C.bits.evy;
        } else {
            val = g_FieldGfxState.flags_08.bits.evy;
        }
    } else {
        val = (s16)((arg0 >= 0x10) ? 0x10 : arg0);
    }

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        g_FieldCtrlState.unk_F6 = val;
        g_FieldHdmaWork[0x34] = g_FieldCtrlState.unk_F6;
        return;
    }
    g_FieldCtrlState.unk_F0 = val;
    g_FieldHdmaWork[2] = g_FieldCtrlState.unk_F0;
    if (!g_FieldCtrlState.flags_12C.bits.bit0) {
        return;
    }
    if (g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
        g_FieldCtrlState.unk_F6 = g_FieldHdmaWork[2];
        g_FieldHdmaWork[0x34] = g_FieldCtrlState.unk_F6;
    }
}

s32 func_ov000_021bde74(s32 *args) {
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        func_ov000_021d7ca4(arg0);
    } else {
        func_ov000_021d7d28(arg0);
    }
    return 0;
}

s32 func_ov000_021bddc4(s32 *args) {
    Ov000CamPos pos;
    Ov000CamPos camPos;
    u16 arg3;
    u16 arg0;

    MapLayerBankA_GetActiveScrollPos(&camPos);
    arg3 = func_ov000_021bbe8c(args, 3);
    pos.x = func_ov000_021bbe8c(args, 2);
    pos.y = func_ov000_021bbe8c(args, 1);
    arg0 = func_ov000_021bbe8c(args, 0);
    switch (arg0) {
    case 1:
        pos.x -= camPos.x;
        pos.y -= camPos.y;
        break;
    case 2:
        pos.y -= 0xD0;
        break;
    }
    FieldParticle_SpawnEmitter(arg3, arg0, &pos);
    return 0;
}

s32 func_ov000_021bdd34(s32 *args) {
    u16 arg5 = func_ov000_021bbe8c(args, 5);
    s32 arg4 = func_ov000_021bbe8c(args, 4);
    s32 arg3 = func_ov000_021bbe8c(args, 3);
    s32 arg2 = func_ov000_021bbe8c(args, 2);
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    s32 arg0 = func_ov000_021bbe8c(args, 0);

    func_ov000_021d7900(arg5, arg4, arg3, arg2, arg1, arg0);
    return 0;
}

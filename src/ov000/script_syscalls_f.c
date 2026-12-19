/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "field_core.h"
#include "field_map.h"
#include "gfx.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000FieldActor {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ u8 unk_04[0x6E];
    /* 0x72 */ u16 unk_72;
} Ov000FieldActor;

extern u8 g_FieldActorListState[];
extern u8 g_FieldMainPalBackup[];
extern u8 g_FieldSubPalBackup[];
extern u16 g_FieldHdmaWork[];
extern u8 g_FieldMainPalWork[];
extern u8 g_FieldSubPalWork[];

extern void func_ov000_021b3fa0(void);
extern void func_ov000_021b41d4(void);
extern s32 MapSwitch_CountFlag5ByType(u16 arg0);
extern void MapSwitch_SetEnabledByType(u16 arg0, u16 arg1);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern s32 func_ov000_021bcd78(s32 *args);
extern void Field_ApplySubPalBlend(s32 arg0, u16 arg1);
extern void Field_ApplyMainPalBlend(s32 arg0, u16 arg1);
extern void Field_StartSubPalFade(s16 arg0, s32 arg1, u16 arg2, u16 arg3);
extern void Field_StartMainPalFade(s16 arg0, s32 arg1, u16 arg2, u16 arg3);
extern void FieldActor_ResetSubEventPositions(void *arg0);
extern void FieldActor_ResetMainEventPositions(void *arg0);
extern void FieldActor_SetSpriteInfo(Ov000FieldActor *actor, u16 arg1);
extern Ov000FieldActor *func_ov000_021e7fe8(s32 index);
extern Ov000FieldActor *func_ov000_021e80b4(s32 index);
extern void func_ov000_021e8344(Ov000FieldActor *actor, u16 dir);
extern void func_ov000_021eaa70(s16 arg0, s32 arg1);
extern void func_ov000_021eae00(Ov000FieldActor *actor, s16 arg1);
extern void func_ov000_021eae6c(Ov000FieldActor *actor, u16 arg1);

s32 func_ov000_021c03a8(s32 *args);
void func_ov000_021c0320(void);
s32 func_ov000_021c0264(s32 *args);
s32 func_ov000_021c0228(s32 *args);
s32 func_ov000_021c01c0(s32 *args);
s32 func_ov000_021c0194(s32 *args);
s32 func_ov000_021c003c(s32 *args);
s32 func_ov000_021c0004(s32 *args);
s32 func_ov000_021bffb0(s32 *args);
s32 func_ov000_021bfe20(s32 *args);
s32 func_ov000_021bfd18(s32 *args);
s32 func_ov000_021bfc20(s32 *args);
s32 func_ov000_021bfb90(s32 *args);

s32 func_ov000_021c03a8(s32 *args) {
    s32 arg5 = func_ov000_021bbe8c(args, 5);
    u16 arg4 = func_ov000_021bbe8c(args, 4);
    s16 arg3 = func_ov000_021bbe8c(args, 3);
    s16 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000FieldActor *actor2 = NULL;
    Ov000FieldActor *actor1;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        actor1 = func_ov000_021e7fe8(arg5);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg5);
        if (actor1 == NULL) {
            return 0;
        }
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            actor2 = func_ov000_021e7fe8(arg5);
            if (actor2 == NULL) {
                return 0;
            }
        }
    }

    FieldActor_SetSpriteInfo(actor1, arg4);
    actor1->x = (s16)(arg3 + 8) * 16;
    actor1->y = (s16)(arg2 + 8) * 16;
    if (arg1 < 8) {
        func_ov000_021e8344(actor1, arg1);
    }
    if (arg0 < 0x15) {
        func_ov000_021eae6c(actor1, arg0);
    }
    if (actor2 != NULL) {
        FieldActor_SetSpriteInfo(actor2, arg4);
        actor2->x = actor1->x;
        actor2->y = actor1->y;
        if (arg1 < 8) {
            func_ov000_021e8344(actor2, arg1);
        }
        if (arg0 < 0x15) {
            func_ov000_021eae6c(actor2, arg0);
        }
    }
    return 0;
}

void func_ov000_021c0320(void) {
    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        FieldActor_ResetSubEventPositions(g_FieldActorListState);
        return;
    }
    FieldActor_ResetMainEventPositions(g_FieldActorListState);
    if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
        FieldActor_ResetSubEventPositions(g_FieldActorListState);
    }
}

s32 func_ov000_021c0264(s32 *args) {
    u16 val = func_ov000_021bbe8c(args, 0);

    if (val < 4) {
        if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
            g_FieldGfxState.flags_00.bits.bits20_23 = val;
        } else {
            g_FieldGfxState.flags_00.bits.bits16_19 = val;
            if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
                g_FieldGfxState.flags_00.bits.bits20_23 = g_FieldGfxState.flags_00.bits.bits16_19;
            }
        }
    }
    return 0;
}

s32 func_ov000_021c0228(s32 *args) {
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    MapSwitch_SetEnabledByType(arg1, arg0);
    return 0;
}

s32 func_ov000_021c01c0(s32 *args) {
    s32 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000FieldActor *actor;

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
    func_ov000_021bbe98(actor->unk_72);
    return 0;
}

s32 func_ov000_021c0194(s32 *args) {
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    func_ov000_021bbe98(MapSwitch_CountFlag5ByType(arg0));
    return 0;
}

s32 func_ov000_021c003c(s32 *args) {
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    s32 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000FieldActor *actor2 = NULL;
    Ov000FieldActor *actor1;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        actor1 = func_ov000_021e7fe8(arg1);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg1);
        if (actor1 == NULL) {
            return 0;
        }
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            actor2 = func_ov000_021e7fe8(arg1);
            if (actor2 == NULL) {
                return 0;
            }
        }
    }
    if (arg1 == -2) {
        if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
            func_ov000_021eaa70(arg0, 1);
        } else {
            func_ov000_021eaa70(arg0, 0);
            if (actor2 != NULL) {
                func_ov000_021eaa70(arg0, 0);
            }
        }
    } else {
        func_ov000_021eae00(actor1, arg0);
        if (actor2 != NULL) {
            func_ov000_021eae00(actor2, arg0);
        }
    }
    return 0;
}

s32 func_ov000_021c0004(s32 *args) {
    g_FieldTransitionState.unk_F0 = func_ov000_021bbe8c(args, 1);
    g_FieldTransitionState.unk_F2 = func_ov000_021bbe8c(args, 0);
    return 0;
}

s32 func_ov000_021bffb0(s32 *args) {
    u16 val = func_ov000_021bbe8c(args, 0);

    switch (val) {
    case 0:
        g_FieldState.flags_CB0.bits.bit4 = 0;
        break;
    case 1:
        g_FieldState.flags_CB0.bits.bit4 = 1;
        break;
    }
    return 0;
}

s32 func_ov000_021bfe20(s32 *args) {
    u16 savedMode;

    if (g_FieldTransitionState.unk_F0 == 1) {
        return 0;
    }
    if (g_FieldFadeState.flags_1A.bits.bit5) {
        g_FieldFadeState.flags_1A.bits.bit5 = 0;
        return func_ov000_021bcd78(args);
    }
    if (g_FieldCtrlState.flags_12C.bits.bit13) {
        Mem_Copy(g_FieldSubPalBackup, g_FieldSubPalWork, 0x400);
        g_FieldCtrlState.flags_12C.bits.bit13 = 0;
    }
    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        Mem_Copy(g_FieldSubPalBackup, g_FieldSubPalWork, 0x400);
        g_FieldFadeState.flags_1A.bits.bit4 = 1;
    } else {
        Mem_Copy(g_FieldMainPalBackup, g_FieldMainPalWork, 0x400);
        if (g_FieldCtrlState.flags_12C.bits.bit0) {
            Mem_Copy(g_FieldSubPalBackup, g_FieldSubPalWork, 0x400);
        }
    }
    g_FieldHdmaWork[0x1C] = 0;
    g_FieldHdmaWork[0x1E] = 0;
    g_FieldHdmaWork[0x1D] = 0;
    g_FieldHdmaWork[0] = *(u16 *)&g_FieldCtrlState.unk_EC;
    g_FieldHdmaWork[1] = *(u16 *)&g_FieldCtrlState.unk_EE;
    g_FieldHdmaWork[2] = *(u16 *)&g_FieldCtrlState.unk_F0;
    savedMode = g_FieldGfxState.flags_00.bits.mode;
    g_FieldGfxState.flags_00.bits.mode = 3;
    g_FieldTransitionState.unk_F8 = func_ov000_021bbe8c(args, 0);
    func_ov000_021b41d4();
    g_FieldGfxState.flags_00.bits.mode = savedMode;
    return 0;
}

s32 func_ov000_021bfd18(s32 *args) {
    u16 savedMode;

    if (g_FieldTransitionState.unk_F2 == 1) {
        return 0;
    }
    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        Mem_Copy(g_FieldSubPalWork, g_FieldSubPalBackup, 0x400);
        g_FieldFadeState.flags_1A.bits.bit4 = 1;
    } else {
        Mem_Copy(g_FieldMainPalWork, g_FieldMainPalBackup, 0x400);
        if (g_FieldCtrlState.flags_12C.bits.bit0) {
            Mem_Copy(g_FieldSubPalWork, g_FieldSubPalBackup, 0x400);
        }
    }
    savedMode = g_FieldGfxState.flags_00.bits.mode;
    g_FieldGfxState.flags_00.bits.mode = 4;
    g_FieldTransitionState.unk_F8 = func_ov000_021bbe8c(args, 0);
    func_ov000_021b3fa0();
    g_FieldGfxState.flags_00.bits.mode = savedMode;
    return 0;
}

s32 func_ov000_021bfc20(s32 *args) {
    s16 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    s32 val;

    if (arg2 == 0 || arg2 == 2) {
        val = 4;
    } else {
        val = 5;
    }
    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        Field_StartSubPalFade(arg2, val, arg1, arg0);
    } else {
        Field_StartMainPalFade(arg2, val, arg1, arg0);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            Field_StartSubPalFade(arg2, val, arg1, arg0);
        }
    }
    return 0;
}

s32 func_ov000_021bfb90(s32 *args) {
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        Field_ApplySubPalBlend(4, arg0);
    } else {
        Field_ApplyMainPalBlend(4, arg0);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            Field_ApplySubPalBlend(4, arg0);
        }
    }
    return 0;
}

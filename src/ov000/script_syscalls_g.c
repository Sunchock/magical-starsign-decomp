/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "script.h"
#include "game_state.h"


extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern void FieldActor_SetSpriteInfo(FieldActor *actor, u16 val);
extern FieldActor *func_ov000_021e7fe8(s32 index);
extern FieldActor *func_ov000_021e80b4(s32 index);
extern void func_ov000_021e8294(FieldActor *actor, s16 val);

s32 func_ov000_021c0b18(s32 *args);
s32 func_ov000_021c0a24(s32 *args);
s32 func_ov000_021c09b0(s32 *args);
s32 func_ov000_021c0958(s32 *args);
s32 func_ov000_021c08e8(s32 *args);
s32 func_ov000_021c07c8(s32 *args);
s32 func_ov000_021c06a8(s32 *args);
s32 func_ov000_021c067c(void);
s32 func_ov000_021c0644(void);
s32 func_ov000_021c060c(void);
s32 func_ov000_021c05b4(s32 *args);
s32 func_ov000_021c056c(s32 *args);

s32 func_ov000_021c0b18(s32 *args) {
    s32 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    FieldActor *actor2 = NULL;
    FieldActor *actor1;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        actor1 = func_ov000_021e7fe8(arg2);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg2);
        if (actor1 == NULL) {
            return 0;
        }
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            actor2 = func_ov000_021e7fe8(arg2);
            if (actor2 == NULL) {
                return 0;
            }
        }
    }
    if (arg1 < 5 && arg0 < 5) {
        actor1->unk_5C[arg1] = arg0;
        if (actor2 != NULL) {
            actor2->unk_5C[arg1] = actor1->unk_5C[arg1];
        }
    }
    return 0;
}

s32 func_ov000_021c0a24(s32 *args) {
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    FieldActor *actor2 = NULL;
    FieldActor *actor1;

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
    FieldActor_SetSpriteInfo(actor1, arg0);
    if (actor2 != NULL) {
        FieldActor_SetSpriteInfo(actor2, arg0);
    }
    return 0;
}

s32 func_ov000_021c09b0(s32 *args) {
    s32 arg0 = func_ov000_021bbe8c(args, 0);
    FieldActor *actor;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        actor = func_ov000_021e7fe8(arg0);
        if (actor == NULL) {
            return 0;
        }
    } else {
        actor = func_ov000_021e80b4(arg0);
        if (actor == NULL) {
            func_ov000_021bbe98(-1);
            return 0;
        }
    }
    func_ov000_021bbe98(actor->unk_6E);
    return 0;
}

s32 func_ov000_021c0958(s32 *args) {
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    s32 arg0 = func_ov000_021bbe8c(args, 0);
    FieldActor *actor = func_ov000_021e80b4(arg1);

    if (actor == NULL) {
        return 0;
    }
    func_ov000_021e8294(actor, (s16)arg0);
    return 0;
}

s32 func_ov000_021c08e8(s32 *args) {
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    s32 arg0 = func_ov000_021bbe8c(args, 0);
    FieldActor *actor = func_ov000_021e80b4(arg1);

    if (actor == NULL) {
        return 0;
    }
    if (arg0 == 1) {
        actor->flags_AC.bit4 = 1;
    } else if (arg0 == 0) {
        actor->flags_AC.bit4 = 0;
    }
    return 0;
}

s32 func_ov000_021c07c8(s32 *args) {
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    FieldActor *actor2 = NULL;
    FieldActor *actor1;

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
    if (arg0 == 1) {
        actor1->flags_A8.bit5 = 1;
    } else if (arg0 == 0) {
        actor1->flags_A8.bit5 = 0;
    }
    if (actor2 != NULL) {
        actor2->flags_A8.bit5 = actor1->flags_A8.bit5;
    }
    return 0;
}

s32 func_ov000_021c06a8(s32 *args) {
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    FieldActor *actor2 = NULL;
    FieldActor *actor1;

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
    if (arg0 == 1) {
        actor1->flags_A8.bit10 = 1;
    } else if (arg0 == 0) {
        actor1->flags_A8.bit10 = 0;
    }
    if (actor2 != NULL) {
        actor2->flags_A8.bit10 = actor1->flags_A8.bit10;
    }
    return 0;
}

s32 func_ov000_021c067c(void) {
    func_ov000_021bbe98(g_FieldState.flags_CB0.bits.bit5);
    return 0;
}

s32 func_ov000_021c0644(void) {
    FieldActor *actor = func_ov000_021e80b4(-1);

    if (actor == NULL) {
        func_ov000_021bbe98(-1);
    } else {
        func_ov000_021bbe98(actor->unk_64);
    }
    return 0;
}

s32 func_ov000_021c060c(void) {
    FieldActor *actor = func_ov000_021e80b4(-1);

    if (actor == NULL) {
        func_ov000_021bbe98(-1);
    } else {
        func_ov000_021bbe98(actor->unk_6E);
    }
    return 0;
}

s32 func_ov000_021c05b4(s32 *args) {
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg0 == 1) {
        g_FieldWarpState.flags_98.bit0 = 0;
    } else if (arg0 == 0) {
        g_FieldWarpState.flags_98.bit0 = 1;
    }
    return 0;
}

s32 func_ov000_021c056c(s32 *args) {
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg0 != 0) {
        g_FieldWarpState.flags_98.bit5 = 1;
    } else {
        g_FieldWarpState.flags_98.bit5 = 0;
    }
    return 0;
}

/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "field_dialog.h"
#include "script.h"
#include "game_state.h"

extern u8 g_FieldMainPalBackup[];
extern u8 g_FieldSubPalBackup[];
extern u8 g_FieldMainPalWork[];
extern u8 g_FieldSubPalWork[];
extern FieldPadExtState g_FieldPadState;
extern u8 g_MapScriptBuf[];
extern u8 g_MapMessageBuf[];

extern void Field_WaitDialogueEnd(void);
extern void func_ov000_021b41d4(void);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern void func_ov000_021bc770(u32 slot);
extern void Field_ExitEventMode(u32 arg0);
extern void func_ov000_021cef60(void *actor, u32 arg1, u16 arg2);
extern FieldActor *func_ov000_021e7fe8(s32 index);
extern FieldActor *func_ov000_021e80b4(s32 index);
extern void *func_ov000_021e8194(s32 index);
extern void func_ov000_021ed65c(void);

s32 ScriptSys_ReloadMapScripts(void);
s32 ScriptSys_WaitFrames(s32 *args);
s32 ScriptSys_WaitInput(s32 *args);
s32 func_ov000_021c640c(s32 *args);
s32 func_ov000_021c6334(s32 *args);
s32 func_ov000_021c62bc(s32 *args);
s32 func_ov000_021c6288(void);
s32 func_ov000_021c6248(void);
s32 func_ov000_021c61ec(s32 *args);
s32 ScriptSys_SetStoryFlag(s32 *args);
s32 ScriptSys_SetEventVar(s32 *args);

s32 ScriptSys_ReloadMapScripts(void) {
    s32 unkCA8;

    if (((ScriptVMContextBits *)&g_ScriptVM)->state == 4) {
        g_FieldState.flags_CB0.raw &= ~1;
        Script_LoadMapBytecode(g_FieldMapState.mapId, g_MapScriptBuf);
        Dialogue_LoadMapMessages(g_FieldMapState.mapId, g_MapMessageBuf);
        ((ScriptVMContextBits *)&g_ScriptVM)->b6 = 1;
        func_ov000_021bc770(2);
        unkCA8 = g_FieldState.unk_CA8;
        ((ScriptVMContextBits *)&g_ScriptVM)->b6 = 0;
        ((ScriptVMContextBits *)&g_ScriptVM)->b5 = 1;
        if (unkCA8 != -1) {
            Mem_Copy(g_FieldMainPalBackup, g_FieldMainPalWork, 0x400);
            if (g_FieldCtrlState.flags_12C.bits.bit0 || g_FieldFadeState.flags_1A.bits.bit3) {
                Mem_Copy(g_FieldSubPalBackup, g_FieldSubPalWork, 0x400);
            }
            func_ov000_021ed65c();
            if (g_FieldGfxState.flags_00.bits.bit29) {
                g_FieldGfxState.flags_00.bits.mode = 3;
                func_ov000_021b41d4();
                Field_WaitDialogueEnd();
                ((ScriptVMContextBits *)&g_ScriptVM)->b5 = 1;
            } else {
                g_FieldGfxState.flags_00.bits.mode = 3;
                func_ov000_021b41d4();
            }
            Field_ExitEventMode(0);
        } else {
            g_FieldCtrlState.flags_12C.bits.bit2 = 1;
        }
    }
    return 0;
}

s32 ScriptSys_WaitFrames(s32 *args) {
    if (((ScriptVMContextBits *)&g_ScriptVM)->state != 4) {
        return 0;
    }
    g_ScriptVM.waitFrames = func_ov000_021bbe8c(args, 0);
    return 1;
}

s32 ScriptSys_WaitInput(s32 *args) {
    u16 mask;
    u32 hit;

    if (((ScriptVMContextBits *)&g_ScriptVM)->state != 4) {
        return 0;
    }
    mask = func_ov000_021bbe8c(args, 0);
    if ((mask & 0x1000) != 0 && g_FieldPadState.unk_14 != 0) {
        func_ov000_021bbe98(0x1000);
        return 0;
    }
    hit = g_FieldPadState.held & mask;
    if (hit == 0) {
        s32 top;
        (*g_ScriptVMPcHolder.pcPtr)--;
        top = g_ScriptVMVars[g_ScriptVM.sp - 1];
        g_ScriptVMVars[g_ScriptVM.sp] = top;
        g_ScriptVM.sp++;
        return 1;
    }
    func_ov000_021bbe98(hit);
    return 0;
}

s32 func_ov000_021c640c(s32 *args) {
    s32 arg0;
    FieldActor *actor;

    if (((ScriptVMContextBits *)&g_ScriptVM)->state != 4) {
        return 0;
    }
    arg0 = func_ov000_021bbe8c(args, 0);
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
    if (actor->unk_38 != 0) {
        s32 top;
        (*g_ScriptVMPcHolder.pcPtr)--;
        top = g_ScriptVMVars[g_ScriptVM.sp - 1];
        g_ScriptVMVars[g_ScriptVM.sp] = top;
        g_ScriptVM.sp++;
        return 1;
    }
    return 0;
}

s32 func_ov000_021c6334(s32 *args) {
    s32 arg0;
    FieldActor *actor;

    if (((ScriptVMContextBits *)&g_ScriptVM)->state != 4) {
        return 0;
    }
    arg0 = func_ov000_021bbe8c(args, 0);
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
    if (!actor->flags_A8.bit11) {
        s32 top;
        (*g_ScriptVMPcHolder.pcPtr)--;
        top = g_ScriptVMVars[g_ScriptVM.sp - 1];
        g_ScriptVMVars[g_ScriptVM.sp] = top;
        g_ScriptVM.sp++;
        return 1;
    }
    return 0;
}

s32 func_ov000_021c62bc(s32 *args) {
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    switch (((ScriptVMContextBits *)&g_ScriptVM)->state) {
    case 0:
    case 2:
    case 3:
        func_ov000_021cef60(func_ov000_021e8194(0), 0, arg0);
        if (((ScriptVMContextBits *)&g_ScriptVM)->state != 0) {
            g_FieldPadState.unk_3A = 3;
        }
        break;
    }
    return 0;
}

s32 func_ov000_021c6288(void) {
    if (((ScriptVMContextBits *)&g_ScriptVM)->state == 4) {
        g_FieldState.flags_CB0.raw |= 8;
    }
    return 0;
}

s32 func_ov000_021c6248(void) {
    if (((ScriptVMContextBits *)&g_ScriptVM)->b3) {
        func_ov000_021bbe98(1);
    } else {
        func_ov000_021bbe98(0);
    }
    return 0;
}

s32 func_ov000_021c61ec(s32 *args) {
    if (((ScriptVMContextBits *)&g_ScriptVM)->state != 4) {
        return 0;
    }
    g_ScriptVM.waitFrames = func_ov000_021bbe8c(args, 0);
    g_FieldGfxState.flags_00.bits.bit28 = 1;
    return 1;
}

s32 ScriptSys_SetStoryFlag(s32 *args) {
    u16 flagId = func_ov000_021bbe8c(args, 1);
    u16 value = func_ov000_021bbe8c(args, 0) & 1;

    if (flagId < 0x800) {
        StoryFlag_Set(flagId, value);
    }
    return 0;
}

s32 ScriptSys_SetEventVar(s32 *args) {
    u16 varId = func_ov000_021bbe8c(args, 1);
    u16 value = func_ov000_021bbe8c(args, 0) & 0xF;

    if (varId < 0x80) {
        EventVar_SetNibble(varId, value);
    }
    return 0;
}

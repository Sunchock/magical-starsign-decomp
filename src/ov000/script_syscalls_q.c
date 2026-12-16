/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000Unk2209A60 {
    /* 0x00 */ u16 trig;
    /* 0x02 */ u16 held;
    /* 0x04 */ u8 unk_04[0x10];
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u8 unk_16[0x24];
    /* 0x3A */ u16 unk_3A;
} Ov000Unk2209A60;

typedef struct Ov000Actor {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ u32 unk_38;
    /* 0x3C */ u8 unk_3C[0x6C];
    /* 0xA8 */ struct {
        u32 bits0_10 : 11;
        u32 bit11 : 1;
        u32 rest : 20;
    } flags_A8;
} Ov000Actor;

extern u8 data_0218454c[];
extern u8 data_0218494c[];
extern u8 data_ov000_02204b28[];
extern u8 data_ov000_02209644[];
extern Ov000Unk2209A60 data_ov000_02209a60;
extern u8 data_ov000_02342444[];
extern u8 data_ov000_0236044c[];

extern void Mem_Copy(const void *src, void *dst, s32 size);
extern void Field_WaitDialogueEnd(void);
extern void func_ov000_021b41d4(void);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern void func_ov000_021bc770(u32 slot);
extern void func_ov000_021ce678(u32 arg0);
extern void func_ov000_021cef60(void *actor, u32 arg1, u16 arg2);
extern Ov000Actor *func_ov000_021e7fe8(s32 index);
extern Ov000Actor *func_ov000_021e80b4(s32 index);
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
        g_FieldState.flags_CB0 &= ~1;
        Script_LoadMapBytecode(g_FieldMapState.mapId, data_ov000_02342444);
        Dialogue_LoadMapMessages(g_FieldMapState.mapId, data_ov000_0236044c);
        ((ScriptVMContextBits *)&g_ScriptVM)->b6 = 1;
        func_ov000_021bc770(2);
        unkCA8 = g_FieldState.unk_CA8;
        ((ScriptVMContextBits *)&g_ScriptVM)->b6 = 0;
        ((ScriptVMContextBits *)&g_ScriptVM)->b5 = 1;
        if (unkCA8 != -1) {
            Mem_Copy(data_0218454c, data_ov000_02204b28, 0x400);
            if (g_FieldCtrlState.flags_12C.bits.bit0 || g_FieldFadeState.flags_1A.bits.bit3) {
                Mem_Copy(data_0218494c, data_ov000_02209644, 0x400);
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
            func_ov000_021ce678(0);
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
    if ((mask & 0x1000) != 0 && data_ov000_02209a60.unk_14 != 0) {
        func_ov000_021bbe98(0x1000);
        return 0;
    }
    hit = data_ov000_02209a60.held & mask;
    if (hit == 0) {
        s32 top;
        (*g_ScriptVMPcHolder.pcPtr)--;
        top = data_02182340[g_ScriptVM.sp - 1];
        data_02182340[g_ScriptVM.sp] = top;
        g_ScriptVM.sp++;
        return 1;
    }
    func_ov000_021bbe98(hit);
    return 0;
}

s32 func_ov000_021c640c(s32 *args) {
    s32 arg0;
    Ov000Actor *actor;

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
        top = data_02182340[g_ScriptVM.sp - 1];
        data_02182340[g_ScriptVM.sp] = top;
        g_ScriptVM.sp++;
        return 1;
    }
    return 0;
}

s32 func_ov000_021c6334(s32 *args) {
    s32 arg0;
    Ov000Actor *actor;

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
        top = data_02182340[g_ScriptVM.sp - 1];
        data_02182340[g_ScriptVM.sp] = top;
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
            data_ov000_02209a60.unk_3A = 3;
        }
        break;
    }
    return 0;
}

s32 func_ov000_021c6288(void) {
    if (((ScriptVMContextBits *)&g_ScriptVM)->state == 4) {
        g_FieldState.flags_CB0 |= 8;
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

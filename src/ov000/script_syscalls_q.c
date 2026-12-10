/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000GfxState {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 mode : 4;
            u32 unk_4 : 20;
            u32 bits24_25 : 2;
            u32 bits26_27 : 2;
            u32 bit28 : 1;
            u32 bit29 : 1;
            u32 rest : 2;
        } bits;
    } flags_00;
} Ov000GfxState;

typedef struct Ov000FieldFadeState {
    /* 0x00 */ u8 unk_00[0x1A];
    /* 0x1A */ struct {
        u16 bits0_2 : 3;
        u16 bit3 : 1;
        u16 rest : 12;
    } flags_1A;
} Ov000FieldFadeState;

typedef struct Ov000Unk217F660 {
    /* 0x000 */ u8 unk_00[0x12C];
    /* 0x12C */ struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bit2 : 1;
        u32 rest : 29;
    } flags_12C;
} Ov000Unk217F660;

typedef struct Ov000Unk217F760 {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u16 mapId;
} Ov000Unk217F760;

typedef struct Ov000Unk2209A60 {
    /* 0x00 */ u16 trig;
    /* 0x02 */ u16 held;
    /* 0x04 */ u8 unk_04[0x10];
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u8 unk_16[0x24];
    /* 0x3A */ u16 unk_3A;
} Ov000Unk2209A60;

typedef struct ScriptVMContextBits {
    /* 0x00 */ u8 unk_00[0x9A];
    /* 0x9A */ u16 state : 3;
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6 : 1;
    u16 b7_8 : 2;
    u16 b9 : 1;
    u16 rest : 6;
} ScriptVMContextBits;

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

extern Ov000GfxState data_02153660;
extern Ov000FieldFadeState data_0217d860;
extern Ov000Unk217F660 data_0217f660;
extern Ov000Unk217F760 data_0217f760;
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

    if (((ScriptVMContextBits *)&data_02183260)->state == 4) {
        data_02181660.flags_CB0 &= ~1;
        Script_LoadMapBytecode(data_0217f760.mapId, data_ov000_02342444);
        Dialogue_LoadMapMessages(data_0217f760.mapId, data_ov000_0236044c);
        ((ScriptVMContextBits *)&data_02183260)->b6 = 1;
        func_ov000_021bc770(2);
        unkCA8 = data_02181660.unk_CA8;
        ((ScriptVMContextBits *)&data_02183260)->b6 = 0;
        ((ScriptVMContextBits *)&data_02183260)->b5 = 1;
        if (unkCA8 != -1) {
            Mem_Copy(data_0218454c, data_ov000_02204b28, 0x400);
            if (data_0217f660.flags_12C.bit0 || data_0217d860.flags_1A.bit3) {
                Mem_Copy(data_0218494c, data_ov000_02209644, 0x400);
            }
            func_ov000_021ed65c();
            if (data_02153660.flags_00.bits.bit29) {
                data_02153660.flags_00.bits.mode = 3;
                func_ov000_021b41d4();
                Field_WaitDialogueEnd();
                ((ScriptVMContextBits *)&data_02183260)->b5 = 1;
            } else {
                data_02153660.flags_00.bits.mode = 3;
                func_ov000_021b41d4();
            }
            func_ov000_021ce678(0);
        } else {
            data_0217f660.flags_12C.bit2 = 1;
        }
    }
    return 0;
}

s32 ScriptSys_WaitFrames(s32 *args) {
    if (((ScriptVMContextBits *)&data_02183260)->state != 4) {
        return 0;
    }
    data_02183260.waitFrames = func_ov000_021bbe8c(args, 0);
    return 1;
}

s32 ScriptSys_WaitInput(s32 *args) {
    u16 mask;
    u32 hit;

    if (((ScriptVMContextBits *)&data_02183260)->state != 4) {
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
        (*data_02182660.pcPtr)--;
        top = data_02182340[data_02183260.sp - 1];
        data_02182340[data_02183260.sp] = top;
        data_02183260.sp++;
        return 1;
    }
    func_ov000_021bbe98(hit);
    return 0;
}

s32 func_ov000_021c640c(s32 *args) {
    s32 arg0;
    Ov000Actor *actor;

    if (((ScriptVMContextBits *)&data_02183260)->state != 4) {
        return 0;
    }
    arg0 = func_ov000_021bbe8c(args, 0);
    if (((ScriptVMContextBits *)&data_02183260)->b9) {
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
        (*data_02182660.pcPtr)--;
        top = data_02182340[data_02183260.sp - 1];
        data_02182340[data_02183260.sp] = top;
        data_02183260.sp++;
        return 1;
    }
    return 0;
}

s32 func_ov000_021c6334(s32 *args) {
    s32 arg0;
    Ov000Actor *actor;

    if (((ScriptVMContextBits *)&data_02183260)->state != 4) {
        return 0;
    }
    arg0 = func_ov000_021bbe8c(args, 0);
    if (((ScriptVMContextBits *)&data_02183260)->b9) {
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
        (*data_02182660.pcPtr)--;
        top = data_02182340[data_02183260.sp - 1];
        data_02182340[data_02183260.sp] = top;
        data_02183260.sp++;
        return 1;
    }
    return 0;
}

s32 func_ov000_021c62bc(s32 *args) {
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    switch (((ScriptVMContextBits *)&data_02183260)->state) {
    case 0:
    case 2:
    case 3:
        func_ov000_021cef60(func_ov000_021e8194(0), 0, arg0);
        if (((ScriptVMContextBits *)&data_02183260)->state != 0) {
            data_ov000_02209a60.unk_3A = 3;
        }
        break;
    }
    return 0;
}

s32 func_ov000_021c6288(void) {
    if (((ScriptVMContextBits *)&data_02183260)->state == 4) {
        data_02181660.flags_CB0 |= 8;
    }
    return 0;
}

s32 func_ov000_021c6248(void) {
    if (((ScriptVMContextBits *)&data_02183260)->b3) {
        func_ov000_021bbe98(1);
    } else {
        func_ov000_021bbe98(0);
    }
    return 0;
}

s32 func_ov000_021c61ec(s32 *args) {
    if (((ScriptVMContextBits *)&data_02183260)->state != 4) {
        return 0;
    }
    data_02183260.waitFrames = func_ov000_021bbe8c(args, 0);
    data_02153660.flags_00.bits.bit28 = 1;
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

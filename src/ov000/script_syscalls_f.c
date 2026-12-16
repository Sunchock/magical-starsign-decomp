/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000Unk217D760 {
    /* 0x00 */ u8 unk_00[0xF0];
    /* 0xF0 */ u16 unk_F0;
    /* 0xF2 */ u16 unk_F2;
    /* 0xF4 */ u8 unk_F4[0x04];
    /* 0xF8 */ u16 unk_F8;
} Ov000Unk217D760;

typedef struct Ov000FieldStateCB0 {
    /* 0x000 */ u8 unk_00[0xCB0];
    /* 0xCB0 */ struct {
        u32 bits0_3 : 4;
        u32 bit4 : 1;
        u32 rest : 27;
    } flags_CB0;
} Ov000FieldStateCB0;

typedef struct Ov000FieldActor {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ u8 unk_04[0x6E];
    /* 0x72 */ u16 unk_72;
} Ov000FieldActor;

extern Ov000Unk217D760 data_0217d760;
extern u8 data_021820fc[];
extern u8 data_0218454c[];
extern u8 data_0218494c[];
extern u16 data_ov000_02200360[];
extern u8 data_ov000_02204b28[];
extern u8 data_ov000_02209644[];

extern void Mem_Copy(const void *src, void *dst, s32 size);

extern void func_ov000_021b3fa0(void);
extern void func_ov000_021b41d4(void);
extern s32 MapSwitch_CountFlag5ByType(u16 arg0);
extern void MapSwitch_SetEnabledByType(u16 arg0, u16 arg1);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern s32 func_ov000_021bcd78(s32 *args);
extern void func_ov000_021ccff8(s32 arg0, u16 arg1);
extern void func_ov000_021cd2f8(s32 arg0, u16 arg1);
extern void func_ov000_021cd600(s16 arg0, s32 arg1, u16 arg2, u16 arg3);
extern void func_ov000_021cd844(s16 arg0, s32 arg1, u16 arg2, u16 arg3);
extern void func_ov000_021db7a0(void *arg0);
extern void func_ov000_021db970(void *arg0);
extern void func_ov000_021dd9f4(Ov000FieldActor *actor, u16 arg1);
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

    func_ov000_021dd9f4(actor1, arg4);
    actor1->x = (s16)(arg3 + 8) * 16;
    actor1->y = (s16)(arg2 + 8) * 16;
    if (arg1 < 8) {
        func_ov000_021e8344(actor1, arg1);
    }
    if (arg0 < 0x15) {
        func_ov000_021eae6c(actor1, arg0);
    }
    if (actor2 != NULL) {
        func_ov000_021dd9f4(actor2, arg4);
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
        func_ov000_021db7a0(data_021820fc);
        return;
    }
    func_ov000_021db970(data_021820fc);
    if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
        func_ov000_021db7a0(data_021820fc);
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
    data_0217d760.unk_F0 = func_ov000_021bbe8c(args, 1);
    data_0217d760.unk_F2 = func_ov000_021bbe8c(args, 0);
    return 0;
}

s32 func_ov000_021bffb0(s32 *args) {
    u16 val = func_ov000_021bbe8c(args, 0);

    switch (val) {
    case 0:
        ((Ov000FieldStateCB0 *)&g_FieldState)->flags_CB0.bit4 = 0;
        break;
    case 1:
        ((Ov000FieldStateCB0 *)&g_FieldState)->flags_CB0.bit4 = 1;
        break;
    }
    return 0;
}

s32 func_ov000_021bfe20(s32 *args) {
    u16 savedMode;

    if (data_0217d760.unk_F0 == 1) {
        return 0;
    }
    if (g_FieldFadeState.flags_1A.bits.bit5) {
        g_FieldFadeState.flags_1A.bits.bit5 = 0;
        return func_ov000_021bcd78(args);
    }
    if (g_FieldCtrlState.flags_12C.bits.bit13) {
        Mem_Copy(data_0218494c, data_ov000_02209644, 0x400);
        g_FieldCtrlState.flags_12C.bits.bit13 = 0;
    }
    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        Mem_Copy(data_0218494c, data_ov000_02209644, 0x400);
        g_FieldFadeState.flags_1A.bits.bit4 = 1;
    } else {
        Mem_Copy(data_0218454c, data_ov000_02204b28, 0x400);
        if (g_FieldCtrlState.flags_12C.bits.bit0) {
            Mem_Copy(data_0218494c, data_ov000_02209644, 0x400);
        }
    }
    data_ov000_02200360[0x1C] = 0;
    data_ov000_02200360[0x1E] = 0;
    data_ov000_02200360[0x1D] = 0;
    data_ov000_02200360[0] = *(u16 *)&g_FieldCtrlState.unk_EC;
    data_ov000_02200360[1] = *(u16 *)&g_FieldCtrlState.unk_EE;
    data_ov000_02200360[2] = *(u16 *)&g_FieldCtrlState.unk_F0;
    savedMode = g_FieldGfxState.flags_00.bits.mode;
    g_FieldGfxState.flags_00.bits.mode = 3;
    data_0217d760.unk_F8 = func_ov000_021bbe8c(args, 0);
    func_ov000_021b41d4();
    g_FieldGfxState.flags_00.bits.mode = savedMode;
    return 0;
}

s32 func_ov000_021bfd18(s32 *args) {
    u16 savedMode;

    if (data_0217d760.unk_F2 == 1) {
        return 0;
    }
    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        Mem_Copy(data_ov000_02209644, data_0218494c, 0x400);
        g_FieldFadeState.flags_1A.bits.bit4 = 1;
    } else {
        Mem_Copy(data_ov000_02204b28, data_0218454c, 0x400);
        if (g_FieldCtrlState.flags_12C.bits.bit0) {
            Mem_Copy(data_ov000_02209644, data_0218494c, 0x400);
        }
    }
    savedMode = g_FieldGfxState.flags_00.bits.mode;
    g_FieldGfxState.flags_00.bits.mode = 4;
    data_0217d760.unk_F8 = func_ov000_021bbe8c(args, 0);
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
        func_ov000_021cd600(arg2, val, arg1, arg0);
    } else {
        func_ov000_021cd844(arg2, val, arg1, arg0);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            func_ov000_021cd600(arg2, val, arg1, arg0);
        }
    }
    return 0;
}

s32 func_ov000_021bfb90(s32 *args) {
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        func_ov000_021ccff8(4, arg0);
    } else {
        func_ov000_021cd2f8(4, arg0);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            func_ov000_021ccff8(4, arg0);
        }
    }
    return 0;
}

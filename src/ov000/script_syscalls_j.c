/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000Unk2182260 {
    /* 0x00 */ u8 unk_00[0x94];
    /* 0x94 */ u16 unk_94;
} Ov000Unk2182260;

typedef struct Ov000Unk233B7C4 {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u8 unk_04[0x08];
} Ov000Unk233B7C4;

typedef struct Ov000Unk233B8F0 {
    /* 0x00 */ struct {
        u32 bits0_30 : 31;
        u32 bit31 : 1;
    } flags;
    /* 0x04 */ u8 unk_04[0x08];
} Ov000Unk233B8F0;

extern Ov000Unk233B7C4 data_ov000_0233b7c4[];
extern Ov000Unk233B8F0 data_ov000_0233b8f0[];

extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern void func_ov000_021ab56c(void);
extern void func_ov000_021ab7b0(void);
extern void func_ov000_021ab9c8(u16 arg0, u16 arg1);
extern void func_ov000_021ac0d0(u16 arg0, u16 arg1);
extern void func_ov000_021ac834(u16 arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4, s32 arg5);
extern void func_ov000_021ac988(u16 arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4, s32 arg5);
extern void func_ov000_021acadc(u16 arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4, s32 arg5);
extern void func_ov000_021acc9c(u16 arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4, s32 arg5);
extern void func_ov000_021ace38(s16 arg0, s32 arg1);
extern void func_ov000_021acf2c(s16 arg0, s32 arg1);
extern u32 func_ov000_021ad99c(u16 arg0);
extern u32 func_ov000_021ad9b8(u16 arg0);
extern void func_ov000_021aecf8(s16 arg0);
extern void func_ov000_021aed64(s16 arg0);
extern void func_ov000_021aedd0(s16 arg0);
extern void func_ov000_021aee3c(s16 arg0);
extern void func_ov000_021aef20(u16 arg0, u16 arg1);
extern void func_ov000_021aeff4(u16 arg0, u16 arg1);
extern void func_ov000_021af0c8(u16 arg0);
extern void func_ov000_021af114(u16 arg0);
extern void func_ov000_021af48c(u16 arg0, u16 arg1, s16 arg2, s32 arg3);
extern void func_ov000_021af698(u16 arg0, u16 arg1, s16 arg2, s32 arg3);

s32 func_ov000_021c2db4(s32 *args);
s32 func_ov000_021c2cc0(s32 *args);
s32 func_ov000_021c2c28(s32 *args);
s32 func_ov000_021c2b90(s32 *args);
s32 func_ov000_021c29b8(s32 *args);
s32 func_ov000_021c2888(s32 *args);
s32 func_ov000_021c2804(s32 *args);
s32 func_ov000_021c2780(s32 *args);
s32 func_ov000_021c26f8(s32 *args);
s32 func_ov000_021c26b0(s32 *args);
s32 func_ov000_021c268c(void);
s32 func_ov000_021c2618(void);

s32 func_ov000_021c2db4(s32 *args) {
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        if (arg1 == -1) {
            func_ov000_021af0c8(arg0);
        } else {
            func_ov000_021aef20((u16)arg1, arg0);
        }
    } else if (arg1 == -1) {
        func_ov000_021af114(arg0);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            func_ov000_021af0c8(arg0);
        }
    } else {
        func_ov000_021aeff4((u16)arg1, arg0);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            func_ov000_021aef20((u16)arg1, arg0);
        }
    }
    return 0;
}

s32 func_ov000_021c2cc0(s32 *args) {
    s32 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        if (((ScriptVMContextBits *)&g_ScriptVM)->state == 4) {
            func_ov000_021aecf8(arg0);
        } else {
            func_ov000_021aed64(arg0);
        }
    } else {
        if (((ScriptVMContextBits *)&g_ScriptVM)->state == 4) {
            func_ov000_021aedd0(arg0);
        } else {
            func_ov000_021aee3c(arg0);
        }
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            if (((ScriptVMContextBits *)&g_ScriptVM)->state == 4) {
                func_ov000_021aecf8(arg0);
            } else {
                func_ov000_021aed64(arg0);
            }
        }
    }
    return 0;
}

s32 func_ov000_021c2c28(s32 *args) {
    s32 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        func_ov000_021ace38(arg0, 0);
    } else {
        func_ov000_021acf2c(arg0, 0);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            func_ov000_021ace38(arg0, 0);
        }
    }
    return 0;
}

s32 func_ov000_021c2b90(s32 *args) {
    s32 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        func_ov000_021ace38(arg0, 1);
    } else {
        func_ov000_021acf2c(arg0, 1);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            func_ov000_021ace38(arg0, 1);
        }
    }
    return 0;
}

s32 func_ov000_021c29b8(s32 *args) {
    u16 arg2 = func_ov000_021bbe8c(args, 2);
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    s16 arg0 = func_ov000_021bbe8c(args, 0);
    u16 i;
    u32 count;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        if (arg1 == -1) {
            count = func_ov000_021ad99c(arg2);
            for (i = 0; i < count; i++) {
                func_ov000_021af48c(arg2, i, arg0, 1);
            }
        } else {
            func_ov000_021af48c(arg2, (u16)arg1, arg0, 1);
        }
    } else {
        if (arg1 == -1) {
            count = func_ov000_021ad9b8(arg2);
            for (i = 0; i < count; i++) {
                func_ov000_021af698(arg2, i, arg0, 1);
            }
        } else {
            func_ov000_021af698(arg2, (u16)arg1, arg0, 1);
        }
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            if (arg1 == -1) {
                count = func_ov000_021ad99c(arg2);
                for (i = 0; i < count; i++) {
                    func_ov000_021af48c(arg2, i, arg0, 1);
                }
            } else {
                func_ov000_021af48c(arg2, (u16)arg1, arg0, 1);
            }
        }
    }
    return 0;
}

s32 func_ov000_021c2888(s32 *args) {
    u16 arg5 = func_ov000_021bbe8c(args, 5);
    u16 arg4 = func_ov000_021bbe8c(args, 4);
    u16 arg3 = func_ov000_021bbe8c(args, 3);
    u16 arg2 = func_ov000_021bbe8c(args, 2);
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    s32 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        func_ov000_021acadc(arg5, arg4, arg3, arg2, (u16)arg1, arg0);
        func_ov000_021ac834(arg5, arg4, arg3, arg2, (u16)arg1, arg0);
    } else {
        func_ov000_021acc9c(arg5, arg4, arg3, arg2, (u16)arg1, arg0);
        func_ov000_021ac988(arg5, arg4, arg3, arg2, (u16)arg1, arg0);
    }
    return 0;
}

s32 func_ov000_021c2804(s32 *args) {
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        func_ov000_021ab9c8(arg1, arg0);
        func_ov000_021ab56c();
    } else {
        func_ov000_021ac0d0(arg1, arg0);
        func_ov000_021ab9c8(arg1, arg0);
        func_ov000_021ab7b0();
    }
    return 0;
}

s32 func_ov000_021c2780(s32 *args) {
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg1 < 0x19) {
        if (arg0 == 1) {
            data_ov000_0233b7c4[arg1].flags &= ~0x800000;
        } else if (arg0 == 0) {
            data_ov000_0233b7c4[arg1].flags |= 0x800000;
        }
    }
    return 0;
}

s32 func_ov000_021c26f8(s32 *args) {
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg1 < 0x19) {
        if (arg0 == 1) {
            data_ov000_0233b8f0[arg1].flags.bit31 = 0;
        } else if (arg0 == 0) {
            data_ov000_0233b8f0[arg1].flags.bit31 = 1;
        }
    }
    return 0;
}

s32 func_ov000_021c26b0(s32 *args) {
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg0 < 4) {
        g_FieldGfxState.flags_00.bits.bits8_11 = arg0;
    }
    return 0;
}

s32 func_ov000_021c268c(void) {
    func_ov000_021bbe98(((Ov000Unk2182260 *)data_02182260)->unk_94);
    return 0;
}

s32 func_ov000_021c2618(void) {
    if (g_FieldCtrlState.flags_12C.bits.bit0) {
        func_ov000_021bbe98(g_FieldGfxState.flags_00.bits.bits24_25);
    } else {
        u32 val = g_FieldGfxState.flags_00.bits.bits26_27;
        if (val == 3) {
            func_ov000_021bbe98(0);
        } else {
            func_ov000_021bbe98(val + 3);
        }
    }
    return 0;
}

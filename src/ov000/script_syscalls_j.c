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
            u32 bits4_7 : 4;
            u32 bits8_11 : 4;
            u32 unk_12 : 12;
            u32 bits24_25 : 2;
            u32 bits26_27 : 2;
            u32 rest : 4;
        } bits;
    } flags_00;
} Ov000GfxState;

typedef struct Ov000Unk217F660 {
    /* 0x000 */ u8 unk_00[0x12C];
    /* 0x12C */ struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags_12C;
} Ov000Unk217F660;

typedef struct Ov000Unk2182260 {
    /* 0x00 */ u8 unk_00[0x94];
    /* 0x94 */ u16 unk_94;
} Ov000Unk2182260;

typedef struct ScriptVMContextBits {
    /* 0x00 */ u8 unk_00[0x9A];
    /* 0x9A */ u16 state : 3;
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6_8 : 3;
    u16 b9 : 1;
    u16 rest : 6;
} ScriptVMContextBits;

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

extern Ov000GfxState data_02153660;
extern Ov000Unk217F660 data_0217f660;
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

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        if (arg1 == -1) {
            func_ov000_021af0c8(arg0);
        } else {
            func_ov000_021aef20((u16)arg1, arg0);
        }
    } else if (arg1 == -1) {
        func_ov000_021af114(arg0);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            func_ov000_021af0c8(arg0);
        }
    } else {
        func_ov000_021aeff4((u16)arg1, arg0);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            func_ov000_021aef20((u16)arg1, arg0);
        }
    }
    return 0;
}

s32 func_ov000_021c2cc0(s32 *args) {
    s32 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        if (((ScriptVMContextBits *)&data_02183260)->state == 4) {
            func_ov000_021aecf8(arg0);
        } else {
            func_ov000_021aed64(arg0);
        }
    } else {
        if (((ScriptVMContextBits *)&data_02183260)->state == 4) {
            func_ov000_021aedd0(arg0);
        } else {
            func_ov000_021aee3c(arg0);
        }
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            if (((ScriptVMContextBits *)&data_02183260)->state == 4) {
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

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        func_ov000_021ace38(arg0, 0);
    } else {
        func_ov000_021acf2c(arg0, 0);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            func_ov000_021ace38(arg0, 0);
        }
    }
    return 0;
}

s32 func_ov000_021c2b90(s32 *args) {
    s32 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        func_ov000_021ace38(arg0, 1);
    } else {
        func_ov000_021acf2c(arg0, 1);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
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

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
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
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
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

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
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

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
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
        data_02153660.flags_00.bits.bits8_11 = arg0;
    }
    return 0;
}

s32 func_ov000_021c268c(void) {
    func_ov000_021bbe98(((Ov000Unk2182260 *)data_02182260)->unk_94);
    return 0;
}

s32 func_ov000_021c2618(void) {
    if (data_0217f660.flags_12C.bit0) {
        func_ov000_021bbe98(data_02153660.flags_00.bits.bits24_25);
    } else {
        u32 val = data_02153660.flags_00.bits.bits26_27;
        if (val == 3) {
            func_ov000_021bbe98(0);
        } else {
            func_ov000_021bbe98(val + 3);
        }
    }
    return 0;
}

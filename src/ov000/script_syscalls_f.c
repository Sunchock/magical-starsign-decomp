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
            u32 unk_4 : 12;
            u32 bits16_19 : 4;
            u32 bits20_23 : 4;
            u32 bits24_25 : 2;
            u32 bits26_27 : 2;
            u32 rest : 4;
        } bits;
    } flags_00;
} Ov000GfxState;

typedef struct Ov000Unk217D760 {
    /* 0x00 */ u8 unk_00[0xF0];
    /* 0xF0 */ u16 unk_F0;
    /* 0xF2 */ u16 unk_F2;
    /* 0xF4 */ u8 unk_F4[0x04];
    /* 0xF8 */ u16 unk_F8;
} Ov000Unk217D760;

typedef struct Ov000FieldFadeState {
    /* 0x00 */ u8 unk_00[0x1A];
    /* 0x1A */ struct {
        u16 bits0_3 : 4;
        u16 bit4 : 1;
        u16 bit5 : 1;
        u16 rest : 10;
    } flags_1A;
} Ov000FieldFadeState;

typedef struct Ov000Unk217F660 {
    /* 0x000 */ u8 unk_00[0xEC];
    /* 0x0EC */ u16 unk_EC;
    /* 0x0EE */ u16 unk_EE;
    /* 0x0F0 */ u16 unk_F0;
    /* 0x0F2 */ u8 unk_F2[0x3A];
    /* 0x12C */ struct {
        u32 bit0 : 1;
        u32 bits1_12 : 12;
        u32 bit13 : 1;
        u32 rest : 18;
    } flags_12C;
} Ov000Unk217F660;

typedef struct Ov000FieldStateCB0 {
    /* 0x000 */ u8 unk_00[0xCB0];
    /* 0xCB0 */ struct {
        u32 bits0_3 : 4;
        u32 bit4 : 1;
        u32 rest : 27;
    } flags_CB0;
} Ov000FieldStateCB0;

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

typedef struct Ov000FieldActor {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ u8 unk_04[0x6E];
    /* 0x72 */ u16 unk_72;
} Ov000FieldActor;

extern Ov000GfxState data_02153660;
extern Ov000Unk217D760 data_0217d760;
extern Ov000FieldFadeState data_0217d860;
extern Ov000Unk217F660 data_0217f660;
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

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        actor1 = func_ov000_021e7fe8(arg5);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg5);
        if (actor1 == NULL) {
            return 0;
        }
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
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
    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        func_ov000_021db7a0(data_021820fc);
        return;
    }
    func_ov000_021db970(data_021820fc);
    if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
        func_ov000_021db7a0(data_021820fc);
    }
}

s32 func_ov000_021c0264(s32 *args) {
    u16 val = func_ov000_021bbe8c(args, 0);

    if (val < 4) {
        if (((ScriptVMContextBits *)&data_02183260)->b9) {
            data_02153660.flags_00.bits.bits20_23 = val;
        } else {
            data_02153660.flags_00.bits.bits16_19 = val;
            if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
                data_02153660.flags_00.bits.bits20_23 = data_02153660.flags_00.bits.bits16_19;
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

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        actor1 = func_ov000_021e7fe8(arg1);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg1);
        if (actor1 == NULL) {
            return 0;
        }
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            actor2 = func_ov000_021e7fe8(arg1);
            if (actor2 == NULL) {
                return 0;
            }
        }
    }
    if (arg1 == -2) {
        if (((ScriptVMContextBits *)&data_02183260)->b9) {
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
        ((Ov000FieldStateCB0 *)&data_02181660)->flags_CB0.bit4 = 0;
        break;
    case 1:
        ((Ov000FieldStateCB0 *)&data_02181660)->flags_CB0.bit4 = 1;
        break;
    }
    return 0;
}

s32 func_ov000_021bfe20(s32 *args) {
    u16 savedMode;

    if (data_0217d760.unk_F0 == 1) {
        return 0;
    }
    if (data_0217d860.flags_1A.bit5) {
        data_0217d860.flags_1A.bit5 = 0;
        return func_ov000_021bcd78(args);
    }
    if (data_0217f660.flags_12C.bit13) {
        Mem_Copy(data_0218494c, data_ov000_02209644, 0x400);
        data_0217f660.flags_12C.bit13 = 0;
    }
    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        Mem_Copy(data_0218494c, data_ov000_02209644, 0x400);
        data_0217d860.flags_1A.bit4 = 1;
    } else {
        Mem_Copy(data_0218454c, data_ov000_02204b28, 0x400);
        if (data_0217f660.flags_12C.bit0) {
            Mem_Copy(data_0218494c, data_ov000_02209644, 0x400);
        }
    }
    data_ov000_02200360[0x1C] = 0;
    data_ov000_02200360[0x1E] = 0;
    data_ov000_02200360[0x1D] = 0;
    data_ov000_02200360[0] = data_0217f660.unk_EC;
    data_ov000_02200360[1] = data_0217f660.unk_EE;
    data_ov000_02200360[2] = data_0217f660.unk_F0;
    savedMode = data_02153660.flags_00.bits.mode;
    data_02153660.flags_00.bits.mode = 3;
    data_0217d760.unk_F8 = func_ov000_021bbe8c(args, 0);
    func_ov000_021b41d4();
    data_02153660.flags_00.bits.mode = savedMode;
    return 0;
}

s32 func_ov000_021bfd18(s32 *args) {
    u16 savedMode;

    if (data_0217d760.unk_F2 == 1) {
        return 0;
    }
    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        Mem_Copy(data_ov000_02209644, data_0218494c, 0x400);
        data_0217d860.flags_1A.bit4 = 1;
    } else {
        Mem_Copy(data_ov000_02204b28, data_0218454c, 0x400);
        if (data_0217f660.flags_12C.bit0) {
            Mem_Copy(data_ov000_02209644, data_0218494c, 0x400);
        }
    }
    savedMode = data_02153660.flags_00.bits.mode;
    data_02153660.flags_00.bits.mode = 4;
    data_0217d760.unk_F8 = func_ov000_021bbe8c(args, 0);
    func_ov000_021b3fa0();
    data_02153660.flags_00.bits.mode = savedMode;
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
    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        func_ov000_021cd600(arg2, val, arg1, arg0);
    } else {
        func_ov000_021cd844(arg2, val, arg1, arg0);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            func_ov000_021cd600(arg2, val, arg1, arg0);
        }
    }
    return 0;
}

s32 func_ov000_021bfb90(s32 *args) {
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        func_ov000_021ccff8(4, arg0);
    } else {
        func_ov000_021cd2f8(4, arg0);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            func_ov000_021ccff8(4, arg0);
        }
    }
    return 0;
}

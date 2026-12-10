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
            u32 rest : 4;
        } bits;
    } flags_00;
    /* 0x04 */ u8 unk_04[0x2C];
    /* 0x30 */ void *unk_30;
    /* 0x34 */ void *unk_34;
} Ov000GfxState;

typedef struct Ov000Unk217D760 {
    /* 0x00 */ u8 unk_00[0xF0];
    /* 0xF0 */ u16 unk_F0;
} Ov000Unk217D760;

typedef struct Ov000Unk217F660 {
    /* 0x000 */ u8 unk_00[0x12C];
    /* 0x12C */ struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags_12C;
} Ov000Unk217F660;

typedef struct Ov000FieldStateExt {
    /* 0x000 */ u8 unk_00[0xC08];
    /* 0xC08 */ void *unk_C08;
    /* 0xC0C */ u8 unk_C0C[0x2C];
    /* 0xC38 */ void *unk_C38;
    /* 0xC3C */ u8 unk_C3C[0x74];
    /* 0xCB0 */ struct {
        u32 bits0_13 : 14;
        u32 bit14 : 1;
        u32 bit15 : 1;
        u32 bits16_17 : 2;
        u32 bits18_19 : 2;
        u32 bit20 : 1;
        u32 bit21 : 1;
        u32 rest : 10;
    } flags_CB0;
} Ov000FieldStateExt;

typedef struct Ov000Unk2182260 {
    /* 0x00 */ u8 unk_00[0x0C];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u8 unk_12[0x2A];
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ u8 unk_42[0x26];
    /* 0x68 */ s16 unk_68;
    /* 0x6A */ s16 unk_6A;
    /* 0x6C */ s16 unk_6C;
    /* 0x6E */ s16 unk_6E;
    /* 0x70 */ u16 unk_70;
    /* 0x72 */ u16 unk_72;
    /* 0x74 */ s16 unk_74;
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u16 unk_78;
    /* 0x7A */ u16 unk_7A;
    /* 0x7C */ u16 unk_7C;
    /* 0x7E */ u16 unk_7E;
    /* 0x80 */ u16 unk_80;
    /* 0x82 */ u16 unk_82;
    /* 0x84 */ u16 unk_84;
    /* 0x86 */ u16 unk_86;
} Ov000Unk2182260;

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
    /* 0x00 */ u8 unk_00[0x46];
    /* 0x46 */ u16 unk_46;
    /* 0x48 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bits3_7 : 5;
        u16 bits8_9 : 2;
        u16 rest : 6;
    } flags_48;
} Ov000Actor;



typedef struct Ov000Unk222DE60 {
    /* 0x00 */ u8 unk_00[0x8C];
    /* 0x8C */ u16 bit0 : 1;
} Ov000Unk222DE60;

typedef struct Ov000Unk22E1360 {
    /* 0x000 */ u8 unk_00[0x1E4];
    /* 0x1E4 */ struct {
        u32 bits0_8 : 9;
        u32 bit9 : 1;
        u32 bit10 : 1;
        u32 rest : 21;
    } flags_1E4;
} Ov000Unk22E1360;

extern Ov000GfxState data_02153660;
extern Ov000Unk217D760 data_0217d760;
extern Ov000Unk217F660 data_0217f660;
extern u8 data_ov000_02204b28[];
extern u8 data_ov000_02209644[];
extern Ov000Unk222DE60 data_ov000_0222de60;
extern Ov000Unk22E1360 data_ov000_022e1360;
extern u8 data_ov000_02311564[];
extern u8 data_ov000_02311964[];
extern u8 data_ov000_0231dd64[];
extern u8 data_ov000_0231e164[];

extern void func_ov000_021ab328(void);
extern void func_ov000_021ab474(void);
extern void func_ov000_021b62f8(s32 index, void *dst);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021ccc10(void);
extern void func_ov000_021ccc58(void);
extern void func_ov000_021ccff8(s32 kind, u16 arg1);
extern void func_ov000_021cd2f8(s32 kind, u16 arg1);
extern void func_ov000_021cd600(s32 mode, s32 kind, u16 arg2, u16 arg3);
extern void func_ov000_021cd844(s32 mode, s32 kind, u16 arg2, u16 arg3);
extern Ov000Actor *func_ov000_021e7fe8(s32 index);
extern Ov000Actor *func_ov000_021e80b4(s32 index);
extern void func_ov000_021eb070(Ov000Actor *actor);
extern void func_ov000_021eb0a4(Ov000Actor *actor, u16 arg1);

s32 func_ov000_021bfa08(s32 *args);
s32 func_ov000_021bf8d4(s32 *args);
s32 func_ov000_021bf74c(s32 *args);
s32 func_ov000_021bf618(s32 *args);
s32 func_ov000_021bf4d4(s32 *args);
s32 func_ov000_021bf3e4(s32 *args);
s32 func_ov000_021bf1dc(s32 *args);
s32 func_ov000_021bf070(s32 *args);
s32 func_ov000_021beea0(s32 *args);
s32 func_ov000_021bedbc(s32 *args);
s32 func_ov000_021bec0c(s32 *args);
s32 func_ov000_021beb90(s32 *args);
s32 func_ov000_021bea50(s32 *args);

s32 func_ov000_021bfa08(s32 *args) {
    s32 kind;
    u16 arg5 = func_ov000_021bbe8c(args, 5);
    u16 arg4 = func_ov000_021bbe8c(args, 4);
    u16 arg3 = func_ov000_021bbe8c(args, 3);

    if (arg5 == 0 || arg5 == 2) {
        kind = 6;
    } else {
        kind = 7;
    }
    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        ((Ov000Unk2182260 *)data_02182260)->unk_3C = func_ov000_021bbe8c(args, 2);
        ((Ov000Unk2182260 *)data_02182260)->unk_3E = func_ov000_021bbe8c(args, 1);
        ((Ov000Unk2182260 *)data_02182260)->unk_40 = func_ov000_021bbe8c(args, 0);
        func_ov000_021cd600(arg5, kind, arg4, arg3);
    } else {
        ((Ov000Unk2182260 *)data_02182260)->unk_0C = func_ov000_021bbe8c(args, 2);
        ((Ov000Unk2182260 *)data_02182260)->unk_0E = func_ov000_021bbe8c(args, 1);
        ((Ov000Unk2182260 *)data_02182260)->unk_10 = func_ov000_021bbe8c(args, 0);
        func_ov000_021cd844(arg5, kind, arg4, arg3);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            ((Ov000Unk2182260 *)data_02182260)->unk_3C = ((Ov000Unk2182260 *)data_02182260)->unk_0C;
            ((Ov000Unk2182260 *)data_02182260)->unk_3E = ((Ov000Unk2182260 *)data_02182260)->unk_0E;
            ((Ov000Unk2182260 *)data_02182260)->unk_40 = ((Ov000Unk2182260 *)data_02182260)->unk_10;
            func_ov000_021cd600(arg5, kind, arg4, arg3);
        }
    }
    return 0;
}

s32 func_ov000_021bf8d4(s32 *args) {
    u16 arg3 = func_ov000_021bbe8c(args, 3);

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        ((Ov000Unk2182260 *)data_02182260)->unk_3C = func_ov000_021bbe8c(args, 2);
        ((Ov000Unk2182260 *)data_02182260)->unk_3E = func_ov000_021bbe8c(args, 1);
        ((Ov000Unk2182260 *)data_02182260)->unk_40 = func_ov000_021bbe8c(args, 0);
        func_ov000_021ccff8(6, arg3);
    } else {
        ((Ov000Unk2182260 *)data_02182260)->unk_0C = func_ov000_021bbe8c(args, 2);
        ((Ov000Unk2182260 *)data_02182260)->unk_0E = func_ov000_021bbe8c(args, 1);
        ((Ov000Unk2182260 *)data_02182260)->unk_10 = func_ov000_021bbe8c(args, 0);
        func_ov000_021cd2f8(6, arg3);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            ((Ov000Unk2182260 *)data_02182260)->unk_3C = ((Ov000Unk2182260 *)data_02182260)->unk_0C;
            ((Ov000Unk2182260 *)data_02182260)->unk_3E = ((Ov000Unk2182260 *)data_02182260)->unk_0E;
            ((Ov000Unk2182260 *)data_02182260)->unk_40 = ((Ov000Unk2182260 *)data_02182260)->unk_10;
            func_ov000_021ccff8(6, arg3);
        }
    }
    return 0;
}

s32 func_ov000_021bf74c(s32 *args) {
    s32 kind;
    u16 arg5 = func_ov000_021bbe8c(args, 5);
    u16 arg4 = func_ov000_021bbe8c(args, 4);
    u16 arg3 = func_ov000_021bbe8c(args, 3);

    if (arg5 == 0 || arg5 == 2) {
        kind = 10;
    } else {
        kind = 11;
    }
    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        ((Ov000Unk2182260 *)data_02182260)->unk_3C = func_ov000_021bbe8c(args, 2);
        ((Ov000Unk2182260 *)data_02182260)->unk_3E = func_ov000_021bbe8c(args, 1);
        ((Ov000Unk2182260 *)data_02182260)->unk_40 = func_ov000_021bbe8c(args, 0);
        func_ov000_021cd600(arg5, kind, arg4, arg3);
    } else {
        ((Ov000Unk2182260 *)data_02182260)->unk_0C = func_ov000_021bbe8c(args, 2);
        ((Ov000Unk2182260 *)data_02182260)->unk_0E = func_ov000_021bbe8c(args, 1);
        ((Ov000Unk2182260 *)data_02182260)->unk_10 = func_ov000_021bbe8c(args, 0);
        func_ov000_021cd844(arg5, kind, arg4, arg3);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            ((Ov000Unk2182260 *)data_02182260)->unk_3C = ((Ov000Unk2182260 *)data_02182260)->unk_0C;
            ((Ov000Unk2182260 *)data_02182260)->unk_3E = ((Ov000Unk2182260 *)data_02182260)->unk_0E;
            ((Ov000Unk2182260 *)data_02182260)->unk_40 = ((Ov000Unk2182260 *)data_02182260)->unk_10;
            func_ov000_021cd600(arg5, kind, arg4, arg3);
        }
    }
    return 0;
}

s32 func_ov000_021bf618(s32 *args) {
    u16 arg3 = func_ov000_021bbe8c(args, 3);

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        ((Ov000Unk2182260 *)data_02182260)->unk_3C = func_ov000_021bbe8c(args, 2);
        ((Ov000Unk2182260 *)data_02182260)->unk_3E = func_ov000_021bbe8c(args, 1);
        ((Ov000Unk2182260 *)data_02182260)->unk_40 = func_ov000_021bbe8c(args, 0);
        func_ov000_021ccff8(10, arg3);
    } else {
        ((Ov000Unk2182260 *)data_02182260)->unk_0C = func_ov000_021bbe8c(args, 2);
        ((Ov000Unk2182260 *)data_02182260)->unk_0E = func_ov000_021bbe8c(args, 1);
        ((Ov000Unk2182260 *)data_02182260)->unk_10 = func_ov000_021bbe8c(args, 0);
        func_ov000_021cd2f8(10, arg3);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            ((Ov000Unk2182260 *)data_02182260)->unk_3C = ((Ov000Unk2182260 *)data_02182260)->unk_0C;
            ((Ov000Unk2182260 *)data_02182260)->unk_3E = ((Ov000Unk2182260 *)data_02182260)->unk_0E;
            ((Ov000Unk2182260 *)data_02182260)->unk_40 = ((Ov000Unk2182260 *)data_02182260)->unk_10;
            func_ov000_021ccff8(10, arg3);
        }
    }
    return 0;
}

s32 func_ov000_021bf4d4(s32 *args) {
    void *buf;
    s32 kind;
    u16 arg3 = func_ov000_021bbe8c(args, 3);
    u16 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg3 == 0 || arg3 == 2) {
        kind = 8;
    } else {
        kind = 9;
    }
    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        buf = data_ov000_0231e164;
        func_ov000_021b62f8(arg0, buf);
        ((Ov000FieldStateExt *)&data_02181660)->unk_C38 = buf;
        func_ov000_021cd600(arg3, kind, arg2, arg1);
    } else {
        buf = data_ov000_0231dd64;
        func_ov000_021b62f8(arg0, buf);
        ((Ov000FieldStateExt *)&data_02181660)->unk_C08 = buf;
        func_ov000_021cd844(arg3, kind, arg2, arg1);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            ((Ov000FieldStateExt *)&data_02181660)->unk_C38 =
                ((Ov000FieldStateExt *)&data_02181660)->unk_C08;
            func_ov000_021cd600(arg3, kind, arg2, arg1);
        }
    }
    return 0;
}

s32 func_ov000_021bf3e4(s32 *args) {
    void *buf;
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        buf = data_ov000_0231e164;
        func_ov000_021b62f8(arg0, buf);
        ((Ov000FieldStateExt *)&data_02181660)->unk_C38 = buf;
        func_ov000_021ccff8(8, arg1);
    } else {
        buf = data_ov000_0231dd64;
        func_ov000_021b62f8(arg0, buf);
        ((Ov000FieldStateExt *)&data_02181660)->unk_C08 = buf;
        func_ov000_021cd2f8(8, arg1);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            ((Ov000FieldStateExt *)&data_02181660)->unk_C38 =
                ((Ov000FieldStateExt *)&data_02181660)->unk_C08;
            func_ov000_021ccff8(8, arg1);
        }
    }
    return 0;
}

s32 func_ov000_021bf1dc(s32 *args) {
    s16 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        if (arg0 != -1) {
            func_ov000_021b62f8((u16)arg0, data_ov000_02311964);
        }
        data_02153660.unk_34 = data_ov000_02311964;
        func_ov000_021ccc10();
    } else {
        if (arg0 != -1) {
            func_ov000_021b62f8((u16)arg0, data_ov000_02311564);
        }
        data_02153660.unk_30 = data_ov000_02311564;
        func_ov000_021ccc58();
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            data_02153660.unk_34 = data_02153660.unk_30;
            func_ov000_021ccc10();
        }
    }
    if (((ScriptVMContextBits *)&data_02183260)->b6) {
        switch (((ScriptVMContextBits *)&data_02183260)->state) {
        case 2:
        case 3:
            if (data_0217d760.unk_F0 == 2) {
                if (((ScriptVMContextBits *)&data_02183260)->b9) {
                    Mem_Fill(data_ov000_02209644, 0x400, 0xFFFFFFFF);
                } else {
                    Mem_Fill(data_ov000_02204b28, 0x400, 0xFFFFFFFF);
                    if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
                        Mem_Fill(data_ov000_02209644, 0x400, 0xFFFFFFFF);
                    }
                }
            } else {
                if (((ScriptVMContextBits *)&data_02183260)->b9) {
                    Mem_Zero(data_ov000_02209644, 0x400);
                } else {
                    Mem_Zero(data_ov000_02204b28, 0x400);
                    if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
                        Mem_Zero(data_ov000_02209644, 0x400);
                    }
                }
            }
            break;
        }
    }
    return 0;
}

s32 func_ov000_021bf070(s32 *args) {
    s32 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    s16 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000Actor *actor2 = NULL;
    Ov000Actor *actor1;

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        actor1 = func_ov000_021e7fe8(arg2);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg2);
        if (actor1 == NULL) {
            return 0;
        }
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            actor2 = func_ov000_021e7fe8(arg2);
            if (actor2 == NULL) {
                return 0;
            }
        }
    }
    func_ov000_021eb0a4(actor1, arg1);
    if (arg0 == 0) {
        actor1->flags_48.bit1 = 1;
    } else if (arg0 == 1) {
        actor1->flags_48.bit2 = 1;
    }
    if (actor2 != NULL) {
        func_ov000_021eb0a4(actor2, arg1);
        actor2->flags_48.bit2 = actor1->flags_48.bit2;
        actor2->flags_48.bit1 = actor1->flags_48.bit1;
    }
    data_ov000_022e1360.flags_1E4.bit10 = 1;
    return 0;
}

s32 func_ov000_021beea0(s32 *args) {
    s32 arg4 = func_ov000_021bbe8c(args, 4);
    u16 arg3 = func_ov000_021bbe8c(args, 3);
    s16 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000Actor *actor2 = NULL;
    Ov000Actor *actor1;

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        actor1 = func_ov000_021e7fe8(arg4);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg4);
        if (actor1 == NULL) {
            return 0;
        }
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            actor2 = func_ov000_021e7fe8(arg4);
            if (actor2 == NULL) {
                return 0;
            }
        }
    }
    func_ov000_021eb0a4(actor1, arg3);
    if (arg2 == 1) {
        actor1->flags_48.bit2 = 1;
    } else if (arg2 == 2) {
        actor1->flags_48.bit1 = 1;
    }
    actor1->unk_46 = arg1;
    actor1->flags_48.bits8_9 = arg0;
    if (actor2 != NULL) {
        func_ov000_021eb0a4(actor2, arg3);
        actor2->flags_48.bit2 = actor1->flags_48.bit2;
        actor2->flags_48.bit1 = actor1->flags_48.bit1;
        actor2->unk_46 = actor1->unk_46;
        actor2->flags_48.bits8_9 = actor1->flags_48.bits8_9;
    }
    data_ov000_022e1360.flags_1E4.bit10 = 1;
    return 0;
}

s32 func_ov000_021bedbc(s32 *args) {
    s32 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000Actor *actor2 = NULL;
    Ov000Actor *actor1;

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        actor1 = func_ov000_021e7fe8(arg0);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg0);
        if (actor1 == NULL) {
            return 0;
        }
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            actor2 = func_ov000_021e7fe8(arg0);
            if (actor2 == NULL) {
                return 0;
            }
        }
    }
    func_ov000_021eb070(actor1);
    if (actor2 != NULL) {
        func_ov000_021eb070(actor2);
    }
    data_ov000_022e1360.flags_1E4.bit9 = data_ov000_0222de60.bit0;
    return 0;
}

s32 func_ov000_021bec0c(s32 *args) {
    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        ((Ov000FieldStateExt *)&data_02181660)->flags_CB0.bit15 = 1;
        ((Ov000Unk2182260 *)data_02182260)->unk_76 = -3;
        ((Ov000FieldStateExt *)&data_02181660)->flags_CB0.bits18_19 =
            func_ov000_021bbe8c(args, 3);
        ((Ov000Unk2182260 *)data_02182260)->unk_72 = func_ov000_021bbe8c(args, 2);
        ((Ov000Unk2182260 *)data_02182260)->unk_6C = func_ov000_021bbe8c(args, 1);
        ((Ov000Unk2182260 *)data_02182260)->unk_6E = func_ov000_021bbe8c(args, 0);
        func_ov000_021ab328();
    } else {
        ((Ov000FieldStateExt *)&data_02181660)->flags_CB0.bit14 = 1;
        ((Ov000Unk2182260 *)data_02182260)->unk_74 = -3;
        ((Ov000FieldStateExt *)&data_02181660)->flags_CB0.bits16_17 =
            func_ov000_021bbe8c(args, 3);
        ((Ov000Unk2182260 *)data_02182260)->unk_70 = func_ov000_021bbe8c(args, 2);
        ((Ov000Unk2182260 *)data_02182260)->unk_68 = func_ov000_021bbe8c(args, 1);
        ((Ov000Unk2182260 *)data_02182260)->unk_6A = func_ov000_021bbe8c(args, 0);
        func_ov000_021ab474();
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            ((Ov000FieldStateExt *)&data_02181660)->flags_CB0.bit15 = 1;
            ((Ov000FieldStateExt *)&data_02181660)->flags_CB0.bits18_19 =
                ((Ov000FieldStateExt *)&data_02181660)->flags_CB0.bits16_17;
            ((Ov000Unk2182260 *)data_02182260)->unk_76 = -1;
            ((Ov000Unk2182260 *)data_02182260)->unk_72 = ((Ov000Unk2182260 *)data_02182260)->unk_70;
            ((Ov000Unk2182260 *)data_02182260)->unk_6C = ((Ov000Unk2182260 *)data_02182260)->unk_68;
            ((Ov000Unk2182260 *)data_02182260)->unk_6E = ((Ov000Unk2182260 *)data_02182260)->unk_6A;
            func_ov000_021ab328();
        }
    }
    return 0;
}

s32 func_ov000_021beb90(s32 *args) {
    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        data_02181660.flags_CB0 &= ~0x8000;
    } else {
        data_02181660.flags_CB0 &= ~0x4000;
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            data_02181660.flags_CB0 &= ~0x8000;
        }
    }
    return 0;
}

s32 func_ov000_021bea50(s32 *args) {
    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        data_02181660.flags_CB0 |= 0x200000;
        ((Ov000Unk2182260 *)data_02182260)->unk_82 = 0;
        ((Ov000Unk2182260 *)data_02182260)->unk_80 = func_ov000_021bbe8c(args, 2);
        ((Ov000Unk2182260 *)data_02182260)->unk_84 = func_ov000_021bbe8c(args, 1);
        ((Ov000Unk2182260 *)data_02182260)->unk_86 = func_ov000_021bbe8c(args, 0);
    } else {
        data_02181660.flags_CB0 |= 0x100000;
        ((Ov000Unk2182260 *)data_02182260)->unk_7A = 0;
        ((Ov000Unk2182260 *)data_02182260)->unk_78 = func_ov000_021bbe8c(args, 2);
        ((Ov000Unk2182260 *)data_02182260)->unk_7C = func_ov000_021bbe8c(args, 1);
        ((Ov000Unk2182260 *)data_02182260)->unk_7E = func_ov000_021bbe8c(args, 0);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            u16 v7E = ((Ov000Unk2182260 *)data_02182260)->unk_7E;
            u16 v7C = ((Ov000Unk2182260 *)data_02182260)->unk_7C;
            u16 v78 = ((Ov000Unk2182260 *)data_02182260)->unk_78;
            data_02181660.flags_CB0 |= 0x200000;
            ((Ov000Unk2182260 *)data_02182260)->unk_82 = 0;
            ((Ov000Unk2182260 *)data_02182260)->unk_80 = v78;
            ((Ov000Unk2182260 *)data_02182260)->unk_84 = v7C;
            ((Ov000Unk2182260 *)data_02182260)->unk_86 = v7E;
        }
    }
    return 0;
}

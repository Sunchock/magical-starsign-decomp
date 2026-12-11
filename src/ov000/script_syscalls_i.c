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

typedef struct Ov000Unk217F660 {
    /* 0x000 */ u8 unk_00[0x12C];
    /* 0x12C */ struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags_12C;
} Ov000Unk217F660;

typedef struct Ov000Unk2183660 {
    /* 0x00 */ u8 unk_00[0xC6];
    /* 0xC6 */ u16 unk_C6;
} Ov000Unk2183660;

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

typedef struct Ov000PosPair {
    s16 x;
    s16 y;
} Ov000PosPair;

typedef struct Ov000WarpEntry {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ u16 bits0_4 : 5;
    u16 rest : 11;
} Ov000WarpEntry;

typedef struct Ov000Actor {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u8 unk_04[0x68];
    /* 0x6C */ u16 unk_6C;
    /* 0x6E */ u16 unk_6E;
    /* 0x70 */ u16 unk_70;
    /* 0x72 */ u16 unk_72;
    /* 0x74 */ u8 unk_74[0x14];
    /* 0x88 */ u16 unk_88;
    /* 0x8A */ u16 unk_8A;
    /* 0x8C */ u8 unk_8C[0x04];
    /* 0x90 */ s16 unk_90;
    /* 0x92 */ u16 unk_92;
    /* 0x94 */ u16 unk_94;
    /* 0x96 */ s16 unk_96;
    /* 0x98 */ s16 unk_98;
    /* 0x9A */ u16 unk_9A;
    /* 0x9C */ u8 unk_9C[0x0C];
    /* 0xA8 */ struct {
        u32 bits0_1 : 2;
        u32 bits2_4 : 3;
        u32 bit5 : 1;
        u32 bits6_9 : 4;
        u32 bit10 : 1;
        u32 rest : 21;
    } flags_A8;
} Ov000Actor;

extern Ov000GfxState data_02153660;
extern Ov000Unk217F660 data_0217f660;
extern Ov000Unk2183660 data_02183660;

extern s32 HW_Div(s32 num, s32 den);

extern void MapLayerBankA_GetActiveScrollPos(Ov000PosPair *outPos);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern void func_ov000_021e77ec(Ov000Actor *actor, s32 arg1, Ov000PosPair *pos, u16 arg3, u16 arg4);
extern void func_ov000_021e7fcc(Ov000Actor *actor, Ov000PosPair *outPos);
extern Ov000Actor *func_ov000_021e7fe8(s32 index);
extern Ov000Actor *func_ov000_021e80b4(s32 index);
extern void func_ov000_021e8e24(Ov000Actor *actor, u16 arg1, u16 arg2, Ov000PosPair *pos);
extern void func_ov000_021e8f6c(Ov000Actor *actor, u16 arg1, Ov000PosPair *pos);
extern void func_ov000_021e90d4(Ov000Actor *actor, u16 arg1, u16 arg2, u16 arg3);
extern Ov000WarpEntry *func_ov000_021ea0c0(u16 index);
extern void func_ov000_021eabd0(u16 arg0, s32 arg1);
extern void func_ov000_021eac2c(u16 arg0, s16 arg1, s32 arg2);
extern void func_ov000_021eb1b8(Ov000Actor *actor);
extern void func_ov000_021eb220(Ov000Actor *actor, u16 arg1);
extern void func_ov000_021eb278(Ov000Actor *actor, u16 arg1, u16 arg2);
extern s32 func_ov000_021f2e18(u16 arg0);

s32 func_ov000_021c25a4(s32 *args);
s32 func_ov000_021c2578(s32 *args);
s32 func_ov000_021c2318(s32 *args);
s32 func_ov000_021c21a8(s32 *args);
s32 func_ov000_021c204c(s32 *args);
s32 func_ov000_021c1ed0(s32 *args);
s32 func_ov000_021c1d8c(s32 *args);
s32 func_ov000_021c1b58(s32 *args);
s32 func_ov000_021c1aac(s32 *args);
s32 func_ov000_021c195c(s32 *args);
s32 func_ov000_021c1860(s32 *args);
s32 func_ov000_021c173c(s32 *args);

s32 func_ov000_021c25a4(s32 *args) {
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (data_02153660.flags_00.bits.bits26_27 == 1) {
        if (data_02183660.unk_C6 != func_ov000_021f2e18(arg0)) {
            func_ov000_021bbe98(1);
            return 0;
        }
    }
    func_ov000_021bbe98(0);
    return 0;
}

s32 func_ov000_021c2578(s32 *args) {
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    func_ov000_021bbe98(func_ov000_021f2e18(arg0));
    return 0;
}

s32 func_ov000_021c2318(s32 *args) {
    s32 arg3 = func_ov000_021bbe8c(args, 3);
    s32 arg2 = func_ov000_021bbe8c(args, 2);
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000Actor *actor1;
    Ov000Actor *actor2 = NULL;

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        actor1 = func_ov000_021e7fe8(arg3);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg3);
        if (actor1 == NULL) {
            return 0;
        }
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            actor2 = func_ov000_021e7fe8(arg3);
            if (actor2 == NULL) {
                return 0;
            }
        }
    }
    if (arg2 == -1 || arg2 >= 5) {
        arg2 = actor1->unk_72 >> 3;
    }
    if (arg1 == -1 || arg1 >= 8) {
        arg1 = actor1->unk_72 & 7;
    }
    if (arg3 == -2) {
        if (((ScriptVMContextBits *)&data_02183260)->b9) {
            func_ov000_021eac2c((u16)arg2, (s16)arg1, 1);
        } else {
            func_ov000_021eac2c((u16)arg2, (s16)arg1, 0);
            if (actor2 != NULL) {
                func_ov000_021eac2c((u16)arg2, (s16)arg1, 1);
            }
        }
    } else {
        if (data_02153660.flags_00.bits.bit29 && arg2 == 4 && actor1->unk_6E > 7) {
            return 0;
        }
        actor1->flags_A8.bits2_4 = arg1;
        func_ov000_021eb278(actor1, (u16)arg2, (u16)arg1);
        if (actor2 != NULL) {
            actor2->flags_A8.bits2_4 = actor1->flags_A8.bits2_4;
            func_ov000_021eb278(actor2, (u16)arg2, (u16)arg1);
        }
    }
    if (arg0 == 0) {
        func_ov000_021eb1b8(actor1);
        if (actor2 != NULL) {
            func_ov000_021eb1b8(actor2);
        }
    }
    return 0;
}

s32 func_ov000_021c21a8(s32 *args) {
    s32 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000Actor *actor1;
    Ov000Actor *actor2 = NULL;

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
    if (arg1 < 0x80) {
        if (arg2 == -2) {
            if (((ScriptVMContextBits *)&data_02183260)->b9) {
                func_ov000_021eabd0(arg1, 1);
            } else {
                func_ov000_021eabd0(arg1, 0);
                if (actor2 != NULL) {
                    func_ov000_021eabd0(arg1, 1);
                }
            }
        } else {
            func_ov000_021eb220(actor1, arg1);
            if (actor2 != NULL) {
                func_ov000_021eb220(actor2, arg1);
            }
        }
    }
    if (arg0 == 0) {
        func_ov000_021eb1b8(actor1);
        if (actor2 != NULL) {
            func_ov000_021eb1b8(actor2);
        }
    }
    return 0;
}

s32 func_ov000_021c204c(s32 *args) {
    s32 arg3 = func_ov000_021bbe8c(args, 3);
    u16 arg2 = func_ov000_021bbe8c(args, 2) + 1;
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000Actor *actor1;
    Ov000Actor *actor2 = NULL;

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        actor1 = func_ov000_021e7fe8(arg3);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg3);
        if (actor1 == NULL) {
            return 0;
        }
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            actor2 = func_ov000_021e7fe8(arg3);
            if (actor2 == NULL) {
                return 0;
            }
        }
    }
    if (arg3 == -2) {
        actor1->unk_6C = 3;
        if (actor2 != NULL) {
            actor2->unk_6C = 3;
        }
    }
    if (arg2 < 9 && arg1 < 6) {
        func_ov000_021e90d4(actor1, arg2, arg1, arg0);
        if (actor2 != NULL) {
            func_ov000_021e90d4(actor2, arg2, arg1, arg0);
        }
    }
    return 0;
}

s32 func_ov000_021c1ed0(s32 *args) {
    Ov000PosPair pos;
    Ov000PosPair camPos;
    s32 arg4;
    u16 arg1;
    u16 arg0;
    Ov000Actor *actor1;
    Ov000Actor *actor2;

    MapLayerBankA_GetActiveScrollPos(&camPos);
    arg4 = func_ov000_021bbe8c(args, 4);
    pos.x = func_ov000_021bbe8c(args, 3);
    pos.y = func_ov000_021bbe8c(args, 2);
    arg1 = func_ov000_021bbe8c(args, 1);
    arg0 = func_ov000_021bbe8c(args, 0);
    actor2 = NULL;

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
    if (arg4 == -2) {
        actor1->unk_6C = 3;
        if (actor2 != NULL) {
            actor2->unk_6C = 3;
        }
    }
    pos.x += 8;
    if (arg1 < 6) {
        func_ov000_021e77ec(actor1, 0, &pos, arg1, arg0);
        if (actor2 != NULL) {
            func_ov000_021e77ec(actor2, 0, &pos, arg1, arg0);
        }
    }
    return 0;
}

s32 func_ov000_021c1d8c(s32 *args) {
    Ov000PosPair pos;
    s32 arg3 = func_ov000_021bbe8c(args, 3);
    u16 arg0;
    Ov000Actor *actor2;
    Ov000Actor *actor1;

    pos.x = func_ov000_021bbe8c(args, 2);
    pos.y = func_ov000_021bbe8c(args, 1);
    arg0 = func_ov000_021bbe8c(args, 0);
    actor2 = NULL;

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        actor1 = func_ov000_021e7fe8(arg3);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg3);
        if (actor1 == NULL) {
            return 0;
        }
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            actor2 = func_ov000_021e7fe8(arg3);
            if (actor2 == NULL) {
                return 0;
            }
        }
    }
    if (arg3 == -2) {
        actor1->unk_6C = 3;
        if (actor2 != NULL) {
            actor2->unk_6C = 3;
        }
    }
    pos.x += 8;
    func_ov000_021e8f6c(actor1, arg0, &pos);
    if (actor2 != NULL) {
        func_ov000_021e8f6c(actor2, arg0, &pos);
    }
    return 0;
}

s32 func_ov000_021c1b58(s32 *args) {
    Ov000PosPair pos;
    s32 arg3 = func_ov000_021bbe8c(args, 3);
    s32 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000Actor *actor1;
    Ov000Actor *target;
    Ov000Actor *actor2;

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        actor1 = func_ov000_021e7fe8(arg3);
        if (actor1 == NULL) {
            return 0;
        }
        target = func_ov000_021e7fe8(arg2);
        if (target == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg3);
        if (actor1 == NULL) {
            return 0;
        }
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            actor2 = func_ov000_021e7fe8(arg3);
            if (actor2 == NULL) {
                return 0;
            }
        }
        target = func_ov000_021e80b4(arg2);
        if (target == NULL) {
            return 0;
        }
    }
    if (arg3 == -2) {
        actor1->unk_6C = 3;
        if (actor2 != NULL) {
            actor2->unk_6C = 3;
        }
    }
    func_ov000_021e7fcc(target, &pos);
    if (arg1 == 0) {
        if (actor1->unk_00 > target->unk_00) {
            pos.x += actor1->unk_88 + target->unk_88;
        } else if (actor1->unk_00 < target->unk_00) {
            pos.x -= actor1->unk_88 + target->unk_88;
        }
    } else {
        if (actor1->unk_02 > target->unk_02) {
            pos.y += actor1->unk_8A + target->unk_8A;
        } else if (actor1->unk_02 < target->unk_02) {
            pos.y -= actor1->unk_8A + target->unk_8A;
        }
    }
    if (arg0 < 6) {
        func_ov000_021e77ec(actor1, 0, &pos, arg0, 2);
        if (actor2 != NULL) {
            func_ov000_021e77ec(actor2, 0, &pos, arg0, 2);
        }
    }
    return 0;
}

s32 func_ov000_021c1aac(s32 *args) {
    Ov000PosPair pos;
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000Actor *actor = func_ov000_021e80b4(arg1);
    Ov000WarpEntry *entry;

    if (actor == NULL) {
        return 0;
    }
    entry = func_ov000_021ea0c0(data_02182060.unk_8C);
    pos.x = entry->x >> 4;
    pos.y = entry->y >> 4;
    func_ov000_021e8f6c(actor, arg0, &pos);
    actor->flags_A8.bits6_9 = entry->bits0_4;
    return 0;
}

s32 func_ov000_021c195c(s32 *args) {
    Ov000PosPair pos;
    Ov000PosPair camPos;
    s32 arg4;
    u16 arg3;
    u16 arg0;
    Ov000Actor *actor1;
    Ov000Actor *actor2;

    MapLayerBankA_GetActiveScrollPos(&camPos);
    arg4 = func_ov000_021bbe8c(args, 4);
    arg3 = func_ov000_021bbe8c(args, 3);
    pos.x = func_ov000_021bbe8c(args, 2);
    pos.y = func_ov000_021bbe8c(args, 1);
    arg0 = func_ov000_021bbe8c(args, 0);
    if (arg0 == 2) {
        pos.y -= 0xD0;
    }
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
    func_ov000_021e8e24(actor1, arg3, arg0, &pos);
    if (actor2 != NULL) {
        func_ov000_021e8e24(actor2, arg3, arg0, &pos);
    }
    return 0;
}

s32 func_ov000_021c1860(s32 *args) {
    s32 arg2 = func_ov000_021bbe8c(args, 2);
    Ov000Actor *actor1;
    Ov000Actor *actor2 = NULL;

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
    actor1->unk_90 = func_ov000_021bbe8c(args, 1);
    actor1->unk_92 = 0;
    actor1->unk_94 = func_ov000_021bbe8c(args, 0);
    if (actor2 != NULL) {
        actor2->unk_90 = actor1->unk_90;
        actor2->unk_92 = 0;
        actor2->unk_94 = actor1->unk_94;
    }
    return 0;
}

s32 func_ov000_021c173c(s32 *args) {
    s32 arg2 = func_ov000_021bbe8c(args, 2);
    Ov000Actor *actor1;
    Ov000Actor *actor2 = NULL;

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
    actor1->unk_96 = func_ov000_021bbe8c(args, 1);
    actor1->unk_98 = func_ov000_021bbe8c(args, 0);
    actor1->unk_9A = 0;
    actor1->unk_92 = 0;
    actor1->unk_94 = HW_Div(actor1->unk_96, actor1->unk_98) << 1;
    if (actor2 != NULL) {
        actor2->unk_96 = actor1->unk_96;
        actor2->unk_98 = actor1->unk_98;
        actor2->unk_9A = 0;
        actor2->unk_92 = 0;
        actor2->unk_94 = actor1->unk_94;
    }
    return 0;
}

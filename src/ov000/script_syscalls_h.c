/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000FieldWarpFlags98 {
    /* 0x00 */ u8 unk_00[0x98];
    /* 0x98 */ struct {
        u16 bit0 : 1;
        u16 bits1_4 : 4;
        u16 bit5 : 1;
        u16 rest : 10;
    } flags_98;
} Ov000FieldWarpFlags98;

typedef struct Ov000Actor {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ u16 unk_64;
    /* 0x66 */ u8 unk_66[0x0C];
    /* 0x72 */ u16 unk_72;
    /* 0x74 */ u8 unk_74[0x02];
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u8 unk_78[0x04];
    /* 0x7C */ u16 unk_7C;
    /* 0x7E */ u8 unk_7E[0x2A];
    /* 0xA8 */ struct {
        u32 bit0 : 1;
        u32 bits1_4 : 4;
        u32 bit5 : 1;
        u32 bits6_9 : 4;
        u32 bit10 : 1;
        u32 bits11_30 : 20;
        u32 bit31 : 1;
    } flags_A8;
} Ov000Actor;


extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern void func_ov000_021bbec0(s32 *args, s32 index, s32 val);
extern void func_ov000_021e7fcc(Ov000Actor *actor, Vec2s *pos);
extern Ov000Actor *func_ov000_021e7fe8(s32 index);
extern Ov000Actor *func_ov000_021e80b4(s32 index);
extern void func_ov000_021e81dc(u16 dir, s32 mode);
extern void func_ov000_021e8238(Vec2s *pos, s32 mode);
extern void func_ov000_021e8344(Ov000Actor *actor, u16 dir);
extern void func_ov000_021e8374(Ov000Actor *actor, Vec2s *pos);
extern void func_ov000_021e9cc4(Ov000Actor *actor);
extern void func_ov000_021e9e20(s32 arg0, s32 arg1);
extern void func_ov000_021eaa14(u16 arg0, s32 mode);
extern void func_ov000_021eaacc(s16 arg0, s32 mode);
extern void func_ov000_021eab28(u16 arg0, s32 mode);
extern void func_ov000_021eace8(u16 targetId, u16 arg1);
extern void func_ov000_021ead70(Ov000Actor *actor, u16 targetId, u16 arg2);
extern void func_ov000_021eadb4(Ov000Actor *actor, u16 arg1);
extern void func_ov000_021eae08(Ov000Actor *actor, s16 arg1);
extern void func_ov000_021eae6c(Ov000Actor *actor, u16 arg1);
extern void func_ov000_021eb120(Ov000Actor *actor);

s32 func_ov000_021c16a4(s32 *args);
s32 func_ov000_021c1684(void);
s32 func_ov000_021c1650(s32 *args);
s32 ScriptSys_SetActorFlags(s32 *args);
s32 ScriptSys_SetActorPos(s32 *args);
s32 ScriptSys_GetActorPos(s32 *args);
s32 ScriptSys_SetActorDir(s32 *args);
s32 ScriptSys_GetActorDir(s32 *args);
s32 ScriptSys_FaceActor(s32 *args);
s32 func_ov000_021c0ea8(s32 *args);
s32 func_ov000_021c0d60(s32 *args);
s32 ScriptSys_SetActorAnim(s32 *args);

s32 func_ov000_021c16a4(s32 *args) {
    s32 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000Actor *actor;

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
    if (actor->flags_A8.bit0) {
        func_ov000_021bbe98(!actor->flags_A8.bit31);
    } else {
        func_ov000_021bbe98(0);
    }
    return 0;
}

s32 func_ov000_021c1684(void) {
    func_ov000_021e9e20(1, 0);
    return 0;
}

s32 func_ov000_021c1650(s32 *args) {
    s32 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000Actor *actor = func_ov000_021e80b4(arg0);

    if (actor == NULL) {
        return 0;
    }
    func_ov000_021e9cc4(actor);
    return 0;
}

s32 ScriptSys_SetActorFlags(s32 *args) {
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000Actor *actor2 = NULL;
    Ov000Actor *actor1;

    if (arg1 == -2) {
        switch (arg0) {
        case 0:
            ((Ov000FieldWarpFlags98 *)&g_FieldWarpState)->flags_98.bit0 = 0;
            break;
        case 1:
            ((Ov000FieldWarpFlags98 *)&g_FieldWarpState)->flags_98.bit0 = 1;
            break;
        default:
            if (arg0 < 0x15) {
                if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
                    func_ov000_021eab28(arg0, 1);
                } else {
                    func_ov000_021eab28(arg0, 0);
                }
            }
            break;
        }
        return 0;
    }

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

    if (arg0 < 0x15) {
        func_ov000_021eae6c(actor1, arg0);
        if (actor2 != NULL) {
            func_ov000_021eae6c(actor2, arg0);
        }
    }
    return 0;
}

s32 ScriptSys_SetActorPos(s32 *args) {
    s32 arg2;
    Ov000Actor *actor1;
    Ov000Actor *actor2;
    Vec2s pos;

    arg2 = func_ov000_021bbe8c(args, 2);
    pos.x = func_ov000_021bbe8c(args, 1);
    pos.y = func_ov000_021bbe8c(args, 0);
    actor2 = NULL;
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

    pos.x += 8;
    pos.y += 0x10;
    if (arg2 == -2) {
        if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
            func_ov000_021e8238(&pos, 1);
        } else {
            func_ov000_021e8238(&pos, 0);
            if (actor2 != NULL) {
                func_ov000_021e8238(&pos, 1);
            }
        }
    } else {
        func_ov000_021e8374(actor1, &pos);
        if (actor2 != NULL) {
            func_ov000_021e8374(actor2, &pos);
        }
    }
    return 0;
}

s32 ScriptSys_GetActorPos(s32 *args) {
    s32 arg2 = func_ov000_021bbe8c(args, 2);
    Vec2s pos;
    Ov000Actor *actor;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        actor = func_ov000_021e7fe8(arg2);
        if (actor == NULL) {
            return 0;
        }
    } else {
        actor = func_ov000_021e80b4(arg2);
        if (actor == NULL) {
            return 0;
        }
    }
    func_ov000_021e7fcc(actor, &pos);
    func_ov000_021bbec0(args, 1, pos.x - 8);
    func_ov000_021bbec0(args, 0, pos.y - 0x10);
    return 0;
}

s32 ScriptSys_SetActorDir(s32 *args) {
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000Actor *actor2 = NULL;
    Ov000Actor *actor1;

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

    if (arg0 < 8) {
        if (arg1 == -2) {
            if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
                func_ov000_021e81dc(arg0, 1);
            } else {
                func_ov000_021e81dc(arg0, 0);
                if (actor2 != NULL) {
                    func_ov000_021e81dc(arg0, 1);
                }
            }
        } else {
            func_ov000_021e8344(actor1, arg0);
            if (actor2 != NULL) {
                func_ov000_021e8344(actor2, arg0);
            }
        }
    }
    return 0;
}

s32 ScriptSys_GetActorDir(s32 *args) {
    s32 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000Actor *actor;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        actor = func_ov000_021e7fe8(arg0);
        if (actor == NULL) {
            func_ov000_021bbe98(0);
            return 0;
        }
    } else {
        actor = func_ov000_021e80b4(arg0);
        if (actor == NULL) {
            func_ov000_021bbe98(0);
            return 0;
        }
    }
    func_ov000_021bbe98(actor->unk_72 & 7);
    return 0;
}

s32 ScriptSys_FaceActor(s32 *args) {
    s32 arg2 = func_ov000_021bbe8c(args, 2);
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000Actor *actor1;
    Ov000Actor *actor2;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        actor1 = func_ov000_021e7fe8(arg2);
        if (actor1 == NULL) {
            return 0;
        }
        actor2 = func_ov000_021e7fe8(arg1);
        if (actor2 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg2);
        if (actor1 == NULL) {
            return 0;
        }
        actor2 = func_ov000_021e80b4(arg1);
        if (actor2 == NULL) {
            return 0;
        }
    }

    if (arg2 == -2) {
        func_ov000_021eace8(actor2->unk_64, arg0);
    } else {
        func_ov000_021ead70(actor1, actor2->unk_64, arg0);
    }
    return 0;
}

s32 func_ov000_021c0ea8(s32 *args) {
    s32 arg1;
    s32 arg0;
    Ov000Actor *actor1;
    Ov000Actor *actor2;

    arg1 = func_ov000_021bbe8c(args, 1);
    arg0 = func_ov000_021bbe8c(args, 0);
    actor2 = NULL;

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
            func_ov000_021eaacc(arg0, 1);
        } else {
            func_ov000_021eaacc(arg0, 0);
            if (actor2 != NULL) {
                func_ov000_021eaacc(arg0, 0);
            }
        }
    } else {
        func_ov000_021eae08(actor1, arg0);
        if (actor2 != NULL) {
            func_ov000_021eae08(actor2, arg0);
        }
    }
    return 0;
}

s32 func_ov000_021c0d60(s32 *args) {
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000Actor *actor2 = NULL;
    Ov000Actor *actor1;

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
            func_ov000_021eaa14(arg0, 1);
        } else {
            func_ov000_021eaa14(arg0, 0);
            if (actor2 != NULL) {
                func_ov000_021eaa14(arg0, 0);
            }
        }
    } else {
        func_ov000_021eadb4(actor1, arg0);
        if (actor2 != NULL) {
            func_ov000_021eadb4(actor2, arg0);
        }
    }
    return 0;
}

s32 ScriptSys_SetActorAnim(s32 *args) {
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    s32 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000Actor *actor2 = NULL;
    Ov000Actor *actor1;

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

    if (arg0 >= -4 && arg0 <= 8) {
        actor1->unk_76 = (s16)arg0;
        switch (arg0) {
        case -4:
        case -3:
        case 5:
        case 6:
        case 7:
        case 8:
            func_ov000_021eb120(actor1);
            break;
        default:
            break;
        }

        if (actor2 != NULL) {
            actor2->unk_76 = actor1->unk_76;
            actor2->unk_7C = actor1->unk_7C;
        }
    }
    return 0;
}

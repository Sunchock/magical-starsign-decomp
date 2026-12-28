/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "field_dialog.h"
#include "gfx.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000WarpPosEntry {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ u16 bits0_4 : 5;
    u16 rest : 11;
} Ov000WarpPosEntry;


extern s32 HW_Div(s32 num, s32 den);

extern void MapLayerBankA_GetActiveScrollPos(Vec2s *outPos);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern void func_ov000_021e77ec(FieldActor *actor, s32 arg1, Vec2s *pos, u16 arg3, u16 arg4);
extern void func_ov000_021e7fcc(FieldActor *actor, Vec2s *outPos);
extern FieldActor *func_ov000_021e7fe8(s32 index);
extern FieldActor *func_ov000_021e80b4(s32 index);
extern void func_ov000_021e8e24(FieldActor *actor, u16 arg1, u16 arg2, Vec2s *pos);
extern void func_ov000_021e8f6c(FieldActor *actor, u16 arg1, Vec2s *pos);
extern void func_ov000_021e90d4(FieldActor *actor, u16 arg1, u16 arg2, u16 arg3);
extern Ov000WarpPosEntry *func_ov000_021ea0c0(u16 index);
extern void func_ov000_021eabd0(u16 arg0, s32 arg1);
extern void func_ov000_021eac2c(u16 arg0, s16 arg1, s32 arg2);
extern void func_ov000_021eb1b8(FieldActor *actor);
extern void func_ov000_021eb220(FieldActor *actor, u16 arg1);
extern void func_ov000_021eb278(FieldActor *actor, u16 arg1, u16 arg2);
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

    if (g_FieldGfxState.flags_00.bits.bits26_27 == 1) {
        if (g_FieldActiveObjState.unk_C6 != func_ov000_021f2e18(arg0)) {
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
    FieldActor *actor1;
    FieldActor *actor2 = NULL;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        actor1 = func_ov000_021e7fe8(arg3);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg3);
        if (actor1 == NULL) {
            return 0;
        }
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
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
        if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
            func_ov000_021eac2c((u16)arg2, (s16)arg1, 1);
        } else {
            func_ov000_021eac2c((u16)arg2, (s16)arg1, 0);
            if (actor2 != NULL) {
                func_ov000_021eac2c((u16)arg2, (s16)arg1, 1);
            }
        }
    } else {
        if (g_FieldGfxState.flags_00.bits.bit29 && arg2 == 4 && actor1->unk_6E > 7) {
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
    FieldActor *actor1;
    FieldActor *actor2 = NULL;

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
    if (arg1 < 0x80) {
        if (arg2 == -2) {
            if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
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
    FieldActor *actor1;
    FieldActor *actor2 = NULL;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        actor1 = func_ov000_021e7fe8(arg3);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg3);
        if (actor1 == NULL) {
            return 0;
        }
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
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
    Vec2s pos;
    Vec2s camPos;
    s32 arg4;
    u16 arg1;
    u16 arg0;
    FieldActor *actor1;
    FieldActor *actor2;

    MapLayerBankA_GetActiveScrollPos(&camPos);
    arg4 = func_ov000_021bbe8c(args, 4);
    pos.x = func_ov000_021bbe8c(args, 3);
    pos.y = func_ov000_021bbe8c(args, 2);
    arg1 = func_ov000_021bbe8c(args, 1);
    arg0 = func_ov000_021bbe8c(args, 0);
    actor2 = NULL;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        actor1 = func_ov000_021e7fe8(arg4);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg4);
        if (actor1 == NULL) {
            return 0;
        }
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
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
    Vec2s pos;
    s32 arg3 = func_ov000_021bbe8c(args, 3);
    u16 arg0;
    FieldActor *actor2;
    FieldActor *actor1;

    pos.x = func_ov000_021bbe8c(args, 2);
    pos.y = func_ov000_021bbe8c(args, 1);
    arg0 = func_ov000_021bbe8c(args, 0);
    actor2 = NULL;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        actor1 = func_ov000_021e7fe8(arg3);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg3);
        if (actor1 == NULL) {
            return 0;
        }
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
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
    Vec2s pos;
    s32 arg3 = func_ov000_021bbe8c(args, 3);
    s32 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    FieldActor *actor1;
    FieldActor *target;
    FieldActor *actor2;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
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
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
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
        if (actor1->x > target->x) {
            pos.x += actor1->unk_88 + target->unk_88;
        } else if (actor1->x < target->x) {
            pos.x -= actor1->unk_88 + target->unk_88;
        }
    } else {
        if (actor1->y > target->y) {
            pos.y += actor1->unk_8A + target->unk_8A;
        } else if (actor1->y < target->y) {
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
    Vec2s pos;
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    FieldActor *actor = func_ov000_021e80b4(arg1);
    Ov000WarpPosEntry *entry;

    if (actor == NULL) {
        return 0;
    }
    entry = func_ov000_021ea0c0(g_FieldWarpState.unk_8C);
    pos.x = entry->x >> 4;
    pos.y = entry->y >> 4;
    func_ov000_021e8f6c(actor, arg0, &pos);
    actor->flags_A8.bits6_9 = entry->bits0_4;
    return 0;
}

s32 func_ov000_021c195c(s32 *args) {
    Vec2s pos;
    Vec2s camPos;
    s32 arg4;
    u16 arg3;
    u16 arg0;
    FieldActor *actor1;
    FieldActor *actor2;

    MapLayerBankA_GetActiveScrollPos(&camPos);
    arg4 = func_ov000_021bbe8c(args, 4);
    arg3 = func_ov000_021bbe8c(args, 3);
    pos.x = func_ov000_021bbe8c(args, 2);
    pos.y = func_ov000_021bbe8c(args, 1);
    arg0 = func_ov000_021bbe8c(args, 0);
    if (arg0 == 2) {
        pos.y -= 0xD0;
    }
    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        actor1 = func_ov000_021e7fe8(arg4);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg4);
        if (actor1 == NULL) {
            return 0;
        }
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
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
    FieldActor *actor1;
    FieldActor *actor2 = NULL;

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
    FieldActor *actor1;
    FieldActor *actor2 = NULL;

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

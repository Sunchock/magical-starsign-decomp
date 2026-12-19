/* Reverse emission order for mwccarm 1.2/sp4 */

#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "game_state.h"
#include "gfx.h"
#include "types.h"
#include "arm9_common.h"

typedef struct FieldWarpCond {
    u32 id : 12;
    u32 type : 2;
    u32 op : 2;
    u32 value : 16;
} FieldWarpCond;

typedef struct FieldExitFlagBits {
    u32 unk_0_3 : 4;
    u32 bit4 : 1;
    u32 bit5 : 1;
    u32 unk_6_29 : 24;
    u32 bit30 : 1;
    u32 bit31 : 1;
} FieldExitFlagBits;

extern u16 Field_DirGetOpposite(u16 arg0);
extern u16 func_ov000_021cdb64(u32 arg0);
extern void Field_DirGetDelta(u16 arg0, s16 *outX, s16 *outY);
extern void FieldEff_ResetAll(void);
extern void FieldParticle_ResetSystem(void);
extern void func_ov000_021e7fcc(FieldActor *actor, Vec2s *outPos);
extern FieldActor *func_ov000_021e8194(u16 idx);
extern void func_ov000_021e8374(FieldActor *actor, const Vec2s *pos);
extern void func_ov000_021e8d94(FieldActor *actor);
extern void func_ov000_021e90d4(FieldActor *actor, u16 dir, u16 speedIdx, s32 dist);
extern void func_ov000_021e9e20(s32 arg0, s32 arg1);

void Field_EnterEventMode(u16 arg0) {
    g_FieldState.flags_CB0.bits.bit0 = 1;
    g_FieldGfxState.flags_00.bits.mode = 1;
    g_FieldState.flags_CB0.bits.bit3 = 0;
    g_FieldEventState.unk_90 = arg0;
    g_FieldState.flags_CB0.bits.bit4 = 0;
    FieldParticle_ResetSystem();
    FieldEff_ResetAll();
}

void Field_ExitEventMode(u32 mode) {
    g_FieldGfxState.flags_00.bits.mode = mode;
    g_FieldState.flags_CB0.bits.bit0 = 0;
    g_FieldState.flags_CB0.bits.bit3 = 0;
    g_FieldState.flags_CB0.bits.bit4 = 0;
    g_FieldState.flags_CB4 |= 2;
    g_FieldWarpState.flags_98.bit6 = 0;
    g_FieldEventState.unk_A6 = 10;
    if (g_FieldGfxState.flags_00.bits.bit29) {
        if (g_FieldEventState.unk_92 == 0) {
            g_FieldEventState.unk_A6 = 0;
        }
    }
}

BOOL Field_EvalCondition(const FieldWarpCond *cond) {
    u32 val;

    if (cond->op == 4) {
        return TRUE;
    }

    val = 0;
    switch (cond->type) {
    case 0:
        val = StoryFlag_Get((u16)cond->id);
        break;
    case 1:
        val = EventVar_GetNibble((u16)cond->id);
        break;
    case 2:
        val = AuxFlagB_GetByte((u16)cond->id);
        break;
    case 3:
        val = AuxFlagC_GetU16((u16)cond->id);
        break;
    }

    switch (cond->op) {
    case 0:
        return val == cond->value;
    case 1:
        return val != cond->value;
    case 2:
        return val > cond->value;
    case 3:
        return val < cond->value;
    default:
        return FALSE;
    }
}

BOOL Field_RollPercentChance(s32 rateIdx) {
    u32 roll = HW_DivMod(Anim_RandU16(), 100);

    switch (rateIdx) {
    case 0:
        return TRUE;
    case 1:
        return roll < 80;
    case 2:
        return roll < 60;
    case 3:
        return roll < 40;
    case 4:
        return roll < 20;
    case 5:
        return roll == 0;
    default:
        return FALSE;
    }
}

void Field_SetWarpExitFlags(const FieldExitFlagBits *entry, u32 arg1) {
    u16 dir = func_ov000_021cdb64(arg1);

    if (!entry->bit30) {
        return;
    }
    g_FieldState.flags_CB0.bits.bit22 = 1;
    g_FieldState.flags_CB0.bits.bit23 = entry->bit4;
    g_FieldState.flags_CB0.bits.bit24 = entry->bit5;
    g_FieldState.flags_CB0.bits.bits27_30 = dir;
}

void Field_StartWarpWalkOut(void) {
    FieldActor *actor;
    u16 dir;

    g_FieldState.flags_CB0.bits.bit25 = 0;
    if (g_FieldState.flags_CB0.bits.bit0) {
        return;
    }
    if (!g_FieldState.flags_CB0.bits.bit22) {
        return;
    }
    if (g_FieldState.flags_CB0.bits.bit23) {
        return;
    }

    actor = func_ov000_021e8194(0);
    dir = ((actor->unk_72 >> 3) == 2) ? 3 : 2;
    actor->unk_6C = 3;
    func_ov000_021e90d4(actor, g_FieldState.flags_CB0.bits.bits27_30, dir, 0x40);
    g_FieldTransitionState.unk_F8 = 0x20;
    g_FieldState.flags_CB0.bits.bit25 = 1;
}

void Field_SetupPartyWarpExit(void) {
    Vec2s pos;
    Vec2s step;
    u16 i;
    FieldActor *actor;

    g_FieldState.flags_CB0.bits.bit26 = 0;
    if (g_FieldState.flags_CB0.bits.bit0) {
        return;
    }
    if (!g_FieldState.flags_CB0.bits.bit22) {
        return;
    }
    if (g_FieldState.flags_CB0.bits.bit24) {
        return;
    }

    actor = func_ov000_021e8194(0);
    actor->unk_6C = 3;
    func_ov000_021e90d4(actor, g_FieldState.flags_CB0.bits.bits27_30, 2, 0x20);
    g_FieldTransitionState.unk_F8 = 0x20;
    g_FieldState.flags_CB0.bits.bit26 = 1;
    func_ov000_021e7fcc(actor, &pos);
    Field_DirGetDelta(Field_DirGetOpposite(g_FieldState.flags_CB0.bits.bits27_30), &step.x, &step.y);
    step.x <<= 4;
    step.y <<= 4;
    pos.x += step.x;
    pos.y += step.y;
    i = 1;
    do {
        FieldActor *member = func_ov000_021e8194(i);
        if (member->flags_A8.bit0) {
            func_ov000_021e8374(member, &pos);
            pos.x += step.x;
            pos.y += step.y;
        }
        i++;
    } while (i < 6);
    func_ov000_021e9e20(1, 0);
}

void Field_ClearWarpExitFlags(void) {
    FieldActor *actor = func_ov000_021e8194(0);

    if (g_FieldState.flags_CB0.bits.bit26) {
        func_ov000_021e8d94(actor);
    }
    g_FieldState.flags_CB0.bits.bit22 = 0;
    g_FieldState.flags_CB0.bits.bit23 = 0;
    g_FieldState.flags_CB0.bits.bit24 = 0;
    g_FieldState.flags_CB0.bits.bit25 = 0;
    g_FieldState.flags_CB0.bits.bit26 = 0;
}

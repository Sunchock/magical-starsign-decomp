/* Reverse emission order for mwccarm 1.2/sp4 */

#include "types.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"

extern FieldEffectHandler data_ov000_021f8ef0[];
extern FieldEffectHandler data_ov000_021f8ef4[];
extern FieldEffectHandler data_ov000_021f8ef8[];

FieldActor *func_ov000_021e8194(u16 index);
void func_ov000_021d5f28(s32 actorIdx, s16 *outPos);
s32 func_ov000_021d6738(s32 slot, u8 animId, u16 frame, s32 unk3, s32 unk4, s32 x, s32 y, s32 unk7);
s32 func_ov000_021da7e4(s32 arg0);

void FieldEff_ActorO_Update(s32 param0, FieldEffectWork *work);
void FieldEff_ActorO_Draw(FieldEffectWork *work);
void FieldEff_ActorO_Dispatch(s32 param0, FieldEffectWork *work);

void FieldEff_ActorN_Update(s32 param0, FieldEffectWork *work);
void FieldEff_ActorN_Draw(FieldEffectWork *work);
void FieldEff_ActorN_Dispatch(s32 param0, FieldEffectWork *work);

void FieldEff_ActorM_Update(s32 param0, FieldEffectWork *work);
void FieldEff_ActorM_Draw(FieldEffectWork *work);
void FieldEff_ActorM_Dispatch(s32 param0, FieldEffectWork *work);

void FieldEff_ActorO_Update(s32 param0, FieldEffectWork *work) {
    s32 tmp;
    u16 actorIdx;
    FieldActor *actor;

    (void)param0;
    tmp = func_ov000_021da7e4(4);
    if (tmp == -1) {
        tmp = 0;
    }
    actorIdx = (u16)tmp;
    actor = func_ov000_021e8194(actorIdx);
    func_ov000_021d5f28(actorIdx, &work->u.actor.targetX);
    work->u.actor.targetY += 4;
    if (work->timer == 0) {
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            work->u.actor.dualScreen = 1;
        } else {
            work->u.actor.dualScreen = 0;
        }
        work->u.actor.unk_10 = (u8)actor->unk_A0;
        work->u.actor.animId = 0;
        work->u.actor.unk_06 = 0;
        work->u.actor.x = work->u.actor.targetX;
        work->u.actor.y = work->u.actor.targetY;
    }
    FieldEff_ActorO_Draw(work);
    if (work->timer == 0x77) {
        work->flags.bits.active = 0;
    }
}

void FieldEff_ActorO_Draw(FieldEffectWork *work) {
    func_ov000_021d6738(0, work->u.actor.animId, work->u.actor.unk_06, 0x7fff, 0,
                        work->u.actor.x, work->u.actor.y, 2);
    work->u.actor.unk_06++;
}

void FieldEff_ActorO_Dispatch(s32 param0, FieldEffectWork *work) {
    data_ov000_021f8ef8[work->state](param0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

void FieldEff_ActorN_Update(s32 param0, FieldEffectWork *work) {
    s32 tmp;
    u16 actorIdx;
    FieldActor *actor;

    (void)param0;
    tmp = func_ov000_021da7e4(5);
    if (tmp == -1) {
        tmp = 0;
    }
    actorIdx = (u16)tmp;
    actor = func_ov000_021e8194(actorIdx);
    func_ov000_021d5f28(actorIdx, &work->u.actor.targetX);
    work->u.actor.targetY += 4;
    if (work->timer == 0) {
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            work->u.actor.dualScreen = 1;
        } else {
            work->u.actor.dualScreen = 0;
        }
        work->u.actor.unk_10 = (u8)actor->unk_A0;
        work->u.actor.animId = 0;
        work->u.actor.unk_06 = 0;
        work->u.actor.x = work->u.actor.targetX;
        work->u.actor.y = work->u.actor.targetY;
    }
    FieldEff_ActorN_Draw(work);
    if (work->timer == 0x77) {
        work->flags.bits.active = 0;
    }
}

void FieldEff_ActorN_Draw(FieldEffectWork *work) {
    func_ov000_021d6738(0, work->u.actor.animId, work->u.actor.unk_06, 0x7fff, 0,
                        work->u.actor.x, work->u.actor.y, 2);
    work->u.actor.unk_06++;
}

void FieldEff_ActorN_Dispatch(s32 param0, FieldEffectWork *work) {
    data_ov000_021f8ef4[work->state](param0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

void FieldEff_ActorM_Update(s32 param0, FieldEffectWork *work) {
    s32 tmp;
    u16 actorIdx;
    FieldActor *actor;

    (void)param0;
    tmp = func_ov000_021da7e4(6);
    if (tmp == -1) {
        tmp = 0;
    }
    actorIdx = (u16)tmp;
    actor = func_ov000_021e8194(actorIdx);
    func_ov000_021d5f28(actorIdx, &work->u.actor.targetX);
    work->u.actor.targetY += 4;
    if (work->timer == 0) {
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            work->u.actor.dualScreen = 1;
        } else {
            work->u.actor.dualScreen = 0;
        }
        work->u.actor.unk_10 = (u8)actor->unk_A0;
        work->u.actor.animId = 0;
        work->u.actor.unk_06 = 0;
        work->u.actor.x = work->u.actor.targetX;
        work->u.actor.y = work->u.actor.targetY;
    }
    FieldEff_ActorM_Draw(work);
    if (work->timer == 0x77) {
        work->flags.bits.active = 0;
    }
}

void FieldEff_ActorM_Draw(FieldEffectWork *work) {
    func_ov000_021d6738(0, work->u.actor.animId, work->u.actor.unk_06, 0x7fff, 0,
                        work->u.actor.x, work->u.actor.y, 2);
    work->u.actor.unk_06++;
}

void FieldEff_ActorM_Dispatch(s32 param0, FieldEffectWork *work) {
    data_ov000_021f8ef0[work->state](param0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

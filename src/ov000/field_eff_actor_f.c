/* Reverse emission order for mwccarm 1.2/sp4 */

#include "types.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"

extern FieldEffectHandler data_ov000_021f8ef0[];
extern FieldEffectHandler data_ov000_021f8ef4[];
extern FieldEffectHandler data_ov000_021f8ef8[];

FieldActor *func_ov000_021e8194(u16 index);
void FieldActor_GetScreenPos(s32 actorIdx, s16 *outPos);
s32 FieldEff_DrawAnimSeq4Nested(s32 slot, u8 animId, u16 frame, s32 unk3, s32 unk4, s32 x, s32 y, s32 unk7);
s32 FieldParty_FindMemberSlot(s32 arg0);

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
    tmp = FieldParty_FindMemberSlot(4);
    if (tmp == -1) {
        tmp = 0;
    }
    actorIdx = (u16)tmp;
    actor = func_ov000_021e8194(actorIdx);
    FieldActor_GetScreenPos(actorIdx, &work->u.actor.targetX);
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
    FieldEff_DrawAnimSeq4Nested(0, work->u.actor.animId, work->u.actor.unk_06, 0x7fff, 0,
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
    tmp = FieldParty_FindMemberSlot(5);
    if (tmp == -1) {
        tmp = 0;
    }
    actorIdx = (u16)tmp;
    actor = func_ov000_021e8194(actorIdx);
    FieldActor_GetScreenPos(actorIdx, &work->u.actor.targetX);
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
    FieldEff_DrawAnimSeq4Nested(0, work->u.actor.animId, work->u.actor.unk_06, 0x7fff, 0,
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
    tmp = FieldParty_FindMemberSlot(6);
    if (tmp == -1) {
        tmp = 0;
    }
    actorIdx = (u16)tmp;
    actor = func_ov000_021e8194(actorIdx);
    FieldActor_GetScreenPos(actorIdx, &work->u.actor.targetX);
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
    FieldEff_DrawAnimSeq4Nested(0, work->u.actor.animId, work->u.actor.unk_06, 0x7fff, 0,
                        work->u.actor.x, work->u.actor.y, 2);
    work->u.actor.unk_06++;
}

void FieldEff_ActorM_Dispatch(s32 param0, FieldEffectWork *work) {
    data_ov000_021f8ef0[work->state](param0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

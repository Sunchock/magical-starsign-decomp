/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"

extern FieldEffectHandler data_ov000_021f8ee4[];
extern FieldEffectHandler data_ov000_021f8ee8[];
extern FieldEffectHandler data_ov000_021f8eec[];

FieldActor *func_ov000_021e8194(u16 index);
void FieldActor_GetScreenPos(s32 actorIdx, s16 *outPos);
s32 FieldEff_DrawAnimSeq4Nested(s32 slot, u8 animId, u16 frame, s32 unk3, s32 unk4, s32 x, s32 y, s32 unk7);
s32 FieldParty_FindMemberSlot(s32 arg0);

void FieldEff_ActorL_Update(s32 param0, FieldEffectWork *work);
void FieldEff_ActorL_Draw(FieldEffectWork *work);
void FieldEff_ActorL_Dispatch(s32 param0, FieldEffectWork *work);
void FieldEff_ActorK_Update(s32 param0, FieldEffectWork *work);
void FieldEff_ActorK_Draw(FieldEffectWork *work);
void FieldEff_ActorK_Dispatch(s32 param0, FieldEffectWork *work);
void FieldEff_ActorJ_Update(s32 param0, FieldEffectWork *work);
void FieldEff_ActorJ_Draw(FieldEffectWork *work);
void FieldEff_ActorJ_Dispatch(s32 param0, FieldEffectWork *work);

void FieldEff_ActorL_Update(s32 param0, FieldEffectWork *work) {
    s32 idx;
    u16 actorIdx;
    FieldActor *actor;

    (void)param0;
    idx = FieldParty_FindMemberSlot(7);
    if (idx == -1) {
        idx = 0;
    }
    actorIdx = (u16)idx;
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
    FieldEff_ActorL_Draw(work);
    if (work->timer == 0x77) {
        work->flags.bits.active = 0;
    }
}

void FieldEff_ActorL_Draw(FieldEffectWork *work) {
    FieldEff_DrawAnimSeq4Nested(0, work->u.actor.animId, work->u.actor.unk_06, 0x7FFF, 0, work->u.actor.x, work->u.actor.y, 2);
    work->u.actor.unk_06++;
}

void FieldEff_ActorL_Dispatch(s32 param0, FieldEffectWork *work) {
    data_ov000_021f8eec[work->state](param0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

void FieldEff_ActorK_Update(s32 param0, FieldEffectWork *work) {
    FieldActor *actor;

    (void)param0;
    actor = func_ov000_021e8194(0);
    FieldActor_GetScreenPos(0, &work->u.actor.targetX);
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
    FieldEff_ActorK_Draw(work);
    if (work->timer == 0x77) {
        work->flags.bits.active = 0;
    }
}

void FieldEff_ActorK_Draw(FieldEffectWork *work) {
    FieldEff_DrawAnimSeq4Nested(0, work->u.actor.animId, work->u.actor.unk_06, 0x7FFF, 0, work->u.actor.x, work->u.actor.y, 2);
    work->u.actor.unk_06++;
}

void FieldEff_ActorK_Dispatch(s32 param0, FieldEffectWork *work) {
    data_ov000_021f8ee8[work->state](param0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

void FieldEff_ActorJ_Update(s32 param0, FieldEffectWork *work) {
    FieldActor *actor;

    (void)param0;
    actor = func_ov000_021e8194(0);
    FieldActor_GetScreenPos(0, &work->u.actor.targetX);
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
    FieldEff_ActorJ_Draw(work);
    if (work->timer == 0x77) {
        work->flags.bits.active = 0;
    }
}

void FieldEff_ActorJ_Draw(FieldEffectWork *work) {
    FieldEff_DrawAnimSeq4Nested(0, work->u.actor.animId, work->u.actor.unk_06, 0x7FFF, 0, work->u.actor.x, work->u.actor.y, 2);
    work->u.actor.unk_06++;
}

void FieldEff_ActorJ_Dispatch(s32 param0, FieldEffectWork *work) {
    data_ov000_021f8ee4[work->state](param0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

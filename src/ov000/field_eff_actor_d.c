/* Reverse emission order for mwccarm 1.2/sp4 */
#include "field_actor.h"
#include "field_core.h"
#include "field_map.h"

extern FieldEffectHandler data_ov000_021f8ed4[];
extern FieldEffectHandler data_ov000_021f8ed8[];
extern u16 data_ov000_021f8edc[];
extern FieldEffectHandler data_ov000_021f8ee0[];

extern s32 FieldParty_FindMemberSlot(s32 arg0);
extern FieldActor *func_ov000_021e8194(u16 index);
extern void FieldActor_GetScreenPos(s32 actorIdx, s16 *outPos);
extern s32 FieldEff_DrawAnimSeq4Nested(s32 slot, u8 animId, u16 frame, s32 unk3, s32 unk4, s32 x, s32 y, s32 unk7);

void FieldEff_ActorI_Update(s32 param0, FieldEffectWork *work);
void FieldEff_ActorI_Draw(FieldEffectWork *work);
void FieldEff_ActorI_Dispatch(s32 param0, FieldEffectWork *work);
void FieldEff_ActorH_Update(s32 param0, FieldEffectWork *work);
void FieldEff_ActorH_Draw(FieldEffectWork *work);
void FieldEff_ActorH_Dispatch(s32 param0, FieldEffectWork *work);
void FieldEff_ActorG_Update(s32 param0, FieldEffectWork *work);
void FieldEff_ActorG_Draw(FieldEffectWork *work);
void FieldEff_ActorG_Dispatch(s32 param0, FieldEffectWork *work);

void FieldEff_ActorI_Update(s32 param0, FieldEffectWork *work) {
    FieldActor *actor;
    u16 actorIdx;
    s32 idx;

    (void)param0;
    idx = FieldParty_FindMemberSlot(3);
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
    FieldEff_ActorI_Draw(work);
    if (work->timer == 0x77) {
        work->flags.bits.active = 0;
    }
}

void FieldEff_ActorI_Draw(FieldEffectWork *work) {
    FieldEff_DrawAnimSeq4Nested(0, work->u.actor.animId, work->u.actor.unk_06, 0x7FFF, 0,
                          work->u.actor.x, work->u.actor.y, 2);
    work->u.actor.unk_06++;
}

void FieldEff_ActorI_Dispatch(s32 param0, FieldEffectWork *work) {
    data_ov000_021f8ee0[work->state](param0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

void FieldEff_ActorH_Update(s32 param0, FieldEffectWork *work) {
    FieldActor *actor;
    u16 actorIdx;
    s32 idx;

    (void)param0;
    idx = FieldParty_FindMemberSlot(4);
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
    FieldEff_ActorH_Draw(work);
    if (work->timer == 0x77) {
        work->flags.bits.active = 0;
    }
}

void FieldEff_ActorH_Draw(FieldEffectWork *work) {
    u16 i;

    for (i = 0; i < 2; i++) {
        FieldEff_DrawAffineOamAnimMain(data_ov000_021f8edc[i], work->u.actor.unk_06, 0x7FFF, 0,
                              work->u.actor.x, work->u.actor.y, 2);
    }
    work->u.actor.unk_06++;
}

void FieldEff_ActorH_Dispatch(s32 param0, FieldEffectWork *work) {
    data_ov000_021f8ed8[work->state](param0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

void FieldEff_ActorG_Update(s32 param0, FieldEffectWork *work) {
    FieldActor *actor;
    u16 actorIdx;
    s32 idx;

    (void)param0;
    idx = FieldParty_FindMemberSlot(5);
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
    FieldEff_ActorG_Draw(work);
    if (work->timer == 0x77) {
        work->flags.bits.active = 0;
    }
}

void FieldEff_ActorG_Draw(FieldEffectWork *work) {
    FieldEff_DrawAnimSeq4Nested(0, work->u.actor.animId, work->u.actor.unk_06, 0x7FFF, 0,
                          work->u.actor.x, work->u.actor.y, 2);
    work->u.actor.unk_06++;
}

void FieldEff_ActorG_Dispatch(s32 param0, FieldEffectWork *work) {
    data_ov000_021f8ed4[work->state](param0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

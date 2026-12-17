/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "game_state.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"

typedef void (*FieldEffectHandler)(s32 param0, FieldEffectWork *work);

extern FieldEffectHandler data_ov000_021f8ea0[];
extern FieldEffectHandler data_ov000_021f8f08[];

FieldActor *func_ov000_021e8194(u16 index);
void func_ov000_021d5f28(s32 actorIdx, s16 *outPos);
s32 func_ov000_021d6738(s32 slot, u8 animId, u16 frame, s32 unk3, s32 unk4, s32 x, s32 y, s32 unk7);

void FieldEff_ActorB_Draw(FieldEffectWork *work);
void FieldEff_ActorA_Draw(FieldEffectWork *work);

static inline void FieldEffActor_UpdateCommon(FieldEffectWork *work, void (*drawFn)(FieldEffectWork *)) {
    u8 actorIdx;
    FieldActor *actor;

    actorIdx = AuxFlagB_GetByte(0x30);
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
    drawFn(work);
    if (work->timer == 0x77) {
        work->flags.bits.active = 0;
    }
}

static inline void FieldEffActor_DrawCommon(FieldEffectWork *work) {
    func_ov000_021d6738(0, work->u.actor.animId, work->u.actor.unk_06, 0x7FFF, 0, work->u.actor.x, work->u.actor.y, 2);
    work->u.actor.unk_06++;
}

static inline void FieldEffActor_DispatchCommon(FieldEffectHandler *table, s32 param0, FieldEffectWork *work) {
    table[work->state](param0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

void FieldEff_ActorB_Update(s32 param0, FieldEffectWork *work) {
    (void)param0;
    FieldEffActor_UpdateCommon(work, FieldEff_ActorB_Draw);
}

void FieldEff_ActorB_Draw(FieldEffectWork *work) {
    FieldEffActor_DrawCommon(work);
}

void FieldEff_ActorB_Dispatch(s32 param0, FieldEffectWork *work) {
    FieldEffActor_DispatchCommon(data_ov000_021f8ea0, param0, work);
}

void FieldEff_ActorA_Update(s32 param0, FieldEffectWork *work) {
    (void)param0;
    FieldEffActor_UpdateCommon(work, FieldEff_ActorA_Draw);
}

void FieldEff_ActorA_Draw(FieldEffectWork *work) {
    FieldEffActor_DrawCommon(work);
}

void FieldEff_ActorA_Dispatch(s32 param0, FieldEffectWork *work) {
    FieldEffActor_DispatchCommon(data_ov000_021f8f08, param0, work);
}

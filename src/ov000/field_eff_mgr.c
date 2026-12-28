/* Reverse emission order for mwccarm 1.2/sp4 */

#include "arm9_common.h"
#include "field_actor.h"
#include "field_core.h"
#include "field_map.h"
#include "types.h"

extern FieldEffectHandler g_FieldEffectHandlers[];
extern FieldEffectHandler data_ov000_021f8eac[];
extern FieldEffectHandler data_ov000_021f8e9c[];

FieldActor *func_ov000_021e8194(u16 index);
void FieldActor_GetScreenPos(s32 actorIdx, s16 *outPos);
s32 FieldEff_DrawAnimSeq4Nested(s32 slot, u8 animId, u16 frame, s32 unk3, s32 unk4, s32 x, s32 y, s32 unk7);
s32 FieldParty_FindMemberSlot(s32 arg0);

FieldEffectWork *FieldEff_AllocSlot(void);
void FieldEff_ActorP_Draw(FieldEffectWork *work);

void FieldEff_Start(u16 type) {
    FieldEffectWork *work;

    if (!g_FieldOverlayFlagB.flags_32.bit0) {
        return;
    }

    work = FieldEff_AllocSlot();
    if (work == NULL) {
        return;
    }

    work->flags.bits.active = 1;
    work->state = type;
    work->timer = 0;
    Mem_Zero(work->u.raw, sizeof(work->u.raw));
}

FieldEffectWork *FieldEff_AllocSlot(void) {
    FieldEffectWork *work;
    u16 i;

    i = 0;
    work = g_FieldEffectWork;
    do {
        if (!work->flags.bits.active) {
            return work;
        }
        i++;
        work++;
    } while (i < 2);

    return NULL;
}

typedef struct FieldEffMgrCtx {
    u8 unk_00[0x20a0];
    s16 unk_20a0;
} FieldEffMgrCtx;

void FieldEff_UpdateAll(FieldEffMgrCtx *arg0) {
    FieldEffectWork *work;
    u16 i;

    work = g_FieldEffectWork;
    i = 0;
    do {
        if (work->flags.bits.active && arg0->unk_20a0 >= 0) {
            g_FieldEffectHandlers[arg0->unk_20a0]((s32)arg0, work);
        }
        i++;
        work++;
    } while (i < 2);
}

void FieldEff_Slot0_Dispatch(s32 arg0, FieldEffectWork *work) {
    data_ov000_021f8eac[work->state](arg0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

void FieldEff_ActorP_Update(s32 arg0, FieldEffectWork *work) {
    s32 idx;
    u16 actorIdx;
    FieldActor *actor;

    (void)arg0;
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
    FieldEff_ActorP_Draw(work);
    if (work->timer == 0x77) {
        work->flags.bits.active = 0;
    }
}

void FieldEff_ActorP_Draw(FieldEffectWork *work) {
    FieldEff_DrawAnimSeq4Nested(0, work->u.actor.animId, work->u.actor.unk_06, 0x7fff, 0, work->u.actor.x, work->u.actor.y, 2);
    work->u.actor.unk_06++;
}

void FieldEff_ActorP_Dispatch(s32 arg0, FieldEffectWork *work) {
    data_ov000_021f8e9c[work->state](arg0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

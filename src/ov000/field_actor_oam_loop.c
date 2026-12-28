/* Reverse emission order for mwccarm 1.2/sp4 */

#include "field_actor.h"
#include "field_core.h"
#include "field_map.h"
#include "gfx.h"
#include "types.h"

typedef struct FieldMapAreaCtrl {
    /* 0x00 */ u8 unk_00[0x4C];
    /* 0x4C */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_4C;
} FieldMapAreaCtrl;

typedef struct FieldPalAnimSlot {
    /* 0x00 */ BgAnimObj anim;
    /* 0x20 */ const u8 *src;
    /* 0x24 */ u8 start;
    /* 0x25 */ u8 end;
    /* 0x26 */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_26;
} FieldPalAnimSlot;

typedef struct FieldHdmaWork {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u8 unk_0C[0x60];
    /* 0x6C */ u32 unk_6C;
} FieldHdmaWork;

typedef struct FieldSubOamWork {
    /* 0x00 */ u8 unk_00[0x9A];
    /* 0x9A */ u16 unk_9A;
} FieldSubOamWork;

typedef struct FieldActorListState {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ u16 unk_140;
    /* 0x142 */ u16 unk_142;
} FieldActorListState;

extern FieldPadExtState g_FieldPadState;
extern FieldMapAreaCtrl g_FieldMapAreaCtrl;
extern FieldPalAnimSlot g_FieldSubPalAnimSlots[];
extern FieldActorListState g_FieldActorListState;
extern FieldHdmaWork g_FieldHdmaWork;

extern u8 g_PartyStatsCache[];
extern u8 data_0217d87c[];
extern u32 g_FieldOamActiveBase;
extern void (*g_FieldOamActiveSlots)(s16 unk0, u16 unk1);
extern FieldOamSlot *g_FieldOamActiveWork;

void PalAnim_CopyRange(const u16 *src, u16 *dst, s32 palIdx, u16 start, u16 end);
void MapLayerBankA_GetActiveScrollPos(Vec2s *outPos);
void MapLayerBankA_GetScrollPos(u16 layer, Vec2s *outPos);
void MapLayerBankB_GetActiveScrollPos(Vec2s *outPos);
void MapLayerBankB_GetScrollPos(u16 layer, Vec2s *outPos);

FieldActor *func_ov000_021e8194(u16 index);
FieldActor *func_ov000_021e8180(u16 index);
void FieldOam_PushSubSortEntry(s16 unk0, u16 unk1);
void FieldOam_PushMainSortEntry(s16 unk0, u16 unk1);

void FieldPalAnim_UpdateMain(void);
void FieldActor_UpdateAndRenderAll(FieldActorListState *list);
void FieldActorOam_UpdateSlots(u8 *unk);
void Field_DrawInteractionIndicatorOam(void);
void Field_DrawVisibleMapEventsB(void);
void func_ov000_021e9bbc(FieldActor *actorA, FieldActor *actorB);
void func_ov000_021e9b90(FieldActor *actorA, FieldActor *actorB);
s32 func_ov000_021e9b08(FieldRect16 *rect, FieldActor *actor);
void func_ov000_021e93e4(FieldActor *actor);
void FieldActor_RenderOam(FieldActor *actor);
void FieldActor_StepAnimFrame(FieldActor *actor);

void FieldPalAnim_StepCopy(FieldPalAnimSlot *slot, const u8 *src, u8 start, u8 end);
void FieldOam_DrawPartyMain(void *unused);
void FieldOam_DrawPartySub(void *unused);
void FieldOam_DrawActorsMain(FieldActorListState *list);
void FieldOam_DrawActorsSub(FieldActorListState *list);

void FieldPalAnim_UpdateSub(void) {
    u16 i;
    FieldPalAnimSlot *slot;

    if (g_FieldPadState.flags_C6.bit0) {
        return;
    }
    if (g_FieldMapAreaCtrl.flags_4C.bit0) {
        return;
    }
    if (g_FieldCtrlState.flags_12C.bits.bit1) {
        return;
    }
    if (g_FieldCtrlState.flags_12C.bits.bit2) {
        return;
    }

    slot = g_FieldSubPalAnimSlots;
    i = 0;
    do {
        if (!slot->flags_26.bit0) {
            return;
        }
        if (slot->anim.type_1c == 0xE) {
            FieldPalAnim_StepCopy(slot, slot->src, slot->start, slot->end);
        }
        i++;
        slot++;
    } while (i < 4);
}

void FieldPalAnim_StepCopy(FieldPalAnimSlot *slot, const u8 *src, u8 start, u8 end) {
    slot->anim.field_12++;
    if (slot->anim.field_12 < slot->anim.field_10) {
        return;
    }
    slot->anim.field_0c++;
    if (slot->anim.field_0c >= slot->anim.flags_1e.bits.bits10_14) {
        slot->anim.field_0c = 0;
    }
    slot->anim.field_12 = 0;
    PalAnim_CopyRange((const u16 *)(src + slot->anim.field_0c * 0x20), slot->anim.ptr_04,
                      slot->anim.flags_1e.bits.bits5_9, start, end);
}

void FieldOam_RenderMain(void) {
    g_FieldHdmaWork.unk_08 |= 0x1000;
    FieldPalAnim_UpdateMain();
    g_FieldOamActiveBase = 0;
    g_FieldOamActiveWork = g_FieldMainOamSlots;
    g_FieldOamActiveSlots = FieldOam_PushMainSortEntry;
    if (!g_FieldWarpState.flags_98.bit0) {
        FieldOam_DrawPartyMain(g_PartyStatsCache);
    }
    FieldOam_DrawActorsMain(&g_FieldActorListState);
    FieldActor_UpdateAndRenderAll(&g_FieldActorListState);
    FieldActorOam_UpdateSlots(data_0217d87c);
    Field_DrawInteractionIndicatorOam();
    Field_DrawVisibleMapEventsB();
    g_FieldMapState.camOffset.x = 0;
    g_FieldMapState.camOffset.y = 0;
}

void FieldOam_RenderSub(void) {
    if (!g_FieldCtrlState.flags_12C.bits.bit0) {
        return;
    }
    FieldPalAnim_UpdateSub();
    ((FieldSubOamWork *)g_FieldSubOamWork)->unk_9A |= 4;
    g_FieldHdmaWork.unk_6C |= 0x1000;
    g_FieldOamActiveBase = 1;
    g_FieldOamActiveWork = g_FieldSubOamSlots;
    g_FieldOamActiveSlots = FieldOam_PushSubSortEntry;
    if (!g_FieldWarpState.flags_98.bit0) {
        FieldOam_DrawPartySub(g_PartyStatsCache);
    }
    FieldOam_DrawActorsSub(&g_FieldActorListState);
    FieldActorOam_UpdateSlots(data_0217d87c);
    *(s16 *)(&g_FieldMapState.unk_04[0]) = 0;
    *(s16 *)(&g_FieldMapState.unk_04[2]) = 0;
}

void FieldOam_DrawPartyMain(void *unused) {
    Vec2s scrollPos;
    FieldRect16 rect;
    FieldActor *actor;
    u16 i;

    i = 0;
    do {
        actor = func_ov000_021e8194(i);
        if (actor->flags_A8.bit0) {
            if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
                FieldActor *subActor = func_ov000_021e8180(i);
                func_ov000_021e9bbc(actor, subActor);
            }
            if (actor->flags_A8.bit30) {
                MapLayerBankA_GetScrollPos(actor->flags_A8.bits28_29, &scrollPos);
            } else {
                MapLayerBankA_GetActiveScrollPos(&scrollPos);
            }
            rect.x = scrollPos.x;
            rect.y = scrollPos.y;
            rect.w = 0x100;
            rect.h = 0xC0;
            if (actor->flags_AC.bit0) {
                if (!func_ov000_021e9b08(&rect, actor)) {
                    actor->flags_A8.bit31 = 1;
                } else {
                    actor->flags_A8.bit31 = 0;
                }
            } else {
                if (!func_ov000_021e9b08(&rect, actor)) {
                    actor->flags_A8.bit31 = 1;
                } else {
                    actor->flags_A8.bit31 = 0;
                    func_ov000_021e93e4(actor);
                    FieldActor_RenderOam(actor);
                }
            }
        }
        i++;
    } while (i < 6);
}

void FieldOam_DrawPartySub(void *unused) {
    Vec2s scrollPos;
    FieldRect16 rect;
    FieldActor *actor;
    u16 i;

    i = 0;
    do {
        actor = func_ov000_021e8180(i);
        if (actor->flags_A8.bit0 && !actor->flags_AC.bit0) {
            if (actor->flags_A8.bit30) {
                MapLayerBankB_GetScrollPos(actor->flags_A8.bits28_29, &scrollPos);
            } else {
                MapLayerBankB_GetActiveScrollPos(&scrollPos);
            }
            rect.x = scrollPos.x;
            rect.y = scrollPos.y;
            rect.w = 0x100;
            rect.h = 0xC0;
            if (!func_ov000_021e9b08(&rect, actor)) {
                actor->flags_A8.bit31 = 1;
            } else {
                actor->flags_A8.bit31 = 0;
                func_ov000_021e93e4(actor);
                FieldActor_RenderOam(actor);
            }
        }
        i++;
    } while (i < 6);
}

void FieldOam_DrawActorsMain(FieldActorListState *list) {
    FieldRect16 rect;
    Vec2s scrollPos;
    FieldActor *actor;
    u16 i;

    for (i = 0; i < list->unk_140; i++) {
        actor = func_ov000_021e8194((u16)(i + 6));
        if (actor->flags_A8.bit0 && !actor->flags_AC.bit0) {
            if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
                FieldActor *subActor = func_ov000_021e8180((u16)(i + 6));
                func_ov000_021e9b90(actor, subActor);
            }
            if (actor->flags_A8.bit30) {
                MapLayerBankA_GetScrollPos(actor->flags_A8.bits28_29, &scrollPos);
            } else {
                MapLayerBankA_GetActiveScrollPos(&scrollPos);
            }
            rect.x = scrollPos.x;
            rect.y = scrollPos.y;
            rect.w = 0x100;
            rect.h = 0xC0;
            if (!func_ov000_021e9b08(&rect, actor)) {
                actor->flags_A8.bit31 = 1;
                if (actor->flags_AC.bit4) {
                    FieldActor_StepAnimFrame(actor);
                }
            } else {
                actor->flags_A8.bit31 = 0;
                func_ov000_021e93e4(actor);
                FieldActor_RenderOam(actor);
            }
        }
    }
}

void FieldOam_DrawActorsSub(FieldActorListState *list) {
    Vec2s scrollPos;
    FieldRect16 rect;
    FieldActor *actor;
    u16 i;

    for (i = 0; i < list->unk_142; i++) {
        actor = func_ov000_021e8180((u16)(i + 6));
        if (actor->flags_A8.bit0 && !actor->flags_AC.bit0) {
            if (actor->flags_A8.bit30) {
                MapLayerBankB_GetScrollPos(actor->flags_A8.bits28_29, &scrollPos);
            } else {
                MapLayerBankB_GetActiveScrollPos(&scrollPos);
            }
            rect.x = scrollPos.x;
            rect.y = scrollPos.y;
            rect.w = 0x100;
            rect.h = 0xC0;
            if (!func_ov000_021e9b08(&rect, actor)) {
                actor->flags_A8.bit31 = 1;
                if (actor->flags_AC.bit4) {
                    FieldActor_StepAnimFrame(actor);
                }
            } else {
                actor->flags_A8.bit31 = 0;
                func_ov000_021e93e4(actor);
                FieldActor_RenderOam(actor);
            }
        }
    }
}

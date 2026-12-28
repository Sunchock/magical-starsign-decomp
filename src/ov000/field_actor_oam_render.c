/* Reverse emission order for mwccarm 1.2/sp4 */

#include "types.h"
#include "arm9_common.h"
#include "gfx.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "field_dialog.h"

typedef struct Unk02183776Entry {
    /* 0x00 */ u8 unk_00[0x22];
    /* 0x22 */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_22;
} Unk02183776Entry;

typedef struct ActiveObjStateView {
    /* 0x000 */ u8 unk_00[0x218];
    /* 0x218 */ struct {
        u32 bits0_1 : 2;
        u32 bits2_4 : 3;
        u32 bits5_7 : 3;
        u32 bits8_11 : 4;
        u32 bit12 : 1;
        u32 rest : 19;
    } flags_218;
} ActiveObjStateView;

typedef struct Unk02183760State {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 rest : 13;
    } flags_14;
} Unk02183760State;

extern u8 g_FieldHdmaWork[];
extern s32 g_FieldOamActiveBase;
extern u16 data_ov000_02200324;
extern u8 *g_FieldOamActiveWork;
extern Unk02183776Entry g_FieldActiveObjEntries[];
extern Unk02183760State data_02183760;

void *func_02004cec(void *bank, u16 idx);

extern FieldActor *func_ov000_021e8194(u16 index);
extern s16 func_ov000_021ea720(FieldActor *actor);
extern s16 func_ov000_021ea7c8(FieldActor *actor);
extern void MapLayerBankA_GetActiveScrollPos(Vec2s *outPos);
extern void MapLayerBankA_GetScrollPos(u16 layer, Vec2s *outPos);
extern void MapLayerBankB_GetActiveScrollPos(Vec2s *outPos);
extern void MapLayerBankB_GetScrollPos(u16 layer, Vec2s *outPos);
extern u16 MapSlotBankA_GetActivePixelHeight(void);
extern u16 MapSlotBankA_GetActivePixelWidth(void);
extern u16 MapSlotBankA_GetPixelHeight(u16 slot);
extern u16 MapSlotBankA_GetPixelWidth(u16 slot);
extern u16 MapSlotBankB_GetActivePixelHeight(void);
extern u16 MapSlotBankB_GetActivePixelWidth(void);
extern u16 MapSlotBankB_GetPixelHeight(u16 slot);
extern u16 MapSlotBankB_GetPixelWidth(u16 slot);

extern BOOL func_ov000_021e9b08(FieldRect16 *rect, FieldActor *actor);
extern void func_ov000_021e93e4(FieldActor *actor);
extern void FieldActor_ApplySubCamOffset(FieldActor *actor, Vec2s *pos);
extern void FieldActor_ApplyMainCamOffset(FieldActor *actor, Vec2s *pos);
extern void FieldActor_UpdateAnim4(FieldActor *actor, s16 x, s16 y);
extern u32 func_ov000_021e9290(FieldActor *actor, u16 unk);
extern s32 FieldActor_SampleAnimSeq2(void *hdr, FieldActor *actor);
extern void FieldActor_BuildOamPartList(void *ptr, FieldActor *actor);
extern void FieldOam_PushCellList(void *ptr, u16 unk6E, u16 unk7E, u16 bit23, u16 unk70, u16 unkA2, s16 unkA6, s16 x, s16 y, s32 unk9);
extern void FieldOam_PushCellListYSelectPrio(void *ptr, u16 unk6E, u16 unk7E, u16 bit23, u16 unk70, u16 *unkA2Ptr, s16 unkA6, s16 x, s16 y);
extern void FieldActor_UpdateAndDrawAnimSeq6(FieldActor *actor, s16 x, s16 y);
extern void FieldActor_StepAnimFrame(FieldActor *actor);

void FieldActor_RenderOam(FieldActor *actor);

void FieldActor_UpdateAndRenderAll(void) {
    FieldRect16 rect;
    Vec2s scrollPos;
    FieldActor *actor;
    u16 i;
    Unk02183776Entry *entry;

    if (!g_FieldGfxState.flags_00.bits.bit29) {
        return;
    }

    entry = g_FieldActiveObjEntries;
    i = 0;
    if (((ActiveObjStateView *)&g_FieldActiveObjState)->flags_218.bits5_7 == 0) {
        return;
    }

    do {
        actor = func_ov000_021e8194((u16)(i + 0x14));
        if (actor->flags_A8.bit0 && entry->flags_22.bit0 &&
            (actor->unk_64 - 0x14) != ((ActiveObjStateView *)&g_FieldActiveObjState)->flags_218.bits2_4) {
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
        entry++;
    } while (i < ((ActiveObjStateView *)&g_FieldActiveObjState)->flags_218.bits5_7);
}

void FieldActor_RenderOam(FieldActor *actor) {
    Vec2s scrollPos;
    Vec2s screenPos;
    s32 dim;
    u16 wrap;
    void *hdr;
    void *bank;
    u16 targetId;
    u16 prevVal;

    if (g_FieldOamActiveBase != 0) {
        if (actor->flags_A8.bit18) {
            scrollPos.x = 0;
            scrollPos.y = 0;
        } else if (actor->flags_A8.bit30) {
            MapLayerBankB_GetScrollPos(actor->flags_A8.bits28_29, &scrollPos);
        } else {
            MapLayerBankB_GetActiveScrollPos(&scrollPos);
        }
    } else {
        if (actor->flags_A8.bit18) {
            if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
                MapLayerBankA_GetActiveScrollPos(&scrollPos);
                scrollPos.x = 0;
            } else {
                scrollPos.x = 0;
                scrollPos.y = 0;
            }
        } else if (actor->flags_A8.bit30) {
            MapLayerBankA_GetScrollPos(actor->flags_A8.bits28_29, &scrollPos);
        } else {
            MapLayerBankA_GetActiveScrollPos(&scrollPos);
        }
    }

    screenPos.x = (actor->x + actor->subX) >> 4;
    screenPos.y = (actor->y + actor->subY) >> 4;

    if (g_FieldOamActiveBase != 0) {
        if (g_FieldGfxState.flags_20.bits.bit0) {
            if (actor->flags_A8.bit30) {
                dim = MapSlotBankB_GetPixelWidth(actor->flags_A8.bits28_29);
            } else {
                dim = MapSlotBankB_GetActivePixelWidth();
            }
            wrap = dim - scrollPos.x;
            if (scrollPos.x >= dim - 0x100 && screenPos.x < 0x100) {
                screenPos.x += wrap;
            } else {
                screenPos.x -= scrollPos.x;
            }
        } else {
            screenPos.x -= scrollPos.x;
        }

        if (g_FieldGfxState.flags_20.bits.bit1) {
            if (actor->flags_A8.bit30) {
                dim = MapSlotBankB_GetPixelHeight(actor->flags_A8.bits28_29);
            } else {
                dim = MapSlotBankB_GetActivePixelHeight();
            }
            wrap = dim - scrollPos.y;
            if (scrollPos.y >= (s32)(dim - 0xC0 + ((u32)actor->height >> 1)) && screenPos.y < 0xC0) {
                screenPos.y += wrap;
            } else {
                screenPos.y -= scrollPos.y;
            }
        } else {
            screenPos.y -= scrollPos.y;
        }
        FieldActor_ApplySubCamOffset(actor, &screenPos);
    } else {
        if (g_FieldGfxState.flags_0C.bits.bit0) {
            if (actor->flags_A8.bit30) {
                dim = MapSlotBankA_GetPixelWidth(actor->flags_A8.bits28_29);
            } else {
                dim = MapSlotBankA_GetActivePixelWidth();
            }
            wrap = dim - scrollPos.x;
            if (scrollPos.x >= dim - 0x100 && screenPos.x < 0x100) {
                screenPos.x += wrap;
            } else {
                screenPos.x -= scrollPos.x;
            }
        } else {
            screenPos.x -= scrollPos.x;
        }

        if (g_FieldGfxState.flags_0C.bits.bit1) {
            if (actor->flags_A8.bit30) {
                dim = MapSlotBankA_GetPixelHeight(actor->flags_A8.bits28_29);
            } else {
                dim = MapSlotBankA_GetActivePixelHeight();
            }
            wrap = dim - scrollPos.y;
            if (scrollPos.y >= (s32)(dim - 0xC0 + ((u32)actor->height >> 1)) && screenPos.y < 0xC0) {
                screenPos.y += wrap;
            } else {
                screenPos.y -= scrollPos.y;
            }
        } else {
            screenPos.y -= scrollPos.y;
        }
        FieldActor_ApplyMainCamOffset(actor, &screenPos);
    }

    screenPos.y -= 1;
    if (actor->unk_90 > 0) {
        screenPos.y += func_ov000_021ea7c8(actor);
    } else if (actor->unk_98 != 0) {
        screenPos.y += func_ov000_021ea720(actor);
    }

    if (*(s16 *)(actor->unk_68 + 2) != -1) {
        FieldActor_UpdateAnim4(actor, screenPos.x, screenPos.y);
    } else {
        do {
            actor->flags_A8.bits14_15 = func_ov000_021e9290(actor, actor->unk_72);
            if (g_FieldOamActiveBase != 0) {
                if (actor->flags_A8.bits14_15 == 0) {
                    hdr = *(void **)(g_FieldHdmaWork + *(u16 *)actor->unk_68 * 4 + 0xCD030);
                } else {
                    hdr = *(void **)(g_FieldHdmaWork + *(u16 *)actor->unk_68 * 4 + 0xCD074);
                }
            } else {
                if (actor->flags_A8.bits14_15 == 0) {
                    hdr = *(void **)(g_FieldHdmaWork + *(u16 *)actor->unk_68 * 4 + 0x7A400);
                } else {
                    hdr = *(void **)(g_FieldHdmaWork + *(u16 *)actor->unk_68 * 4 + 0x7A444);
                }
            }
            bank = func_020049e8(hdr);
        } while (FieldActor_SampleAnimSeq2(func_020049dc(hdr), actor) == -1);

        if (g_FieldGfxState.flags_00.bits.bit29 && actor->flags_B4.bit24) {
            data_ov000_02200324 = *(s16 *)actor->unk_74;
            if (!data_02183760.flags_14.bit0 && !data_02183760.flags_14.bit2 &&
                !((ActiveObjStateView *)&g_FieldActiveObjState)->flags_218.bit12) {
                actor->flags_B4.bit24 = 0;
                *(s16 *)actor->unk_74 = -1;
            }
        }

        targetId = data_ov000_02200324;
        if (*(void **)(actor->unk_20 + 4) == NULL || *(s16 *)actor->unk_74 != targetId) {
            *(s16 *)actor->unk_74 = targetId;
            *(void **)(actor->unk_20 + 4) = func_02004cec(bank, targetId);
            FieldActor_BuildOamPartList(*(void **)(actor->unk_20 + 4), actor);
        }

        if (actor->flags_B4.bit22) {
            prevVal = *(u16 *)(g_FieldOamActiveWork + 0x52C28);
            FieldOam_PushCellList(
                *(void **)(actor->unk_20 + 4),
                actor->unk_6E,
                *(u16 *)actor->unk_7E,
                actor->flags_B4.bit23,
                actor->unk_70,
                *(u16 *)actor->unk_A2,
                *(s16 *)(actor->unk_A2 + 4),
                screenPos.x,
                screenPos.y,
                0
            );
            if (*(u16 *)(g_FieldOamActiveWork + 0x52C28) == prevVal) {
                actor->flags_A8.bit31 = 1;
            } else {
                actor->flags_A8.bit31 = 0;
            }
        } else {
            FieldOam_PushCellListYSelectPrio(
                *(void **)(actor->unk_20 + 4),
                actor->unk_6E,
                *(u16 *)actor->unk_7E,
                actor->flags_B4.bit23,
                actor->unk_70,
                (u16 *)actor->unk_A2,
                *(s16 *)(actor->unk_A2 + 4),
                screenPos.x,
                screenPos.y
            );
        }
    }

    FieldActor_UpdateAndDrawAnimSeq6(actor, screenPos.x, screenPos.y);
    actor->subX = 0;
    actor->subY = 0;
    FieldActor_StepAnimFrame(actor);
}

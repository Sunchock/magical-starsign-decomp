/* Reverse emission order for mwccarm 1.2/sp4 */

#include "arm9_common.h"
#include "field_actor.h"
#include "field_core.h"
#include "field_map.h"
#include "game_state.h"
#include "gfx.h"
#include "types.h"

typedef struct FieldActorOamSub {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ void *cellEntry;
    /* 0x44 */ u8 unk_44[0x08];
    /* 0x4C */ u16 unk_4C;
    /* 0x4E */ u16 unk_4E;
    /* 0x50 */ u16 animId;
    /* 0x52 */ s16 animFrame;
    /* 0x54 */ u8 unk_54[0x02];
    /* 0x56 */ u16 animTimer;
    /* 0x58 */ u16 unk_58;
    /* 0x5A */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_5A;
} FieldActorOamSub;

STATIC_ASSERT(sizeof(FieldActorOamSub) == 0x5C, FieldActorOamSub_size);

typedef struct FieldActorOamSlot {
    /* 0x00 */ struct {
        u32 bits0_4 : 5;
        u32 prio : 2;
        u32 rest : 25;
    } flags_00;
    /* 0x04 */ u8 unk_04[0x08];
    /* 0x0C */ u16 flagId;
    /* 0x0E */ u8 unk_0E[0x02];
    /* 0x10 */ Vec2s pos;
    /* 0x14 */ u8 unk_14[0x04];
    /* 0x18 */ u16 animTimer;
    /* 0x1A */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bits2_3 : 2;
        u16 bit4 : 1;
        u16 bit5 : 1;
        u16 bit6 : 1;
        u16 bit7 : 1;
        u16 bit8 : 1;
        u16 bit9 : 1;
        u16 rest : 6;
    } flags_1A;
} FieldActorOamSlot;

STATIC_ASSERT(sizeof(FieldActorOamSlot) == 0x1C, FieldActorOamSlot_size);

extern u16 data_ov000_02200324;
extern u16 data_ov000_02200328;
extern s32 g_FieldOamActiveBase;
extern u8 *g_FieldOamActiveWork;
extern FieldActorOamSub g_FieldActorMainGfxSlots[];
extern FieldActorOamSub g_FieldActorSubGfxSlots[];

void *func_02004cec(void *bank, u16 idx);
void *func_02004d68(void *hdr);
void *func_02004d74(void *hdr);
u16 AnimSeq2_GetDuration(const void *seq);
void *AnimSeq2_GetEntry(void *bank, u16 idx);
u8 AnimSeq2_SampleFrame(void *bank, u16 idx, u16 time);
u16 AnimSeq4_GetDuration(const void *seq);
void *AnimSeq4_GetEntry(void *bank, u16 idx);
void *CellBank_GetEntry(void *bank, u16 idx);

void MapLayerBankA_GetActiveScrollPos(Vec2s *outPos);
void MapLayerBankB_GetActiveScrollPos(Vec2s *outPos);
void Field_ApplySubCamOffset(Vec2s *pos);
void Field_ApplyMainCamOffset(Vec2s *pos);
void Field_UpdateActorAnimSlots(void);
void FieldActorOam_BuildPartList(void *cell, FieldActorOamSub *sub);
void FieldActorOam_DrawCell(void *cell, u16 a1, u16 a2, u16 prio, s32 x, s32 y);
void FieldActor_UpdateAndDrawAnimSeq2Parts(FieldActor *actor, s32 a1, s32 a2);
s32 func_ov000_021e9ae0(const FieldRect16 *rect, const FieldActorOamSlot *slot);
void func_ov000_021e9be8(void *work);
void func_ov000_021eb1c8(FieldActor *actor);

s32 FieldActor_SampleAnimSeq4(void *bank, FieldActor *actor);
void FieldActorOam_DrawSub(FieldActorOamSub *sub, Vec2s *pos, u16 prio);

void FieldActor_UpdateAnim4(FieldActor *actor, s32 a1, s32 a2) {
    void *hdr;
    void *cellBank;
    void *animBank;
    u16 cellIdx;

    hdr = *(void **)(g_FieldOamActiveWork + *(s16 *)(actor->unk_68 + 2) * 4 + 0x4B84C);
    cellBank = func_02004d74(hdr);
    animBank = func_02004d68(hdr);
    FieldActor_SampleAnimSeq4(animBank, actor);
    cellIdx = data_ov000_02200324;
    if (*(s16 *)actor->unk_74 != cellIdx) {
        *(u16 *)actor->unk_74 = cellIdx;
        *(void **)(actor->unk_20 + 8) = CellBank_GetEntry(cellBank, cellIdx);
        func_ov000_021e9be8(g_FieldOamActiveWork + 0x4B85C + *(s16 *)(actor->unk_68 + 2) * 0x80);
    }
    FieldActor_UpdateAndDrawAnimSeq2Parts(actor, a1, a2);
}

s32 FieldActor_SampleAnimSeq2(void *bank, FieldActor *actor) {
    u8 *entry;
    u16 animId;
    u16 dur;
    u8 *p;
    u16 sum;

    animId = actor->unk_72;
    entry = (u8 *)AnimSeq2_GetEntry(bank, animId);
    dur = AnimSeq2_GetDuration(entry);
    data_ov000_02200328 = dur;
    if (actor->unk_7C >= dur) {
        actor->flags_A8.bit11 = 1;
        if (actor->flags_A8.bit12) {
            func_ov000_021eb1c8(actor);
            actor->flags_A8.bit11 = 0;
            actor->flags_A8.bit12 = 0;
            return -1;
        }
        if (actor->flags_A8.bit25) {
            actor->unk_7C = dur - 1;
        } else {
            actor->unk_7C = 0;
        }
    }
    if (*(u16 *)entry == 0) {
        data_ov000_02200324 = 0;
        return 0;
    }
    p = entry + 2;
    sum = 0;
    while (1) {
        sum += p[1];
        if (sum >= actor->unk_7C) {
            break;
        }
        p += 2;
    }
    data_ov000_02200324 = p[0];
    return (s16)animId;
}

s32 FieldActor_SampleAnimSeq4(void *bank, FieldActor *actor) {
    u8 *entry;
    u16 animId;
    u16 dur;
    u8 *p;
    u16 sum;

    animId = actor->unk_72;
    entry = (u8 *)AnimSeq4_GetEntry(bank, animId);
    dur = AnimSeq4_GetDuration(entry);
    data_ov000_02200328 = dur;
    if (actor->unk_7C >= dur) {
        actor->flags_A8.bit11 = 1;
        if (actor->flags_A8.bit12) {
            func_ov000_021eb1c8(actor);
            actor->flags_A8.bit11 = 0;
            actor->flags_A8.bit12 = 0;
            return -1;
        }
        if (actor->flags_A8.bit25) {
            actor->unk_7C = dur - 1;
        } else {
            actor->unk_7C = 0;
        }
    }
    if (*entry == 0) {
        data_ov000_02200324 = 0;
        return 0;
    }
    p = entry + 2;
    sum = 0;
    while (1) {
        sum += *(u16 *)(p + 2);
        if (sum >= actor->unk_7C) {
            break;
        }
        p += 4;
    }
    data_ov000_02200324 = p[0];
    return (s16)animId;
}

void FieldActorOam_UpdateSlots(FieldActorOamSlot *slots) {
    u16 i;
    Vec2s scroll;
    FieldRect16 rect;

    if (g_FieldOamActiveBase != 0) {
        MapLayerBankB_GetActiveScrollPos(&scroll);
    } else {
        MapLayerBankA_GetActiveScrollPos(&scroll);
    }
    rect.x = scroll.x;
    rect.y = scroll.y;
    rect.w = 0x100;
    rect.h = 0xC0;

    i = 0;
    do {
        FieldActorOamSub *sub;
        void *hdr;
        void *cellBank;
        void *animBank;
        u8 frame;
        u16 dur;

        if (!slots->flags_1A.bit0) {
            break;
        }
        if (!slots->flags_1A.bit1 || slots->flags_1A.bit5) {
            goto next;
        }
        if (!func_ov000_021e9ae0(&rect, slots)) {
            slots->flags_1A.bit9 = 1;
            goto next;
        }
        slots->flags_1A.bit9 = 0;

        if (slots->flags_1A.bit6 || slots->flags_1A.bit7) {
            if (slots->flags_1A.bit6) {
                if (g_FieldOamActiveBase != 0) {
                    sub = &g_FieldActorSubGfxSlots[slots->flags_1A.bits2_3 * 4 + 2];
                } else {
                    sub = &g_FieldActorMainGfxSlots[slots->flags_1A.bits2_3 * 4 + 2];
                }
            } else {
                if (g_FieldOamActiveBase != 0) {
                    sub = &g_FieldActorSubGfxSlots[slots->flags_1A.bits2_3 * 4 + 3];
                } else {
                    sub = &g_FieldActorMainGfxSlots[slots->flags_1A.bits2_3 * 4 + 3];
                }
            }
            if (!sub->flags_5A.bit0) {
                goto next;
            }
            switch (sub->unk_4C) {
            case 0x2D:
                hdr = g_FieldOamActiveWork + 0x50BFC;
                break;
            case 0x36:
                hdr = g_FieldOamActiveWork + 0x4DBFC;
                break;
            case 0x37:
                hdr = g_FieldOamActiveWork + 0x51BFC;
                break;
            case 0x38:
                hdr = g_FieldOamActiveWork + 0x4EBFC;
                break;
            case 0x55:
                hdr = g_FieldOamActiveWork + 0x4FBFC;
                break;
            case 0x3F:
            case 0x40:
            case 0x41:
            case 0x42:
            case 0x43:
            case 0x44:
            case 0x45:
                hdr = g_FieldOamActiveWork + 0x4CBFC;
                break;
            default:
                hdr = g_FieldOamActiveWork + 0x4BBFC;
                break;
            }
            cellBank = func_020049e8(hdr);
            animBank = func_020049dc(hdr);
            frame = AnimSeq2_SampleFrame(animBank, sub->animId, slots->animTimer);
            if (sub->animFrame != frame) {
                sub->animFrame = frame;
                sub->cellEntry = func_02004cec(cellBank, frame);
                FieldActorOam_BuildPartList(sub->cellEntry, sub);
            }
            FieldActorOam_DrawSub(sub, &slots->pos, (u16)slots->flags_00.prio);
            dur = AnimSeq2_GetDuration(AnimSeq2_GetEntry(animBank, sub->animId));
            slots->animTimer++;
            if (slots->animTimer >= dur) {
                if (slots->flags_1A.bit6) {
                    g_FieldState.flags_CB0.bits.bit1 = 0;
                    slots->flags_1A.bit6 = 0;
                    if (slots->flags_1A.bit8) {
                        slots->flags_1A.bit4 = 0;
                        slots->flags_1A.bit8 = 0;
                        AuxFlagD_SetBit(slots->flagId, 0);
                    }
                } else {
                    slots->flags_1A.bit7 = 0;
                }
            }
        } else {
            if (g_FieldOamActiveBase != 0) {
                sub = &g_FieldActorSubGfxSlots[slots->flags_1A.bits2_3 * 4 + slots->flags_1A.bit4];
            } else {
                sub = &g_FieldActorMainGfxSlots[slots->flags_1A.bits2_3 * 4 + slots->flags_1A.bit4];
            }
            if (!sub->flags_5A.bit0) {
                goto next;
            }
            switch (sub->unk_4C) {
            case 0x2D:
                hdr = g_FieldOamActiveWork + 0x50BFC;
                break;
            case 0x36:
                hdr = g_FieldOamActiveWork + 0x4DBFC;
                break;
            case 0x37:
                hdr = g_FieldOamActiveWork + 0x51BFC;
                break;
            case 0x38:
                hdr = g_FieldOamActiveWork + 0x4EBFC;
                break;
            case 0x55:
                hdr = g_FieldOamActiveWork + 0x4FBFC;
                break;
            case 0x3F:
            case 0x40:
            case 0x41:
            case 0x42:
            case 0x43:
            case 0x44:
            case 0x45:
                hdr = g_FieldOamActiveWork + 0x4CBFC;
                break;
            default:
                hdr = g_FieldOamActiveWork + 0x4BBFC;
                break;
            }
            cellBank = func_020049e8(hdr);
            animBank = func_020049dc(hdr);
            frame = AnimSeq2_SampleFrame(animBank, sub->animId, sub->animTimer);
            if (sub->animFrame != frame) {
                sub->animFrame = frame;
                sub->cellEntry = func_02004cec(cellBank, frame);
                FieldActorOam_BuildPartList(sub->cellEntry, sub);
            }
            FieldActorOam_DrawSub(sub, &slots->pos, (u16)slots->flags_00.prio);
            AnimSeq2_GetDuration(AnimSeq2_GetEntry(animBank, sub->animId));
        }
    next:
        i++;
        slots++;
    } while (i < 0x14);

    Field_UpdateActorAnimSlots();
}

void FieldActorOam_DrawSub(FieldActorOamSub *sub, Vec2s *pos, u16 prio) {
    Vec2s scroll;
    Vec2s screenPos;

    if (g_FieldOamActiveBase != 0) {
        MapLayerBankB_GetActiveScrollPos(&scroll);
    } else {
        MapLayerBankA_GetActiveScrollPos(&scroll);
    }
    screenPos.x = pos->x - scroll.x;
    screenPos.y = pos->y - scroll.y;
    if (g_FieldOamActiveBase != 0) {
        Field_ApplySubCamOffset(&screenPos);
    } else {
        Field_ApplyMainCamOffset(&screenPos);
    }
    FieldActorOam_DrawCell(sub->cellEntry, sub->unk_58, sub->unk_4E, (u16)(3 - prio), screenPos.x, screenPos.y);
}

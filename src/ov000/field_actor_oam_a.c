/* Reverse emission order for mwccarm 1.2/sp4 */

#include "types.h"
#include "arm9_common.h"
#include "gfx.h"
#include "game_state.h"
#include "field_map.h"
#include "field_actor.h"
#include "field_dialog.h"

typedef struct GameFrameStateLocal {
    /* 0x000 */ u8 unk_00[0xEFC];
    /* 0xEFC */ u32 unk_EFC;
} GameFrameStateLocal;

typedef struct Unk02183776Entry {
    /* 0x00 */ u8 unk_00[0x1A];
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[0x06];
    /* 0x22 */ struct {
        u16 bit0 : 1;
        u16 bits1_3 : 3;
        u16 rest : 12;
    } flags_22;
} Unk02183776Entry;

typedef struct Unk02183760State {
    /* 0x00 */ u8 unk_00[0xEE];
    /* 0xEE */ u16 unk_EE;
    /* 0xF0 */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_F0;
    /* 0xF2 */ u16 unk_F2;
    /* 0xF4 */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_F4;
} Unk02183760State;

typedef struct ActorOamCellEntry {
    /* 0x00 */ s8 y;
    /* 0x01 */ s8 x;
    /* 0x02 */ union {
        u16 raw;
        struct {
            u16 tile : 10;
            u16 flip : 2;
            u16 size : 2;
            u16 shape : 2;
        } bits;
    } attr;
    /* 0x04 */ u16 unk_04;
} ActorOamCellEntry;

typedef struct ActorOamCellData {
    /* 0x00 */ u16 count;
    /* 0x02 */ ActorOamCellEntry entries[1];
} ActorOamCellData;

typedef struct ActorOamPart {
    /* 0x00 */ u16 tileOffset;
    /* 0x02 */ u16 bitSize;
} ActorOamPart;

typedef struct ActorOamPartList {
    /* 0x00 */ ActorOamPart parts[16];
    /* 0x40 */ u8 unk_40[0x14];
    /* 0x54 */ u16 count;
} ActorOamPartList;

typedef struct FieldPadStateLocal {
    /* 0x00 */ u8 unk_00[0xC6];
    /* 0xC6 */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_C6;
} FieldPadStateLocal;

typedef struct FieldMapAreaCtrlLocal {
    /* 0x00 */ u8 unk_00[0x4C];
    /* 0x4C */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_4C;
} FieldMapAreaCtrlLocal;

typedef struct FieldAnimSlot0217 {
    /* 0x00 */ u8 unk_00[0x4C];
    /* 0x4C */ u16 unk_4C;
    /* 0x4E */ u16 unk_4E;
    /* 0x50 */ u16 unk_50;
    /* 0x52 */ u8 unk_52[0x04];
    /* 0x56 */ u16 unk_56;
    /* 0x58 */ u8 unk_58[0x04];
} FieldAnimSlot0217;

typedef struct FieldOamWork02200334 {
    /* 0x00000 */ FieldOamSlot slots[128];
    /* 0x00600 */ u8 unk_00600[0x52628];
    /* 0x52C28 */ u16 oamCount;
} FieldOamWork02200334;

extern GameFrameStateLocal g_GameFrameState;
extern Unk02183776Entry g_FieldActiveObjEntries[];
extern Unk02183760State data_02183760;
extern u8 *g_FieldOamActiveWork;
extern void (*g_FieldOamActiveSlots)(s16, s32);
extern FieldPadStateLocal g_FieldPadState;
extern FieldMapAreaCtrlLocal g_FieldMapAreaCtrl;
extern u16 data_ov000_02200328;
extern u32 g_FieldOamActiveBase;
extern FieldAnimSlot0217 g_FieldActorSubGfxSlots[];
extern FieldAnimSlot0217 g_FieldActorMainGfxSlots[];

u16 func_ov000_021cdb64(s32 idx);
void Field_DirGetDelta(s32 dir, s16 *outDx, s16 *outDy);
void func_ov000_0219d81c(s32 arg0, u16 frame, s16 x, s16 y, s32 arg4);
void func_ov000_0219d894(s32 arg0, s32 arg1, s16 arg2, s32 arg3, s32 arg4);
u16 Oam_GetAttrBitSize(s32 shape, s32 size);
void *AnimSeq2_GetEntry(void *bank, u16 idx);
u16 AnimSeq2_GetDuration(const void *seq);

/* 0x021e1f0c */
void FieldActor_DrawTalkBubblePrompt(FieldActor *actor, s32 x, s32 y) {
    s16 dx;
    s16 dy;
    Unk02183776Entry *entry;
    u16 dir;

    if (actor->unk_64 == 0) {
        entry = &g_FieldActiveObjEntries[(g_FieldActiveObjState.flags_218 & 0x1F) >> 2];
        dir = func_ov000_021cdb64((u16)(actor->unk_72 & 7));
    } else {
        if (actor->unk_64 < 0x14) {
            return;
        }
        entry = &g_FieldActiveObjEntries[actor->unk_64 - 0x14];
        dir = func_ov000_021cdb64((u16)(entry->unk_1A & 7));
    }

    switch (entry->flags_22.bits1_3) {
    case 0:
        return;
    case 2:
        Field_DirGetDelta(dir, &dx, &dy);
        func_ov000_0219d81c(0, (u16)g_GameFrameState.unk_EFC, (s16)(x + dx * 8), (s16)(dy * 12 + y), 1);
        break;
    case 3:
        break;
    }
}

/* 0x021e1dac */
void FieldActor_UpdateOverlayPromptBlink(void) {
    s16 offset;
    s32 isEven;

    isEven = (HW_Div(g_GameFrameState.unk_EFC, 15) & 1) == 0 ? 1 : 0;
    offset = 0;

    if (data_02183760.flags_F0.bit0) {
        if (isEven) {
            func_ov000_0219d894(1, 0, 0, 0, 0);
        }
        data_02183760.unk_EE--;
        if (data_02183760.unk_EE == 0) {
            data_02183760.flags_F0.bit0 = 0;
        }
        offset += 0x20;
    }

    if (data_02183760.flags_F4.bit0) {
        if (!isEven) {
            switch (g_GameState.flags.bits.language) {
            case 2:
            case 3:
            case 4:
                func_ov000_0219d894(0, 0, (s16)(offset + 4), 0, 0);
                break;
            default:
                func_ov000_0219d894(0, 0, offset, 0, 0);
                break;
            }
        }
        data_02183760.unk_F2--;
        if (data_02183760.unk_F2 == 0) {
            data_02183760.flags_F4.bit0 = 0;
            *(u32 *)((u8 *)&g_FieldActiveObjState + 0x1F8) = 0;
        }
    }
}

/* 0x021e1c6c */
void FieldActorOam_DrawCell(ActorOamCellData *cell, u16 baseTile, s32 pal, s32 prio, s16 x, s16 y) {
    ActorOamCellEntry *entry;
    u16 i;

    entry = cell->entries;
    for (i = 0; i < cell->count; i++, entry++) {
        FieldOamWork02200334 *work = (FieldOamWork02200334 *)g_FieldOamActiveWork;
        u16 bitSize;
        if (work->oamCount >= 0x80) {
            return;
        }
        {
            FieldOamSlot *slot = &work->slots[work->oamCount];
            *(u32 *)&slot->attr0 = ((u32)((entry->y + y) & 0xFF)) |
                                   (((u32)entry->attr.bits.shape) << 14) |
                                   (((u32)((entry->x + x) & 0x1FF)) << 16) |
                                   (((u32)(entry->attr.raw & 0x3C00)) << 18);
            slot->attr2 = (u16)((pal << 12) | (baseTile | (prio << 10)));
        }
        g_FieldOamActiveSlots((s16)(y - 0xC0), prio);
        bitSize = Oam_GetAttrBitSize(entry->attr.bits.shape, entry->attr.bits.size);
        if (bitSize == 1) {
            bitSize++;
        }
        baseTile = (u16)(baseTile + ((u32)bitSize >> 1));
    }
}

/* 0x021e1b94 */
void FieldActor_BuildOamPartList(ActorOamCellData *cell, FieldActor *actor) {
    u16 count;
    u16 i;
    s32 limit;
    ActorOamCellEntry *entry;
    ActorOamPart *dst;

    count = (u16)(cell->count > 0x10 ? 0x10 : cell->count);

    switch (actor->unk_6E) {
    case 0xBC:
        limit = 0x40;
        break;
    default:
        limit = -1;
        break;
    }

    *(u16 *)((u8 *)actor + 0x7A) = 0;
    dst = *(ActorOamPart **)((u8 *)actor + 0x50);
    entry = cell->entries;
    for (i = 0; i < count; i++, entry++) {
        if (limit <= 0 || limit >= entry->attr.bits.tile) {
            dst->tileOffset = (u16)(entry->attr.bits.tile << 6);
            dst->bitSize = Oam_GetAttrBitSize(entry->attr.bits.shape, entry->attr.bits.size);
            if (dst->bitSize == 1) {
                dst->bitSize++;
            }
            dst++;
            (*(u16 *)((u8 *)actor + 0x7A))++;
        }
    }
}

/* 0x021e1af8 */
void FieldActorOam_BuildPartList(ActorOamCellData *cell, ActorOamPartList *dst) {
    u16 count;
    u16 i;
    ActorOamCellEntry *entry;
    ActorOamPart *part;

    count = cell->count;
    if (count > 0x10) {
        count = 0x10;
    }
    dst->count = count;
    entry = cell->entries;
    part = dst->parts;
    for (i = 0; i < dst->count; i++, entry++, part++) {
        part->tileOffset = (u16)(entry->attr.bits.tile << 6);
        part->bitSize = Oam_GetAttrBitSize(entry->attr.bits.shape, entry->attr.bits.size);
        if (part->bitSize == 1) {
            part->bitSize++;
        }
    }
}

/* 0x021e1964 */
void FieldActor_StepAnimFrame(FieldActor *actor) {
    s32 speed;

    if (g_FieldPadState.flags_C6.bit0) {
        return;
    }
    if (g_FieldMapAreaCtrl.flags_4C.bit0) {
        return;
    }
    if (actor->flags_A8.bit13) {
        actor->flags_A8.bit13 = 0;
        return;
    }
    switch (g_FieldGfxState.flags_00.bits.mode) {
    case 7:
    case 8:
    case 9:
        if (actor->unk_64 != 0) {
            return;
        }
        break;
    }
    speed = actor->unk_76;
    if (speed > 0) {
        if (speed >= 5) {
            s32 step = 6 - speed;
            if ((s32)actor->unk_7C >= step) {
                actor->unk_7C = (u16)(actor->unk_7C - step);
            } else {
                actor->unk_7C = (u16)(data_ov000_02200328 - 1);
            }
        } else {
            actor->unk_7C += speed;
        }
        return;
    }

    switch (speed) {
    case -1:
        if ((g_GameFrameState.unk_EFC & 1) == 0) {
            actor->unk_7C++;
        }
        break;
    case -2:
        if ((g_GameFrameState.unk_EFC & 3) == 0) {
            actor->unk_7C++;
        }
        break;
    case -3:
        if ((g_GameFrameState.unk_EFC & 1) == 0) {
            if (actor->unk_7C != 0) {
                actor->unk_7C--;
            } else {
                actor->unk_7C = (u16)(data_ov000_02200328 - 1);
            }
        }
        break;
    case -4:
        if ((g_GameFrameState.unk_EFC & 3) == 0) {
            if (actor->unk_7C != 0) {
                actor->unk_7C--;
            } else {
                actor->unk_7C = (u16)(data_ov000_02200328 - 1);
            }
        }
        break;
    }
}

/* 0x021e17ac */
void Field_UpdateActorAnimSlots(void) {
    FieldAnimSlot0217 *slot;
    u16 i;
    u16 j;

    slot = (g_FieldOamActiveBase != 0) ? g_FieldActorSubGfxSlots : g_FieldActorMainGfxSlots;
    i = 0;
    do {
        j = 0;
        do {
            void *bank;
            u32 dur;
            switch (slot->unk_4C) {
            case 0x2D:
                bank = g_FieldOamActiveWork + 0x50BFC;
                break;
            case 0x36:
                bank = g_FieldOamActiveWork + 0x4DBFC;
                break;
            case 0x37:
                bank = g_FieldOamActiveWork + 0x51BFC;
                break;
            case 0x38:
                bank = g_FieldOamActiveWork + 0x4EBFC;
                break;
            case 0x55:
                bank = g_FieldOamActiveWork + 0x4FBFC;
                break;
            case 0x3F:
            case 0x40:
            case 0x41:
            case 0x42:
            case 0x43:
            case 0x44:
            case 0x45:
                bank = g_FieldOamActiveWork + 0x4CBFC;
                break;
            default:
                bank = g_FieldOamActiveWork + 0x4BBFC;
                break;
            }
            dur = AnimSeq2_GetDuration(AnimSeq2_GetEntry(func_020049dc(bank), slot->unk_50));
            slot->unk_56++;
            if (slot->unk_56 >= dur) {
                slot->unk_56 = 0;
            }
            slot++;
        } while (++j < 4);
    } while (++i < 3);
}

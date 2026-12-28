/* Reverse emission order for mwccarm 1.2/sp4 */

#include "types.h"
#include "arm9_common.h"
#include "field_map.h"
#include "field_actor.h"

typedef struct FieldActorAnimSlot {
    /* 0x00 */ u16 timer;
    /* 0x02 */ s16 yOffset;
    /* 0x04 */ union {
        u16 raw;
        struct {
            u16 active : 1;
            u16 hold : 1;
            u16 loop : 1;
            u16 animIdx : 5;
            u16 prio : 2;
            u16 rest : 6;
        } bits;
    } flags;
} FieldActorAnimSlot;

typedef struct FieldOamPartAnim {
    /* 0x00 */ void *cells[16];
    /* 0x40 */ u16 frames[16];
    /* 0x60 */ u16 timers[16];
} FieldOamPartAnim;

typedef struct FieldOamWork {
    /* 0x00000 */ FieldOamSlot oamSlots[128];
    /* 0x00600 */ u8 unk_00600[0x4A1C4];
    /* 0x4A7C4 */ void *animBanks[0x1098 / 4];
    /* 0x4B85C */ FieldOamPartAnim partAnims[1];
    /* 0x4B8DC */ u8 unk_4B8DC[0x734C];
    /* 0x52C28 */ u16 oamCount;
} FieldOamWork;

typedef struct FieldOamBitFlags {
    u16 bit0 : 1;
    u16 rest : 15;
} FieldOamBitFlags;

typedef struct FieldAnimSeq2Entry {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ union {
        u16 raw;
        struct {
            u16 seqIdx : 8;
            u16 active : 1;
            u16 rest : 7;
        } bits;
        u8 seqIdxByte;
    } u;
} FieldAnimSeq2Entry;

typedef struct FieldCellOamType0 {
    /* 0x00 */ union {
        s8 y;
        struct {
            u16 yLo : 8;
            u16 unk : 6;
            u16 shape : 2;
        } bits;
    } w0;
    /* 0x02 */ struct {
        u16 x : 9;
        u16 attr1Hi : 7;
    } w1;
    /* 0x04 */ struct {
        u16 tile : 10;
        u16 prio : 2;
        u16 pal : 4;
    } w2;
} FieldCellOamType0;

typedef struct FieldCellOamType2 {
    /* 0x00 */ s8 y;
    /* 0x01 */ s8 x;
    /* 0x02 */ union {
        u16 raw;
        struct {
            u16 tile : 10;
            u16 attr1Hi : 4;
            u16 shape : 2;
        } bits;
    } w1;
    /* 0x04 */ struct {
        u16 pal : 4;
        u16 rest : 12;
    } w2;
} FieldCellOamType2;

typedef struct FieldCellOamType6 {
    /* 0x00 */ union {
        s8 y;
        struct {
            u16 yLo : 8;
            u16 pal : 4;
            u16 rest : 4;
        } bits;
    } w0;
    /* 0x02 */ struct {
        u16 flags : 14;
        u16 shape : 2;
    } w1;
    /* 0x04 */ s16 x;
} FieldCellOamType6;

extern FieldOamBitFlags g_FieldPadState[];
extern FieldOamBitFlags g_FieldMapAreaCtrl[];
extern u32 g_FieldOamActiveBase;
extern void (*g_FieldOamActiveSlots)(s16 y, s32 prio);
extern FieldOamWork *g_FieldOamActiveWork;
extern u8 data_ov000_02282360[];
extern u8 data_ov000_02230360[];

u16 Oam_GetAttrBitSize(s32 shape, s32 size);
u8 AnimSeq2_SampleFrame(void *bank, u16 idx, u16 time);
u16 AnimSeq6_GetDuration(const void *seq);
void *AnimSeq6_GetEntry(void *bank, u16 idx);
void *func_02004cec(void *bank, u16 idx);
s32 func_ov000_021e94e4(const void *entry, s32 x, s32 y);
s32 func_ov000_021e95a0(const void *entry, s32 x, s32 y);
void FieldActor_UpdateOverlayPromptBlink(void);
void FieldActor_DrawTalkBubblePrompt(FieldActor *actor, s16 x, s16 y);

void FieldOam_PushCellType0(const u16 *cellData, u16 tileBase, u16 palBase, s32 prio, s16 x, s16 y);
void FieldOam_PushCellType2(const u16 *cellData, u16 tileBase, u16 flags, u16 palBase, s32 prio, s32 x, s32 y);

/* 0x021e2630 */
void FieldOam_PushCellType6(const u16 *cellData, s32 unused, u16 tileBase, u32 flags, u16 palBase,
                        s32 prio, s32 sortY, s32 x, s32 y, BOOL useFixedY) {
    u16 count = (*cellData > 16) ? 16 : *cellData;
    const FieldCellOamType6 *entry = (const FieldCellOamType6 *)(cellData + 1);
    u16 i = 0;

    (void)unused;
    if (count != 0) {
        do {
            if (g_FieldOamActiveWork->oamCount >= 0x80) {
                return;
            }
            if (func_ov000_021e94e4(entry, x, y) != 0) {
                FieldOamSlot *slot = &g_FieldOamActiveWork->oamSlots[g_FieldOamActiveWork->oamCount];
                slot->attr0 = ((flags << 26) >> 16) | ((entry->w0.y + y) & 0xFF) | (entry->w1.shape << 14);
                slot->attr1 = ((entry->x + x) & 0x1FF) | (((u32)entry->w1.flags >> 10) << 12);
                slot->attr2 = tileBase | (prio << 10) | ((palBase + entry->w0.bits.pal) << 12);

                g_FieldOamActiveSlots((s16)((useFixedY ? -192 : (s16)(y - 192)) + sortY), prio);
            }
            {
                u16 bitSize = Oam_GetAttrBitSize(entry->w1.shape, (u32)entry->w1.flags >> 12);
                if (bitSize == 1) {
                    bitSize++;
                }
                tileBase += (u32)bitSize >> 1;
            }
            i++;
            entry++;
        } while (i < count);
    }
}

/* 0x021e24cc */
void FieldActor_UpdateAndDrawAnimSeq2Parts(FieldActor *actor, s32 x, s32 y) {
    u16 *seq = *(u16 **)((u8 *)actor + 0x28);
    FieldAnimSeq2Entry *entry = (FieldAnimSeq2Entry *)(seq + 1);
    u16 i;

    for (i = 0; i < *seq; i++, entry++) {
        if (entry->u.bits.active) {
            s16 actorSlot = *(s16 *)((u8 *)actor + 0x6A);
            u16 timer = g_FieldOamActiveWork->partAnims[actorSlot].timers[i];
            void *bank;
            void *cellBank;
            void *seqBank;
            u8 frame;
            void *cell;

            g_FieldOamActiveWork->partAnims[actorSlot].timers[i] = timer + 1;
            bank = g_FieldOamActiveWork->animBanks[*(u16 *)((u8 *)actor + 0x68)];
            cellBank = func_020049e8(bank);
            seqBank = func_020049dc(bank);
            frame = AnimSeq2_SampleFrame(seqBank, entry->u.seqIdxByte, timer);
            cell = func_02004cec(cellBank, frame);
            g_FieldOamActiveWork->partAnims[*(s16 *)((u8 *)actor + 0x6A)].cells[i] = cell;
            g_FieldOamActiveWork->partAnims[*(s16 *)((u8 *)actor + 0x6A)].frames[i] = frame;
            FieldOam_PushCellType2(
                (const u16 *)cell,
                *(u16 *)((u8 *)actor + 0x7E),
                actor->flags_B4.bit23,
                actor->unk_70,
                *(u16 *)((u8 *)actor + 0xA2),
                (s16)(x + entry->x),
                (s16)(y + entry->y)
            );
        }
    }
}

/* 0x021e236c */
void FieldOam_PushCellType2(const u16 *cellData, u16 tileBase, u16 flags, u16 palBase, s32 prio, s32 x, s32 y) {
    u16 count = *cellData;
    const FieldCellOamType2 *entry = (const FieldCellOamType2 *)(cellData + 1);
    u16 i;

    for (i = 0; i < count; entry++, i++) {
        if (g_FieldOamActiveWork->oamCount >= 0x80) {
            return;
        }
        if (func_ov000_021e95a0(entry, x, y) != 0) {
            FieldOamSlot *slot = &g_FieldOamActiveWork->oamSlots[g_FieldOamActiveWork->oamCount];

            *(u32 *)&slot->attr0 = (((u32)flags << 26) >> 16)
                | ((entry->y + y) & 0xFF)
                | (entry->w1.bits.shape << 14)
                | (((entry->x + x) & 0x1FF) << 16)
                | ((entry->w1.raw & 0x3C00) << 18);
            slot->attr2 = (prio << 10)
                | (tileBase + entry->w1.bits.tile)
                | ((palBase + entry->w2.pal) << 12);
            g_FieldOamActiveSlots(-192, prio);
        }
    }
}

/* 0x021e2134 */
void FieldActor_UpdateAndDrawAnimSeq6(FieldActor *actor, s16 x, s16 y) {
    FieldActorAnimSlot *slot;
    void *cellBank;
    void *seqBank;
    u16 tileBase;
    u16 palBase;
    u16 animIdx;
    s16 yOff;
    u32 dur;
    void *cell;

    if (g_FieldGfxState.flags_00.bits.bit29) {
        if (g_FieldPadState[0xC6 / 2].bit0) {
            return;
        }
        if (g_FieldMapAreaCtrl[0x4C / 2].bit0) {
            return;
        }
        FieldActor_UpdateOverlayPromptBlink();
        if (actor->unk_64 != 0 && actor->unk_64 < 0x14) {
            return;
        }
        FieldActor_DrawTalkBubblePrompt(actor, x, y);
        return;
    }

    if (g_FieldMapAreaCtrl[0x4C / 2].bit0) {
        return;
    }
    if (actor->flags_48.bit0) {
        slot = (FieldActorAnimSlot *)(&actor->unk_3C[8]);
    } else if (((FieldActorAnimSlot *)(&actor->unk_4A[0]))->flags.bits.active) {
        slot = (FieldActorAnimSlot *)(&actor->unk_4A[0]);
    } else {
        return;
    }

    if (g_FieldOamActiveBase != 0) {
        cellBank = func_020049e8(*(void **)(data_ov000_02282360 + 0xE90));
        seqBank = func_020049dc(*(void **)(data_ov000_02282360 + 0xE90));
        tileBase = 0x340;
        palBase = 0xD;
    } else {
        cellBank = func_020049e8(*(void **)(data_ov000_02230360 + 0x260));
        seqBank = func_020049dc(*(void **)(data_ov000_02230360 + 0x260));
        tileBase = 0x340;
        palBase = 0xD;
    }

    animIdx = slot->flags.bits.animIdx;
    yOff = -20 + slot->yOffset;
    dur = AnimSeq6_GetDuration(AnimSeq6_GetEntry(seqBank, animIdx));
    if (slot->timer >= dur) {
        if (slot->flags.bits.loop) {
            slot->timer = 0;
        } else if (slot->flags.bits.hold) {
            slot->timer = dur - 1;
        } else {
            slot->flags.bits.active = 0;
            slot->flags.bits.loop = 0;
            slot->flags.bits.hold = 0;
            return;
        }
    }

    cell = func_02004d24(cellBank, AnimSeq6_SampleFrame(seqBank, animIdx, slot->timer));
    FieldOam_PushCellType0((const u16 *)cell, tileBase, palBase, slot->flags.bits.prio, x, (s16)(y + yOff));
    slot->timer++;
}

/* 0x021e2018 */
void FieldOam_PushCellType0(const u16 *cellData, u16 tileBase, u16 palBase, s32 prio, s16 x, s16 y) {
    const FieldCellOamType0 *entry = (const FieldCellOamType0 *)(cellData + 1);
    u16 i;
    s32 zero = 0;

    for (i = 0; i < *cellData; i++, entry++) {
        FieldOamSlot *slot;

        if (g_FieldOamActiveWork->oamCount >= 0x80) {
            return;
        }
        slot = &g_FieldOamActiveWork->oamSlots[g_FieldOamActiveWork->oamCount];
        *(u32 *)&slot->attr0 = ((entry->w0.y + y) & 0xFF)
            | (entry->w0.bits.shape << 14)
            | (((x + entry->w1.x) & 0x1FF) << 16)
            | (entry->w1.attr1Hi << 25);
        slot->attr2 = (prio << 10)
            | (tileBase + entry->w2.tile)
            | ((palBase + entry->w2.pal) << 12);
        g_FieldOamActiveSlots(zero, prio);
    }
}

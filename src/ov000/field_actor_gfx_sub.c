/* Reverse emission order for mwccarm 1.2/sp4 */

#include "arm9_common.h"
#include "field_actor.h"
#include "field_map.h"
#include "types.h"

typedef struct Ov000ActorInfo {
    /* 0x00 */ u32 widthTilesMinus1 : 4;
    /* 0x00 */ u32 heightTilesMinus1 : 4;
    /* 0x00 */ u32 bits8_23 : 16;
    /* 0x00 */ u32 bits24_27 : 4;
    /* 0x00 */ u32 bit28 : 1;
    /* 0x00 */ u32 bit29 : 1;
    /* 0x00 */ u32 rest : 2;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06[2];
} Ov000ActorInfo;

STATIC_ASSERT(sizeof(Ov000ActorInfo) == 8, Ov000ActorInfo_size);

typedef struct FieldSubEffectSlot {
    /* 0x00 */ u32 bit0 : 1;
    /* 0x00 */ u32 type : 4;
    /* 0x00 */ u32 rest : 27;
    /* 0x04 */ u8 unk_04[0x16];
    /* 0x1A */ union {
        u16 raw;
        struct {
            u16 bits0_1 : 2;
            u16 bits2_3 : 2;
            u16 rest : 12;
        } bits;
    } flags_1A;
} FieldSubEffectSlot;

STATIC_ASSERT(sizeof(FieldSubEffectSlot) == 0x1C, FieldSubEffectSlot_size);

u8 AnimSeq2_SampleFrame(void *bank, u16 idx, u16 time);
void *func_02004cec(void *bank, u16 idx);

void func_ov000_021e7be4(u16 palId, u16 mapType, void *dst);
Ov000ActorInfo *func_ov000_021e797c(u16 index);
void FieldActor_InitSubGfx(void);
void FieldActor_InitMainGfx(void);

extern u8 g_FieldHdmaWork[];
extern u16 data_ov000_022d57c8[];
extern u8 g_FieldSubActorPalBuf[];
extern FieldSubEffectSlot data_0217daac[];
extern u16 data_ov000_021f9198[];
extern u8 data_02180aa8[];

extern u8 data_ov000_02280b98[];
extern u8 data_ov000_0227db98[];
extern u8 data_ov000_02281b98[];
extern u8 data_ov000_0227eb98[];
extern u8 data_ov000_0227fb98[];
extern u8 data_ov000_0227cb98[];
extern u8 data_ov000_0227bb98[];

extern u8 data_ov000_022d37c8[];
extern u8 data_ov000_022d07c8[];
extern u8 data_ov000_022d47c8[];
extern u8 data_ov000_022d17c8[];
extern u8 data_ov000_022d27c8[];
extern u8 data_ov000_022cf7c8[];
extern u8 data_ov000_022ce7c8[];

/* 0x021dde9c */
void FieldActor_AllocSubPaletteSlot(FieldActor *actor) {
    u16 i = 0;
    u16 palId = *(u16 *)((u8 *)actor + 0x4C);
    u16 entry;
    void *dst;

    do {
        entry = *(u16 *)(g_FieldHdmaWork + i * 2 + 0xD5468);
        if (palId == (entry & ~0x8000)) {
            break;
        }
        if (entry == 0) {
            data_ov000_022d57c8[i] = palId;
            if (i < 12) {
                dst = g_FieldSubActorPalBuf + i * 0x20;
                func_ov000_021e7be4(*(u16 *)((u8 *)actor + 0x4C), g_FieldMapState.unk_0E, dst);
                func_02002f34(g_FieldSubBgWork, dst, (u16)(i + 16), 0x20);
            }
            break;
        }
        i++;
    } while (i < 17);

    *(u16 *)((u8 *)actor + 0x4E) = i;
}

/* 0x021dde40 */
BOOL FieldActor_FindSubPaletteSlot(FieldActor *actor, u32 palId) {
    u16 i = 0;

    do {
        if (palId == (*(u16 *)(g_FieldHdmaWork + i * 2 + 0xD5468) & 0xFFFF7FFF)) {
            *(u16 *)((u8 *)actor + 0x4E) = i;
            return TRUE;
        }
        i++;
    } while (i < 17);

    return FALSE;
}

/* 0x021ddd2c */
void FieldSubEffect_AssignPaletteSlots(s16 *slots) {
    FieldSubEffectSlot *entry;
    u16 i;
    u16 j;
    u16 count;
    u16 val;

    i = 0;
    do {
        slots[i] = -1;
        i++;
    } while (i < 3);

    count = *(u16 *)((u8 *)&g_FieldMapState + 0x14);
    if (count == 0) {
        return;
    }

    entry = data_0217daac;
    for (i = 0; i < *(u16 *)((u8 *)&g_FieldMapState + 0x14); i++, entry++) {
        val = data_ov000_021f9198[entry->type];
        entry->flags_1A.bits.bits2_3 = 0;
        j = 0;
        do {
            if (slots[j] == -1) {
                entry->flags_1A.bits.bits2_3 = j;
                slots[j] = val;
                break;
            }
            if (val == slots[j]) {
                entry->flags_1A.bits.bits2_3 = j;
                break;
            }
            j++;
        } while (j < 3);
    }
}

/* 0x021ddc20 */
void FieldSubEffect_SampleAnim(s32 id, u16 idx) {
    void *bank;
    void *a;
    void *b;
    u8 frame;

    switch (id) {
    case 0x2D:
        bank = data_ov000_02280b98;
        break;
    case 0x36:
        bank = data_ov000_0227db98;
        break;
    case 0x37:
        bank = data_ov000_02281b98;
        break;
    case 0x38:
        bank = data_ov000_0227eb98;
        break;
    case 0x55:
        bank = data_ov000_0227fb98;
        break;
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
        bank = data_ov000_0227cb98;
        break;
    default:
        bank = data_ov000_0227bb98;
        break;
    }

    a = func_020049e8(bank);
    b = func_020049dc(bank);
    frame = AnimSeq2_SampleFrame(b, idx, 0);
    func_02004cec(a, frame);
}

/* 0x021ddb14 */
void FieldSubEffect_SampleAnimAlt(s32 id, u16 idx) {
    void *bank;
    void *a;
    void *b;
    u8 frame;

    switch (id) {
    case 0x2D:
        bank = data_ov000_022d37c8;
        break;
    case 0x36:
        bank = data_ov000_022d07c8;
        break;
    case 0x37:
        bank = data_ov000_022d47c8;
        break;
    case 0x38:
        bank = data_ov000_022d17c8;
        break;
    case 0x55:
        bank = data_ov000_022d27c8;
        break;
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
        bank = data_ov000_022cf7c8;
        break;
    default:
        bank = data_ov000_022ce7c8;
        break;
    }

    a = func_020049e8(bank);
    b = func_020049dc(bank);
    frame = AnimSeq2_SampleFrame(b, idx, 0);
    func_02004cec(a, frame);
}

/* 0x021dd9f4 */
void FieldActor_SetSpriteInfo(FieldActor *actor, u16 index) {
    Ov000ActorInfo *info;
    u16 i;

    if (actor->unk_6E == index) {
        return;
    }

    info = func_ov000_021e797c(index);
    actor->flags_B4.bits18_21 = info->bits24_27;
    *(u32 *)&actor->flags_B4 =
        (*(u32 *)&actor->flags_B4 & ~0x20000) | (info->bit29 << 17);
    actor->unk_88 = (u32)info->unk_04 >> 1;
    actor->unk_8A = (u32)info->unk_05 >> 1;
    *(u16 *)&actor->unk_8C[0] = actor->unk_88 << 4;
    *(u16 *)&actor->unk_8C[2] = actor->unk_8A << 4;
    actor->subX = 0;
    actor->subY = 0;
    actor->width = (info->widthTilesMinus1 + 1) * 8;
    actor->height = (info->heightTilesMinus1 + 1) * 8;

    i = 0;
    do {
        actor->unk_5C[i] = -1;
        i++;
    } while (i < 5);

    actor->unk_6E = index;
    if ((u32)actor >= (u32)data_02180aa8) {
        FieldActor_InitSubGfx();
    } else {
        FieldActor_InitMainGfx();
    }
}

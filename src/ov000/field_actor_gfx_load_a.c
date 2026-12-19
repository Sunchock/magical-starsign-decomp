/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "field_map.h"

typedef struct Ov000ActorInfo {
    /* 0x00 */ struct {
        u32 bits0_13 : 14;
        u32 bits14_23 : 10;
        u32 bits24_27 : 4;
        u32 rest : 4;
    } flags_00;
} Ov000ActorInfo;

typedef struct FieldActorGfxSlot {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ u32 unk_40;
    /* 0x44 */ u8 unk_44[0x04];
    /* 0x48 */ u32 unk_48;
    /* 0x4C */ u16 unk_4C;
    /* 0x4E */ u16 unk_4E;
    /* 0x50 */ u16 unk_50;
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ u16 unk_54;
    /* 0x56 */ u8 unk_56[0x02];
    /* 0x58 */ u16 unk_58;
    /* 0x5A */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 rest : 15;
        } bits;
    } flags_5A;
} FieldActorGfxSlot;

STATIC_ASSERT(sizeof(FieldActorGfxSlot) == 0x5C, FieldActorGfxSlot_size);

typedef struct FieldActorMapSwitchEntry {
    /* 0x00 */ struct {
        u32 bit0 : 1;
        u32 bits1_4 : 4;
        u32 rest : 27;
    } flags_00;
    /* 0x04 */ u8 unk_04[0x16];
    /* 0x1A */ union {
        u16 raw;
        struct {
            u16 bits0_1 : 2;
            u16 bits2_3 : 2;
            u16 rest : 12;
        } bits;
    } flags_1A;
} FieldActorMapSwitchEntry;

STATIC_ASSERT(sizeof(FieldActorMapSwitchEntry) == 0x1C, FieldActorMapSwitchEntry_size);

extern u8 g_FieldHdmaWork[];
extern u8 g_GameFrameState[];
extern u8 data_02185460[];
extern FieldActorGfxSlot g_FieldActorSubGfxSlots[];
extern FieldActorMapSwitchEntry data_0217d87c[];
extern u32 data_ov000_021f9178[];
extern u16 data_ov000_021f91b4[];
extern u8 g_FieldMainActorPalBuf[];
extern u16 g_FieldMainActorPalOwners[];
extern u8 g_FieldSubActorPalBuf[];
extern u8 data_ov000_022cf7c8[];
extern u8 data_ov000_022d07c8[];
extern u8 data_ov000_022d17c8[];
extern u8 data_ov000_022d27c8[];
extern u8 data_ov000_022d37c8[];
extern u8 data_ov000_022d47c8[];

extern void FieldSubEffect_AssignPaletteSlots(s16 *outIds);
extern BOOL FieldActor_FindSubPaletteSlot(FieldActorGfxSlot *slot, u32 id);
extern void FieldActor_AllocSubPaletteSlot(FieldActorGfxSlot *slot);
extern u32 FieldSubEffect_SampleAnimAlt(u16 id, u16 arg1);
extern Ov000ActorInfo *func_ov000_021e797c(u16 index);
extern void func_ov000_021e7b44(u16 id, s32 type, void *dst);
extern void func_ov000_021e7be4(u16 id, u16 type, void *dst);

void FieldActorGfx_AllocMainPaletteSlot(FieldActorGfxSlot *slot);
BOOL FieldActorGfx_FindMainPaletteSlot(FieldActorGfxSlot *slot, u32 id);
void FieldActorGfx_CollectMainCharIds(s16 *outIds);
void FieldActorGfx_LoadSubSpritesheets(void);

void FieldActorGfx_AllocMainPaletteSlot(FieldActorGfxSlot *slot) {
    u16 i = 0;
    u16 id = slot->unk_4C;

    do {
        u16 entry = *(u16 *)(g_FieldHdmaWork + i * 2 + 0x82838);
        if (id == (entry & ~0x8000)) {
            break;
        }
        if (entry == 0) {
            g_FieldMainActorPalOwners[i] = slot->unk_4C;
            if (i < 0xC) {
                u8 *buf = g_FieldMainActorPalBuf + i * 0x20;
                func_ov000_021e7be4(slot->unk_4C, g_FieldMapState.unk_0C, buf);
                func_02002f34(g_FieldMainBgWork, buf, (u16)(i + 0x10), 0x20);
            }
            break;
        }
    } while (++i < 0x11);

    slot->unk_4E = i;
}

BOOL FieldActorGfx_FindMainPaletteSlot(FieldActorGfxSlot *slot, u32 id) {
    u16 i = 0;

    do {
        if (id == (*(u16 *)(g_FieldHdmaWork + i * 2 + 0x82838) & ~0x8000)) {
            slot->unk_4E = i;
            return TRUE;
        }
    } while (++i < 0x11);

    return FALSE;
}

void FieldActorGfx_CollectMainCharIds(s16 *outIds) {
    u16 i;
    u16 j;
    u16 count;
    FieldActorMapSwitchEntry *entry;

    i = 0;
    do {
        outIds[i] = -1;
    } while (++i < 3);

    if (*(u16 *)((u8 *)&g_FieldMapState + 0x12) == 0) {
        return;
    }

    entry = data_0217d87c;
    for (i = 0; i < *(u16 *)((u8 *)&g_FieldMapState + 0x12); i++, entry++) {
        u16 val = data_ov000_021f91b4[entry->flags_00.bits1_4];
        entry->flags_1A.bits.bits2_3 = 0;
        j = 0;
        do {
            s16 slot = outIds[j];
            if (slot == -1) {
                entry->flags_1A.bits.bits2_3 = j;
                outIds[j] = val;
                break;
            }
            if (val == slot) {
                entry->flags_1A.bits.bits2_3 = j;
                break;
            }
        } while (++j < 3);
    }
}

void FieldActorGfx_LoadSubSpritesheets(void) {
    s16 ids[3];
    BOOL loaded37;
    BOOL loaded2D;
    BOOL loaded55;
    BOOL loaded38;
    BOOL loaded36;
    BOOL hasHeroVariant;
    u16 vramSlot;
    u32 texOffset;
    u16 i;
    FieldActorGfxSlot *slot;
    u16 j;

    if (*(u16 *)((u8 *)&g_FieldMapState + 0x14) == 0) {
        return;
    }

    FieldSubEffect_AssignPaletteSlots(ids);
    loaded37 = FALSE;
    vramSlot = *(u16 *)(data_02185460 + 0xF6);
    texOffset = *(u32 *)(g_GameFrameState + 0xEF0);
    loaded2D = FALSE;
    loaded55 = FALSE;
    loaded38 = FALSE;
    loaded36 = FALSE;
    hasHeroVariant = FALSE;

    i = 0;
    slot = g_FieldActorSubGfxSlots;
    do {
        s32 id = ids[i];
        u16 idU16 = (u16)id;
        j = 0;
        do {
            if (id == -1) {
                slot->unk_54 = 0;
            } else {
                Ov000ActorInfo *info = func_ov000_021e797c(idU16);
                u32 count;

                slot->flags_5A.bits.bit0 = 1;
                slot->unk_4C = idU16;
                slot->unk_58 = vramSlot;
                slot->unk_50 = data_ov000_021f9178[j];
                slot->unk_52 = -1;
                slot->unk_54 = 0;
                slot->unk_48 = texOffset;

                switch (id) {
                case 0x2D:
                    if (!FieldActor_FindSubPaletteSlot(slot, 0x38) &&
                        !FieldActor_FindSubPaletteSlot(slot, 0x3C) &&
                        !FieldActor_FindSubPaletteSlot(slot, 0x3E)) {
                        FieldActor_AllocSubPaletteSlot(slot);
                    }
                    if (!loaded2D) {
                        func_ov000_021e7b44(idU16, 0, data_ov000_022d37c8);
                    }
                    loaded2D = TRUE;
                    break;
                case 0x36:
                    if (!FieldActor_FindSubPaletteSlot(slot, 0x39) &&
                        !FieldActor_FindSubPaletteSlot(slot, 0x108)) {
                        FieldActor_AllocSubPaletteSlot(slot);
                    }
                    if (!loaded36) {
                        func_ov000_021e7b44(idU16, 0, data_ov000_022d07c8);
                    }
                    loaded36 = TRUE;
                    break;
                case 0x37:
                    if (!FieldActor_FindSubPaletteSlot(slot, 0x33) &&
                        !FieldActor_FindSubPaletteSlot(slot, 0x3B)) {
                        FieldActor_AllocSubPaletteSlot(slot);
                    }
                    if (!loaded37) {
                        func_ov000_021e7b44(idU16, 0, data_ov000_022d47c8);
                    }
                    loaded37 = TRUE;
                    break;
                case 0x38:
                    if (!FieldActor_FindSubPaletteSlot(slot, 0x2D) &&
                        !FieldActor_FindSubPaletteSlot(slot, 0x3C) &&
                        !FieldActor_FindSubPaletteSlot(slot, 0x3E)) {
                        FieldActor_AllocSubPaletteSlot(slot);
                    }
                    if (!loaded38) {
                        func_ov000_021e7b44(idU16, 0, data_ov000_022d17c8);
                    }
                    loaded38 = TRUE;
                    break;
                case 0x55:
                    FieldActor_AllocSubPaletteSlot(slot);
                    if (!loaded55) {
                        func_ov000_021e7b44(idU16, 0, data_ov000_022d27c8);
                    }
                    loaded55 = TRUE;
                    break;
                case 0x3F:
                case 0x40:
                case 0x41:
                case 0x42:
                case 0x43:
                case 0x44:
                case 0x45:
                    if (hasHeroVariant) {
                        slot->unk_4E = 0xA;
                    } else {
                        slot->unk_4E = 0xB;
                    }
                    func_ov000_021e7be4(idU16, g_FieldMapState.unk_0E,
                                        g_FieldSubActorPalBuf + slot->unk_4E * 0x20);
                    func_02002f34(g_FieldSubBgWork,
                                  g_FieldSubActorPalBuf + slot->unk_4E * 0x20,
                                  (u16)(slot->unk_4E + 0x10), 0x20);
                    func_ov000_021e7b44(idU16, 0, data_ov000_022cf7c8);
                    *(s16 *)((u8 *)&g_FieldMapState + 0x18) = slot->unk_4E;
                    break;
                default:
                    if (hasHeroVariant) {
                        slot->unk_4E = 0xA;
                    } else {
                        slot->unk_4E = 0xB;
                    }
                    func_ov000_021e7be4(idU16, g_FieldMapState.unk_0E,
                                        g_FieldSubActorPalBuf + slot->unk_4E * 0x20);
                    func_02002f34(g_FieldSubBgWork,
                                  g_FieldSubActorPalBuf + slot->unk_4E * 0x20,
                                  (u16)(slot->unk_4E + 0x10), 0x20);
                    func_ov000_021e7b44(idU16, 0, data_ov000_022cf7c8);
                    break;
                }

                if (j == 3 && id != 0x38) {
                    slot->unk_40 = 0;
                } else {
                    slot->unk_40 = FieldSubEffect_SampleAnimAlt(idU16, (u16)data_ov000_021f9178[j]);
                }

                count = info->flags_00.bits14_23;
                texOffset += count * 0x20;
                vramSlot += (count + 1) >> 1;
                if (count & 1) {
                    texOffset += 0x20;
                }
            }
            j++;
            slot++;
        } while (j < 4);

        if (id >= 0x3E && id <= 0x45) {
            hasHeroVariant = TRUE;
        }
    } while (++i < 3);

    *(u32 *)(g_GameFrameState + 0xEF0) = texOffset;
    *(u16 *)(data_02185460 + 0xF6) = vramSlot;
}

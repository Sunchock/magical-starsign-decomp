#include "character.h"
#include "equip_stats.h"
#include "game_state.h"
#include "gfx.h"
#include "menu.h"

typedef struct MenuMainDrawLaunchCtx {
    u8 unk_00[4];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags4;           /* +0x04 */
    u8 unk_08[0x0C];
    u32 unk_14;         /* +0x14 */
} MenuMainDrawLaunchCtx;

typedef struct MenuMainDrawDirtyState {
    u8 unk_00[0x6EC];
    u32 unk_6EC;        /* +0x6EC */
    u32 unk_6F0;        /* +0x6F0 */
    u8 unk_6F4[0x1A8];
    u32 money;          /* +0x89C */
    u8 unk_8A0[0x328];
    u32 bg0Dirty;       /* +0xBC8 */
    u32 bg1Dirty;       /* +0xBCC */
} MenuMainDrawDirtyState;

typedef struct MenuMainDrawPartyCounter {
    u8 unk_00[0xA2];
    u16 count;          /* +0xA2 */
} MenuMainDrawPartyCounter;

typedef struct MenuMainDrawState {
    u8 unk_00[0xC8];
    u16 state;          /* +0xC8 */
    u8 unk_CA[0x28];
    u16 unk_F2;         /* +0xF2 */
    u16 unk_F4;         /* +0xF4 */
} MenuMainDrawState;

typedef struct MenuMainDrawUiFlags {
    u8 unk_00[0x2A4];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags2A4;         /* +0x2A4 */
    u8 unk_2A8[0x77C];
    struct {
        u32 unk_00 : 15;
        u32 bit15  : 1;
        u32 rest   : 16;
    } flagsA24;         /* +0xA24 */
} MenuMainDrawUiFlags;

typedef struct MenuMainDrawSelectedState {
    u8 unk_00[0x98];
    u16 unk_98;         /* +0x98 */
    u8 unk_9A[0x04];
    u16 unk_9E;         /* +0x9E */
} MenuMainDrawSelectedState;

typedef struct MenuMainDrawGx2d {
    u8 unk_00[0x08];
    volatile u32 dispCnt; /* +0x08 */
} MenuMainDrawGx2d;

typedef struct MenuSlotCoord {
    u16 unk_00;         /* +0x00 */
    u16 unk_02;         /* +0x02 */
    u16 unk_04;         /* +0x04 */
    u16 unk_06;         /* +0x06 */
    s16 x;              /* +0x08 */
    s16 y;              /* +0x0A */
} MenuSlotCoord;

typedef union MenuGfxBgSlotEntry {
    u16 raw;
    struct {
        u16 palOffset : 4;
        u16 slotIdx   : 4;
        u16 rest      : 8;
    } bits;
} MenuGfxBgSlotEntry;

typedef union MenuPlanetItemRef {
    u16 raw;
    struct {
        u16 slot    : 4;
        u16 entryId : 8;
        u16 rest    : 4;
    } bits;
} MenuPlanetItemRef;

typedef struct MenuPlanetNoteEntry {
    u16 type;           /* +0x00 */
    s16 unk_02;         /* +0x02 */
    s16 unk_04;         /* +0x04 */
    u8 unk_06[0x0C];
} MenuPlanetNoteEntry;

typedef union MagicSlotBits {
    u32 raw;
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 rest : 30;
    } bits;
} MagicSlotBits;

typedef struct MenuLabel16 {
    u8 data[0x10];
} MenuLabel16;

typedef struct MenuSaveSlotHeader {
    u32 playTimeFrames; /* +0x00 */
    u8 unk_04[4];
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 rest : 14;
    } flags8;           /* +0x08 */
    u8 unk_0A[0x18];
    u16 name[8];        /* +0x22 */
} MenuSaveSlotHeader;

extern MenuMainDrawLaunchCtx data_0218e0c8;

extern const MenuSlotCoord data_ov001_021c5604[];
extern const MenuSlotCoord data_ov001_021c5610[];
extern const MenuSlotCoord data_ov001_021c564c[];
extern const MenuLabel16 data_ov001_021c5790[];
extern const MenuLabel16 data_ov001_021c57a0;
extern const MenuLabel16 data_ov001_021c57b0;
extern const MenuLabel16 data_ov001_021c57c0;
extern const MenuLabel16 data_ov001_021c57d0;
extern const MenuLabel16 data_ov001_021c5850;
extern const MenuLabel16 data_ov001_021c58e0;
extern const MenuLabel16 data_ov001_021c58f0;
extern const MenuLabel16 data_ov001_021c5900;
extern const MenuLabel16 data_ov001_021c5910;
extern const MenuPlanetNoteEntry data_ov001_021c6bd0[];
extern const u16 data_ov001_021c7558[];
extern MenuMainDrawGx2d data_ov001_021dc158;
extern ScreenBuf data_ov001_021dc220;
extern MenuMainDrawDirtyState data_ov001_021e0158;
extern MenuMainDrawDirtyState data_ov001_021e5158;
extern MenuMainDrawPartyCounter data_ov001_021e5958;
extern u16 data_ov001_021e59e0[];
extern MenuPlanetItemRef data_ov001_021e9c66[];
extern MenuGfxBgSlotEntry data_ov001_021e9d98[];
extern MenuMainDrawUiFlags data_ov001_021ed158;
extern MenuMainDrawSelectedState data_ov001_021ed358;
extern MenuMainDrawState data_ov001_021eda58;

extern void func_02024e68(void *dst, const void *src, u32 size);
extern void Gx2d_ClearBgRect(ScreenBuf *screen, const void *rect, s32 bg, s32 markDirty);
extern const u16 *NameTable_GetPartyOrNpcName(s32 id);
extern Character *Party_GetCharacter(s32 index);
extern PartyEquipStats *Item_GetDataPtr(s32 partySlot);
extern s32 Party_FindMemberSlot(u32 charId);
extern const u16 *MenuMsg_GetStringPtr(s32 index);
extern s32 GlyphStr_MeasureLineWidth(const u16 *start, const u16 *end);
extern void MenuText_QueueRangeSub(const u16 *start, const u16 *end, u16 x, u16 y, u16 color, u16 align);
extern void Menu_DrawIconSprite(u16 spriteId, u16 frame, s16 x, s16 y, u16 flags);
extern void Menu_DrawNumber(s32 val, u16 x, u32 y, u32 digits, u16 zeroPad, u16 zeroChar, u16 pal);
extern void Menu_DrawLabel16(const void *src, u16 x, u16 y);
extern void Menu_DrawOamTile(s16 x, s16 y, u32 tile, u32 pal, u32 shape, u32 size, u32 prio);
extern void Menu_DrawOamNumber(s32 val, s16 x, s16 y, u32 digits, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
extern void Menu_DrawMainBg1TileBlock4x4(s16 x, s16 y, u32 palOffset);
extern void Menu_DrawPortraitOam(s16 x, s16 y, s32 slot, u32 flip);
extern void Menu_DrawPackSprite634(u16 spriteId, u16 frame, s16 x, s16 y, u16 flags);
extern void Menu_DrawPackSprite62C(u16 spriteId, u16 frame, s16 x, s16 y, u16 flags);
extern s32 Item_CheckEquipElement(const Character *ch, s32 itemId);
extern void Menu_ComputeEquipStats(const Character *ch, PartyEquipStats *stats, s32 previewItemId,
                                   s32 slotIdx, s32 mode);
extern void Char_GetTopThreeStatDiffs(const PartyEquipStats *a, const PartyEquipStats *b, s16 *outStats);
extern s32 Char_GetCoreStat(const PartyEquipStats *stats, s32 statIdx);
extern s32 ShopCart_GetTotalPrice(s32 isBuy);

void Menu_DrawMainPartyEquipDiffCards(s32 itemId);
void Menu_DrawMainPartyHpMpGrid(void);
void Menu_DrawMainEquipStatComparison(const Character *ch, const EquipTargetStats *curStats, const EquipTargetStats *newStats);
void Menu_DrawMainPlanetNotesMarkers(s32 selectedIdx);
void Menu_DrawPlanetOrMagicMainList(void);
void Menu_DrawMainLockedPlanetSlots(void);
void Menu_DrawMainLockedMagicSlots(void);
void Menu_DrawMainCharStatsHeader(s32 slotIdx);
void Menu_DrawShopMoneyAndCartTotal(void);
void Menu_DrawSaveSlotCard(const MenuSaveSlotHeader *slot, s32 unused, s16 x, s16 y, s32 isSelected);
void Menu_DrawMainMoneyAndPlayTime(void);
void Menu_DrawMainPlayTime(s32 frames, s16 x, s16 y, s32 showColon);
void Menu_DrawMainExpGauge(s32 exp);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_DrawMainPartyEquipDiffCards(s32 itemId) {
    PartyEquipStats *curStats;
    s16 x = 0;
    s16 y = 0;
    u16 i;

    for (i = 0; i < data_ov001_021e5958.count; i++) {
        Character *ch = Party_GetCharacter(i);
        PartyEquipStats previewStats;
        s16 topStats[3];
        u16 j;

        curStats = Item_GetDataPtr(i);
        if (itemId == 0) {
            func_02024e68(&previewStats, curStats, sizeof(PartyEquipStats));
        } else if (Item_CheckEquipElement(ch, itemId) != 0) {
            Menu_ComputeEquipStats(ch, &previewStats, itemId, 0, 0);
        } else {
            func_02024e68(&previewStats, curStats, sizeof(PartyEquipStats));
        }

        Char_GetTopThreeStatDiffs(curStats, &previewStats, topStats);
        Menu_DrawPortraitOam((s16)(x + 8), (s16)(y + 8), i, 0);
        Menu_DrawNumber(ch->level, (u16)(x + 0x40), (u16)(y + 8), 2, 0, 0xC0, 0);
        Menu_DrawLabel16(&data_ov001_021c5790[data_ov001_021c7558[ch->flags.bits.element]],
                         (u16)(x + 0x30), (u16)(y + 0x18));

        for (j = 0; j < 3; j++) {
            if (topStats[j] != -1) {
                s32 curVal = Char_GetCoreStat(curStats, (u16)topStats[j]);
                s32 newVal = Char_GetCoreStat(&previewStats, (u16)topStats[j]);
                u16 rowY = (u16)(y + 0x28 + j * 0x10);

                Menu_DrawLabel16(&data_ov001_021c5790[topStats[j] + 0xF],
                                 (u16)(x + 8), rowY);
                Menu_DrawNumber(curVal, (u16)(x + 0x18), rowY, 3, 1, 0xC0, 0);
                if (curVal != newVal) {
                    if (curVal < newVal) {
                        Menu_DrawIconSprite(3, 0, (s16)(x + 0x2C), (s16)rowY, 0);
                    } else if (curVal > newVal) {
                        Menu_DrawIconSprite(0x5C, 0, (s16)(x + 0x2C), (s16)rowY, 0);
                    }
                    if (newVal >= 100) {
                        Menu_DrawNumber(newVal, (u16)(x + 0x38), rowY, 3, 1, 0xC0, 0);
                    } else {
                        Menu_DrawNumber(newVal, (u16)(x + 0x30), rowY, 3, 1, 0xC0, 0);
                    }
                }
            }
        }

        if (i == 2) {
            x = 0;
            y += 0x58;
        } else {
            x += 0x50;
        }
    }
}

void Menu_DrawMainPartyHpMpGrid(void) {
    s16 x = 0;
    s16 y = 0;
    u16 i;

    for (i = 0; i < data_ov001_021e5958.count; i++) {
        Character *ch = Party_GetCharacter(i);
        PartyEquipStats *stats = Item_GetDataPtr(i);
        const u16 *name = NameTable_GetPartyOrNpcName(ch->charId);

        MenuText_QueueRangeSub(name, name + 8, (u16)(x + 0xA), (u16)(y + 0x2A), 0xD, 1);
        Menu_DrawPortraitOam((s16)(x + 8), (s16)(y + 8), i, 0);
        Menu_DrawNumber(ch->level, (u16)(x + 0x40), (u16)(y + 8), 2, 0, 0xC0, 0);
        Menu_DrawLabel16(&data_ov001_021c5790[data_ov001_021c7558[ch->flags.bits.element]],
                         (u16)(x + 0x30), (u16)(y + 0x18));

        Menu_DrawNumber(ch->hpQ4 >> 4, (u16)(x + 8), (u16)(y + 0x38), 4, 1, 0xC0, 0);
        Menu_DrawLabel16(&data_ov001_021c57a0, (u16)(x + 0x28), (u16)(y + 0x38));
        Menu_DrawNumber(stats->base.hp, (u16)(x + 0x30), (u16)(y + 0x38), 4, 0, 0xC0, 0);

        Menu_DrawNumber(ch->mpQ4 >> 4, (u16)(x + 0x10), (u16)(y + 0x48), 3, 1, 0xC0, 0);
        Menu_DrawLabel16(&data_ov001_021c57a0, (u16)(x + 0x28), (u16)(y + 0x48));
        Menu_DrawNumber(stats->base.mp, (u16)(x + 0x30), (u16)(y + 0x48), 3, 0, 0xC0, 0);

        if (i == 2) {
            y += 0x58;
            x = 0;
        } else {
            x += 0x50;
        }
    }
}

void Menu_DrawMainEquipStatComparison(const Character *ch, const EquipTargetStats *curStats, const EquipTargetStats *newStats) {
    const u16 *name = NameTable_GetPartyOrNpcName(ch->charId);

    MenuText_QueueRangeSub(name, name + 8, 0xC, 0xA, 0xD, 1);
    Menu_DrawLabel16(&data_ov001_021c5850, 0x50, 8);
    Menu_DrawNumber(ch->level, 0x60, 8, 2, 0, 0xC0, 0);

    Menu_DrawNumber(ch->hpQ4 >> 4, 0x20, 0x18, 4, 1, 0xC0, 0);
    Menu_DrawLabel16(&data_ov001_021c57a0, 0x46, 0x18);
    Menu_DrawNumber(curStats->hp, 0x4E, 0x18, 4, 0, 0xC0, 0);

    Menu_DrawNumber(ch->mpQ4 >> 4, 0x28, 0x28, 3, 1, 0xC0, 0);
    Menu_DrawLabel16(&data_ov001_021c57a0, 0x46, 0x28);
    Menu_DrawNumber(curStats->mp, 0x4E, 0x28, 3, 0, 0xC0, 0);

    Menu_DrawNumber(curStats->crit, 0x30, 0x38, 3, 1, 0xC0, 0);
    Menu_DrawLabel16(&data_ov001_021c57b0, 0x48, 0x38);
    if (curStats->crit != newStats->crit) {
        if (curStats->crit < newStats->crit) {
            Menu_DrawIconSprite(3, 0, 0x4C, 0x38, 0);
        } else if (curStats->crit > newStats->crit) {
            Menu_DrawIconSprite(0x5C, 0, 0x4C, 0x38, 0);
        }
        Menu_DrawNumber(newStats->crit, 0x58, 0x38, 3, 1, 0xC0, 0);
        Menu_DrawLabel16(&data_ov001_021c57b0, 0x70, 0x38);
    }

    Menu_DrawNumber(curStats->power, 0x30, 0x48, 3, 1, 0xC0, 0);
    if (curStats->power != newStats->power) {
        if (curStats->power < newStats->power) {
            Menu_DrawIconSprite(3, 0, 0x48, 0x48, 0);
        } else if (curStats->power > newStats->power) {
            Menu_DrawIconSprite(0x5C, 0, 0x48, 0x48, 0);
        }
        Menu_DrawNumber(newStats->power, 0x58, 0x48, 3, 1, 0xC0, 0);
    }

    Menu_DrawNumber(curStats->spirit, 0x30, 0x58, 3, 1, 0xC0, 0);
    if (curStats->spirit != newStats->spirit) {
        if (curStats->spirit < newStats->spirit) {
            Menu_DrawIconSprite(3, 0, 0x48, 0x58, 0);
        } else if (curStats->spirit > newStats->spirit) {
            Menu_DrawIconSprite(0x5C, 0, 0x48, 0x58, 0);
        }
        Menu_DrawNumber(newStats->spirit, 0x58, 0x58, 3, 1, 0xC0, 0);
    }

    Menu_DrawNumber(curStats->defense, 0x30, 0x68, 3, 1, 0xC0, 0);
    if (curStats->defense != newStats->defense) {
        if (curStats->defense < newStats->defense) {
            Menu_DrawIconSprite(3, 0, 0x48, 0x68, 0);
        } else if (curStats->defense > newStats->defense) {
            Menu_DrawIconSprite(0x5C, 0, 0x48, 0x68, 0);
        }
        Menu_DrawNumber(newStats->defense, 0x58, 0x68, 3, 1, 0xC0, 0);
    }

    Menu_DrawNumber(curStats->magicDef, 0x30, 0x78, 3, 1, 0xC0, 0);
    if (curStats->magicDef != newStats->magicDef) {
        if (curStats->magicDef < newStats->magicDef) {
            Menu_DrawIconSprite(3, 0, 0x48, 0x78, 0);
        } else if (curStats->magicDef > newStats->magicDef) {
            Menu_DrawIconSprite(0x5C, 0, 0x48, 0x78, 0);
        }
        Menu_DrawNumber(newStats->magicDef, 0x58, 0x78, 3, 1, 0xC0, 0);
    }

    Menu_DrawNumber(curStats->agility, 0x30, 0x88, 3, 1, 0xC0, 0);
    if (curStats->agility != newStats->agility) {
        if (curStats->agility < newStats->agility) {
            Menu_DrawIconSprite(3, 0, 0x48, 0x88, 0);
        } else if (curStats->agility > newStats->agility) {
            Menu_DrawIconSprite(0x5C, 0, 0x48, 0x88, 0);
        }
        Menu_DrawNumber(newStats->agility, 0x58, 0x88, 3, 1, 0xC0, 0);
    }

    Menu_DrawMainExpGauge(ch->exp);
    Menu_DrawIconSprite(0x28, 0, 8, 0xA0, 0);
}

void Menu_DrawMainPlanetNotesMarkers(s32 selectedIdx) {
    u16 prio = data_ov001_021ed158.flags2A4.bit0 ? 2 : 1;
    MenuPlanetItemRef *ref = data_ov001_021e9c66;
    u16 i = 0;

    if (data_ov001_021eda58.unk_F2 == 0) {
        return;
    }

    do {
        const MenuPlanetNoteEntry *entry = &data_ov001_021c6bd0[ref->bits.entryId];
        u16 spriteId = (entry->type == 0) ? 0xA : 8;

        if (selectedIdx != -1 && (s32)(i + 1) == selectedIdx) {
            spriteId++;
        }
        Menu_DrawPackSprite62C(spriteId, (u16)data_0218e0c8.unk_14, entry->unk_02, entry->unk_04, prio);
        i++;
        ref++;
    } while (i < data_ov001_021eda58.unk_F2);
}

void Menu_DrawPlanetOrMagicMainList(void) {
    MenuGfxBgSlotEntry *entry;
    u16 i;

    if (data_ov001_021eda58.unk_F4 != 0) {
        data_ov001_021dc158.dispCnt |= 0x200;
        data_ov001_021e0158.bg1Dirty = 1;
        Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 1, 0);
    }

    for (entry = data_ov001_021e9d98, i = 0; i < data_ov001_021eda58.unk_F4; i++, entry++) {
        const MenuSlotCoord *slot;
        s32 charId;
        const u16 *name;
        s32 width;

        if (data_ov001_021ed158.flagsA24.bit15 != 0) {
            slot = &data_ov001_021c564c[entry->bits.slotIdx];
        } else {
            slot = &data_ov001_021c5604[entry->bits.slotIdx];
        }

        if (!data_ov001_021ed158.flagsA24.bit15) {
            if (i == 0) {
                charId = (g_GameState.flags.bits.heroGender == 0) ? 1 : 2;
            } else {
                charId = slot->unk_00;
            }
        } else {
            if (!((MagicSlotBits *)g_MagicSlots)[slot->unk_06].bits.bit1) {
                const u16 *s0 = MenuMsg_GetStringPtr(0x18);
                const u16 *s1 = MenuMsg_GetStringPtr(0x19);
                s32 w = GlyphStr_MeasureLineWidth(s0, s1);

                MenuText_QueueRangeSub(s0, s1, (u16)((slot->x + 0x24) - (w >> 1)),
                                       (u16)(slot->y + 0x25), 0xD, 1);
                continue;
            }
            charId = slot->unk_00;
        }

        Menu_DrawMainBg1TileBlock4x4((s16)(slot->x + 8), (s16)(slot->y + 8), entry->bits.palOffset);
        name = NameTable_GetPartyOrNpcName(charId);
        width = GlyphStr_MeasureLineWidth(name, name + 8);
        MenuText_QueueRangeSub(name, name + 8, (u16)((slot->x + 0x24) - (width >> 1)),
                               (u16)(slot->y + 0x25), 0xD, 1);
        Menu_DrawOamNumber(g_Characters[charId].level, (s16)(slot->x + 0x36), (s16)(slot->y + 0x18),
                            2, 0, 0x2E0, 2, 0, 0, 0);

        if (slot->unk_00 == 0) {
            Menu_DrawPackSprite62C(0x1A, 0, slot->x, slot->y, 0);
        } else if (Party_FindMemberSlot(slot->unk_00) != -1) {
            Menu_DrawPackSprite62C(0x1A, 0, slot->x, slot->y, 0);
        }
    }

    if (data_ov001_021ed158.flagsA24.bit15 != 0) {
        Menu_DrawMainLockedMagicSlots();
    } else {
        Menu_DrawMainLockedPlanetSlots();
    }
}

void Menu_DrawMainLockedPlanetSlots(void) {
    u16 i = 1;
    const MenuSlotCoord *slot = data_ov001_021c5610;

    do {
        if (StoryFlag_Get(slot->unk_04) == 0) {
            const u16 *s0 = MenuMsg_GetStringPtr(0x17);
            const u16 *s1 = MenuMsg_GetStringPtr(0x18);
            s32 width = GlyphStr_MeasureLineWidth(s0, s1);

            MenuText_QueueRangeSub(s0, s1, (u16)((slot->x + 0x24) - (width >> 1)),
                                   (u16)(slot->y + 0x25), 0xD, 1);
            Menu_DrawOamTile((s16)(slot->x + 0x35), (s16)(slot->y + 0x18), 0x2EB, 2, 0, 0, 0);
            Menu_DrawOamTile((s16)(slot->x + 0x3B), (s16)(slot->y + 0x18), 0x2EB, 2, 0, 0, 0);
        }
        i++;
        slot++;
    } while (i < 6);
}

void Menu_DrawMainLockedMagicSlots(void) {
    u16 i = 0;
    const MenuSlotCoord *slot = data_ov001_021c564c;

    do {
        if (!((MagicSlotBits *)g_MagicSlots)[slot->unk_06].bits.bit0) {
            const u16 *s0 = MenuMsg_GetStringPtr(0x17);
            const u16 *s1 = MenuMsg_GetStringPtr(0x18);
            s32 width = GlyphStr_MeasureLineWidth(s0, s1);

            MenuText_QueueRangeSub(s0, s1, (u16)((slot->x + 0x24) - (width >> 1)),
                                   (u16)(slot->y + 0x25), 0xD, 1);
            Menu_DrawOamTile((s16)(slot->x + 0x35), (s16)(slot->y + 0x18), 0x2EB, 2, 0, 0, 0);
            Menu_DrawOamTile((s16)(slot->x + 0x3B), (s16)(slot->y + 0x18), 0x2EB, 2, 0, 0, 0);
        }
        i++;
        slot++;
    } while (i < 7);
}

void Menu_DrawMainCharStatsHeader(s32 slotIdx) {
    u16 charIdx = data_ov001_021e59e0[slotIdx];
    Character *ch;
    PartyEquipStats *stats;
    const u16 *name;

    if (charIdx == 0xFF) {
        return;
    }

    ch = Party_GetCharacter(charIdx);
    stats = Item_GetDataPtr(charIdx);
    name = NameTable_GetPartyOrNpcName(ch->charId);

    MenuText_QueueRangeSub(name, name + 8, 0x70, 0xA, 0xD, 1);
    Menu_DrawPortraitOam(8, 8, charIdx, 0);
    Menu_DrawNumber(ch->level, 0x58, 8, 2, 0, 0xC0, 0);
    Menu_DrawNumber(ch->hpQ4 >> 4, 0x48, 0x18, 4, 1, 0xC0, 0);
    Menu_DrawNumber(ch->mpQ4 >> 4, 0x50, 0x28, 3, 1, 0xC0, 0);

    Menu_DrawNumber(stats->base.crit, 0x80, 0x18, 3, 1, 0xC0, 0);
    Menu_DrawLabel16(&data_ov001_021c57b0, 0x98, 0x18);
    Menu_DrawNumber(stats->base.defense, 0x80, 0x28, 3, 1, 0xC0, 0);
    Menu_DrawNumber(stats->base.power, 0xB0, 0x18, 3, 1, 0xC0, 0);
    Menu_DrawNumber(stats->base.magicDef, 0xB0, 0x28, 3, 1, 0xC0, 0);
    Menu_DrawNumber(stats->base.spirit, 0xE0, 0x18, 3, 1, 0xC0, 0);
    Menu_DrawNumber(stats->base.agility, 0xE0, 0x28, 3, 1, 0xC0, 0);
}

void Menu_DrawShopMoneyAndCartTotal(void) {
    s32 total;

    Menu_DrawNumber(data_ov001_021e5158.money, 0xB8, 8, 6, 1, 0xC0, 0);
    Menu_DrawLabel16(&data_ov001_021c5790[0], 0xE8, 8);

    if (data_ov001_021eda58.state <= 0x19) {
        return;
    }

    total = ShopCart_GetTotalPrice(data_ov001_021eda58.state == 0x1A ? 1 : 0);
    Menu_DrawNumber(total, 0xB8, 0x18, 6, 1, 0xC0, 0);
    Menu_DrawLabel16(&data_ov001_021c5790[0], 0xE8, 0x18);
}

void Menu_DrawSaveSlotCard(const MenuSaveSlotHeader *slot, s32 unused, s16 x, s16 y, s32 isSelected) {
    s32 hide = 0;
    const u16 *name;
    const u16 *end;
    s32 width;

    if (data_ov001_021ed158.flags2A4.bit0 != 0 && data_ov001_021ed358.unk_98 == 6) {
        switch (data_ov001_021ed358.unk_9E) {
        case 0x49:
        case 0x4A:
        case 0x4B:
            hide = 1;
            break;
        }
    }
    if (hide) {
        return;
    }

    if (slot->flags8.bit1 != 0) {
        Menu_DrawPackSprite634((u16)(isSelected != 0 ? 2 : 3), 0, (s16)(x + 0x10), (s16)(y + 0x20), 1);
    } else {
        Menu_DrawPackSprite634((u16)(isSelected != 0 ? 0 : 1), 0, (s16)(x + 0xE), (s16)(y + 0x24), 1);
    }

    name = slot->name;
    end = name + 8;
    width = GlyphStr_MeasureLineWidth(name, end);
    MenuText_QueueRangeSub(name, end, (u16)((x + 0x2F) - (width >> 1)), (u16)(y + 0x12), 0xD, 1);
    Menu_DrawMainPlayTime(slot->playTimeFrames, (s16)(x + 0x28), (s16)(y + 0x6C), 1);
}

void Menu_DrawMainMoneyAndPlayTime(void) {
    s32 showColon;

    Menu_DrawIconSprite(0x48, (u16)data_0218e0c8.unk_14, 8, 2, 0);
    Menu_DrawNumber(data_ov001_021e5158.money, 0x18, 0, 6, 1, 0xC0, 0);
    Menu_DrawLabel16(&data_ov001_021c5790[0], 0x48, 0);

    showColon = ((HW_Div(data_0218e0c8.unk_14, 30) & 1) == 0) ? 1 : 0;
    Menu_DrawMainPlayTime(g_GameState.playTimeFrames, 0xD0, 0, showColon);
}

void Menu_DrawMainPlayTime(s32 frames, s16 x, s16 y, s32 showColon) {
    s32 hours = HW_Div(frames, 0x34BC0);
    s32 rem = HW_DivMod(frames, 0x34BC0);
    s32 mins;

    if (g_GameState.flags.bits.language == 3) {
        Menu_DrawLabel16(&data_ov001_021c57c0, (u16)(x - 0x20), y);
    } else {
        Menu_DrawLabel16(&data_ov001_021c57c0, (u16)(x - 0x18), y);
    }
    Menu_DrawNumber(hours, x, y, 2, 2, 0xC0, 0);

    if (showColon != 0) {
        Menu_DrawLabel16(&data_ov001_021c57d0, (u16)(x + 0x10), y);
    }

    mins = HW_Div(rem, 0xE10);
    HW_DivMod(rem, 0xE10);
    Menu_DrawNumber(mins, (u16)(x + 0x18), y, 2, 2, 0xC0, 0);
}

void Menu_DrawMainExpGauge(s32 exp) {
    u16 rem = (u16)HW_DivMod(exp, 100);
    u16 tens = (u16)HW_Div(rem, 10);
    u16 ones = (u16)HW_DivMod(rem, 10);
    u16 i = 0;

    if (tens > 0) {
        do {
            Menu_DrawLabel16(&data_ov001_021c5910, (u16)(i * 8 + 0x20), 0x98);
            i++;
        } while (i < tens);
    }

    if (ones >= 8) {
        Menu_DrawLabel16(&data_ov001_021c5900, (u16)(tens * 8 + 0x20), 0x98);
    } else if (ones >= 5) {
        Menu_DrawLabel16(&data_ov001_021c58f0, (u16)(tens * 8 + 0x20), 0x98);
    } else if (ones >= 2) {
        Menu_DrawLabel16(&data_ov001_021c58e0, (u16)(tens * 8 + 0x20), 0x98);
    }
}

#include "character.h"
#include "equip_stats.h"
#include "gfx.h"
#include "menu.h"
#include "menu_item_collect.h"

typedef struct MenuPoint16 {
    s16 x;
    s16 y;
} MenuPoint16;

typedef struct MenuSubDrawDesc {
    u16 scrollOffset;
    u16 unk_02;
    s16 unk_04;
    s16 unk_06;
    u16 unk_08;
    u16 unk_0A;
    s16 unk_0C;
    u16 unk_0E;
} MenuSubDrawDesc;

typedef struct MenuSubDrawUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00 : 6;
        u32 bit6   : 1;
        u32 bit7   : 1;
        u32 bit8   : 1;
        u32 rest   : 23;
    } flagsA24;
} MenuSubDrawUiFlags;

typedef struct MenuSubDrawLaunchCtx {
    u8 unk_00[0x24];
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bit2 : 1;
        u32 bit3 : 1;
        u32 rest : 28;
    } flags24;
} MenuSubDrawLaunchCtx;

typedef struct MenuSubDrawSelectedState {
    u8 unk_00[0x8C];
    u16 unk_8C;         /* +0x8C */
    u16 itemId;         /* +0x8E */
    u16 unk_90;         /* +0x90 */
    struct {
        u16 bit0      : 1;
        u16 equipSlot : 3;
        u16 rest      : 12;
    } flags92;          /* +0x92 */
    u8 unk_94[0x0A];
    u16 unk_9E;         /* +0x9E */
} MenuSubDrawSelectedState;

typedef struct MenuSubDrawCtrl {
    u8 unk_00[0x06];
    u16 unk_06;         /* +0x06 */
    u8 unk_08[0x0C];
    u16 unk_14;         /* +0x14 */
} MenuSubDrawCtrl;

typedef struct MenuSubDrawLayoutState {
    u8 unk_00[0x24];
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 rest : 13;
    } flags24;          /* +0x24 */
} MenuSubDrawLayoutState;

typedef struct MenuSubDrawPartyCounter {
    u8 unk_00[0xA2];
    u16 count;          /* +0xA2 */
} MenuSubDrawPartyCounter;

typedef struct MenuSubDrawRowSpacing {
    u8 unk_00[0x9A];
    u16 unk_9A;         /* +0x9A */
} MenuSubDrawRowSpacing;

typedef struct MenuSubDrawFooterState {
    u8 unk_00[0x80];
    u16 unk_80;         /* +0x80 */
    u16 unk_82;         /* +0x82 */
    u8 unk_84[0x04];
    u16 unk_88;         /* +0x88 */
    u16 unk_8A;         /* +0x8A */
} MenuSubDrawFooterState;

extern MenuSubDrawLaunchCtx data_0218e0c8;
extern ItemFieldStride data_0204a304[];
extern ItemFieldStride data_0204a308[];

extern const MenuPoint16 data_ov001_021c5414[];
extern const u8 data_ov001_021c5960[];
extern const u8 data_ov001_021c5970[];
extern const u8 data_ov001_021c5a30[];
extern const u8 data_ov001_021c5a40[];
extern const u16 data_ov001_021c7648[];
extern MenuSubDrawFooterState data_ov001_021dc158;
extern MenuSubDrawPartyCounter data_ov001_021e5958;
extern MenuStateDesc data_ov001_021e59fc[];
extern MenuStateDesc data_ov001_021e5a2c;
extern MenuItemListEntry data_ov001_021e5c6c[][0x200];
extern MenuSubDrawUiFlags data_ov001_021ed158;
extern MenuSubDrawSelectedState data_ov001_021ed358;
extern MenuState data_ov001_021eda58;
extern u16 data_ov001_021edb38[];
extern MenuSubDrawRowSpacing data_ov001_02209758;
extern MenuSubDrawCtrl data_ov001_02225458;
extern MenuSubDrawLayoutState data_ov001_02233258;

extern void func_02024e68(void *dst, const void *src, u32 size);
extern Character *Party_GetCharacter(s32 index);
extern PartyEquipStats *Item_GetDataPtr(s32 partySlot);
extern const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);
extern const u16 *NameTable_GetPartyOrNpcName(u8 charId);
extern const u16 *MenuMsg_GetStringPtr(s32 index);
extern void MenuText_QueueRangeMain(const u16 *start, const u16 *end, u16 x, u16 y, u16 color, u16 align);
extern void MenuText_QueueFormattedMain(const u16 *start, const u16 *end, u16 x, u16 y, u16 color, u16 align);
extern void Menu_DrawSubSprite(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags);
extern u16 Menu_ClampAddU16(s32 cur, s32 max, u16 delta);
extern void Menu_DrawMainBg2RowSlots(u32 x, u32 y, u32 cols, u32 rows, u32 visRows);
extern void Item_DrawSubTypeIcon(s32 itemId, s32 x, s32 y, s32 isSelected);
extern void Menu_ComputeEquipStats(const Character *ch, PartyEquipStats *stats, s32 previewItemId,
                                   s32 isUnequip, u16 unequipSlot);
extern s32 Item_CheckEquipElement(const Character *ch, s32 itemId);
extern void Char_GetTopThreeStatDiffs(const PartyEquipStats *a, const PartyEquipStats *b, s16 *outStats);
extern s32 Char_GetCoreStat(const PartyEquipStats *stats, s32 statIdx);
extern void Item_GetTopTwoStatBonuses(s32 itemId, u16 *outStat1, u16 *outVal1, u16 *outStat2, u16 *outVal2);

extern void Menu_DrawSubNumber(s32 val, u16 x, u16 y, u32 digits, u16 zeroPad, u16 zeroChar, u16 pal);
extern void Menu_DrawSubOamNumber(s32 val, s16 x, s16 y, u32 digits, u16 zeroPad, u16 zeroChar, u16 pal,
                                s32 a7, s32 a8, s32 a9);
extern void Menu_DrawSubLabel16(const void *src, u16 x, u16 y);
extern void Menu_DrawSubPageIndicator(u16 a, u16 b, u32 c, u32 d);
extern void Menu_DrawSubPortraitOam(s16 x, s16 y, s32 partySlot, s32 a3);
extern void Menu_DrawSubIconSpritePrio2(s32 a0, s16 x, s16 y);
extern void Menu_DrawSubPromptAndHeader(s32 slot, s32 spriteId);
extern void Menu_DrawEquipStatComparison(const Character *ch, const PartyEquipStats *curStats,
                                const PartyEquipStats *previewStats);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_DrawSubPrompt5(void) {
    Menu_DrawSubPromptAndHeader(5, 0x33);
}

void Menu_DrawSubNop4(void) {
}

void Menu_DrawSubNop3(void) {
}

void Menu_DrawSubNop2(void) {
}

void Menu_DrawSubNop1(void) {
}

void Menu_DrawInvListSubPanel(MenuSubDrawDesc *desc) {
    u16 listIdx;
    MenuStateDesc *tabDesc;
    u16 visCount;
    MenuItemListEntry *entry;
    u16 i;

    data_ov001_02225458.unk_14 |= 0x40;
    if (data_ov001_021e5a2c.unk_04 != -1) {
        const MenuPoint16 *pos = data_ov001_021c5414;
        s32 idx = data_ov001_021e5a2c.unk_04;
        Menu_DrawSubSprite((u16)(idx + 0x3C), 0, pos[idx].x, pos[idx].y, 0);
    }

    listIdx = (u16)(desc->unk_0C - 4);
    tabDesc = &data_ov001_021e59fc[desc->unk_0C];
    if (desc->unk_06 != -1) {
        u16 itemId;

        Menu_DrawSubIconSpritePrio2(0x2C, 0x78, (s16)(desc->unk_06 * data_ov001_02225458.unk_06 + 8));
        itemId = (u16)data_ov001_021e5c6c[listIdx][tabDesc->unk_08 + desc->unk_06].itemId;
        if (data_ov001_02233258.flags24.bit0 == 0 && data_ov001_02233258.flags24.bit1 == 0) {
            if (data_0218e0c8.flags24.bit3 != 0 || data_ov001_021ed158.flagsA24.bit8 != 0) {
                switch (data_ov001_021eda58.state) {
                case 6: {
                    u16 elem = (u16)data_0204a308[itemId].val;
                    if (elem != 7) {
                        const u16 *s0 = MenuMsg_GetStringPtr((u16)(elem + 7));
                        const u16 *s1 = MenuMsg_GetStringPtr((u16)(elem + 8));
                        MenuText_QueueFormattedMain(s0, s1, 0x18, 0x88, 0xA, 1);
                    }
                    break;
                }
                case 9: {
                    const u16 *s0 = MenuMsg_GetStringPtr(data_ov001_021ed358.unk_9E);
                    const u16 *s1 = MenuMsg_GetStringPtr((u16)(data_ov001_021ed358.unk_9E + 1));
                    MenuText_QueueFormattedMain(s0, s1, 0x18, 0x94, 0xD, 1);
                    break;
                }
                }
            } else {
                const u16 *s0 = NameTable_GetStringPtr(0xE, itemId);
                const u16 *s1 = NameTable_GetStringPtr(0xE, (u16)(itemId + 1));
                MenuText_QueueFormattedMain(s0, s1, 0xA, 0x88, 0xD, 1);
            }
        }
    }

    visCount = Menu_ClampAddU16(tabDesc->unk_08, tabDesc->unk_02, 6);
    entry = &data_ov001_021e5c6c[listIdx][tabDesc->unk_08];
    Menu_DrawMainBg2RowSlots(0x78, 8, 0xC, 6, visCount);

    for (i = 0; i < visCount; i++, entry++) {
        s32 sel = (i == desc->unk_06) ? 1 : 0;

        Item_DrawSubTypeIcon((u16)entry->itemId, 0x68, (s16)(i * data_ov001_02209758.unk_9A + 8), sel);
        Menu_DrawSubNumber(entry->qty, 0xE0, (u16)(i * data_ov001_02225458.unk_06 + 8), 2, 1, 0xC0, 0);
        if (data_ov001_02233258.flags24.bit0 != 0) {
            const u16 *s0 = NameTable_GetStringPtr(8, (u16)entry->itemId);
            const u16 *s1 = NameTable_GetStringPtr(8, (u16)(entry->itemId + 1));
            MenuText_QueueRangeMain(s0, s1, 0x78, (u16)(i * data_ov001_02225458.unk_06 + 0xA), 0xD, 1);
        }
    }

    Menu_DrawSubPageIndicator(data_ov001_021edb38[listIdx], tabDesc->unk_08, 0x30, 0);
    data_ov001_021dc158.unk_80 = 0;
    data_ov001_021dc158.unk_88 = 0xFFFE;
    data_ov001_021dc158.unk_82 = 0;
    data_ov001_021dc158.unk_8A = 0xFFFE;
}

void Menu_DrawEquipStatusSubPanel(MenuSubDrawDesc *desc) {
    PartyEquipStats previewStats;
    Character *ch;
    PartyEquipStats *curStats;

    ch = Party_GetCharacter(desc->unk_0A);
    curStats = Item_GetDataPtr(desc->unk_0A);

    if (data_ov001_021ed158.flagsA24.bit6 != 0 && data_ov001_021ed358.itemId == 0) {
        Menu_ComputeEquipStats(ch, &previewStats, 0, 1, data_ov001_021ed358.flags92.equipSlot);
    } else if (data_ov001_021ed358.itemId == 0) {
        func_02024e68(&previewStats, curStats, sizeof(PartyEquipStats));
    } else if (Item_CheckEquipElement(ch, data_ov001_021ed358.itemId) != 0) {
        Menu_ComputeEquipStats(ch, &previewStats, data_ov001_021ed358.itemId, 0, 0);
    } else {
        func_02024e68(&previewStats, curStats, sizeof(PartyEquipStats));
    }

    Menu_DrawEquipStatComparison(ch, curStats, &previewStats);
    Menu_DrawSubIconSpritePrio2(0x2C, 0x90,
                        (s16)((data_ov001_021ed358.unk_8C - 1) * data_ov001_02225458.unk_06 + 8));
    if (ch->unk_34 != 0) {
        const u16 *s0 = NameTable_GetStringPtr(5, ch->unk_34);
        const u16 *s1 = NameTable_GetStringPtr(5, (u16)(ch->unk_34 + 1));
        MenuText_QueueRangeMain(s0, s1, 0x18, 0xA2, 0xD, 1);
    }
    data_ov001_021dc158.unk_82 = 0xFFFE;
    data_ov001_021dc158.unk_8A = 0xFFF6;
}

void Menu_DrawSubNop0(void) {
}

void Menu_DrawPartySummarySubCards(void) {
    u32 hideName;
    u32 hidePortrait;
    s16 x;
    s16 y;
    u16 i;

    hideName = 0;
    hidePortrait = 0;
    if (data_ov001_02233258.flags24.bit2 != 0) {
        hideName = 1;
    }
    if (data_ov001_02233258.flags24.bit1 != 0 || data_ov001_02233258.flags24.bit2 != 0) {
        hidePortrait = 1;
    }

    x = 0;
    y = 0;
    i = 0;
    if (data_ov001_021e5958.count > 0) {
        do {
            Character *ch = Party_GetCharacter(i);
            Item_GetDataPtr(i);

            if (hideName == 0) {
                const u16 *name = NameTable_GetPartyOrNpcName(ch->charId);
                MenuText_QueueRangeMain(name, name + 8, (u16)(x + 8), (u16)(y + 0x44), 0xD, 1);
            }
            if (hidePortrait == 0) {
                Menu_DrawSubPortraitOam((s16)(x + 8), (s16)(y + 0x18), i, 0);
            }
            Menu_DrawSubOamNumber(ch->hpQ4 >> 4, (s16)(x + 0x30), (s16)(y + 0x20), 4, 1, 0x2E0, 2, 0, 0, 0);
            Menu_DrawSubOamNumber(ch->mpQ4 >> 4, (s16)(x + 0x38), (s16)(y + 0x30), 3, 1, 0x2E0, 2, 0, 0, 0);
            Menu_DrawSubOamNumber(ch->level, (s16)(x + 0x18), (s16)(y + 0x3A), 2, 0, 0x2E0, 2, 0, 0, 0);
            Menu_DrawSubOamNumber((u16)HW_DivMod(ch->exp, 100), (s16)(x + 0x3E), (s16)(y + 0x3A), 2, 1,
                                0x2E0, 2, 0, 0, 0);

            if (i == 2) {
                x = 0;
                y += 0x44;
            } else {
                x += 0x54;
            }
            i++;
        } while (i < data_ov001_021e5958.count);
    }
}

void Menu_DrawPartyHpMpTargetCards(s32 itemId) {
    u32 isHpItem;
    s16 x;
    s16 y;
    u16 i;

    isHpItem = (data_0204a304[itemId].val == 1) ? 1 : 0;
    x = 0;
    y = 0;
    i = 0;
    if (data_ov001_021e5958.count > 0) {
        do {
            Character *ch = Party_GetCharacter(i);
            PartyEquipStats *stats = Item_GetDataPtr(i);
            const u16 *name = NameTable_GetPartyOrNpcName(ch->charId);

            MenuText_QueueRangeMain(name, name + 8, (u16)(x + 0xA), (u16)(y + 0x2A), 0xD, 1);
            Menu_DrawSubPortraitOam((s16)(x + 8), (s16)(y + 8), i, 0);
            Menu_DrawSubNumber(ch->level, (u16)(x + 0x40), (u16)(y + 8), 2, 0, 0xC0, 0);
            Menu_DrawSubLabel16(&data_ov001_021c5960[data_ov001_021c7648[ch->flags.bits.element] * 0x10],
                                (u16)(x + 0x30), (u16)(y + 0x18));

            if (itemId != 0) {
                if (isHpItem != 0) {
                    Menu_DrawSubLabel16(data_ov001_021c5a30, (u16)(x + 0x20), (u16)(y + 0x38));
                    Menu_DrawSubNumber(ch->hpQ4 >> 4, (u16)(x + 8), (u16)(y + 0x48), 4, 1, 0xC0, 0);
                    Menu_DrawSubLabel16(data_ov001_021c5970, (u16)(x + 0x28), (u16)(y + 0x48));
                    Menu_DrawSubNumber(stats->base.hp, (u16)(x + 0x30), (u16)(y + 0x48), 4, 0, 0xC0, 0);
                } else {
                    Menu_DrawSubLabel16(data_ov001_021c5a40, (u16)(x + 0x20), (u16)(y + 0x38));
                    Menu_DrawSubNumber(ch->mpQ4 >> 4, (u16)(x + 0x10), (u16)(y + 0x48), 3, 1, 0xC0, 0);
                    Menu_DrawSubLabel16(data_ov001_021c5970, (u16)(x + 0x28), (u16)(y + 0x48));
                    Menu_DrawSubNumber(stats->base.mp, (u16)(x + 0x30), (u16)(y + 0x48), 3, 0, 0xC0, 0);
                }
            }

            if (i == 2) {
                x = 0;
                y += 0x58;
            } else {
                x += 0x50;
            }
            i++;
        } while (i < data_ov001_021e5958.count);
    }
}

void Menu_DrawPartyStatBoostPreviewCards(s32 itemId) {
    u16 stat1;
    u16 val1;
    u16 stat2;
    u16 val2;
    s16 x;
    s16 y;
    u16 i;

    Item_GetTopTwoStatBonuses(itemId, &stat1, &val1, &stat2, &val2);
    x = 0;
    y = 0;
    i = 0;
    if (data_ov001_021e5958.count > 0) {
        do {
            Character *ch = Party_GetCharacter(i);
            PartyEquipStats *stats = Item_GetDataPtr(i);
            const u16 *name = NameTable_GetPartyOrNpcName(ch->charId);

            MenuText_QueueRangeMain(name, name + 8, (u16)(x + 0xA), (u16)(y + 0x2A), 0xD, 1);
            Menu_DrawSubPortraitOam((s16)(x + 8), (s16)(y + 8), i, 0);
            Menu_DrawSubNumber(ch->level, (u16)(x + 0x40), (u16)(y + 8), 2, 0, 0xC0, 0);
            Menu_DrawSubLabel16(&data_ov001_021c5960[data_ov001_021c7648[ch->flags.bits.element] * 0x10],
                                (u16)(x + 0x30), (u16)(y + 0x18));

            if (stat1 != 7) {
                u16 base1 = (u16)Char_GetCoreStat(stats, stat1);
                Menu_DrawSubLabel16(&data_ov001_021c5960[(stat1 + 0xF) * 0x10], (u16)(x + 8),
                                    (u16)(y + 0x38));
                Menu_DrawSubNumber(base1, (u16)(x + 0x18), (u16)(y + 0x38), 3, 1, 0xC0, 0);
                Menu_DrawSubSprite(0x39, 0, (s16)(x + 0x2C), (s16)(y + 0x38), 0);
                Menu_DrawSubNumber(base1 + val1, (u16)(x + 0x38), (u16)(y + 0x38), 3, 1, 0xC0, 0);
            }

            if (stat2 != 7) {
                u16 base2 = (u16)Char_GetCoreStat(stats, stat2);
                Menu_DrawSubLabel16(&data_ov001_021c5960[(stat2 + 0xF) * 0x10], (u16)(x + 8),
                                    (u16)(y + 0x48));
                Menu_DrawSubNumber(base2, (u16)(x + 0x18), (u16)(y + 0x48), 3, 1, 0xC0, 0);
                Menu_DrawSubSprite(0x39, 0, (s16)(x + 0x2C), (s16)(y + 0x48), 0);
                Menu_DrawSubNumber(base2 + val2, (u16)(x + 0x38), (u16)(y + 0x48), 3, 1, 0xC0, 0);
            }

            if (i == 2) {
                x = 0;
                y += 0x58;
            } else {
                x += 0x50;
            }
            i++;
        } while (i < data_ov001_021e5958.count);
    }
}

void Menu_DrawPartyEquipDiffCards(s32 itemId) {
    s16 x;
    s16 y;
    u16 i;

    x = 0;
    y = 0;
    for (i = 0; i < data_ov001_021e5958.count; i++) {
        Character *ch = Party_GetCharacter(i);
        PartyEquipStats *curStats = Item_GetDataPtr(i);
        PartyEquipStats previewStats;
        s16 topStats[3];
        u16 j;

        if (itemId == 0) {
            func_02024e68(&previewStats, curStats, sizeof(PartyEquipStats));
        } else if (Item_CheckEquipElement(ch, itemId) != 0) {
            Menu_ComputeEquipStats(ch, &previewStats, itemId, 0, 0);
        } else {
            func_02024e68(&previewStats, curStats, sizeof(PartyEquipStats));
        }

        Char_GetTopThreeStatDiffs(curStats, &previewStats, topStats);
        Menu_DrawSubPortraitOam((s16)(x + 8), (s16)(y + 8), i, 0);
        Menu_DrawSubNumber(ch->level, (u16)(x + 0x40), (u16)(y + 8), 2, 0, 0xC0, 0);
        Menu_DrawSubLabel16(
            &data_ov001_021c5960[data_ov001_021c7648[ch->flags.bits.element] * 0x10],
            (u16)(x + 0x30), (u16)(y + 0x18));

        for (j = 0; j < 3; j++) {
            if (topStats[j] != -1) {
                s32 curVal = Char_GetCoreStat(curStats, (u16)topStats[j]);
                s32 newVal = Char_GetCoreStat(&previewStats, (u16)topStats[j]);

                Menu_DrawSubLabel16(&data_ov001_021c5960[(topStats[j] + 0xF) * 0x10],
                                    (u16)(x + 8), (u16)(y + 0x28 + j * 0x10));
                Menu_DrawSubNumber(curVal, (u16)(x + 0x18), (u16)(y + 0x28 + j * 0x10), 3, 1, 0xC0,
                                    0);
                if (curVal != newVal) {
                    if (curVal < newVal) {
                        Menu_DrawSubSprite(0x39, 0, (s16)(x + 0x2C), (s16)(y + 0x28 + j * 0x10), 0);
                    } else if (curVal > newVal) {
                        Menu_DrawSubSprite(0x3E, 0, (s16)(x + 0x2C), (s16)(y + 0x28 + j * 0x10), 0);
                    }
                    if (newVal >= 100) {
                        Menu_DrawSubNumber(newVal, (u16)(x + 0x38), (u16)(y + 0x28 + j * 0x10), 3,
                                            1, 0xC0, 0);
                    } else {
                        Menu_DrawSubNumber(newVal, (u16)(x + 0x30), (u16)(y + 0x28 + j * 0x10), 3,
                                            1, 0xC0, 0);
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

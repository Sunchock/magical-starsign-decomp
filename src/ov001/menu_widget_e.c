#include "character.h"
#include "game_state.h"
#include "gfx.h"
#include "menu.h"
#include "menu_item_collect.h"

typedef struct MenuSlotCoord {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
    s16 x;
    s16 y;
} MenuSlotCoord;

typedef struct MenuWidgetEUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00 : 15;
        u32 bit15  : 1;
        u32 rest   : 16;
    } flagsA24; /* +0xA24 */
} MenuWidgetEUiFlags;

typedef struct MenuSubBgDirtyState {
    u8 unk_00[0xBCC];
    u32 bg1Dirty; /* +0xBCC */
    u32 bg2Dirty; /* +0xBD0 */
    u32 bg3Dirty; /* +0xBD4 */
} MenuSubBgDirtyState;

extern ScreenBuf data_ov001_021dc220;
extern MenuSubBgDirtyState data_ov001_021e0158;
extern MenuItemListEntry data_ov001_021e5c6c[][0x200];
extern MenuWidgetEUiFlags data_ov001_021ed158;
extern u8 data_ov001_021ed410[];
extern MenuState data_ov001_021eda58;
extern u16 data_ov001_021edb38[];
extern const MenuSlotCoord data_ov001_021c5604[];
extern const MenuSlotCoord data_ov001_021c564c[];

extern void Gx2d_ClearBgRect(ScreenBuf *screen, const void *rect, s32 bg, s32 markDirty);
extern const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);
extern const u16 *MenuMsg_GetStringPtr(s32 index);
extern const CharBaseStats *Char_GetBaseStatsPtr(s32 charId);
extern Character *Party_GetCharacter(s32 index);
extern void *Item_GetDataPtr(s32 itemId);
extern u16 Menu_ClampAddU16(u16 cur, u16 max, u16 delta);
extern void MenuText_SetLastOamEntryFlagsSub(s32 a, s32 b);
extern void MenuText_QueueRangeAltSub(const u16 *start, const u16 *end, u16 x, u16 y, u16 color);

void Menu_QueuePartyCharEquipAndSpellsBgText(MenuStateDesc *desc);
void MenuWidget_MarkSubBg1Dirty_State03(MenuStateDesc *desc);
void Menu_QueueItemTabSubListNames(MenuStateDesc *desc);
void MenuWidget_Noop_State0A(MenuStateDesc *desc);
void MenuWidget_Noop_State0B(MenuStateDesc *desc);
void MenuWidget_Noop_State0C(MenuStateDesc *desc);
void MenuWidget_Noop_State0D(MenuStateDesc *desc);
void Menu_QueueFormationCharEquipAndSpellsBgText(MenuStateDesc *desc);
void MenuWidget_Noop_State0F(MenuStateDesc *desc);
void MenuWidget_MarkSubBg1Dirty_State10(MenuStateDesc *desc);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_QueuePartyCharEquipAndSpellsBgText(MenuStateDesc *desc) {
    Character *ch;
    const CharBaseStats *baseStats;
    u16 i;

    ch = Party_GetCharacter(desc->unk_0A);
    Item_GetDataPtr(desc->unk_0A);
    baseStats = Char_GetBaseStatsPtr(ch->charId);

    if (ch->unk_34 == 0) {
        const u16 *s0 = MenuMsg_GetStringPtr(0);
        const u16 *s1 = MenuMsg_GetStringPtr(1);

        MenuText_QueueRangeAltSub(s0, s1, 2, 9, 0xD);
        MenuText_SetLastOamEntryFlagsSub(1, 0);
    }

    i = 0;
    do {
        const u16 *s0;
        const u16 *s1;

        if (ch->equip[i] == 0) {
            s0 = MenuMsg_GetStringPtr(0);
            s1 = MenuMsg_GetStringPtr(1);
        } else {
            s0 = NameTable_GetStringPtr(8, ch->equip[i]);
            s1 = NameTable_GetStringPtr(8, (u16)(ch->equip[i] + 1));
        }
        MenuText_QueueRangeAltSub(s0, s1, 0xC, i, 0xD);
        i++;
    } while (i < 5);

    i = 0;
    do {
        u16 spellId = baseStats->spellLearnTable[i * 2 + 1];
        u16 reqLevel = baseStats->spellLearnTable[i * 2 + 2];
        const u16 *s0;
        const u16 *s1;

        if (spellId == 0 || (u32)ch->level < reqLevel) {
            s0 = MenuMsg_GetStringPtr(0);
            s1 = MenuMsg_GetStringPtr(1);
        } else {
            s0 = NameTable_GetStringPtr(5, spellId);
            s1 = NameTable_GetStringPtr(5, (u16)(spellId + 1));
        }
        MenuText_QueueRangeAltSub(s0, s1, 0xC, (u16)(i + 5), 0xD);
        MenuText_SetLastOamEntryFlagsSub(1, 1);
        i++;
    } while (i < 5);
}

void MenuWidget_MarkSubBg1Dirty_State03(MenuStateDesc *desc) {
    (void)desc;
    data_ov001_021e0158.bg1Dirty = 1;
}

void Menu_QueueItemTabSubListNames(MenuStateDesc *desc) {
    u16 tabIdx = (u16)(data_ov001_021eda58.state - 4);
    u16 visCount;
    u16 i;
    MenuItemListEntry *entry;

    if (data_ov001_021edb38[tabIdx] == 0) {
        Gx2d_ClearBgRect(&data_ov001_021dc220, data_ov001_021ed410, 1, 1);
        return;
    }

    visCount = Menu_ClampAddU16(desc->unk_08, desc->unk_02, 6);
    i = 0;
    entry = &data_ov001_021e5c6c[tabIdx][desc->unk_08];
    if (visCount == 0) {
        return;
    }

    do {
        const u16 *s0 = NameTable_GetStringPtr(8, (u16)entry->itemId);
        const u16 *s1 = NameTable_GetStringPtr(8, (u16)(entry->itemId + 1));

        MenuText_QueueRangeAltSub(s0, s1, 0xA, i, 0xD);
        MenuText_SetLastOamEntryFlagsSub(1, 0);
        i++;
        entry++;
    } while (i < visCount);
}

void MenuWidget_Noop_State0A(MenuStateDesc *desc) {
    (void)desc;
}

void MenuWidget_Noop_State0B(MenuStateDesc *desc) {
    (void)desc;
}

void MenuWidget_Noop_State0C(MenuStateDesc *desc) {
    (void)desc;
}

void MenuWidget_Noop_State0D(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_QueueFormationCharEquipAndSpellsBgText(MenuStateDesc *desc) {
    const MenuSlotCoord *slot;
    u16 charIdx;
    Character *ch;
    const CharBaseStats *baseStats;
    u16 i;

    if (data_ov001_021ed158.flagsA24.bit15 != 0) {
        slot = &data_ov001_021c564c[desc->unk_0A];
    } else {
        slot = &data_ov001_021c5604[desc->unk_0A];
    }

    charIdx = slot->unk_00;
    if (charIdx == 0) {
        ch = &g_Characters[g_GameState.flags.bits.heroGender + 1];
    } else {
        ch = &g_Characters[charIdx];
    }

    baseStats = Char_GetBaseStatsPtr(ch->charId);

    if (ch->unk_34 == 0) {
        const u16 *s0 = MenuMsg_GetStringPtr(0);
        const u16 *s1 = MenuMsg_GetStringPtr(1);

        MenuText_QueueRangeAltSub(s0, s1, 2, 9, 0xD);
        MenuText_SetLastOamEntryFlagsSub(1, 0);
    }

    i = 0;
    do {
        const u16 *s0;
        const u16 *s1;

        if (ch->equip[i] == 0) {
            s0 = MenuMsg_GetStringPtr(0);
            s1 = MenuMsg_GetStringPtr(1);
        } else {
            s0 = NameTable_GetStringPtr(8, ch->equip[i]);
            s1 = NameTable_GetStringPtr(8, (u16)(ch->equip[i] + 1));
        }
        MenuText_QueueRangeAltSub(s0, s1, 0xC, i, 0xD);
        i++;
    } while (i < 5);

    i = 0;
    do {
        u16 spellId = baseStats->spellLearnTable[i * 2 + 1];
        u16 reqLevel = baseStats->spellLearnTable[i * 2 + 2];
        const u16 *s0;
        const u16 *s1;

        if (spellId == 0 || (u32)ch->level < reqLevel) {
            s0 = MenuMsg_GetStringPtr(0);
            s1 = MenuMsg_GetStringPtr(1);
        } else {
            s0 = NameTable_GetStringPtr(5, spellId);
            s1 = NameTable_GetStringPtr(5, (u16)(spellId + 1));
        }
        MenuText_QueueRangeAltSub(s0, s1, 0xC, (u16)(i + 5), 0xD);
        MenuText_SetLastOamEntryFlagsSub(1, 1);
        i++;
    } while (i < 5);
}

void MenuWidget_Noop_State0F(MenuStateDesc *desc) {
    (void)desc;
}

void MenuWidget_MarkSubBg1Dirty_State10(MenuStateDesc *desc) {
    (void)desc;
    data_ov001_021e0158.bg1Dirty = 1;
}

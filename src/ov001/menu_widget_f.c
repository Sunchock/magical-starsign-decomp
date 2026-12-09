#include "character.h"
#include "gfx.h"
#include "menu.h"
#include "menu_item_collect.h"

typedef struct MenuRect16 {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
} MenuRect16;

typedef struct MenuWidgetFUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00 : 2;
        u32 bit2   : 1;
        u32 unk_03 : 29;
    } flagsA24;         /* +0xA24 */
} MenuWidgetFUiFlags;

typedef struct MenuWidgetFSelectedState {
    u8 unk_00[0x8C];
    u16 unk_8C;         /* +0x8C */
    u8 unk_8E[0x04];
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags92;          /* +0x92 */
} MenuWidgetFSelectedState;

typedef struct MenuSubBgDirtyState {
    u8 unk_00[0xBCC];
    u32 bg1Dirty;       /* +0xBCC */
    u32 bg2Dirty;       /* +0xBD0 */
    u32 bg3Dirty;       /* +0xBD4 */
} MenuSubBgDirtyState;

typedef void (*MenuWidgetDescFunc)(MenuStateDesc *desc);

extern ScreenBuf data_ov001_021dc220;
extern MenuSubBgDirtyState data_ov001_021e0158;
extern ScreenBuf data_ov001_021e0d3c;
extern MenuStateDesc data_ov001_021e59fc[];
extern MenuStateDesc data_ov001_021e5c5c;
extern MenuItemListEntry data_ov001_021e5c6c[][0x200];
extern MenuWidgetFUiFlags data_ov001_021ed158;
extern MenuWidgetFSelectedState data_ov001_021ed358;
extern MenuRect16 data_ov001_021ed410;
extern MenuState data_ov001_021eda58;
extern u16 data_ov001_021edb38[];
extern MenuWidgetDescFunc data_ov001_021c770c[];
extern MenuWidgetDescFunc data_ov001_021c7728[];

extern void Gx2d_ClearBgRect(ScreenBuf *screen, const void *rect, s32 bg, s32 markDirty);
extern const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);
extern const u16 *MenuMsg_GetStringPtr(s32 index);
extern void *Item_GetDataPtr(s32 itemId);
extern Character *Party_GetCharacter(s32 index);
extern const CharBaseStats *Char_GetBaseStatsPtr(s32 charId);
extern u16 Menu_ClampAddU16(s32 cur, s32 max, u16 delta);
extern void MenuText_SetLastOamEntryFlagsMain(s32 a, s32 b);
extern void MenuText_QueueRangeAltMain(const u16 *start, const u16 *end, u16 x, u16 y, u16 color);

void Menu_QueueEquipTabItemListAltText(MenuStateDesc *desc);
void Menu_QueueCharEquipAndSpellsAltText(MenuStateDesc *desc);
void Menu_AltText_Noop(MenuStateDesc *desc);
void Menu_UpdateMainAltText(void);
void Menu_DispatchSubBg1PreviewState(u32 state);
void Menu_MarkSubBg1DirtyState01(MenuStateDesc *desc);
void Menu_MarkSubBg1DirtyState00(MenuStateDesc *desc);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_QueueEquipTabItemListAltText(MenuStateDesc *desc) {
    u16 tabIdx = (u16)(data_ov001_021eda58.state - 4);
    u16 count = data_ov001_021edb38[tabIdx];
    MenuStateDesc *subDesc = &data_ov001_021e59fc[(s16)desc->unk_0C];
    u16 visCount;
    u16 i;
    MenuItemListEntry *entry;

    if (count == 0) {
        Gx2d_ClearBgRect(&data_ov001_021e0d3c, &data_ov001_021ed410, 1, 1);
        return;
    }

    visCount = Menu_ClampAddU16(subDesc->unk_08, count, 6);
    i = 0;
    entry = &data_ov001_021e5c6c[tabIdx][subDesc->unk_08];
    if (visCount == 0) {
        return;
    }

    do {
        const u16 *s0 = NameTable_GetStringPtr(8, (u16)entry->itemId);
        const u16 *s1 = NameTable_GetStringPtr(8, (u16)(entry->itemId + 1));

        MenuText_QueueRangeAltMain(s0, s1, 10, i, 0xD);
        MenuText_SetLastOamEntryFlagsMain(1, 0);
        i++;
        entry++;
    } while (i < visCount);
}

void Menu_QueueCharEquipAndSpellsAltText(MenuStateDesc *desc) {
    Character *ch;
    const CharBaseStats *baseStats;
    u16 i;

    ch = Party_GetCharacter(desc->unk_0A);
    Item_GetDataPtr(desc->unk_0A);
    baseStats = Char_GetBaseStatsPtr(ch->charId);

    if (ch->unk_34 == 0) {
        const u16 *s0 = MenuMsg_GetStringPtr(0);
        const u16 *s1 = MenuMsg_GetStringPtr(1);

        MenuText_QueueRangeAltMain(s0, s1, 2, 9, 0xD);
        MenuText_SetLastOamEntryFlagsMain(1, 0);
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
        MenuText_QueueRangeAltMain(s0, s1, 0xC, i, 0xD);
        i++;
    } while (i < 5);

    i = 0;
    do {
        const u16 *s0;
        const u16 *s1;
        u16 spellId = baseStats->spellLearnTable[i * 2 + 1];
        u16 learnLevel = baseStats->spellLearnTable[i * 2 + 2];

        if (spellId == 0 || (u32)ch->level < learnLevel) {
            s0 = MenuMsg_GetStringPtr(0);
            s1 = MenuMsg_GetStringPtr(1);
        } else {
            s0 = NameTable_GetStringPtr(5, spellId);
            s1 = NameTable_GetStringPtr(5, (u16)(spellId + 1));
        }
        MenuText_QueueRangeAltMain(s0, s1, 0xC, (u16)(i + 5), 0xD);
        MenuText_SetLastOamEntryFlagsMain(1, 1);
        i++;
    } while (i < 5);
}

void Menu_AltText_Noop(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_UpdateMainAltText(void) {
    if (data_ov001_021ed158.flagsA24.bit2 != 0) {
        return;
    }
    data_ov001_021ed158.flagsA24.bit2 = 1;

    switch (data_ov001_021eda58.state) {
    case 0:
    case 1:
    case 2:
    case 14:
        Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 1, 0);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        Gx2d_ClearBgRect(&data_ov001_021dc220, &data_ov001_021ed410, 1, 0);
        break;
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
        Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 1, 0);
        break;
    case 23:
    case 24:
        Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 1, 0);
        break;
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
        Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 1, 0);
        break;
    case 36:
    case 37:
        Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 1, 0);
        break;
    }

    if (data_ov001_021ed358.flags92.bit0 != 0) {
        if (data_ov001_021ed358.unk_8C < 7) {
            data_ov001_021c770c[data_ov001_021ed358.unk_8C](&data_ov001_021e5c5c);
        }
    } else {
        if (data_ov001_021eda58.state < 0x26) {
            data_ov001_021c7728[data_ov001_021eda58.state](
                &data_ov001_021e59fc[data_ov001_021eda58.state]);
        }
    }
}

void Menu_DispatchSubBg1PreviewState(u32 state) {
    switch (state) {
    case 0:
    case 1:
    case 2:
    case 14:
        Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 1, 0);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        Gx2d_ClearBgRect(&data_ov001_021dc220, &data_ov001_021ed410, 1, 0);
        break;
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
        Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 1, 0);
        break;
    case 35:
        break;
    }

    if (data_ov001_021ed358.flags92.bit0 != 0) {
        if (data_ov001_021ed358.unk_8C < 7) {
            data_ov001_021c770c[data_ov001_021ed358.unk_8C](&data_ov001_021e5c5c);
        }
    } else {
        if (data_ov001_021eda58.state < 0x26) {
            data_ov001_021c7728[state](&data_ov001_021e59fc[state]);
        }
    }
}

void Menu_MarkSubBg1DirtyState01(MenuStateDesc *desc) {
    (void)desc;
    data_ov001_021e0158.bg1Dirty = 1;
}

void Menu_MarkSubBg1DirtyState00(MenuStateDesc *desc) {
    (void)desc;
    data_ov001_021e0158.bg1Dirty = 1;
}

#include "enemy.h"
#include "gfx.h"
#include "menu.h"

typedef struct MenuWidgetUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00     : 16;
        u32 detailOpen : 1;
        u32 unk_11     : 15;
    } flags_A24;
} MenuWidgetUiFlags;

typedef struct MenuWidgetSubBgDirtyState {
    u8 unk_00[0xBCC];
    u32 bg1Dirty; /* +0xBCC */
} MenuWidgetSubBgDirtyState;

typedef struct ShopListEntry {
    u32 itemId    : 10;
    u32 qty       : 10;
    u32 type      : 5;
    u32 canAfford : 1;
    u32 unk_1A    : 6;
} ShopListEntry;

typedef struct ShopListHeader {
    u8 unk_00[0x1C];
    u16 count;
} ShopListHeader;

typedef struct EncyclopediaCharNameEntry {
    u16 name[8];
    u8 unk_10[0x64];
} EncyclopediaCharNameEntry;

extern ScreenBuf data_ov001_021dc220;
extern MenuWidgetSubBgDirtyState data_ov001_021e0158;
extern BestiaryEntry data_ov001_021e9930[];
extern BestiaryEntry data_ov001_021e99f8[];
extern BestiaryEntry data_ov001_021e9ac0[];
extern ShopListEntry data_ov001_021e9da8[];
extern EncyclopediaCharNameEntry data_ov001_021ea62c[];
extern MenuWidgetUiFlags data_ov001_021ed158;
extern u16 data_ov001_021ed4e0[];
extern u16 data_ov001_021edb20[];
extern ShopListHeader data_ov001_021edb58;

extern void Gx2d_ClearBgRect(void *gx, const void *rect, s32 bg, s32 markDirty);
extern const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);
extern u16 Menu_ClampAddU16(u16 a, u16 b, u16 limit);
extern void MenuText_SetLastOamEntryFlagsSub(s32 a, s32 b);
extern void MenuText_QueueFormattedRangeOamSub(const u16 *start, const u16 *end, u16 x, u16 y, u16 color);
extern void MenuText_QueueRangeAltSub(const u16 *start, const u16 *end, u16 x, u16 y, u16 color);
extern const u16 *EncyclopediaMsg_GetSpellSkillDescPtr(u16 index);
extern const u16 *EncyclopediaMsg_GetOrbItemDescPtr(u16 index);

void Encyclopedia_QueueOrbsOrItemsBgText(MenuStateDesc *desc);
void Encyclopedia_QueueSpellsOrSkillsBgText(MenuStateDesc *desc);
void Encyclopedia_QueueCharsBgText(MenuStateDesc *desc);
void MenuWidget_MarkSubBg1Dirty_State15(MenuStateDesc *desc);
void MenuWidget_Noop_State16(MenuStateDesc *desc);
void Encyclopedia_QueueCharsBgTextThunk(MenuStateDesc *desc);
void MenuWidget_MarkSubBg1Dirty_State18Thunk(MenuStateDesc *desc);
void MenuWidget_MarkSubBg1Dirty_State19(MenuStateDesc *desc);
void Shop_QueueItemListBgText(MenuStateDesc *desc);
void MenuWidget_MarkSubBg1Dirty_State1B(MenuStateDesc *desc);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Encyclopedia_QueueOrbsOrItemsBgText(MenuStateDesc *desc) {
    if (data_ov001_021ed158.flags_A24.detailOpen == 0) {
        u16 visCount = Menu_ClampAddU16(desc->scrollOffset, desc->unk_02, 8);
        u16 i;
        BestiaryEntry *entry = &data_ov001_021e9930[desc->scrollOffset];

        for (i = 0; i < visCount; i++) {
            const u16 *s0 = EncyclopediaMsg_GetOrbItemDescPtr((u16)entry->enemyId);
            const u16 *s1 = EncyclopediaMsg_GetOrbItemDescPtr((u16)(entry->enemyId + 1));

            MenuText_QueueFormattedRangeOamSub(s0, s1, 4, (u16)(i + 2), 0xD);
            MenuText_SetLastOamEntryFlagsSub(1, 0);
            entry++;
        }
    } else {
        MenuText_QueueRangeAltSub(data_ov001_021ed4e0, data_ov001_021edb20, 2, 2, 0xD);
        MenuText_SetLastOamEntryFlagsSub(1, 0);
    }
}

void Encyclopedia_QueueSpellsOrSkillsBgText(MenuStateDesc *desc) {
    if (data_ov001_021ed158.flags_A24.detailOpen == 0) {
        u16 visCount = Menu_ClampAddU16(desc->scrollOffset, desc->unk_02, 8);
        u16 i;
        BestiaryEntry *entry = &data_ov001_021e99f8[desc->scrollOffset];

        for (i = 0; i < visCount; i++) {
            const u16 *s0 = EncyclopediaMsg_GetSpellSkillDescPtr((u16)entry->enemyId);
            const u16 *s1 = EncyclopediaMsg_GetSpellSkillDescPtr((u16)(entry->enemyId + 1));

            MenuText_QueueFormattedRangeOamSub(s0, s1, 4, (u16)(i + 2), 0xD);
            MenuText_SetLastOamEntryFlagsSub(1, 0);
            entry++;
        }
    } else {
        MenuText_QueueRangeAltSub(data_ov001_021ed4e0, data_ov001_021edb20, 2, 2, 0xD);
        MenuText_SetLastOamEntryFlagsSub(1, 0);
    }
}

void Encyclopedia_QueueCharsBgText(MenuStateDesc *desc) {
    u16 visCount;
    u16 i;
    BestiaryEntry *entry;

    if (data_ov001_021ed158.flags_A24.detailOpen != 0) {
        return;
    }
    visCount = Menu_ClampAddU16(desc->scrollOffset, desc->unk_02, 8);
    entry = &data_ov001_021e9ac0[desc->scrollOffset];
    for (i = 0; i < visCount; i++) {
        const u16 *name = data_ov001_021ea62c[entry->enemyId].name;

        MenuText_QueueRangeAltSub(name, name + 8, 4, (u16)(i + 2), 0xD);
        MenuText_SetLastOamEntryFlagsSub(1, 0);
        entry++;
    }
}

void MenuWidget_MarkSubBg1Dirty_State15(MenuStateDesc *desc) {
    data_ov001_021e0158.bg1Dirty = 1;
}

void MenuWidget_Noop_State16(MenuStateDesc *desc) {
}

void Encyclopedia_QueueCharsBgTextThunk(MenuStateDesc *desc) {
    Encyclopedia_QueueCharsBgText(desc);
}

void MenuWidget_MarkSubBg1Dirty_State18Thunk(MenuStateDesc *desc) {
    MenuWidget_MarkSubBg1Dirty_State15(desc);
}

void MenuWidget_MarkSubBg1Dirty_State19(MenuStateDesc *desc) {
    data_ov001_021e0158.bg1Dirty = 1;
}

void Shop_QueueItemListBgText(MenuStateDesc *desc) {
    u16 visCount;
    u16 i;
    ShopListEntry *entry;

    if (data_ov001_021edb58.count == 0) {
        Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 1, 1);
        return;
    }
    visCount = Menu_ClampAddU16(desc->scrollOffset, desc->unk_02, 5);
    entry = &data_ov001_021e9da8[desc->scrollOffset];
    for (i = 0; i < visCount; i++) {
        const u16 *s0 = NameTable_GetStringPtr(8, (u16)entry->itemId);
        const u16 *s1 = NameTable_GetStringPtr(8, (u16)(entry->itemId + 1));

        if (entry->canAfford != 0) {
            MenuText_QueueRangeAltSub(s0, s1, 2, (u16)(i + 3), 0xD);
        } else {
            MenuText_QueueRangeAltSub(s0, s1, 2, (u16)(i + 3), 0xE);
        }
        entry++;
    }
}

void MenuWidget_MarkSubBg1Dirty_State1B(MenuStateDesc *desc) {
    data_ov001_021e0158.bg1Dirty = 1;
}

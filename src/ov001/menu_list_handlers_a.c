#include "character.h"
#include "equip_stats.h"
#include "game_state.h"
#include "menu.h"
#include "menu_item_collect.h"
#include "save.h"

typedef struct MenuListNavState {
    u8 unk_00[0xC8];
    u16 state;          /* +0xC8 */
    u16 subState;       /* +0xCA */
    u16 unk_CC;         /* +0xCC */
    u8 unk_CE[6];
    s16 unk_D4;         /* +0xD4 */
    s16 unk_D6;         /* +0xD6 */
} MenuListNavState;

typedef struct MenuListUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00 : 6;
        u32 bit6   : 1;
        u32 bit7   : 1;
        u32 bit8   : 1;
        u32 rest   : 23;
    } flagsA24;         /* +0xA24 */
} MenuListUiFlags;

typedef struct MenuListSelectedState {
    u8 unk_00[0x8E];
    u16 itemId;         /* +0x8E */
    u16 unk_90;         /* +0x90 */
    struct {
        u16 bit0      : 1;
        u16 equipSlot : 3;
        u16 rest      : 12;
    } flags92;          /* +0x92 */
    u8 unk_94[0x0A];
    u16 unk_9E;         /* +0x9E */
} MenuListSelectedState;

typedef struct MenuListAuxState {
    u8 unk_00[0x28];
    u16 unk_28;         /* +0x28 */
    u8 unk_2A[0xB4];
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flagsDE;          /* +0xDE */
} MenuListAuxState;

typedef struct MenuListSortState {
    u8 unk_00[0x20];
    u16 sortType;       /* +0x20 */
} MenuListSortState;

typedef struct MenuListDirtyFlags {
    u8 unk_00[0x128];
    struct {
        u32 bit0   : 1;
        u32 bit1   : 1;
        u32 unk_02 : 24;
        u32 bit26  : 1;
        u32 rest   : 5;
    } flags_128;        /* +0x128 */
} MenuListDirtyFlags;

typedef struct SaveSlotFlagEntry {
    struct {
        u16 isValid : 1;
        u16 rest    : 15;
    } flags;
    u8 unk_02[0x4E];
} SaveSlotFlagEntry;

extern u16 data_02072f00[];
extern SaveSlotFlagEntry data_020730c4[];
extern u16 g_Inventory[INVENTORY_MAX_ITEMS];

extern MenuListSortState data_ov001_021e5c58;
extern MenuItemListEntry data_ov001_021e8c6c[];
extern MenuListUiFlags data_ov001_021ed158;
extern MenuListSelectedState data_ov001_021ed358;
extern MenuListNavState data_ov001_021eda58;
extern MenuListAuxState data_ov001_021edb58;
extern MenuListDirtyFlags data_ov001_02233158;

extern void func_02002a1c(void);
extern void func_020060fc(s32 ch, s16 seId);
extern void Menu_WaitFramesOrTouch(u32 frames);
extern void Menu_SlideOutState(s32 a);
extern void Menu_UpdateMainAltText(void);
extern void Menu_UpdateMainBg1AltText(void);
extern void Menu_OpenSubWindow(MenuStateDesc *param, s32 mode);
extern void Menu_EnterRootState(void);
extern void Menu_RequestExit(s32 exitCode);
extern s32 Save_EraseCardAndResetHeader(void);
extern s32 Save_BackupSharedBlock(void);
extern void Menu_PlayConsumableUseSe(s32 itemId);
extern void *Item_GetDataPtr(s32 partySlot);
extern Character *Party_GetCharacter(s32 index);
extern s32 Character_CanEquipElementalOrb(const Character *ch, s32 itemId);
extern void Character_SetElementFromOrb(Character *ch, void *unused, s32 itemId);
extern s32 Menu_UseConsumableItem(Character *ch, EquipTargetStats *stats, s32 itemId);
extern s32 Item_CheckEquipElement(const Character *ch, s32 itemId);
extern void Menu_SwapEquipmentSlot(Character *ch, EquipTargetStats *stats, s32 slot, u32 newItemId);
extern void Menu_SyncItemUseSubCursor(void);
extern void Menu_SortItemList(u32 sortType, s32 appendCancel);
extern void ItemCat_BuildEquipListForSlot(const Character *ch, s32 slot, s32 includeEmpty);
extern void Menu_RefreshInvTabCursor(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_HandleSaveSlotNavRoot(MenuStateDesc *param) {
    switch (param->unk_04) {
    case 3:
        func_020060fc(4, 0x66);
        Menu_SlideOutState(0);
        Menu_EnterRootState();
        Menu_UpdateMainAltText();
        data_ov001_02233158.flags_128.bit1 = 1;
        break;
    case 4:
        func_020060fc(4, 0x65);
        break;
    case 5:
        func_020060fc(4, 0x65);
        break;
    }
}

void Menu_HandleSaveSlotOpenConfirm(MenuStateDesc *param) {
    if (!data_020730c4[param->unk_08 + param->unk_04].flags.isValid) {
        func_020060fc(4, 0x67);
        return;
    }
    func_020060fc(4, 0x65);
    if (data_02072f00[0] == 3) {
        Menu_OpenSubWindow(param, 0);
        return;
    }
    Menu_OpenSubWindow(param, 1);
}

void Menu_HandleSaveSlotNavExit(MenuStateDesc *param) {
    switch (param->unk_04) {
    case 3:
        func_020060fc(4, 0x66);
        Menu_RequestExit(5);
        break;
    case 4:
        func_020060fc(4, 0x65);
        break;
    case 5:
        func_020060fc(4, 0x65);
        break;
    }
}

void Menu_HandleSaveEraseConfirm(MenuStateDesc *param) {
    switch (param->unk_04) {
    case 0:
        func_020060fc(4, 0x65);
        if (data_ov001_021ed358.unk_9E == 0x4C) {
            data_ov001_021ed358.unk_9E = 0x4D;
            return;
        }
        data_ov001_021ed358.unk_9E = 0x38;
        Menu_OpenSubWindow(param, 6);
        Menu_WaitFramesOrTouch(1);
        if (Save_EraseCardAndResetHeader() == 0) {
            data_ov001_021ed358.unk_9E = 0x4B;
            Menu_OpenSubWindow(NULL, 6);
            Menu_WaitFramesOrTouch(1);
            func_02002a1c();
        }
        Menu_RequestExit(5);
        break;
    case 1:
        func_020060fc(4, 0x66);
        Menu_RequestExit(5);
        break;
    }
}

void Menu_HandleSharedSaveConfirm(MenuStateDesc *param) {
    if (param->unk_04 != 0) {
        return;
    }
    func_020060fc(4, 0x65);
    if (data_02072f00[0] == 0xA) {
        Menu_WaitFramesOrTouch(1);
        if (Save_BackupSharedBlock() != 0) {
            func_020060fc(4, 0xB7);
            Menu_RequestExit(5);
        } else {
            func_020060fc(4, 0x67);
            if (data_0207326c.lastError == 0) {
                data_ov001_021ed358.unk_9E = 0x48;
                Menu_OpenSubWindow(NULL, 6);
            } else {
                data_ov001_021ed358.unk_9E = 0x49;
                Menu_OpenSubWindow(NULL, 6);
                Menu_WaitFramesOrTouch(1);
                func_02002a1c();
            }
        }
    }
    Menu_RequestExit(5);
}

void Menu_HandlePartyTargetSelect(MenuStateDesc *param, s32 confirm) {
    void *stats;
    Character *ch;
    u16 slot;
    u32 qty;

    if (confirm == 0) {
        slot = (u16)(param->unk_04 - 1);
        ch = Party_GetCharacter(slot);
        Item_GetDataPtr(slot);
        if (data_ov001_021eda58.state == 6) {
            if (Item_CheckEquipElement(ch, data_ov001_021ed358.itemId) == 0) {
                data_ov001_021ed158.flagsA24.bit8 = 1;
            }
        } else if (data_ov001_021eda58.state == 9) {
            if (Character_CanEquipElementalOrb(ch, data_ov001_021ed358.itemId) == 0) {
                data_ov001_021ed158.flagsA24.bit8 = 1;
            }
        }
        return;
    }

    if (param->unk_04 == 0) {
        func_020060fc(4, 0x66);
        param->unk_06 = -1;
        data_ov001_021edb58.flagsDE.bit0 = 0;
        Menu_SlideOutState(data_ov001_021eda58.state);
        data_ov001_021eda58.subState = 0x15;
        data_ov001_021eda58.unk_CC = 0x13;
        Menu_UpdateMainAltText();
        Menu_UpdateMainBg1AltText();
        return;
    }

    slot = (u16)(param->unk_04 - 1);
    ch = Party_GetCharacter(slot);
    stats = Item_GetDataPtr(slot);

    switch (data_ov001_021eda58.state) {
    case 4:
    case 5:
        if (Menu_UseConsumableItem(ch, stats, data_ov001_021ed358.itemId) != 0) {
            Menu_PlayConsumableUseSe(data_ov001_021ed358.itemId);
        } else {
            func_020060fc(4, 0x66);
        }
        break;
    case 6:
        if (Item_CheckEquipElement(ch, data_ov001_021ed358.itemId) == 0) {
            func_020060fc(4, 0x67);
            Menu_WaitFramesOrTouch(0xFFFF);
            return;
        }
        func_020060fc(4, 0x65);
        Menu_SwapEquipmentSlot(ch, stats, data_ov001_021ed358.flags92.equipSlot,
                               data_ov001_021ed358.itemId);
        break;
    case 9:
        if (Character_CanEquipElementalOrb(ch, data_ov001_021ed358.itemId) == 0) {
            func_020060fc(4, 0x67);
            data_ov001_021ed358.unk_9E = 0xF;
            data_ov001_021edb58.unk_28 = ch->unk_34;
            Menu_WaitFramesOrTouch(0xFFFF);
            return;
        }
        func_020060fc(4, 0xFE);
        Character_SetElementFromOrb(ch, stats, data_ov001_021ed358.itemId);
        data_ov001_021edb58.unk_28 = ch->unk_34;
        data_ov001_021ed358.unk_9E = 0xE;
        Menu_WaitFramesOrTouch(0xFFFF);
        data_ov001_021ed158.flagsA24.bit8 = 1;
        break;
    }

    Menu_RefreshInvTabCursor();
    qty = g_Inventory[data_ov001_021ed358.itemId];
    if (qty >= 99) {
        qty = 99;
    }
    if ((u16)qty > 0) {
        Menu_SyncItemUseSubCursor();
        Menu_UpdateMainAltText();
        Menu_UpdateMainBg1AltText();
        return;
    }

    Menu_UpdateMainAltText();
    Menu_UpdateMainBg1AltText();
    param->unk_06 = -1;
    data_ov001_021edb58.flagsDE.bit0 = 0;
    Menu_SlideOutState(data_ov001_021eda58.state);
    data_ov001_021eda58.subState = 0x15;
    data_ov001_021eda58.unk_CC = 0x13;
    Menu_UpdateMainAltText();
    Menu_UpdateMainBg1AltText();
}

void Menu_HandleEquipListSelect(MenuStateDesc *param, s32 confirm) {
    void *stats;
    Character *ch;
    u16 slot;

    slot = (u16)(param->unk_04 - 0xA);
    if (confirm != 0 && data_ov001_021ed158.flagsA24.bit7 != 0 &&
        slot == data_ov001_021eda58.unk_D6 && slot == data_ov001_021eda58.unk_D4) {
        ch = Party_GetCharacter(param->unk_0A);
        stats = Item_GetDataPtr(param->unk_0A);
        if (Item_CheckEquipElement(ch, (u16)data_ov001_021e8c6c[param->unk_08 + slot].itemId) == 0) {
            func_020060fc(4, 0x67);
            data_ov001_021ed158.flagsA24.bit8 = 1;
            Menu_WaitFramesOrTouch(0xFFFF);
            return;
        }
        func_020060fc(4, 0x65);
        Menu_SwapEquipmentSlot(ch, stats, data_ov001_021ed358.flags92.equipSlot,
                               (u16)data_ov001_021e8c6c[param->unk_08 + slot].itemId);
        Menu_RefreshInvTabCursor();
        if (ch->equip[data_ov001_021ed358.flags92.equipSlot] == 0) {
            ItemCat_BuildEquipListForSlot(ch, data_ov001_021ed358.flags92.equipSlot, 0);
        } else {
            ItemCat_BuildEquipListForSlot(ch, data_ov001_021ed358.flags92.equipSlot, 1);
        }
        Menu_UpdateMainAltText();
        Menu_UpdateMainBg1AltText();
        data_ov001_021eda58.unk_D4 = -1;
        data_ov001_021edb58.flagsDE.bit0 = 0;
        Menu_SlideOutState(data_ov001_021eda58.state);
        data_ov001_021eda58.unk_D4 = -1;
        data_ov001_021ed158.flagsA24.bit6 = 0;
        data_ov001_021ed158.flagsA24.bit7 = 0;
        data_ov001_021ed158.flagsA24.bit8 = 0;
        data_ov001_021eda58.unk_D6 = -1;
        data_ov001_021eda58.subState = 0x15;
        data_ov001_021eda58.unk_CC = 0x13;
        Menu_UpdateMainAltText();
        Menu_UpdateMainBg1AltText();
        return;
    }

    if (confirm != 0 && data_ov001_021ed158.flagsA24.bit6 != 0 &&
        slot == data_ov001_021eda58.unk_D4) {
        data_ov001_021eda58.unk_D6 = data_ov001_021eda58.unk_D4;
        data_ov001_021ed158.flagsA24.bit7 = 1;
        data_ov001_021ed358.itemId = data_ov001_021e8c6c[param->unk_08 + slot].itemId;
        return;
    }

    if (data_ov001_021ed158.flagsA24.bit6 == 0) {
        func_020060fc(4, 0x65);
        data_ov001_021ed158.flagsA24.bit6 = 1;
        data_ov001_021ed158.flagsA24.bit7 = 0;
        data_ov001_021ed158.flagsA24.bit8 = 0;
        data_ov001_021eda58.unk_D4 = slot;
        data_ov001_021eda58.unk_D6 = -1;
        data_ov001_021ed358.itemId = data_ov001_021e8c6c[param->unk_08 + slot].itemId;
        return;
    }

    if (data_ov001_021eda58.unk_D4 != slot) {
        func_020060fc(4, 0x65);
        data_ov001_021eda58.unk_D4 = slot;
        data_ov001_021ed158.flagsA24.bit8 = 0;
        data_ov001_021ed358.itemId = data_ov001_021e8c6c[param->unk_08 + slot].itemId;
    }
}

void Menu_HandleEquipListAction(MenuStateDesc *param) {
    s32 action = param->unk_04;

    switch (action) {
    case 0:
        func_020060fc(4, 0x66);
        data_ov001_021eda58.unk_D4 = -1;
        data_ov001_021edb58.flagsDE.bit0 = 0;
        Menu_SlideOutState(data_ov001_021eda58.state);
        data_ov001_021eda58.unk_D4 = -1;
        data_ov001_021ed158.flagsA24.bit6 = 0;
        data_ov001_021ed158.flagsA24.bit7 = 0;
        data_ov001_021ed158.flagsA24.bit8 = 0;
        data_ov001_021eda58.unk_D6 = -1;
        data_ov001_021eda58.subState = 0x15;
        data_ov001_021eda58.unk_CC = 0x13;
        Menu_UpdateMainAltText();
        Menu_UpdateMainBg1AltText();
        data_ov001_02233158.flags_128.bit26 = 1;
        break;
    case 1:
        func_020060fc(4, 0x65);
        param->unk_08 -= 6;
        data_ov001_021eda58.unk_D4 = -1;
        data_ov001_021ed158.flagsA24.bit6 = 0;
        data_ov001_021ed158.flagsA24.bit7 = 0;
        data_ov001_021ed158.flagsA24.bit8 = 0;
        data_ov001_021eda58.unk_D6 = -1;
        Menu_UpdateMainAltText();
        break;
    case 2:
        func_020060fc(4, 0x65);
        param->unk_08 += 6;
        data_ov001_021eda58.unk_D4 = -1;
        data_ov001_021ed158.flagsA24.bit6 = 0;
        data_ov001_021ed158.flagsA24.bit7 = 0;
        data_ov001_021ed158.flagsA24.bit8 = 0;
        data_ov001_021eda58.unk_D6 = -1;
        Menu_UpdateMainAltText();
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9: {
        u16 sortType = (u16)(action - 3);
        Character *ch;

        if (data_ov001_021e5c58.sortType == sortType) {
            return;
        }
        func_020060fc(4, 0x65);
        data_ov001_021e5c58.sortType = sortType;
        ch = Party_GetCharacter(param->unk_0A);
        ItemCat_BuildEquipListForSlot(ch, data_ov001_021ed358.flags92.equipSlot, 0);
        if (ch->equip[data_ov001_021ed358.flags92.equipSlot] == 0) {
            Menu_SortItemList(data_ov001_021e5c58.sortType, 0);
        } else {
            Menu_SortItemList(data_ov001_021e5c58.sortType, 1);
        }
        param->unk_08 = 0;
        data_ov001_021ed158.flagsA24.bit6 = 0;
        data_ov001_021ed158.flagsA24.bit7 = 0;
        data_ov001_021ed158.flagsA24.bit8 = 0;
        data_ov001_021eda58.unk_D4 = -1;
        data_ov001_021eda58.unk_D6 = -1;
        Menu_UpdateMainAltText();
        break;
    }
    }
}

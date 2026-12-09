#include "menu.h"
#include "menu_item_collect.h"
#include "save.h"

typedef struct MenuListNavState {
    u8 unk_00[0xC8];
    u16 state;          /* +0xC8 */
    u16 subState;       /* +0xCA */
    u8 unk_CC[0x08];
    s16 unk_D4;         /* +0xD4 */
} MenuListNavState;

typedef struct MenuListUiFlags {
    u8 unk_00[0x2A4];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags_2A4;        /* +0x2A4 */
    u8 unk_2A8[0x77C];
    struct {
        u32 unk_00 : 6;
        u32 bit6   : 1;
        u32 unk_07 : 7;
        u32 bit14  : 1;
        u32 unk_0F : 17;
    } flags_A24;        /* +0xA24 */
} MenuListUiFlags;

typedef struct MenuListSelectedState {
    u8 unk_00[0x8E];
    u16 itemId;         /* +0x8E */
    u8 unk_90[0x0E];
    u16 unk_9E;         /* +0x9E */
} MenuListSelectedState;

typedef struct MenuNameEditState {
    u8 unk_00[0x3A];
    s16 unk_3A;         /* +0x3A */
    struct {
        u16 unk_00 : 6;
        u16 unk_06 : 4;
        u16 unk_0A : 6;
    } flags3C;          /* +0x3C */
} MenuNameEditState;

typedef struct MenuNameEditFlags {
    u16 unk_00 : 6;
    u16 unk_06 : 4;
    u16 unk_0A : 6;
} MenuNameEditFlags;

typedef struct MenuAmigoIconState {
    u8 unk_00[0x4C8];
    struct {
        u32 unk_00 : 21;
        u32 icon   : 4;
        u32 unk_15 : 7;
    } bits_4C8;         /* +0x4C8 */
} MenuAmigoIconState;

typedef struct AmigoIconBits {
    u32 unk_00 : 21;
    u32 icon   : 4;
    u32 unk_15 : 7;
} AmigoIconBits;

typedef struct MenuListDirtyFlags {
    u8 unk_00[0x13C];
    u32 flags_13C;      /* +0x13C */
} MenuListDirtyFlags;

typedef struct MenuListLayoutAux {
    u8 unk_00[0x42];
    u16 unk_42;         /* +0x42 */
} MenuListLayoutAux;

typedef struct ShopBuyListEntry {
    u32 itemId : 10;
    u32 unk_0A : 22;
} ShopBuyListEntry;

typedef struct SaveSlotFlagsEntry {
    union {
        u16 raw;
        struct {
            u16 isValid : 1;
            u16 rest    : 15;
        } bits;
    } slotFlags;        /* +0x00 */
    u8 unk_02[0x4E];
} SaveSlotFlagsEntry;

extern MenuListNavState data_ov001_021eda58;
extern MenuListUiFlags data_ov001_021ed158;
extern MenuListSelectedState data_ov001_021ed358;
extern MenuNameEditState data_ov001_021e9d58;
extern MenuNameEditFlags data_ov001_021e9d94;
extern u16 data_ov001_021e9c8c[];
extern u16 data_ov001_021e9cde[];
extern u16 data_ov001_021ea63c[];
extern u16 data_02075904[];
extern s16 data_ov001_021edb5c[];
extern MenuAmigoIconState data_ov001_021ea158;
extern MenuListDirtyFlags data_ov001_02233158;
extern MenuListLayoutAux data_ov001_02233258;
extern MenuItemListEntry data_ov001_021e5c6c[][0x200];
extern ShopBuyListEntry data_ov001_021e9da8[];
extern u16 data_02072f00[];
extern SaveSlotFlagsEntry data_020730c4[];

extern void func_02002a1c(void);
extern void func_020060fc(s32 ch, s16 seId);
extern void GlyphStr_CopyRange(u16 *dst, const u16 *start, const u16 *end);
extern s32 GlyphStr_FindNewlineIndex(const u16 *start, const u16 *end);
extern void Menu_FadeTransitionToState(s32 a, s32 b);
extern void Menu_WaitFramesOrTouch(u32 frames);
extern void Menu_SyncBattleFormation(void);
extern void Menu_UpdateMainAltText(void);
extern void Menu_OpenSubWindow(MenuStateDesc *desc, s32 mode);
extern void Menu_EnterState_ItemOrShopTab(s32 state);
extern void Menu_EnterState19(void);
extern void Menu_EnterState1A(void);
extern void Menu_EnterState1B(void);
extern void Menu_RequestExit(s32 exitCode);
extern s32 Save_WriteFullSlot(u16 slot);
extern void AmigoMsg_BackspaceChar(void);
extern BOOL AmigoMsg_InsertNewline(void);
extern void AmigoMsg_LoadKeyboardPage(void);
extern s32 ShopCart_CanAddToCart(s32 itemId, s32 qty, s32 isBuy);
extern void ShopCart_RemoveItem(u32 itemId, u32 qty);
extern void ShopCart_AddItem(u32 itemId, u16 qty);
extern s32 ShopCart_GetTotalQty(void);
extern s32 ShopCart_GetItemQty(u32 itemId);
extern void ShopCart_CommitSale(void);
extern void ShopCart_CommitBuy(void);
extern void ShopCart_Clear(void);
extern void Shop_UpdateAffordability(void);
extern void Shop_BuildItemList(s32 shopId);
extern void Menu_RefreshShopTabCursor(void);
extern void Menu_RebuildItemCategories(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_HandleAmigoCommentAction(MenuStateDesc *desc) {
    s32 icon;
    u32 val;

    switch (desc->unk_04) {
    case 0:
    case 1:
    case 2:
        func_020060fc(4, 0x65);
        data_ov001_021e9d58.flags3C.unk_06 = (u16)desc->unk_04;
        data_ov001_021e9d58.unk_3A = -1;
        AmigoMsg_LoadKeyboardPage();
        data_ov001_021eda58.subState = 0x15;
        return;
    case 3:
        if (data_ov001_021e9d58.flags3C.unk_00 == 0) {
            return;
        }
        func_020060fc(4, 0x66);
        data_ov001_021e9d94.unk_00--;
        if (data_ov001_021e9c8c[data_ov001_021e9d58.flags3C.unk_00] == 0xFF01) {
            AmigoMsg_BackspaceChar();
        } else {
            data_ov001_021e9c8c[data_ov001_021e9d58.flags3C.unk_00] = 0xFFFF;
        }
        data_ov001_021e9d58.unk_3A = -1;
        data_0207326c.flags.bits.needsSharedFlush = 1;
        return;
    case 4:
        func_020060fc(4, 0x65);
        data_ov001_021e9d58.unk_3A = -1;
        GlyphStr_CopyRange(data_ov001_021ea63c, data_ov001_021e9c8c, data_ov001_021e9c8c + 0x29);
        GlyphStr_CopyRange(data_02075904, data_ov001_021e9c8c, data_ov001_021e9c8c + 0x29);
        Menu_FadeTransitionToState(0x17, 1);
        return;
    case 5:
        func_020060fc(4, 0x66);
        data_ov001_021e9d58.unk_3A = -1;
        Menu_FadeTransitionToState(0x17, 1);
        return;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    default:
        return;
    }

    icon = data_ov001_021edb5c[desc->unk_04 - 6];
    if (icon == -1) {
        desc->unk_04 = -1;
        return;
    }
    func_020060fc(4, 0x65);
    data_ov001_021ea158.bits_4C8.icon = (u32)icon;
    val = data_ov001_021ea158.bits_4C8.icon;
    ((AmigoIconBits *)&g_AmigoRecords[0].flags)->icon = val;
    data_ov001_02233158.flags_13C |= 0x200;
    data_ov001_02233258.unk_42 = (u16)val;
    data_0207326c.flags.bits.needsSharedFlush = 1;
}

void Menu_HandleAmigoCommentKeyInput(MenuStateDesc *desc) {
    s32 key;
    u16 ch;

    data_ov001_021e9d58.unk_3A = (s16)(desc->unk_04 - 0xE);
    key = data_ov001_021e9d58.unk_3A;
    if (key < 0 || key > 0x59) {
        desc->unk_04 = -1;
        data_ov001_021e9d58.unk_3A = -1;
        return;
    }
    if (key == 0x59) {
        if (AmigoMsg_InsertNewline() == 0) {
            desc->unk_04 = -1;
        }
        data_ov001_021e9d58.unk_3A = -1;
        return;
    }
    ch = data_ov001_021e9cde[key];
    if (data_ov001_021e9d58.flags3C.unk_00 >= 0x29) {
        func_020060fc(4, 0x67);
        return;
    }
    func_020060fc(4, 0x65);
    data_ov001_021e9c8c[data_ov001_021e9d58.flags3C.unk_00] = ch;
    data_ov001_021e9d94.unk_00++;
    if (GlyphStr_FindNewlineIndex(data_ov001_021e9c8c, data_ov001_021e9cde) == -1 &&
        data_ov001_021e9d58.flags3C.unk_00 == 0x14) {
        data_ov001_021e9c8c[0x14] = 0xFF01;
        data_ov001_021e9d94.unk_00++;
    }
    data_0207326c.flags.bits.needsSharedFlush = 1;
}

void Menu_HandleShopMainAction(MenuStateDesc *desc) {
    func_020060fc(4, 0x65);
    switch (desc->unk_04) {
    case 0:
        Menu_EnterState1A();
        Menu_UpdateMainAltText();
        break;
    case 1:
        Menu_EnterState1B();
        Menu_UpdateMainAltText();
        break;
    case 2:
        Menu_RequestExit(0);
        break;
    }
}

void Menu_HandleShopBuyAction(MenuStateDesc *desc) {
    s32 qty;
    u16 itemId;

    itemId = (u16)data_ov001_021e9da8[desc->unk_08 + data_ov001_021eda58.unk_D4].itemId;
    switch (desc->unk_04) {
    case 0:
        if (ShopCart_GetTotalQty() == 0) {
            desc->unk_04 = -1;
            return;
        }
        func_020060fc(4, 0x11A);
        ShopCart_CommitBuy();
        ShopCart_Clear();
        Menu_RebuildItemCategories();
        Shop_BuildItemList(data_02072f00[1]);
        data_ov001_021eda58.unk_D4 = -1;
        data_ov001_021ed358.itemId = 0;
        data_ov001_021ed158.flags_A24.bit6 = 0;
        Menu_UpdateMainAltText();
        return;
    case 1:
        func_020060fc(4, 0x66);
        if (data_ov001_021ed158.flags_A24.bit6 != 0) {
            ShopCart_Clear();
            Shop_BuildItemList(data_02072f00[1]);
            data_ov001_021eda58.unk_D4 = -1;
            data_ov001_021ed358.itemId = 0;
            data_ov001_021ed158.flags_A24.bit6 = 0;
            Menu_UpdateMainAltText();
            return;
        }
        func_020060fc(4, 0x66);
        Menu_EnterState19();
        ShopCart_Clear();
        Shop_BuildItemList(data_02072f00[1]);
        data_ov001_021ed358.itemId = 0;
        Menu_UpdateMainAltText();
        return;
    case 2:
        func_020060fc(4, 0x65);
        desc->unk_08 -= 5;
        data_ov001_021eda58.unk_D4 = -1;
        data_ov001_021ed358.itemId = 0;
        data_ov001_021ed158.flags_A24.bit6 = 0;
        Menu_UpdateMainAltText();
        return;
    case 3:
        func_020060fc(4, 0x65);
        desc->unk_08 += 5;
        data_ov001_021eda58.unk_D4 = -1;
        data_ov001_021ed358.itemId = 0;
        data_ov001_021ed158.flags_A24.bit6 = 0;
        Menu_UpdateMainAltText();
        return;
    case 4:
        if (ShopCart_CanAddToCart(itemId, 1, 1) == 0) {
            desc->unk_04 = -1;
            return;
        }
        func_020060fc(4, 0x65);
        ShopCart_AddItem(itemId, 1);
        Shop_UpdateAffordability();
        Menu_UpdateMainAltText();
        return;
    case 5:
        qty = ShopCart_GetItemQty(itemId);
        if (qty == 0) {
            desc->unk_04 = -1;
            return;
        }
        func_020060fc(4, 0x65);
        ShopCart_RemoveItem(itemId, 1);
        Shop_UpdateAffordability();
        if (qty == 1) {
            data_ov001_021ed358.itemId = 0;
            data_ov001_021ed158.flags_A24.bit6 = 0;
            data_ov001_021eda58.unk_D4 = -1;
        }
        Menu_UpdateMainAltText();
        return;
    default:
        return;
    }
}

void Menu_HandleShopBuyRowSelect(MenuStateDesc *desc) {
    u16 itemId;
    s32 qty;

    itemId = (u16)data_ov001_021e9da8[desc->unk_08 + desc->unk_04 - 6].itemId;
    qty = ShopCart_GetItemQty(itemId);
    if (ShopCart_CanAddToCart(itemId, 1, 1) != 0) {
        func_020060fc(4, 0x65);
        data_ov001_021ed158.flags_A24.bit6 = 1;
        data_ov001_021eda58.unk_D4 = (s16)(desc->unk_04 - 6);
        data_ov001_021ed358.itemId = itemId;
        Shop_UpdateAffordability();
        Menu_UpdateMainAltText();
        return;
    }
    if (qty != 0) {
        func_020060fc(4, 0x65);
        data_ov001_021ed158.flags_A24.bit6 = 1;
        data_ov001_021eda58.unk_D4 = (s16)(desc->unk_04 - 6);
        data_ov001_021ed358.itemId = itemId;
        return;
    }
    func_020060fc(4, 0x67);
}

void Menu_HandleShopSellCatAction(MenuStateDesc *desc) {
    switch (desc->unk_04) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        func_020060fc(4, 0x65);
        if (desc->unk_04 == 4) {
            Menu_EnterState_ItemOrShopTab(0x20);
        } else {
            Menu_EnterState_ItemOrShopTab((u16)(desc->unk_04 + 0x1C));
        }
        Menu_UpdateMainAltText();
        return;
    case 5:
        func_020060fc(4, 0x66);
        Menu_EnterState19();
        ShopCart_Clear();
        data_ov001_021ed358.itemId = 0;
        Menu_UpdateMainAltText();
        return;
    default:
        return;
    }
}

void Menu_HandleShopSellTabSwitch(MenuStateDesc *desc) {
    s32 action;
    u16 targetState;

    action = desc->unk_04;
    switch (action) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        if (action == 4) {
            targetState = 0x20;
        } else {
            targetState = (u16)(action + 0x1C);
        }
        if (data_ov001_021eda58.state == targetState) {
            return;
        }
        func_020060fc(4, 0x65);
        Menu_EnterState_ItemOrShopTab(targetState);
        data_ov001_021ed358.itemId = 0;
        data_ov001_021ed158.flags_A24.bit6 = 0;
        data_ov001_021eda58.unk_D4 = -1;
        Menu_UpdateMainAltText();
        return;
    default:
        return;
    }
}

void Menu_HandleShopSellRowSelect(MenuStateDesc *desc) {
    u16 tabIdx;
    u16 itemId;

    if (data_ov001_021eda58.state == 0x20) {
        tabIdx = 5;
    } else {
        tabIdx = (u16)(data_ov001_021eda58.state - 0x1C);
    }
    itemId = (u16)data_ov001_021e5c6c[tabIdx][desc->unk_08 + desc->unk_04 - 6].itemId;
    if (ShopCart_GetItemQty(itemId) == 0 && ShopCart_CanAddToCart(itemId, 1, 0) == 0) {
        func_020060fc(4, 0x67);
        return;
    }
    func_020060fc(4, 0x65);
    data_ov001_021ed158.flags_A24.bit6 = 1;
    data_ov001_021eda58.unk_D4 = (s16)(desc->unk_04 - 6);
    data_ov001_021ed358.itemId = itemId;
}

void Menu_HandleShopSellAction(MenuStateDesc *desc) {
    s32 qty;
    u16 tabIdx;
    u16 itemId;

    if (data_ov001_021eda58.state == 0x20) {
        tabIdx = 5;
    } else {
        tabIdx = (u16)(data_ov001_021eda58.state - 0x1C);
    }
    itemId = (u16)data_ov001_021e5c6c[tabIdx][desc->unk_08 + data_ov001_021eda58.unk_D4].itemId;
    switch (desc->unk_04) {
    case 0:
        func_020060fc(4, 0x11A);
        ShopCart_CommitSale();
        ShopCart_Clear();
        Menu_RefreshShopTabCursor();
        Shop_BuildItemList(data_02072f00[1]);
        data_ov001_021eda58.unk_D4 = -1;
        data_ov001_021ed358.itemId = 0;
        data_ov001_021ed158.flags_A24.bit6 = 0;
        Menu_UpdateMainAltText();
        return;
    case 1:
        if (data_ov001_021ed158.flags_A24.bit6 != 0) {
            func_020060fc(4, 0x66);
            ShopCart_Clear();
            Shop_BuildItemList(data_02072f00[1]);
            data_ov001_021eda58.unk_D4 = -1;
            data_ov001_021ed358.itemId = 0;
            data_ov001_021ed158.flags_A24.bit6 = 0;
            Menu_UpdateMainAltText();
            return;
        }
        func_020060fc(4, 0x66);
        Menu_EnterState19();
        ShopCart_Clear();
        Shop_BuildItemList(data_02072f00[1]);
        data_ov001_021ed358.itemId = 0;
        Menu_UpdateMainAltText();
        return;
    case 2:
        func_020060fc(4, 0x65);
        desc->unk_08 -= 4;
        data_ov001_021eda58.unk_D4 = -1;
        data_ov001_021ed358.itemId = 0;
        data_ov001_021ed158.flags_A24.bit6 = 0;
        Menu_UpdateMainAltText();
        return;
    case 3:
        func_020060fc(4, 0x65);
        desc->unk_08 += 4;
        data_ov001_021eda58.unk_D4 = -1;
        data_ov001_021ed358.itemId = 0;
        data_ov001_021ed158.flags_A24.bit6 = 0;
        Menu_UpdateMainAltText();
        return;
    case 4:
        if (ShopCart_CanAddToCart(itemId, 1, 0) == 0) {
            desc->unk_04 = -1;
            return;
        }
        func_020060fc(4, 0x65);
        ShopCart_AddItem(itemId, 1);
        Menu_UpdateMainAltText();
        return;
    case 5:
        qty = ShopCart_GetItemQty(itemId);
        if (qty == 0) {
            desc->unk_04 = -1;
            return;
        }
        func_020060fc(4, 0x65);
        ShopCart_RemoveItem(itemId, 1);
        if (qty == 1) {
            data_ov001_021ed358.itemId = 0;
            data_ov001_021ed158.flags_A24.bit6 = 0;
            data_ov001_021eda58.unk_D4 = -1;
        }
        Menu_UpdateMainAltText();
        return;
    default:
        return;
    }
}

void Menu_HandleSaveSlotSelect(MenuStateDesc *desc) {
    data_ov001_021ed158.flags_A24.bit14 = 1;
    func_020060fc(4, 0x65);
    if (data_020730c4[desc->unk_08 + desc->unk_04].slotFlags.bits.isValid != 0) {
        Menu_OpenSubWindow(desc, 3);
        return;
    }
    data_ov001_021ed358.unk_9E = 0x30;
    Menu_OpenSubWindow(desc, 6);
    Menu_WaitFramesOrTouch(1);
    Menu_SyncBattleFormation();
    if (Save_WriteFullSlot((u16)(desc->unk_08 + desc->unk_04)) != 0) {
        func_020060fc(4, 0xB7);
        data_ov001_021ed158.flags_2A4.bit0 = 0;
        return;
    }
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

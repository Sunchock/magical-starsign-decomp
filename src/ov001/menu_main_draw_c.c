#include "game_state.h"
#include "gfx.h"
#include "item.h"
#include "menu.h"
#include "save.h"

typedef struct MenuItemListEntry {
    u32 itemId  : 10;
    u32 qty     : 10;
    u32 itemType: 5;
    u32 isValid : 1;
    u32 canEquip: 1;
    u32 unk_1B  : 5;
} MenuItemListEntry;

typedef struct MenuPoint16 {
    s16 x;
    s16 y;
} MenuPoint16;

typedef struct MenuMainDrawLaunchCtx {
    u8 unk_00[4];
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 rest : 30;
    } flags4;           /* +0x04 */
    u8 unk_08[0x0C];
    u32 unk_14;         /* +0x14 */
    u8 unk_18[0x0C];
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bit2 : 1;
        u32 bit3 : 1;
        u32 bit4 : 1;
        u32 bit5 : 1;
        u32 rest : 26;
    } flags24;          /* +0x24 */
} MenuMainDrawLaunchCtx;

typedef struct MenuMainDrawUiFlags {
    u8 unk_00[0x2A4];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags2A4;         /* +0x2A4 */
    u8 unk_2A8[0x77C];
    struct {
        u32 unk_00 : 8;
        u32 bit8   : 1;
        u32 unk_09 : 5;
        u32 bit14  : 1;
        u32 rest   : 17;
    } flagsA24;         /* +0xA24 */
} MenuMainDrawUiFlags;

typedef struct MenuMainDrawSelectedState {
    u8 unk_00[0x8C];
    u16 unk_8C;         /* +0x8C */
    u16 itemId;         /* +0x8E */
    u8 unk_90[0x08];
    u16 unk_98;         /* +0x98 */
    u8 unk_9A[0x04];
    u16 unk_9E;         /* +0x9E */
} MenuMainDrawSelectedState;

typedef struct MenuMainDrawState {
    u8 unk_00[0xC8];
    u16 state;          /* +0xC8 */
    u8 unk_CA[0x0A];
    s16 unk_D4;         /* +0xD4 */
    u8 unk_D6[0x16];
    u16 shopItemCount;  /* +0xEC */
} MenuMainDrawState;

typedef struct MenuMainDrawShopTabState {
    u8 unk_00[0x20];
    u16 unk_20;         /* +0x20 */
    u16 unk_22;         /* +0x22 */
} MenuMainDrawShopTabState;

typedef struct MenuMainDrawTextFlags {
    u8 unk_00[0x9A];
    u16 lineHeight;     /* +0x9A */
    u8 unk_9C[0x0C];
    u16 flags;          /* +0xA8 */
} MenuMainDrawTextFlags;

typedef struct MenuItemElemStride {
    u32 val;
    u8 pad[0x44];
} MenuItemElemStride;

extern u16 data_02072f00;
extern MenuMainDrawLaunchCtx data_0218e0c8;
extern MenuItemElemStride data_0204a304[];
extern MenuItemElemStride data_0204a308[];
extern u16 g_Inventory[INVENTORY_MAX_ITEMS];

extern const MenuPoint16 data_ov001_021c52f0[];
extern const MenuPoint16 data_ov001_021c53b0[];
extern const MenuPoint16 data_ov001_021c53c8[];
extern const MenuPoint16 data_ov001_021c53e0[];
extern const MenuPoint16 data_ov001_021c5430[];
extern const MenuPoint16 data_ov001_021c5570[];
extern const u8 data_ov001_021c5790[];

extern Gx2dState data_ov001_021dc158;
extern MenuStateDesc data_ov001_021e5bac;
extern MenuItemListEntry data_ov001_021e5c6c[][0x200];
extern MenuItemListEntry data_ov001_021e8c6c[];
extern MenuMainDrawUiFlags data_ov001_021ed158;
extern MenuMainDrawSelectedState data_ov001_021ed358;
extern MenuMainDrawState data_ov001_021eda58;
extern u16 data_ov001_021edb38[];
extern MenuMainDrawShopTabState data_ov001_021edb58;
extern MenuMainDrawTextFlags data_ov001_02209758;
extern MenuLayoutState data_ov001_02233258;
extern SaveHeaderBlock data_ov001_0223329c;

extern const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);
extern const u16 *MenuMsg_GetStringPtr(s32 index);
extern s16 GlyphStr_MeasureLineWidth(const u16 *start, const u16 *end);
extern u16 Menu_ClampAddU16(u16 cur, u16 max, u16 delta);
extern void Item_DrawIcon(s32 itemId, s32 x, s32 y);
extern s32 ShopCart_GetItemQty(u32 itemId);
extern s32 ShopCart_GetTotalQty(void);
extern void Menu_DrawIconSprite(u16 spriteId, u16 frame, s16 x, s16 y, u16 flags);
extern void Menu_DrawNumber(s32 val, u16 x, u32 y, u32 digits, u16 zeroPad, u16 zeroChar, u16 pal);
extern void Menu_DrawLabel16(const void *src, s16 x, u16 y);
extern void Menu_DrawSubBg2RowSlots(u32 x, u32 y, u32 cols, u32 rows, u32 visRows);
extern void Menu_DrawSubBg2WindowGrid(u32 x, u32 y, u32 cols, u32 rows, u32 visRows, s32 topStyle);
extern void MenuText_QueueRangeSub(const u16 *start, const u16 *end, u16 x, u16 y, u16 color, u16 align);
extern void MenuText_QueueFormattedSub(const u16 *str, const u16 *unused, s16 x, s16 y, u16 color, u16 align);

extern void Menu_DrawListPageIndicator(u16 count, u16 scrollOffset, s32 x, s32 y, u32 arg4);
extern void Menu_DrawPageIndicator(u16 count, u16 scrollOffset, s32 x, s32 y);
extern void Menu_DrawIconSpritePrio2(s32 spriteId, s32 x, s16 y);
extern void Menu_DrawSaveSlotCard(const SaveSlotSummary *slot, u16 slotIdx, s16 x, s16 y, u32 isSelected);
extern void Menu_DrawShopMoneyAndCartTotal(void);
extern void Menu_DrawMainPartyHpMpGrid(void);
extern void Menu_DrawMainPartyEquipDiffCards(void);
extern void Menu_DrawPartyStatBoostMainCards(void);
extern void Menu_DrawPartyHpMpMainCards(void);

void Menu_DrawMainItemList(MenuStateDesc *desc);
void Menu_DrawItemDetailAndAction(MenuStateDesc *desc);
void Menu_DrawSaveSlotCards(MenuStateDesc *desc, const SaveHeaderBlock *hdr);
void Menu_DrawSaveModeStatusPrompt(void);
void Menu_DrawSaveConfirmDialog(MenuStateDesc *desc);
void Menu_DrawSaveSelectPrompt(MenuStateDesc *desc);
void Menu_DrawSaveResultMessage(MenuStateDesc *desc);
void Menu_DrawSaveSlotOverwriteView(MenuStateDesc *desc);
void Menu_DrawShopSellItemList(MenuStateDesc *desc);
void Menu_DrawShopSellTabSelect(MenuStateDesc *desc);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_DrawShopSellTabSelect(MenuStateDesc *desc) {
    s32 sel;

    Menu_DrawIconSprite(0x40, 0, 0x10, 8, 0);
    sel = desc->unk_04;
    if (sel != -1) {
        const MenuPoint16 *pos = &data_ov001_021c53b0[sel];

        switch (sel) {
        case 4:
            Menu_DrawIconSprite(0x32, 0, pos->x, pos->y, 0);
            break;
        case 5:
            Menu_DrawIconSprite(0x34, 0, pos->x, pos->y, 0);
            break;
        default:
            Menu_DrawIconSprite((u16)(sel + 0x2E), 0, pos->x, pos->y, 0);
            break;
        }
    }
    Menu_DrawShopMoneyAndCartTotal();
    Menu_DrawIconSprite(0x33, 0, 8, 0x18, 0);
}

void Menu_DrawShopSellItemList(MenuStateDesc *desc) {
    u32 listIdx;
    s32 selTab;
    s32 sel;
    u16 visCount;
    MenuItemListEntry *entry;
    u16 i;

    if (data_ov001_021eda58.unk_D4 != -1 && ShopCart_GetTotalQty() != 0) {
        const u16 *s0 = MenuMsg_GetStringPtr(0x2E);
        const u16 *s1 = MenuMsg_GetStringPtr(0x2F);
        MenuText_QueueRangeSub(s0, s1, 0x10, 0xA, 0xD, 1);
    } else {
        Menu_DrawIconSprite(0x40, 0, 0x10, 8, 0);
    }

    selTab = data_ov001_021e5bac.unk_04;
    if (selTab != -1) {
        const MenuPoint16 *pos = &data_ov001_021c53b0[selTab];

        if (selTab == 4) {
            Menu_DrawIconSprite(0x32, 0, pos->x, pos->y, 0);
        } else {
            Menu_DrawIconSprite((u16)(selTab + 0x2E), 0, pos->x, pos->y, 0);
        }
    }

    if (data_ov001_021eda58.state == 0x20) {
        listIdx = 5;
    } else {
        listIdx = (u16)(data_ov001_021eda58.state - 0x1C);
    }

    sel = desc->unk_04;
    if (sel != -1) {
        const MenuPoint16 *pos = &data_ov001_021c53c8[sel];

        switch (sel) {
        case 0:
            Menu_DrawIconSprite(0x2C, 0, pos->x, pos->y, 0);
            break;
        case 1:
            if (data_ov001_021eda58.unk_D4 == -1 && ShopCart_GetTotalQty() == 0) {
                Menu_DrawIconSprite(0x34, 0, 8, pos->y, 0);
            } else {
                Menu_DrawIconSprite(0x2D, 0, pos->x, pos->y, 0);
            }
            break;
        case 2:
            Menu_DrawIconSprite(0x26, 0, pos->x, pos->y, 0);
            break;
        case 3:
            Menu_DrawIconSprite(0x28, 0, pos->x, pos->y, 0);
            break;
        }
    }

    if (data_ov001_021eda58.unk_D4 != -1) {
        u16 itemId;
        s32 cartQty;
        u32 invQty;

        Menu_DrawIconSpritePrio2(0x23, 0x18,
                            (s16)(data_ov001_021eda58.unk_D4 * data_ov001_02209758.lineHeight + 0x62));
        itemId = (u16)data_ov001_021e5c6c[listIdx][desc->unk_08 + data_ov001_021eda58.unk_D4].itemId;
        cartQty = ShopCart_GetItemQty(itemId);
        invQty = g_Inventory[itemId];
        if (invQty >= 99) {
            invQty = 99;
        }
        if (cartQty < (s32)invQty) {
            u16 spriteId = (u16)((desc->unk_04 == 4) ? 0x36 : 0x35);
            Menu_DrawIconSprite(spriteId, (u16)data_0218e0c8.unk_14, 0xE0,
                                (s16)(data_ov001_021eda58.unk_D4 * data_ov001_02209758.lineHeight + 0x52),
                                0);
        }
        if (cartQty != 0) {
            u16 spriteId = (u16)((desc->unk_04 == 5) ? 0x38 : 0x37);
            Menu_DrawIconSprite(spriteId, (u16)data_0218e0c8.unk_14, 0xE0,
                                (s16)(data_ov001_021eda58.unk_D4 * data_ov001_02209758.lineHeight + 0x72),
                                0);
        }
        if (ShopCart_GetTotalQty() != 0) {
            Menu_DrawIconSprite(0x3A, 0, 8, 0x18, 0);
        }
        Menu_DrawIconSprite(0x3B, 0, 0x50, 0x18, 0);
    } else if (desc->unk_04 >= 6) {
        Menu_DrawIconSpritePrio2(0x23, 0x18,
                            (s16)((desc->unk_04 - 6) * data_ov001_02209758.lineHeight + 0x62));
        if (ShopCart_GetTotalQty() != 0) {
            Menu_DrawIconSprite(0x3A, 0, 8, 0x18, 0);
        }
        Menu_DrawIconSprite(0x3B, 0, 0x50, 0x18, 0);
    } else {
        if (ShopCart_GetTotalQty() == 0) {
            Menu_DrawIconSprite(0x33, 0, 8, 0x18, 0);
        } else {
            Menu_DrawIconSprite(0x3A, 0, 8, 0x18, 0);
            Menu_DrawIconSprite(0x3B, 0, 0x50, 0x18, 0);
        }
    }

    visCount = Menu_ClampAddU16(desc->unk_08, desc->unk_02, 4);
    entry = &data_ov001_021e5c6c[listIdx][desc->unk_08];
    Menu_DrawSubBg2WindowGrid(8, 0x62, 0xE, 4, visCount, 0);

    i = 0;
    if (visCount != 0) {
        do {
            s32 cartQty;

            Item_DrawIcon((u16)entry->itemId, 8,
                          (s16)(i * data_ov001_02209758.lineHeight + 0x62));
            Menu_DrawNumber(data_0204a300[entry->itemId].sellPrice, 0x88,
                            (u16)(i * data_ov001_02209758.lineHeight + 0x60), 6, 1, 0xC0, 0);
            Menu_DrawLabel16(data_ov001_021c5790, 0xB8,
                             (u16)(i * data_ov001_02209758.lineHeight + 0x60));
            Menu_DrawNumber(entry->qty, 0xC8,
                            (u16)(i * data_ov001_02209758.lineHeight + 0x60), 2, 1, 0xC0, 0);
            cartQty = ShopCart_GetItemQty((u16)entry->itemId);
            if (cartQty != 0) {
                Menu_DrawNumber(cartQty, 0xE0,
                                (u16)(i * data_ov001_02209758.lineHeight + 0x60), 2, 1, 0xC0, 0);
            } else if (data_ov001_021eda58.unk_D4 == i) {
                Menu_DrawNumber(0, 0xE0,
                                (u16)(i * data_ov001_02209758.lineHeight + 0x60), 2, 1, 0xC0, 0);
            }
            i++;
            entry++;
        } while (i < visCount);
    }

    Menu_DrawShopMoneyAndCartTotal();
    if (desc->unk_02 == 0) {
        const u16 *s0 = MenuMsg_GetStringPtr(6);
        const u16 *s1 = MenuMsg_GetStringPtr(7);
        s16 w = GlyphStr_MeasureLineWidth(s0, s1);
        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x80, 0xD, 1);
    } else {
        Menu_DrawListPageIndicator(data_ov001_021edb38[listIdx], desc->unk_08, 0, 0x20, 0);
    }

    data_ov001_021dc158.bgHofs[0] = 0;
    data_ov001_021dc158.bgVofs[0] = 0;
    data_ov001_021dc158.bgHofs[1] = 0;
    data_ov001_021dc158.bgVofs[1] = 0xFFFC;
}

void Menu_DrawSaveSlotOverwriteView(MenuStateDesc *desc) {
    if (data_0218e0c8.flags24.bit5 != 0) {
        Menu_DrawSaveSlotCards(desc, &data_ov001_0223329c);
    } else {
        Menu_DrawSaveSlotCards(desc, &g_SaveSlotHeaders);
    }

    if (!data_ov001_021ed158.flagsA24.bit14 && !data_ov001_021ed158.flags2A4.bit0 &&
        !data_ov001_02233258.flags24.bit0 && !data_ov001_02233258.flags24.bit1) {
        const u16 *s0 = MenuMsg_GetStringPtr(0x42);
        const u16 *s1 = MenuMsg_GetStringPtr(0x43);
        s16 w = GlyphStr_MeasureLineWidth(s0, s1);

        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x94, 0xD, 1);
    } else if (data_ov001_021edb58.unk_22 != 0 && !data_ov001_021ed158.flags2A4.bit0) {
        const u16 *s0 = MenuMsg_GetStringPtr(0x3E);
        const u16 *s1 = MenuMsg_GetStringPtr(0x3F);
        s32 w = GlyphStr_MeasureLineWidth(s0, s1);

        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x94, 0xD, 1);
        data_ov001_021edb58.unk_22--;
    }
}

void Menu_DrawSaveResultMessage(MenuStateDesc *desc) {
    Menu_DrawSaveSlotCards(desc, &g_SaveSlotHeaders);
    if (data_ov001_021edb58.unk_22 != 0 && !data_ov001_021ed158.flags2A4.bit0) {
        const u16 *s0 = MenuMsg_GetStringPtr(0x3E);
        const u16 *s1 = MenuMsg_GetStringPtr(0x3F);
        s32 w = GlyphStr_MeasureLineWidth(s0, s1);

        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x94, 0xD, 1);
        data_ov001_021edb58.unk_22--;
    }
}

void Menu_DrawSaveSelectPrompt(MenuStateDesc *desc) {
    Menu_DrawSaveSlotCards(desc, &g_SaveSlotHeaders);
    if (!data_0218e0c8.flags24.bit0 && !data_ov001_021ed158.flags2A4.bit0) {
        const u16 *s0 = MenuMsg_GetStringPtr(0x43);
        const u16 *s1 = MenuMsg_GetStringPtr(0x44);
        s16 w = GlyphStr_MeasureLineWidth(s0, s1);

        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x94, 0xD, 1);
    }
}

void Menu_DrawSaveConfirmDialog(MenuStateDesc *desc) {
    s16 savedSel;

    if (!data_ov001_021ed158.flags2A4.bit0) {
        s32 sel = desc->unk_04;
        if (sel != -1) {
            const MenuPoint16 *pos = &data_ov001_021c52f0[sel];
            Menu_DrawIconSprite((u16)(sel + 0x56), 0, pos->x, pos->y, 0);
        }
        if (data_0218e0c8.flags24.bit1) {
            const u16 *s0;
            const u16 *s1;

            data_ov001_02209758.flags |= 0x20;
            s0 = MenuMsg_GetStringPtr(data_ov001_021ed358.unk_9E);
            s1 = MenuMsg_GetStringPtr((u16)(data_ov001_021ed358.unk_9E + 1));
            GlyphStr_MeasureLineWidth(s0, s1);
            if (data_ov001_021ed358.unk_9E == 0x4D) {
                MenuText_QueueRangeSub(s0, s1, 0x30, 0x88, 0xA, 1);
            } else {
                MenuText_QueueRangeSub(s0, s1, 0x30, 0x88, 0xD, 1);
            }
        }
    }

    savedSel = desc->unk_04;
    desc->unk_04 = -1;
    Menu_DrawSaveSlotCards(desc, &g_SaveSlotHeaders);
    desc->unk_04 = savedSel;
}

void Menu_DrawSaveModeStatusPrompt(void) {
    u16 mode = data_02072f00;

    if (mode == 0xA && data_0218e0c8.flags24.bit3 && !data_ov001_021ed158.flags2A4.bit0) {
        const u16 *s0 = MenuMsg_GetStringPtr(0x3C);
        const u16 *s1 = MenuMsg_GetStringPtr(0x3D);
        s16 w = GlyphStr_MeasureLineWidth(s0, s1);

        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x8C, 0xD, 1);
        s0 = MenuMsg_GetStringPtr(0x3D);
        s1 = MenuMsg_GetStringPtr(0x3E);
        w = GlyphStr_MeasureLineWidth(s0, s1);
        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x9C, 0xD, 1);
        return;
    }

    if (!data_0218e0c8.flags24.bit1) {
        return;
    }

    data_ov001_02209758.flags |= 0x20;
    switch (mode) {
    case 9: {
        const u16 *s0 = MenuMsg_GetStringPtr(0x4E);
        const u16 *s1 = MenuMsg_GetStringPtr(0x4F);
        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (GlyphStr_MeasureLineWidth(s0, s1) >> 1)), 0x8C,
                               0xD, 1);
        break;
    }
    case 0xA: {
        const u16 *s0;
        const u16 *s1;

        if (data_ov001_021ed158.flags2A4.bit0) {
            return;
        }
        s0 = MenuMsg_GetStringPtr(0x4F);
        s1 = MenuMsg_GetStringPtr(0x50);
        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (GlyphStr_MeasureLineWidth(s0, s1) >> 1)), 0x8C,
                               0xD, 1);
        break;
    }
    case 0xB: {
        const u16 *s0 = MenuMsg_GetStringPtr(0x50);
        const u16 *s1 = MenuMsg_GetStringPtr(0x51);
        s16 w = GlyphStr_MeasureLineWidth(s0, s1);
        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x8C, 0xD, 1);
        break;
    }
    }
}

void Menu_DrawSaveSlotCards(MenuStateDesc *desc, const SaveHeaderBlock *hdr) {
    const u16 *s0;
    const u16 *s1;
    const SaveSlotSummary *slot;
    u16 i;

    if (!data_0218e0c8.flags24.bit0 && !data_0218e0c8.flags4.bit1 &&
        !data_ov001_021ed158.flags2A4.bit0 && desc->scrollOffset != 0x24) {
        s32 sel = desc->unk_04;
        if (sel != -1) {
            const MenuPoint16 *pos = &data_ov001_021c53e0[sel];
            if (sel == 3) {
                Menu_DrawIconSprite(1, 0, pos->x, pos->y, 0);
            }
        }
        if (desc->unk_08 == 0) {
            Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
        }
    }

    s0 = MenuMsg_GetStringPtr(0x2F);
    s1 = MenuMsg_GetStringPtr(0x30);
    slot = hdr->slots;
    i = 0;
    do {
        if (slot->slotFlags.bits.isValid) {
            Menu_DrawSaveSlotCard(slot, i, (s16)(i * 0x50), 0, (desc->unk_04 == i) ? 1 : 0);
        } else {
            MenuText_QueueRangeSub(s0, s1, (u16)(i * 0x50 + 0x18), 0x11, 0xD, 1);
            Menu_DrawIconSprite(0x58, 0, (s16)(i * 0x50 + 0x28), 0x40, 0);
        }
        i++;
        slot++;
    } while (i <= 2);

    if (data_ov001_021eda58.state == 0x24) {
        if (data_ov001_021ed158.flags2A4.bit0 && data_ov001_021ed358.unk_98 == 6) {
            Menu_DrawIconSprite(0x59, 0, 0x80, 0xA8, 0);
            Menu_DrawIconSprite(0x59, 0, 0xB0, 0xA8, 0);
        }
    } else if (data_ov001_021ed158.flags2A4.bit0) {
        if (data_ov001_021ed358.unk_98 == 0 || data_ov001_021ed358.unk_98 == 6) {
            Menu_DrawIconSprite(0x59, 0, 0x80, 0xA8, 0);
            Menu_DrawIconSprite(0x59, 0, 0xB0, 0xA8, 0);
        }
    } else {
        Menu_DrawIconSprite(0x59, 0, 0x80, 0xA8, 0);
        Menu_DrawIconSprite(0x59, 0, 0xB0, 0xA8, 0);
    }
}

void Menu_DrawItemDetailAndAction(MenuStateDesc *desc) {
    s32 sel = desc->unk_04;

    if (sel != -1) {
        const MenuPoint16 *pos = &data_ov001_021c5430[sel];

        if (sel == 0) {
            Menu_DrawIconSprite(1, 0, pos->x, pos->y, 0);
        } else {
            Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
            Menu_DrawIconSprite(2, 0, pos->x, pos->y, 0);
        }
    } else {
        Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
    }

    switch (data_0204a304[data_ov001_021ed358.itemId].val) {
    case 1:
    case 2:
        Menu_DrawPartyHpMpMainCards();
        break;
    case 5:
        Menu_DrawPartyStatBoostMainCards();
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        Menu_DrawMainPartyEquipDiffCards();
        break;
    case 13:
        Menu_DrawMainPartyHpMpGrid();
        break;
    }
}

void Menu_DrawMainItemList(MenuStateDesc *desc) {
    s32 sel;
    u16 tab;
    u16 spriteId;
    u16 visCount;
    MenuItemListEntry *entry;
    u16 i;

    data_ov001_02209758.flags |= 0x40;
    sel = desc->unk_04;
    if (sel != -1) {
        const MenuPoint16 *pos = &data_ov001_021c5570[sel];

        switch (sel) {
        case 0:
            Menu_DrawIconSprite(1, 0, pos->x, pos->y, 0);
            break;
        case 1:
            Menu_DrawIconSprite(5, 0, pos->x, pos->y, 0);
            break;
        case 2:
            Menu_DrawIconSprite(7, 0, pos->x, pos->y, 0);
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            Menu_DrawIconSprite((u16)(sel + 0x32), 0, pos->x, pos->y, 0);
            break;
        }
    }

    tab = data_ov001_021edb58.unk_20;
    {
        const MenuPoint16 *pos = &data_ov001_021c5570[tab + 3];
        Menu_DrawIconSprite((u16)(tab + 0x35), 0, pos->x, pos->y, 0);
    }

    if (data_ov001_021eda58.unk_D4 != -1) {
        u16 itemId;

        Menu_DrawIconSpritePrio2(0x2C, 0x80,
                            (s16)(data_ov001_021eda58.unk_D4 * data_ov001_02209758.lineHeight + 8));
        itemId = (u16)data_ov001_021e8c6c[desc->unk_08 + data_ov001_021eda58.unk_D4].itemId;
        if (data_0218e0c8.flags24.bit3 || data_ov001_021ed158.flagsA24.bit8) {
            u16 elem = (u16)data_0204a308[itemId].val;
            if (elem != 7) {
                const u16 *s0 = MenuMsg_GetStringPtr((u16)(elem + 7));
                const u16 *s1 = MenuMsg_GetStringPtr((u16)(elem + 8));
                MenuText_QueueFormattedSub(s0, s1, 0x18, 0x88, 0xA, 1);
            }
        } else {
            const u16 *s0;
            const u16 *s1;
            if (itemId == 0) {
                s0 = MenuMsg_GetStringPtr(5);
                s1 = MenuMsg_GetStringPtr(6);
            } else {
                s0 = NameTable_GetStringPtr(0xE, itemId);
                s1 = NameTable_GetStringPtr(0xE, (u16)(itemId + 1));
            }
            MenuText_QueueFormattedSub(s0, s1, 0xA, 0x88, 0xD, 1);
        }
    }

    spriteId = (u16)(((data_ov001_021ed358.unk_8C - 1) << 1) + 0x1A);
    visCount = Menu_ClampAddU16(desc->unk_08, desc->unk_02, 6);
    entry = &data_ov001_021e8c6c[desc->unk_08];
    Menu_DrawSubBg2RowSlots(0x80, 8, 0xC, 6, visCount);

    i = 0;
    if (visCount != 0) {
        do {
            if (entry->itemId != 0) {
                if (i == data_ov001_021eda58.unk_D4) {
                    Menu_DrawIconSprite((u16)(spriteId + 1), 0, 0x70,
                                        (s16)(i * data_ov001_02209758.lineHeight + 8), 0);
                } else {
                    Menu_DrawIconSprite(spriteId, 0, 0x70,
                                        (s16)(i * data_ov001_02209758.lineHeight + 8), 0);
                }
                Menu_DrawNumber(entry->qty, 0xE8,
                                (u16)(i * data_ov001_02209758.lineHeight + 8), 2, 1, 0xC0, 0);
                if (data_ov001_02233258.flags24.bit0) {
                    const u16 *s0 = NameTable_GetStringPtr(8, (u16)entry->itemId);
                    const u16 *s1 = NameTable_GetStringPtr(8, (u16)(entry->itemId + 1));
                    MenuText_QueueRangeSub(s0, s1, 0x82,
                                           (u16)(i * data_ov001_02209758.lineHeight + 0xA), 0xD, 1);
                }
            }
            i++;
            entry++;
        } while (i < visCount);
    }

    Menu_DrawPageIndicator(data_ov001_021eda58.shopItemCount, desc->unk_08, 0, 0);
    Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
    data_ov001_021dc158.bgHofs[0] = 0;
    data_ov001_021dc158.bgVofs[0] = 0xFFFE;
    data_ov001_021dc158.bgHofs[1] = 2;
    data_ov001_021dc158.bgVofs[1] = 0xFFFE;
}

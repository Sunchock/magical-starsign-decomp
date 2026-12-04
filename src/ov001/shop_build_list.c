#include "game_state.h"
#include "item.h"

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

typedef struct ShopMoneyState {
    u8 unk_00[0x89C];
    u32 money;
} ShopMoneyState;

typedef struct ShopTableEntry {
    u16 items[0x1E];
} ShopTableEntry;

extern ShopTableEntry data_ov001_021c64c8[];
extern ShopMoneyState data_ov001_021e5158;
extern ShopListEntry data_ov001_021e9da8[];
extern ShopListHeader data_ov001_021edb58;

void Shop_BuildItemList(s32 shopId) {
    const u16 *shopItems;
    ShopListEntry *dst;
    u16 i;

    Mem_Zero(data_ov001_021e9da8, 0x78);
    dst = data_ov001_021e9da8;
    shopItems = data_ov001_021c64c8[shopId].items;
    data_ov001_021edb58.count = 0;

    for (i = 0; i < 0x1E; i++) {
        u16 itemId = shopItems[i];
        u32 price;
        u16 qty;

        if (itemId == 0) {
            return;
        }
        price = data_0204a300[itemId].buyPrice;
        dst->itemId = itemId;
        qty = g_GameState.inventory[itemId];
        if (qty >= 99) {
            qty = 99;
        }
        dst->qty = qty;
        dst->type = data_0204a300[itemId].type;
        if (data_ov001_021e5158.money >= price) {
            dst->canAfford = 1;
        } else {
            dst->canAfford = 0;
        }
        data_ov001_021edb58.count++;
        dst++;
    }
}

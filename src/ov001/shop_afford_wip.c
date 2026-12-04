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

extern ShopMoneyState data_ov001_021e5158;
extern ShopListEntry data_ov001_021e9da8[];
extern ShopListHeader data_ov001_021edb58;

extern u32 ShopCart_GetTotalPrice(s32 isBuy);
extern s32 ShopCart_GetItemQty(u16 itemId);

void Shop_UpdateAffordability(void) {
    u32 cartTotal = ShopCart_GetTotalPrice(1);
    u16 i;

    for (i = 0; i < data_ov001_021edb58.count; i++) {
        ShopListEntry *entry = &data_ov001_021e9da8[i];
        u16 itemId = (u16)entry->itemId;
        u32 price = data_0204a300[itemId].buyPrice;

        entry->canAfford = 1;
        if (data_ov001_021e5158.money < cartTotal) {
            entry->canAfford = 0;
        } else if (data_ov001_021e5158.money - cartTotal < price) {
            entry->canAfford = 0;
        }
        if (ShopCart_GetItemQty(itemId) != 0) {
            entry->canAfford = 1;
        }
    }
}

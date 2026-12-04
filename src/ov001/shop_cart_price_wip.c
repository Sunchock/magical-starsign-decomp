#include "shop_cart.h"

s32 ShopCart_GetTotalPrice(s32 isBuy) {
    s32 total;
    u16 i;
    ShopCartEntry *entry;
    s32 price;

    if (data_ov001_021edb58.count == 0) {
        return 0;
    }

    total = 0;
    for (i = 0, entry = data_ov001_021e9e20; i < data_ov001_021edb58.count; i++, entry++) {
        if (entry->itemId != 0) {
            price = isBuy ? data_0204a300[entry->itemId].buyPrice
                          : data_0204a300[entry->itemId].sellPrice;
            total += entry->qty * price;
        }
    }

    if ((u32)total >= 999999) {
        total = 999999;
    }
    return total;
}

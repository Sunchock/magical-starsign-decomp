#ifndef SHOP_CART_H
#define SHOP_CART_H

#include "types.h"

typedef struct ShopCartEntry {
    u16 itemId;
    u16 qty;
} ShopCartEntry;

typedef struct ShopCartState {
    u8 unk_00[0x1E];
    u16 count;
} ShopCartState;

typedef struct ItemPriceEntry {
    u8 unk_00[0x38];
    s32 buyPrice;
    s32 sellPrice;
    u8 unk_40[8];
} ItemPriceEntry;

extern ItemPriceEntry data_0204a300[];
extern ShopCartEntry data_ov001_021e9e20[512];
extern ShopCartState data_ov001_021edb58;

#endif /* SHOP_CART_H */

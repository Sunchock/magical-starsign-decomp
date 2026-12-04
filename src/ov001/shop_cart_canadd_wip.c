#include "game_state.h"
#include "shop_cart.h"

typedef struct ItemBuyPriceStride {
    s32 buyPrice;
    u8 pad[0x44];
} ItemBuyPriceStride;

extern u16 g_Inventory[INVENTORY_MAX_ITEMS];
extern ItemBuyPriceStride data_0204a338[];

extern s32 ShopCart_GetItemQty(u32 itemId);
extern s32 ShopCart_GetTotalPrice(s32 isBuy);

s32 ShopCart_CanAddToCart(s32 itemId, s32 qty, s32 isBuy) {
    u32 cartQty;
    u32 invQty;
    s32 totalPrice;

    cartQty = ShopCart_GetItemQty(itemId);
    if (cartQty >= 99) {
        return 0;
    }

    if (isBuy != 0) {
        invQty = g_Inventory[itemId];
        if (invQty >= 99) {
            invQty = 99;
        }
        if ((u32)(qty + (cartQty + invQty)) > 99) {
            return 0;
        }
        totalPrice = ShopCart_GetTotalPrice(1);
        totalPrice += data_0204a338[itemId].buyPrice * qty;
        return g_GameState.money >= (u32)totalPrice;
    }

    invQty = g_Inventory[itemId];
    if (invQty >= 99) {
        invQty = 99;
    }
    return cartQty + qty <= invQty;
}

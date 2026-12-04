#include "shop_cart.h"

extern void Mem_Zero(void *dst, u32 size);
extern void Mem_Copy(const void *src, void *dst, u32 size);

void ShopCart_AddItem(u32 itemId, u16 qty) {
    ShopCartEntry *entry;
    u16 i;

    if (itemId == 0) {
        return;
    }

    for (i = 0, entry = data_ov001_021e9e20; i < 0x200; i++, entry++) {
        if (entry->itemId == itemId) {
            if (entry->qty < 99) {
                entry->qty += qty;
            }
            return;
        }
        if (entry->itemId == 0) {
            entry->itemId = (u16)itemId;
            entry->qty = qty;
            data_ov001_021edb58.count++;
            return;
        }
    }
}

void ShopCart_Compact(void);

void ShopCart_RemoveItem(u32 itemId, u32 qty) {
    ShopCartEntry *entry;
    u16 i;

    if (itemId == 0) {
        return;
    }

    for (i = 0, entry = data_ov001_021e9e20; i < 0x200; i++, entry++) {
        if (entry->itemId == itemId) {
            if (entry->qty > qty) {
                entry->qty -= qty;
            } else {
                entry->itemId = 0;
                entry->qty = 0;
                ShopCart_Compact();
            }
            return;
        }
    }
}

void ShopCart_Compact(void) {
    u8 tmp[0x800];
    ShopCartEntry *entry;
    u16 i;

    Mem_Zero(tmp, 0x800);
    data_ov001_021edb58.count = 0;

    for (i = 0, entry = data_ov001_021e9e20; i < 0x200; i++, entry++) {
        if (entry->itemId != 0) {
            Mem_Copy(entry, tmp + data_ov001_021edb58.count * 4, 4);
            data_ov001_021edb58.count++;
        }
    }
    Mem_Copy(tmp, data_ov001_021e9e20, 0x800);
}

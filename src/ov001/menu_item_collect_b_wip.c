#include "menu_item_collect.h"

void ItemCat_CollectType5(MenuItemListEntry *dst, u16 *outCount) {
    u16 i;

    for (i = 1; i < INVENTORY_MAX_ITEMS; i++) {
        u32 qty = Menu_GetCappedItemQty(i);
        if (qty != 0) {
            u16 type = (u16)data_0204a300[i].type;
            switch (type) {
            case 5:
                PUSH_COLLECTED_ITEM(dst, outCount, i, qty, type);
                break;
            }
        }
    }
}

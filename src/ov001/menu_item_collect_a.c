#include "menu_item_collect.h"

/* Reverse emission order for mwccarm 1.2/sp4 */

void ItemCat_CollectTypeB(MenuItemListEntry *dst, u16 *outCount) {
    u16 i;

    for (i = 1; i < INVENTORY_MAX_ITEMS; i++) {
        u32 qty = Menu_GetCappedItemQty(i);
        if (qty != 0) {
            u16 type = (u16)data_0204a300[i].type;
            switch (type) {
            case 0xB:
                PUSH_COLLECTED_ITEM(dst, outCount, i, qty, type);
                break;
            }
        }
    }
}

void ItemCat_CollectKeyItems(MenuItemListEntry *dst, u16 *outCount) {
    u16 i;

    for (i = 1; i < INVENTORY_MAX_ITEMS; i++) {
        u32 qty = Menu_GetCappedItemQty(i);
        if (qty != 0) {
            u16 type = (u16)data_0204a300[i].type;
            switch (type) {
            case 0xD:
                PUSH_COLLECTED_ITEM(dst, outCount, i, qty, type);
                break;
            }
        }
    }
}

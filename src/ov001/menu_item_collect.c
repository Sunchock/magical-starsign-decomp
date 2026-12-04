#include "menu_item_collect.h"

/* Reverse emission order for mwccarm 1.2/sp4 */

void ItemCat_CollectEquipment(MenuItemListEntry *dst, u16 *outCount) {
    u16 i;

    for (i = 1; i < INVENTORY_MAX_ITEMS; i++) {
        u32 qty = Menu_GetCappedItemQty(i);
        if (qty != 0) {
            u16 type = (u16)data_0204a300[i].type;
            switch (type) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                break;
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
                PUSH_COLLECTED_ITEM(dst, outCount, i, qty, type);
                break;
            }
        }
    }
}

void ItemCat_CollectConsumables(MenuItemListEntry *dst, u16 *outCount) {
    u16 i;

    for (i = 1; i < INVENTORY_MAX_ITEMS; i++) {
        u32 qty = Menu_GetCappedItemQty(i);
        if (qty != 0) {
            u16 type = (u16)data_0204a300[i].type;
            switch (type) {
            case 0:
            case 3:
            case 4:
            case 0xC:
                PUSH_COLLECTED_ITEM(dst, outCount, i, qty, type);
                break;
            }
        }
    }
}

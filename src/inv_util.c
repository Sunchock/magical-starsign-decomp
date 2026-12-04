#include "types.h"

extern u16 data_02074378[];

/* Reverse emission order for mwccarm 1.2/sp4 */

void Inventory_AddItemCapped(s32 itemId, s32 delta) {
    if (delta + data_02074378[itemId] < 99) {
        data_02074378[itemId] += delta;
    } else {
        data_02074378[itemId] = 99;
    }
}

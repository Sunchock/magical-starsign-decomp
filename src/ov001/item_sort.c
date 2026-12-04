#include "types.h"

typedef struct ItemSortData {
    u8 unk_00[0x20];
    s32 stat20;
    s32 stat24;
    s32 stat28;
    s32 stat2C;
    s32 stat30;
    s8 byte34;
    u8 unk_35[0x13];
} ItemSortData;

typedef struct MenuItemListEntry {
    u32 itemId  : 10;
    u32 slot    : 10;
    u32 qty     : 5;
    u32 isCancel: 1;
    u32 unk_1A  : 6;
} MenuItemListEntry;

typedef struct MenuListNavState {
    u8 unk_00[0xEC];
    u16 count;
} MenuListNavState;

typedef void (*ItemSortFunc)(MenuItemListEntry *list, u32 count);

extern ItemSortData data_0204a300[];
extern ItemSortFunc data_ov001_021c7e38[7];
extern MenuItemListEntry data_ov001_021e8c6c[];
extern MenuListNavState data_ov001_021eda58;

#define DEFINE_ITEM_SORT(name, field)                                                       \
    void name(MenuItemListEntry *list, u32 count) {                                         \
        MenuItemListEntry tmp;                                                              \
        u16 i;                                                                              \
        u16 j;                                                                              \
                                                                                            \
        for (i = 1; i < count; i++) {                                                       \
            for (j = i; j >= 1 && data_0204a300[list[j - 1].itemId].field <                 \
                                  data_0204a300[list[j].itemId].field; j--) {               \
                tmp = list[j];                                                              \
                list[j] = list[j - 1];                                                      \
                list[j - 1] = tmp;                                                          \
            }                                                                               \
        }                                                                                   \
    }

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_SortItemList(u32 sortType, s32 appendCancel) {
    if (sortType < 7) {
        data_ov001_021c7e38[sortType](data_ov001_021e8c6c, data_ov001_021eda58.count);
    }
    if (appendCancel != 0) {
        MenuItemListEntry *entry = &data_ov001_021e8c6c[data_ov001_021eda58.count];
        entry->itemId = 0;
        entry->slot = 1;
        entry->qty = 0;
        entry->isCancel = 1;
        data_ov001_021eda58.count++;
    }
}

DEFINE_ITEM_SORT(ItemSort_ByByte34, byte34)
DEFINE_ITEM_SORT(ItemSort_ByStat20, stat20)
DEFINE_ITEM_SORT(ItemSort_ByStat28, stat28)
DEFINE_ITEM_SORT(ItemSort_ByStat24, stat24)
DEFINE_ITEM_SORT(ItemSort_ByStat2C, stat2C)
DEFINE_ITEM_SORT(ItemSort_ByStat30, stat30)

void ItemSort_None(MenuItemListEntry *list, u32 count) {
    (void)list;
    (void)count;
}

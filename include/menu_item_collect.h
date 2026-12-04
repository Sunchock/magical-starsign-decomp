#ifndef MENU_ITEM_COLLECT_H
#define MENU_ITEM_COLLECT_H

#include "game_state.h"

typedef struct ItemCatInfo {
    u8 unk_00[4];
    u32 type;
    u32 element;
    u8 unk_0C[8];
    s32 hasElementReq;
    u8 unk_18[0x30];
} ItemCatInfo;

typedef struct MenuItemListEntry {
    u32 itemId  : 10;
    u32 qty     : 10;
    u32 itemType: 5;
    u32 isValid : 1;
    u32 canEquip: 1;
    u32 unk_1B  : 5;
} MenuItemListEntry;

extern ItemCatInfo data_0204a300[];

static inline u16 Menu_GetCappedItemQty(u16 itemId) {
    u32 qty = g_GameState.inventory[itemId];
    if (qty >= 99) {
        qty = 99;
    }
    return (u16)qty;
}

#define PUSH_COLLECTED_ITEM(dst, outCount, i, qtyVal, typeVal) \
    do {                                                       \
        (dst)->itemId = (i);                                   \
        (dst)->qty = (qtyVal);                                 \
        (dst)->itemType = (typeVal);                           \
        (dst)->isValid = 1;                                    \
        (*(outCount))++;                                       \
        (dst)++;                                               \
    } while (0)

#endif /* MENU_ITEM_COLLECT_H */

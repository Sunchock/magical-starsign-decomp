#include "game_state.h"
#include "shop_cart.h"

typedef struct CoreStatStruct {
    u8 unk_00[0x0C];
    s16 stat0;
    u16 unk_0E;
    s16 stat1;
    u16 unk_12;
    s16 stat2;
    u16 unk_16;
    s16 stat3;
    u16 unk_1A;
    s16 stat4;
    u16 unk_1E;
    s16 stat5;
} CoreStatStruct;

extern void Mem_Zero(void *dst, u32 size);
extern void Inventory_AddItem(s32 itemId, s32 amount);
extern void Inventory_RemoveItem(s32 itemId, u32 amount);
extern void Money_Add(s32 amount);
extern void Money_Subtract(u32 amount);

s32 Char_GetCoreStat(const CoreStatStruct *ch, s32 statIdx) {
    switch (statIdx) {
    case 0:
        return ch->stat0;
    case 1:
        return ch->stat1;
    case 2:
        return ch->stat2;
    case 3:
        return ch->stat3;
    case 4:
        return ch->stat4;
    case 5:
        return ch->stat5;
    default:
        return 0;
    }
}

void ShopCart_Clear(void) {
    data_ov001_021edb58.count = 0;
    Mem_Zero(data_ov001_021e9e20, 0x800);
}

void ShopCart_CommitBuy(void) {
    ShopCartEntry *entry;
    u16 i;

    for (i = 0, entry = data_ov001_021e9e20; i < data_ov001_021edb58.count; i++, entry++) {
        if (entry->itemId == 0) {
            continue;
        }
        Inventory_AddItem(entry->itemId, entry->qty);
        {
            u32 price = data_0204a300[entry->itemId].buyPrice;
            Money_Subtract(price * entry->qty);
        }
        switch (entry->itemId) {
        case 0x44:
        case 0x45:
        case 0x46:
            StoryFlag_Set(0x468, 1);
            break;
        case 0x4A:
        case 0x4B:
            StoryFlag_Set(0x469, 1);
            break;
        }
    }
}

void ShopCart_CommitSale(void) {
    ShopCartEntry *entry;
    u16 i;

    for (i = 0, entry = data_ov001_021e9e20; i < data_ov001_021edb58.count; i++, entry++) {
        if (entry->itemId != 0) {
            u32 price;
            Inventory_RemoveItem(entry->itemId, entry->qty);
            price = data_0204a300[entry->itemId].sellPrice;
            Money_Add(price * entry->qty);
        }
    }
}

s32 ShopCart_GetItemQty(u32 itemId) {
    ShopCartEntry *entry;
    u16 i;

    if (itemId == 0) {
        return 0;
    }
    if (data_ov001_021edb58.count == 0) {
        return 0;
    }

    entry = data_ov001_021e9e20;
    for (i = 0; i < data_ov001_021edb58.count; i++, entry++) {
        if (entry->itemId == itemId) {
            return entry->qty;
        }
    }
    return 0;
}

u16 ShopCart_GetTotalQty(void) {
    u16 i;
    u16 total;
    ShopCartEntry *entry;

    if (data_ov001_021edb58.count == 0) {
        return 0;
    }

    total = 0;
    entry = data_ov001_021e9e20;
    for (i = 0; i < data_ov001_021edb58.count; i++, entry++) {
        total += entry->qty;
    }
    return total;
}

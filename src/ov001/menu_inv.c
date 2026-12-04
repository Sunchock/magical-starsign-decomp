#include "character.h"
#include "game_state.h"

typedef struct MenuMoneyState {
    u8 unk_00[0x89C];
    u32 money;
} MenuMoneyState;

extern MenuMoneyState data_ov001_021e5158;
extern u16 g_Inventory[INVENTORY_MAX_ITEMS];

void Character_SetElementFromOrb(Character *ch, s32 unused, s32 itemId) {
    u8 element;

    switch (itemId) {
    case 0x32:
        element = 0x24;
        break;
    case 0x33:
        element = 0x25;
        break;
    case 0x34:
        element = 0x26;
        break;
    case 0x35:
        element = 0x27;
        break;
    case 0x36:
        element = 0x28;
        break;
    default:
        return;
    }
    ch->unk_34 = element;
}

s32 Character_CanEquipElementalOrb(const Character *ch, s32 itemId) {
    u8 element;

    if (ch->unk_34 == 0) {
        return 1;
    }

    switch (itemId) {
    case 0x32:
        element = 0x24;
        break;
    case 0x33:
        element = 0x25;
        break;
    case 0x34:
        element = 0x26;
        break;
    case 0x35:
        element = 0x27;
        break;
    case 0x36:
        element = 0x28;
        break;
    default:
        return 0;
    }
    return ch->unk_34 != element;
}

void Inventory_AddItem(s32 itemId, s32 amount) {
    u16 count;

    count = g_Inventory[itemId];
    if (count >= 99) {
        count = 99;
    }
    g_Inventory[itemId] = count;
    if (g_Inventory[itemId] + amount < 99) {
        g_Inventory[itemId] += amount;
    } else {
        g_Inventory[itemId] = 99;
    }
}

void Inventory_RemoveItem(s32 itemId, u32 amount) {
    u16 count;

    count = g_Inventory[itemId];
    if (count >= 99) {
        count = 99;
    }
    g_Inventory[itemId] = count;
    if (g_Inventory[itemId] > amount) {
        g_Inventory[itemId] -= amount;
    } else {
        g_Inventory[itemId] = 0;
    }
}

void Money_Add(s32 amount) {
    u32 next;

    next = data_ov001_021e5158.money + amount;
    if (next < 999999) {
        data_ov001_021e5158.money = next;
    } else {
        data_ov001_021e5158.money = 999999;
    }
    g_GameState.money = data_ov001_021e5158.money;
}

void Money_Subtract(u32 amount) {
    if (data_ov001_021e5158.money > amount) {
        data_ov001_021e5158.money -= amount;
    } else {
        data_ov001_021e5158.money = 0;
    }
    g_GameState.money = data_ov001_021e5158.money;
}

u16 Menu_ClampAddU16(s32 cur, s32 max, u16 delta) {
    if (cur + delta > max) {
        delta = (u16)(max - cur);
    }
    return delta;
}

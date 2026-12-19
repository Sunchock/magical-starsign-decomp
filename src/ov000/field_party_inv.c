/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "character.h"
#include "equip_stats.h"
#include "game_state.h"
#include "field_core.h"

extern u16 g_Inventory[];

extern Character *FieldParty_GetCharacter(s32 slot);
extern EquipTargetStats *Party_GetStatsCache(s32 slot);

/* 0x021dadec */
void GameState_AddMoney(s32 delta) {
    u32 total = g_GameState.money + delta;

    if (total > 999999) {
        g_GameState.money = 999999;
    } else {
        g_GameState.money = total;
    }
}

/* 0x021dada8 */
void FieldInventory_AddItem(u32 itemId, s32 delta) {
    s32 total;

    if (itemId >= 0x200) {
        return;
    }
    total = g_Inventory[itemId];
    total += delta;
    if (total < 0) {
        g_Inventory[itemId] = 0;
    } else if (total > 99) {
        g_Inventory[itemId] = 99;
    } else {
        g_Inventory[itemId] += delta;
    }
}

/* 0x021dad24 */
void FieldEvent_GiveItem(void *obj, s32 itemId, u16 count, s32 arg3) {
    u16 cur = g_Inventory[itemId];

    if (cur >= 99) {
        cur = 99;
    }
    if ((s32)cur >= 99) {
        if (arg3 != 0) {
            g_FieldEventState.unk_92 = 0x12;
        } else {
            g_FieldEventState.unk_92 = 0x11;
        }
        *(u16 *)((u8 *)obj + 0x1A) |= 0x100;
        return;
    }
    FieldInventory_AddItem(itemId, count);
    if (count > 1) {
        g_FieldEventState.unk_92 = 0x10;
    } else {
        g_FieldEventState.unk_92 = 0xF;
    }
}

/* 0x021dacc0 */
void FieldEvent_GiveMoney(void *obj, u16 amount) {
    if (g_GameState.money >= 999999) {
        g_FieldEventState.unk_92 = 0x14;
        *(u16 *)((u8 *)obj + 0x1A) |= 0x100;
        return;
    }
    GameState_AddMoney(amount);
    g_FieldEventState.unk_92 = 0x13;
}

/* 0x021dac0c */
void Field_SyncPartyHpMpFromEquip(u16 mode) {
    u16 i;

    for (i = 0; i < g_FieldWarpState.unk_8C; i++) {
        Character *ch = FieldParty_GetCharacter(i);
        EquipTargetStats *stats = Party_GetStatsCache(i);

        if (ch->charId != 0) {
            switch (mode) {
            case 0:
                ch->hpQ4 = stats->hp << 4;
                ch->mpQ4 = stats->mp << 4;
                break;
            case 1:
                ch->hpQ4 = stats->hp << 4;
                break;
            case 2:
                ch->mpQ4 = stats->mp << 4;
                break;
            }
        }
    }
}

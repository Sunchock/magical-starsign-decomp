#include "character.h"

typedef struct EquipTargetStats {
    s32 hp;
    s32 unk_04;
    s16 mp;
} EquipTargetStats;

extern void Menu_EquipItemAndClampStats(Character *ch, EquipTargetStats *stats, s32 slot, u32 itemId);
extern void Inventory_AddItem(s32 itemId, s32 amount);
extern void Inventory_RemoveItem(s32 itemId, u32 amount);

void Menu_SwapEquipmentSlot(Character *ch, EquipTargetStats *stats, s32 slot, u32 newItemId) {
    u16 oldItemId;
    s32 savedHp;
    s32 savedMp;
    s32 targetMp;

    oldItemId = ch->equip[slot];
    if (oldItemId != 0 && oldItemId == newItemId) {
        return;
    }

    savedHp = ch->hpQ4;
    savedMp = ch->mpQ4;
    if (oldItemId != 0) {
        Menu_EquipItemAndClampStats(ch, stats, slot, 0);
    }
    Menu_EquipItemAndClampStats(ch, stats, slot, newItemId);

    if (savedHp > ch->hpQ4) {
        if (savedHp > (stats->hp << 4)) {
            ch->hpQ4 = stats->hp << 4;
        } else {
            ch->hpQ4 = savedHp;
        }
    }

    if (savedMp > ch->mpQ4) {
        targetMp = stats->mp << 4;
        if (savedMp > targetMp) {
            ch->mpQ4 = targetMp;
        } else {
            ch->mpQ4 = savedMp;
        }
    }

    if (oldItemId != 0) {
        Inventory_AddItem(oldItemId, 1);
    }
    if (newItemId != 0) {
        Inventory_RemoveItem(newItemId, 1);
    }
}

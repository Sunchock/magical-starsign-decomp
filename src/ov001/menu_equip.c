#include "character.h"

typedef struct ItemFieldStride {
    s32 val;
    u8 pad[0x44];
} ItemFieldStride;

typedef struct EquipTargetStats {
    s32 hp;
    s32 unk_04;
    s16 mp;
} EquipTargetStats;

extern void func_0200cdb0(s32 itemId, Character *ch);
extern void Inventory_RemoveItem(s32 itemId, u32 amount);
extern void Menu_ComputeEquipStats(const Character *ch, EquipTargetStats *stats, s32 previewItemId,
                                   s32 isUnequip, u16 unequipSlot);

extern ItemFieldStride data_0204a304[];
extern ItemFieldStride data_0204a308[];
extern ItemFieldStride data_0204a314[];

void Menu_EquipItemAndClampStats(Character *ch, EquipTargetStats *stats, s32 slot, u16 itemId) {
    ch->equip[slot] = itemId;
    Menu_ComputeEquipStats(ch, stats, 0, 0, 0);
    if ((ch->hpQ4 >> 4) > stats->hp) {
        ch->hpQ4 = stats->hp << 4;
    }
    if ((ch->mpQ4 >> 4) > stats->mp) {
        ch->mpQ4 = stats->mp << 4;
    }
}

s32 Item_CheckEquipElement(const Character *ch, s32 itemId) {
    if (data_0204a314[itemId].val != 1) {
        return 1;
    }
    return ch->flags.bits.element == (u32)data_0204a308[itemId].val;
}

s32 Menu_UseConsumableItem(Character *ch, EquipTargetStats *stats, s32 itemId) {
    s32 type;
    s32 consumed;
    s32 savedMaxHp;
    s32 savedMaxMp;

    type = data_0204a304[itemId].val;
    consumed = 1;
    switch (type) {
    case 1:
        if (stats->hp == (ch->hpQ4 >> 4)) {
            consumed = 0;
        }
        break;
    case 2:
        if (stats->mp == (ch->mpQ4 >> 4)) {
            consumed = 0;
        }
        break;
    }

    savedMaxHp = ch->maxHpQ4;
    savedMaxMp = ch->maxMpQ4;
    ch->maxHpQ4 = stats->hp << 4;
    ch->maxMpQ4 = stats->mp << 4;
    func_0200cdb0(itemId, ch);
    if (consumed != 0) {
        Inventory_RemoveItem(itemId, 1);
    }
    ch->maxHpQ4 = savedMaxHp;
    ch->maxMpQ4 = savedMaxMp;
    Menu_ComputeEquipStats(ch, stats, 0, 0, 0);
    return consumed;
}

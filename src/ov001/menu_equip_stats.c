#include "equip_stats.h"
#include "game_state.h"

/* Reverse emission order for mwccarm 1.2/sp4 */

typedef struct ItemEquipData {
    u8 unk_00[0x18];
    s32 hpQ4;
    s32 mpQ4;
    s32 powerQ4;
    s32 defenseQ4;
    s32 spiritQ4;
    s32 magicDefQ4;
    s32 agilityQ4;
    s8 crit;
    u8 unk_35[0x13];
} ItemEquipData;

typedef struct EquipSetFieldS32 {
    s32 val;
    u8 pad[0x28];
} EquipSetFieldS32;

typedef struct EquipSetFieldS8 {
    s8 val;
    u8 pad[0x2B];
} EquipSetFieldS8;

typedef struct EquipSetItems {
    u16 unk_00;
    u16 itemIds[5];
    u8 pad[0x20];
} EquipSetItems;

extern s8 data_02036438[];
extern ItemEquipData data_0204a300[];
extern ItemFieldStride data_0204a304[];

extern EquipSetItems data_02053300[];
extern EquipSetFieldS32 data_0205330c[];
extern EquipSetFieldS32 data_02053310[];
extern EquipSetFieldS32 data_02053314[];
extern EquipSetFieldS32 data_02053318[];
extern EquipSetFieldS32 data_0205331c[];
extern EquipSetFieldS32 data_02053320[];
extern EquipSetFieldS32 data_02053324[];
extern EquipSetFieldS8 data_02053328[];

void Menu_ApplyEquipSetBonus(const Character *ch, EquipTargetStats *stats, const u16 *equip);

void Menu_ComputeEquipStats(const Character *ch, EquipTargetStats *stats, s32 previewItemId,
                            s32 isUnequip, u16 unequipSlot) {
    u16 equip[CHAR_EQUIP_SLOTS];
    s32 baseHp;
    s32 baseMp;
    u16 i;
    s32 val;
    s16 crit;

    baseHp = ch->maxHpQ4 >> 4;
    baseMp = ch->maxMpQ4 >> 4;
    for (i = 0; i < 5; i++) {
        equip[i] = ch->equip[i];
    }

    if (isUnequip != 0) {
        equip[unequipSlot] = 0;
    } else if (previewItemId != 0) {
        equip[data_0204a304[previewItemId].val - 6] = previewItemId;
    }

    stats->hpBonus = 0;
    stats->mpBonus = 0;
    stats->powerBonus = 0;
    stats->defenseBonus = 0;
    stats->spiritBonus = 0;
    stats->magicDefBonus = 0;
    stats->agilityBonus = 0;
    stats->critBonus = data_02036438[ch->charId * 100];

    for (i = 0; i < 5; i++) {
        stats->hpBonus += data_0204a300[equip[i]].hpQ4 >> 4;
        stats->mpBonus += data_0204a300[equip[i]].mpQ4 >> 4;
        stats->powerBonus += (s16)data_0204a300[equip[i]].powerQ4 >> 4;
        stats->defenseBonus += (s16)data_0204a300[equip[i]].defenseQ4 >> 4;
        stats->spiritBonus += (s16)data_0204a300[equip[i]].spiritQ4 >> 4;
        stats->magicDefBonus += (s16)data_0204a300[equip[i]].magicDefQ4 >> 4;
        stats->agilityBonus += (s16)data_0204a300[equip[i]].agilityQ4 >> 4;
        stats->critBonus += data_0204a300[equip[i]].crit;
    }

    Menu_ApplyEquipSetBonus(ch, stats, equip);

    val = baseHp + stats->hpBonus;
    if (val >= 9999) {
        val = 9999;
    }
    stats->hp = val;

    val = baseMp + stats->mpBonus;
    if (val >= 999) {
        val = 999;
    }
    stats->mp = val;

    val = (ch->power >> 4) + stats->powerBonus;
    if (val >= 0xFF) {
        val = 0xFF;
    }
    stats->power = val;

    val = (ch->defense >> 4) + stats->defenseBonus;
    if (val >= 0xFF) {
        val = 0xFF;
    }
    stats->defense = val;

    val = (ch->spirit >> 4) + stats->spiritBonus;
    if (val >= 0xFF) {
        val = 0xFF;
    }
    stats->spirit = val;

    val = (ch->magicDef >> 4) + stats->magicDefBonus;
    if (val >= 0xFF) {
        val = 0xFF;
    }
    stats->magicDef = val;

    val = (ch->agility >> 4) + stats->agilityBonus;
    if (val >= 0xFF) {
        val = 0xFF;
    }
    stats->agility = val;

    crit = stats->critBonus;
    if (crit >= 100) {
        crit = 100;
    }
    stats->crit = crit;

    if (stats->hp < 1) {
        stats->hp = 1;
    }
    if (stats->mp < 0) {
        stats->mp = 0;
    }
    if (stats->power < 0) {
        stats->power = 0;
    }
    if (stats->defense < 0) {
        stats->defense = 0;
    }
    if (stats->spirit < 0) {
        stats->spirit = 0;
    }
    if (stats->magicDef < 0) {
        stats->magicDef = 0;
    }
    if (stats->agility < 0) {
        stats->agility = 0;
    }
    if (stats->crit < 0) {
        stats->crit = 0;
    }
}

void Menu_ApplyEquipSetBonus(const Character *ch, EquipTargetStats *stats, const u16 *equip) {
    s32 matched;
    u16 i;

    matched = 0;
    if (equip != NULL) {
        if (equip[0] == 0x1B9 && equip[1] == 0x1BA && equip[2] == 0x1BB &&
            equip[3] == 0x1BC && equip[4] == 0x1BD) {
            matched = 1;
        }
    } else if (ch->equip[0] == 0x1B9 && ch->equip[1] == 0x1BA && ch->equip[2] == 0x1BB &&
               ch->equip[3] == 0x1BC && ch->equip[4] == 0x1BD) {
        matched = 1;
    }

    if (matched != 0) {
        if (StoryFlag_Get(0x45F) != 0) {
            stats->hpBonus = g_Characters[13].level * 10;
        }
        if (StoryFlag_Get(0x460) != 0) {
            stats->mpBonus = g_Characters[14].level * 10;
        }
        if (StoryFlag_Get(0x45B) != 0) {
            stats->powerBonus = g_Characters[10].level;
        }
        if (StoryFlag_Get(0x459) != 0) {
            stats->defenseBonus = g_Characters[8].level;
        }
        if (StoryFlag_Get(0x45D) != 0) {
            stats->spiritBonus = g_Characters[12].level;
        }
        if (StoryFlag_Get(0x45C) != 0) {
            stats->magicDefBonus = g_Characters[11].level;
        }
        if (StoryFlag_Get(0x45A) != 0) {
            stats->agilityBonus = g_Characters[9].level;
        }
        return;
    }

    {
        s32 setMatched;
        u16 j;
        setMatched = 0;
        j = 0;
        do {
            if (equip != NULL) {
                if (equip[0] == data_02053300[j].itemIds[0] &&
                    equip[1] == data_02053300[j].itemIds[1] &&
                    equip[2] == data_02053300[j].itemIds[2] &&
                    equip[3] == data_02053300[j].itemIds[3] &&
                    equip[4] == data_02053300[j].itemIds[4]) {
                    setMatched = 1;
                }
            } else {
                if (ch->equip[0] == data_02053300[j].itemIds[0] &&
                    ch->equip[1] == data_02053300[j].itemIds[1] &&
                    ch->equip[2] == data_02053300[j].itemIds[2] &&
                    ch->equip[3] == data_02053300[j].itemIds[3] &&
                    ch->equip[4] == data_02053300[j].itemIds[4]) {
                    setMatched = 1;
                }
            }
            if (setMatched != 0) {
                stats->hpBonus = data_0205330c[j].val >> 4;
                stats->mpBonus = data_02053310[j].val >> 4;
                stats->powerBonus = (s16)data_02053314[j].val >> 4;
                stats->defenseBonus = (s16)data_02053318[j].val >> 4;
                stats->spiritBonus = (s16)data_0205331c[j].val >> 4;
                stats->magicDefBonus = (s16)data_02053320[j].val >> 4;
                stats->agilityBonus = (s16)data_02053324[j].val >> 4;
                stats->critBonus = data_02036438[ch->charId * 100] + data_02053328[j].val;
                return;
            }
            j++;
        } while (j < 12);
    }
}

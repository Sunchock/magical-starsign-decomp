#include "equip_stats.h"
#include "item.h"

extern s8 data_02036438[];

extern void Menu_ApplyEquipSetBonus(const Character *ch, EquipTargetStats *stats, const u16 *equip);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_ComputeCurrentEquipBonuses(const Character *ch, EquipTargetStats *stats) {
    u16 i;

    stats->hpBonus = 0;
    stats->mpBonus = 0;
    stats->powerBonus = 0;
    stats->defenseBonus = 0;
    stats->spiritBonus = 0;
    stats->magicDefBonus = 0;
    stats->agilityBonus = 0;
    stats->critBonus = data_02036438[ch->charId * 100];

    for (i = 0; i < 5; i++) {
        stats->hpBonus += data_0204a300[ch->equip[i]].hpQ4 >> 4;
        stats->mpBonus += data_0204a300[ch->equip[i]].mpQ4 >> 4;
        stats->powerBonus += (s16)data_0204a300[ch->equip[i]].powerQ4 >> 4;
        stats->defenseBonus += (s16)data_0204a300[ch->equip[i]].defenseQ4 >> 4;
        stats->spiritBonus += (s16)data_0204a300[ch->equip[i]].spiritQ4 >> 4;
        stats->magicDefBonus += (s16)data_0204a300[ch->equip[i]].magicDefQ4 >> 4;
        stats->agilityBonus += (s16)data_0204a300[ch->equip[i]].agilityQ4 >> 4;
        stats->critBonus += data_0204a300[ch->equip[i]].crit;
    }

    Menu_ApplyEquipSetBonus(ch, stats, NULL);
}

void Menu_FinalizeEquipStats(const Character *ch, EquipTargetStats *stats) {
    s32 val;
    s16 crit;

    val = (ch->maxHpQ4 >> 4) + stats->hpBonus;
    if (val >= 9999) {
        val = 9999;
    }
    stats->hp = val;

    val = (ch->maxMpQ4 >> 4) + stats->mpBonus;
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

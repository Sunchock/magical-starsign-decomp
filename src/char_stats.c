#include "character.h"
#include "types.h"

typedef struct MemViewObj {
    void *vtable;
    void *ptr;
    u32 size;
} MemViewObj;

extern void *data_02060ee4;
extern void func_0202c748(void *ptr);
extern s32 Mod(s32 a, s32 b);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Char_InitStatsForLevel(Character *ch, s32 level) {
    const CharBaseStats *base = &g_CharBaseStatsTable[ch->charId];
    s32 delta;

    ch->level = 1;
    ch->maxHpQ4 = base->baseHpQ4;
    ch->maxMpQ4 = base->baseMpQ4;
    ch->hpQ4 = base->baseHpQ4;
    ch->mpQ4 = base->baseMpQ4;
    ch->power = base->basePower;
    ch->defense = base->baseDefense;
    ch->spirit = base->baseSpirit;
    ch->magicDef = base->baseMagicDef;
    ch->agility = base->baseAgility;

    delta = level - ch->level;
    ch->level += delta;
    ch->maxHpQ4 += delta * base->hpGrowthQ4;
    ch->maxMpQ4 += delta * base->mpGrowthQ4;
    ch->hpQ4 += delta * base->hpGrowthQ4;
    ch->mpQ4 += delta * base->mpGrowthQ4;
    ch->power += delta * base->powerGrowth;
    ch->defense += delta * base->defenseGrowth;
    ch->spirit += delta * base->spiritGrowth;
    ch->magicDef += delta * base->magicDefGrowth;
    ch->agility += delta * base->agilityGrowth;
}

s32 func_0200d9d4(Character *ch) {
    const CharBaseStats *base = &g_CharBaseStatsTable[ch->charId];
    s32 totalExp = ch->exp + ch->level * 100;
    s32 levelsGained;

    if (totalExp < 0) {
        totalExp = 0;
    } else if (totalExp > 9900) {
        totalExp = 9900;
    }

    levelsGained = 0;
    while ((u32)totalExp >= (u32)((ch->level + 1) * 100)) {
        levelsGained++;
        ch->level++;
        ch->maxHpQ4 += base->hpGrowthQ4;
        ch->maxMpQ4 += base->mpGrowthQ4;
        ch->hpQ4 += base->hpGrowthQ4;
        ch->mpQ4 += base->mpGrowthQ4;
        ch->power += base->powerGrowth;
        ch->defense += base->defenseGrowth;
        ch->spirit += base->spiritGrowth;
        ch->magicDef += base->magicDefGrowth;
        ch->agility += base->agilityGrowth;
    }

    ch->exp = Mod(totalExp, 100);
    return levelsGained;
}

MemViewObj *func_0200d9b4(MemViewObj *self) {
    self->vtable = &data_02060ee4;
    func_0202c748(self);
    return self;
}

u32 func_0200d9ac(const MemViewObj *self) {
    return self->size;
}

void func_0200d9a4(MemViewObj *self, u32 size) {
    self->size = size;
}

void func_0200d99c(MemViewObj *self, void *ptr) {
    self->ptr = ptr;
}

void func_0200d98c(MemViewObj *self) {
    self->vtable = &data_02060ee4;
}

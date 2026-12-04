#ifndef EQUIP_STATS_H
#define EQUIP_STATS_H

#include "character.h"

typedef struct ItemFieldStride {
    s32 val;
    u8 pad[0x44];
} ItemFieldStride;

typedef struct EquipTargetStats {
    /* 0x00 */ s32 hp;
    /* 0x04 */ s32 hpBonus;
    /* 0x08 */ s16 mp;
    /* 0x0A */ s16 mpBonus;
    /* 0x0C */ s16 power;
    /* 0x0E */ s16 powerBonus;
    /* 0x10 */ s16 defense;
    /* 0x12 */ s16 defenseBonus;
    /* 0x14 */ s16 spirit;
    /* 0x16 */ s16 spiritBonus;
    /* 0x18 */ s16 magicDef;
    /* 0x1A */ s16 magicDefBonus;
    /* 0x1C */ s16 agility;
    /* 0x1E */ s16 agilityBonus;
    /* 0x20 */ s16 crit;
    /* 0x22 */ s16 critBonus;
} EquipTargetStats;

typedef struct PartyEquipStats {
    /* 0x00 */ EquipTargetStats base;
    /* 0x24 */ s32 savedMaxHp;
    /* 0x28 */ s16 savedMaxMp;
    /* 0x2A */ u16 pad_2A;
} PartyEquipStats;

STATIC_ASSERT(sizeof(PartyEquipStats) == 0x2C, PartyEquipStats_size);

#endif /* EQUIP_STATS_H */

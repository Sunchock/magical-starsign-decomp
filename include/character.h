#ifndef MAGICAL_STARSIGN_CHARACTER_H
#define MAGICAL_STARSIGN_CHARACTER_H

#include "types.h"

#define MAX_CHARACTERS 30
#define CHAR_EQUIP_SLOTS 6
#define CHAR_SPELL_LEARN_PAIRS 6

/* Runtime character data (0x44 bytes, g_Characters[30] at 0x02073A70). */
typedef struct Character {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 unk_0 : 2;
            u32 element : 4;
            u32 unk_6 : 26;
        } bits;
    } flags;                       /* bits 0..5: element / class */
    /* 0x04 */ u8 charId;          /* 1=Hero, 3=Mokka, 4=Lassi, 5=Pico, 6=Chai, 7=Sorbet, ... */
    /* 0x05 */ u8 spriteId;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ s32 level;
    /* 0x0C */ s32 exp;
    /* 0x10 */ s32 hpQ4;           /* Current HP in Q4 fixed-point (HP * 16) */
    /* 0x14 */ s32 mpQ4;           /* Current MP in Q4 fixed-point (MP * 16) */
    /* 0x18 */ s32 maxHpQ4;        /* Max HP in Q4 fixed-point (MaxHP * 16) */
    /* 0x1C */ s32 maxMpQ4;        /* Max MP in Q4 fixed-point (MaxMP * 16) */
    /* 0x20 */ s32 power;
    /* 0x24 */ s32 defense;
    /* 0x28 */ s32 spirit;
    /* 0x2C */ s32 magicDef;
    /* 0x30 */ s32 agility;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35;
    /* 0x36 */ u16 equip[5];
    /* 0x40 */ u8 status;
    /* 0x41 */ u8 unk_41[3];
} Character;

STATIC_ASSERT(sizeof(Character) == 0x44, Character_size);

/* Constant character base stats and growth table (0x64 bytes, g_CharBaseStatsTable at 0x02036418). */
typedef struct CharBaseStats {
    /* 0x00 */ u16 charId;
    /* 0x02 */ u16 initialLevel;
    /* 0x04 */ s32 baseHpQ4;
    /* 0x08 */ s32 baseMpQ4;
    /* 0x0C */ s32 basePower;
    /* 0x10 */ s32 baseDefense;
    /* 0x14 */ s32 baseSpirit;
    /* 0x18 */ s32 baseMagicDef;
    /* 0x1C */ s32 baseAgility;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 hpGrowthQ4;
    /* 0x28 */ s32 mpGrowthQ4;
    /* 0x2C */ s32 powerGrowth;
    /* 0x30 */ s32 defenseGrowth;
    /* 0x34 */ s32 spiritGrowth;
    /* 0x38 */ s32 magicDefGrowth;
    /* 0x3C */ s32 agilityGrowth;
    /* 0x40 */ u16 spellLearnTable[CHAR_SPELL_LEARN_PAIRS * 2]; /* (learnLevel, spellId) pairs */
    /* 0x58 */ u8 affinities[12];
} CharBaseStats;

STATIC_ASSERT(sizeof(CharBaseStats) == 0x64, CharBaseStats_size);

extern Character g_Characters[MAX_CHARACTERS];
extern const CharBaseStats g_CharBaseStatsTable[MAX_CHARACTERS];

void Party_InitCharacters(void);
void Party_ResetInventoryAndStats(void);
void Char_InitStatsForLevel(Character *ch, s32 level);

#endif /* MAGICAL_STARSIGN_CHARACTER_H */

#ifndef MAGICAL_STARSIGN_ENEMY_H
#define MAGICAL_STARSIGN_ENEMY_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ENEMY_COUNT 305
#define BESTIARY_LIST_MAX 255
#define MAP_ENCOUNTER_COUNT 800

/* Static enemy table entry (0x78 bytes, g_EnemyDataTable[305] at 0x02036fd0-0x0203fec8). */
typedef struct EnemyDataEntry {
    /* 0x00 */ u32 id;
    /* 0x04 */ u32 element;             /* 0..6 element, 7 = none */
    /* 0x08 */ u16 level;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ s32 maxHpQ4;
    /* 0x10 */ s32 maxMpQ4;
    /* 0x14 */ s32 powerQ4;
    /* 0x18 */ s32 defenseQ4;
    /* 0x1C */ s32 spiritQ4;
    /* 0x20 */ s32 magicDefQ4;
    /* 0x24 */ s32 agilityQ4;
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 initialStatusId;
    /* 0x2A */ u8 initialStatusChance;  /* % chance (0..100) */
    /* 0x2B */ u8 unk_2B;
    /* 0x2C */ s16 elemRes[7];          /* elemental resistances (100 = normal) */
    /* 0x3A */ s16 unk_3A;
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ u32 unk_40;
    /* 0x44 */ u16 daySkills[3];        /* mv2name table 6 IDs (Light/Day) */
    /* 0x4A */ u16 nightSkills[3];      /* mv2name table 6 IDs (Dark/Night) */
    /* 0x50 */ u16 daySpells[3];        /* mv2name table 5 IDs (Light/Day) */
    /* 0x56 */ u16 nightSpells[3];      /* mv2name table 5 IDs (Dark/Night) */
    /* 0x5C */ u32 exp;                 /* base EXP reward (0..120, read as u8 in ov002) */
    /* 0x60 */ u32 biras;               /* Biras reward (0..30000) */
    /* 0x64 */ u16 dropItemId;          /* ItemDataEntry ID */
    /* 0x66 */ u16 dropRate;            /* drop chance % (read as u8 in ov002) */
    /* 0x68 */ u16 sfxGroup;
    /* 0x6A */ u16 sfxIds[6];
    /* 0x76 */ u8 habitatId;            /* mv2name table 12 ID */
    /* 0x77 */ u8 pad_77;
} EnemyDataEntry;

STATIC_ASSERT(sizeof(EnemyDataEntry) == 0x78, EnemyDataEntry_size);

/* Enemy battle visual descriptor (0x18 bytes, g_EnemyVisualTable[305] at 0x0203fec8-0x02041b60). */
typedef struct EnemyVisualEntry {
    /* 0x00 */ u8 unk_00[0x16];
    /* 0x16 */ u8 partCount;
    /* 0x17 */ u8 unk_17;
} EnemyVisualEntry;

STATIC_ASSERT(sizeof(EnemyVisualEntry) == 0x18, EnemyVisualEntry_size);

/* Random encounter sub-entry & weighted group (0x98 bytes, data_02041b60 at 0x02041b60-0x02044e74). */
typedef struct EncounterSubEntry {
    u16 enemyId;
    u16 unk_02;
} EncounterSubEntry;

typedef struct EncounterSubGroup {
    u8 weight;
    u8 unk_01;
    EncounterSubEntry entries[6];
    u16 pad_1A;
} EncounterSubGroup;

typedef struct EncounterGroup {
    u8 unk_00[0x0C];
    EncounterSubGroup sub[5];
} EncounterGroup;

STATIC_ASSERT(sizeof(EncounterGroup) == 0x98, EncounterGroup_size);

/* Per-map day/night encounter group table (0x12 bytes, data_02054e6c[800] at 0x02054e6c-0x020586ac). */
typedef struct MapEncounterRow {
    u16 mapId;
    u16 dayGroups[4];
    u16 nightGroups[4];
} MapEncounterRow;

STATIC_ASSERT(sizeof(MapEncounterRow) == 0x12, MapEncounterRow_size);

/* Fixed/boss encounter table row (0x26 bytes, data_020539b2). */
typedef struct FixedEncounterRow {
    u8 unk_00[0x26];
} FixedEncounterRow;

STATIC_ASSERT(sizeof(FixedEncounterRow) == 0x26, FixedEncounterRow_size);

typedef struct BestiaryEntry {
    u32 enemyId    : 10;
    u32 displayNum : 10;
    u32 state      : 5;
    u32 active     : 1;
    u32 unk_1A     : 1;
    u32 discovered : 1;
    u32 unk_1C     : 4;
} BestiaryEntry;

STATIC_ASSERT(sizeof(BestiaryEntry) == 4, BestiaryEntry_size);

extern EnemyDataEntry g_EnemyDataTable[ENEMY_COUNT];

#ifdef __cplusplus
}
#endif

#endif /* MAGICAL_STARSIGN_ENEMY_H */

#include "game_state.h"
#include "types.h"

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

typedef struct MapEncounterRow {
    u16 mapId;
    u16 dayGroups[4];
    u16 nightGroups[4];
} MapEncounterRow;

typedef struct FixedEncounterRow {
    u8 unk_00[0x26];
} FixedEncounterRow;

typedef struct EncounterContext {
    u16 mode;
    u16 mapId;
    u16 areaIdx;
    u16 fixedId;
    u8 unk_08[6];
    u16 groupId;
    u16 subIdx;
    u16 resolvedFixedId;
    u8 entryIdx;
} EncounterContext;

extern u32 RNG_Next(void);
extern EncounterGroup data_02041b60[];
extern MapEncounterRow data_02054e6c[];
extern FixedEncounterRow data_020539b2[];

#define g_Encounter (*(EncounterContext *)&g_BattleSkipFlag)

u16 func_0200cc44(s32 mapId, s32 areaIdx);
s32 func_0200cbd8(s32 groupId);
s32 func_0200cb7c(s32 groupId, s32 subIdx);
u16 func_0200cb70(s32 id);
s32 func_0200cb68(s32 id);
BOOL func_0200cb48(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

u16 func_0200cccc(void) {
    s32 result = 0;

    switch (g_Encounter.mode) {
    case 0:
        g_Encounter.groupId = func_0200cc44(g_Encounter.mapId, g_Encounter.areaIdx);
        g_Encounter.subIdx = (u16)func_0200cbd8(g_Encounter.groupId);
        g_Encounter.entryIdx = (u8)func_0200cb7c(g_Encounter.groupId, g_Encounter.subIdx);
        result = data_02041b60[g_Encounter.groupId]
                     .sub[g_Encounter.subIdx]
                     .entries[g_Encounter.entryIdx]
                     .enemyId;
        break;
    case 1:
        g_Encounter.resolvedFixedId = func_0200cb70(g_Encounter.fixedId);
        g_Encounter.entryIdx = (u8)func_0200cb68(g_Encounter.resolvedFixedId);
        result = *(u16 *)(data_020539b2[g_Encounter.resolvedFixedId].unk_00 +
                          g_Encounter.entryIdx * 4);
        break;
    }
    return (u16)result;
}

u16 func_0200cc44(s32 mapId, s32 areaIdx) {
    s32 i;

    for (i = 0; i < 0x320; i++) {
        if (mapId == data_02054e6c[i].mapId) {
            if (func_0200cb48() == TRUE) {
                return data_02054e6c[i].dayGroups[areaIdx];
            }
            return data_02054e6c[i].nightGroups[areaIdx];
        }
    }
    return 0;
}

s32 func_0200cbd8(s32 groupId) {
    s32 i;
    s32 acc;
    s32 roll = (s32)(RNG_Next() % 100);

    acc = 0;
    for (i = 0; i < 5; i++) {
        acc += data_02041b60[groupId].sub[i].weight;
        if (roll < acc) {
            return i;
        }
    }
    return 0;
}

s32 func_0200cb7c(s32 groupId, s32 subIdx) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 6; i++) {
        if (data_02041b60[groupId].sub[subIdx].entries[i].enemyId != 0) {
            count++;
        }
    }
    if (count <= 0) {
        count = 1;
    }
    return (s32)(RNG_Next() % (u32)count);
}

u16 func_0200cb70(s32 id) {
    return (u16)id;
}

s32 func_0200cb68(s32 id) {
    (void)id;
    return 0;
}

BOOL func_0200cb48(void) {
    return g_GameState.flags.bits.lightDarkPhase == 0;
}

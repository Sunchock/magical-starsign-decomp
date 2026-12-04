#include "character.h"
#include "game_state.h"

#define AMIGO_RECORD_COUNT 101

typedef struct AmigoRecord {
    /* 0x00 */ u8 unk_00[0x0C];
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ u8 unk_1C[0x52];
    /* 0x6E */ u8 pad_6E[2];
} AmigoRecord;

STATIC_ASSERT(sizeof(AmigoRecord) == 0x70, AmigoRecord_size);

#ifdef __cplusplus
extern "C" {
#endif
extern AmigoRecord g_AmigoRecords[AMIGO_RECORD_COUNT];
extern u16 data_02074de0[8];
extern u16 data_02074df0[5][8];
extern u16 data_02074e40[7][8];
extern u16 data_02060340[7];
extern u8 data_020758a8[];

extern void Overlay_LoadMainSlot(s32 overlayId);
extern s32 Save_InitOrLoadSharedBlock(void);
extern void Party_ResetInventoryAndStats(void);
extern const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);
extern void GlyphStr_CopyRange(u16 *dst, const u16 *start, const u16 *end);
#ifdef __cplusplus
}
#endif

void Party_InitCharacters(void);
void Amigo_InitRecords(void);

void NewGame_Init(void) {
    GameState_Init();
    Party_InitCharacters();
    Amigo_InitRecords();
    Overlay_LoadMainSlot(1);
    Save_InitOrLoadSharedBlock();
    NewGame_InitMagicSlots();
    Party_ResetInventoryAndStats();
}

void GameState_Init(void) {
    u16 i;

    g_GameState.flags.bits.heroGender = 0;
    g_GameState.flags.bits.heroElement = 0;
    g_GameState.flags.bits.unk_3 = 0;
    g_GameState.flags.bits.unk_7 = 0;
    g_GameState.flags.bits.lightDarkPhase = 0;
    g_GameState.flags.bits.unk_9 = 0;

    g_GameState.lightDarkCounter = 0;
    g_GameState.planetOrbitAngles[0] = 0;
    g_GameState.planetOrbitAngles[1] = 0;
    g_GameState.planetOrbitAngles[2] = 0;
    g_GameState.planetOrbitAngles[3] = 0;
    g_GameState.planetOrbitAngles[4] = 0;
    g_GameState.unk_B3E = 0;
    g_GameState.playTimeFrames = 0;
    g_GameState.money = 0;
    g_GameState.unk_768[0] = 0;
    g_GameState.unk_768[1] = 0;
    g_GameState.unk_768[2] = 0;
    g_GameState.unk_768[3] = 0;
    g_GameState.currentMapId = 0;

    for (i = 0; i < PARTY_MAX_MEMBERS; i++) {
        g_GameState.partyMemberIds[i] = 0;
        g_GameState.partyPosX[i] = 0;
        g_GameState.partyPosY[i] = 0;
        g_GameState.partyDir[i] = 0;
    }

    for (i = 0; i < BATTLE_FORMATION_SLOTS; i++) {
        g_GameState.battleFormation[i] = 0xFF;
    }
    g_GameState.battleFormation[0] = 0;

    for (i = 0; i < INVENTORY_MAX_ITEMS; i++) {
        g_GameState.inventory[i] = 0;
    }

    for (i = 0; i < STORY_FLAGS_BYTES; i++) {
        g_GameState.storyFlags[i] = 0;
    }

    for (i = 0; i < EVENT_VARS_BYTES; i++) {
        g_GameState.eventVars[i] = 0;
        g_GameState.auxFlagsB[i] = 0;
        g_GameState.auxFlagsC[i] = 0;
    }

    for (i = 0; i < 0x80; i++) {
        g_GameState.auxFlagsD[i] = 0;
    }

    for (i = 0; i < 800; i++) {
        g_GameState.defaultStateTable[i] = GameState_GetDefaultTableByte(i);
    }

    for (i = 0; i < TRIGGERED_EVENT_LOG_SIZE; i++) {
        g_GameState.triggeredEventLog[i] = 0xFF;
    }

    Mem_Fill(data_02074de0, 0x10, 0xFFFFFFFF);
    GlyphStr_CopyRange(data_02074de0, NameTable_GetStringPtr(1, 1), NameTable_GetStringPtr(1, 2));

    for (i = 0; i < 5; i++) {
        Mem_Fill(data_02074df0[i], 0x10, 0xFFFFFFFF);
        GlyphStr_CopyRange(
            data_02074df0[i],
            NameTable_GetStringPtr(1, (u16)(i + 3)),
            NameTable_GetStringPtr(1, (u16)(i + 4))
        );
    }

    for (i = 0; i < 7; i++) {
        Mem_Fill(data_02074e40[i], 0x10, 0xFFFFFFFF);
        GlyphStr_CopyRange(
            data_02074e40[i],
            NameTable_GetStringPtr(2, data_02060340[i]),
            NameTable_GetStringPtr(2, (u16)(data_02060340[i] + 1))
        );
    }

    g_GameState.playTimeFrames = 0;
}

void Party_InitCharacters(void) {
    u16 i;
    u16 j;

    for (i = 0; i < MAX_CHARACTERS; i++) {
        g_Characters[i].level = 0;
        g_Characters[i].exp = 0;
        g_Characters[i].unk_34 = 0;
        for (j = 0; j < 5; j++) {
            g_Characters[i].equip[j] = 0;
        }
    }

    g_Characters[0].charId = 0;
    g_Characters[0].spriteId = 0;
    g_Characters[0].flags.bits.unk_0 = 0;
    g_Characters[0].flags.bits.element = 7;

    g_Characters[1].charId = 1;
    g_Characters[1].spriteId = 1;
    g_Characters[1].flags.bits.unk_0 = 0;
    g_Characters[1].flags.bits.element = 5;

    g_Characters[2].charId = 2;
    g_Characters[2].spriteId = 2;
    g_Characters[2].flags.bits.unk_0 = 1;
    g_Characters[2].flags.bits.element = 5;

    g_Characters[3].charId = 3;
    g_Characters[3].spriteId = 3;
    g_Characters[3].flags.bits.unk_0 = 2;
    g_Characters[3].flags.bits.element = 3;

    g_Characters[4].charId = 4;
    g_Characters[4].spriteId = 4;
    g_Characters[4].flags.bits.unk_0 = 1;
    g_Characters[4].flags.bits.element = 2;

    g_Characters[5].charId = 5;
    g_Characters[5].spriteId = 5;
    g_Characters[5].flags.bits.unk_0 = 0;
    g_Characters[5].flags.bits.element = 0;

    g_Characters[6].charId = 6;
    g_Characters[6].spriteId = 6;
    g_Characters[6].flags.bits.unk_0 = 0;
    g_Characters[6].flags.bits.element = 1;

    g_Characters[7].charId = 7;
    g_Characters[7].spriteId = 7;
    g_Characters[7].flags.bits.unk_0 = 1;
    g_Characters[7].flags.bits.element = 4;

    g_Characters[8].charId = 8;
    g_Characters[8].spriteId = 0x10;
    g_Characters[8].flags.bits.unk_0 = 2;
    g_Characters[8].flags.bits.element = 3;

    g_Characters[9].charId = 9;
    g_Characters[9].spriteId = 0x0D;
    g_Characters[9].flags.bits.unk_0 = 2;
    g_Characters[9].flags.bits.element = 2;

    g_Characters[10].charId = 10;
    g_Characters[10].spriteId = 0x0E;
    g_Characters[10].flags.bits.unk_0 = 2;
    g_Characters[10].flags.bits.element = 0;

    g_Characters[11].charId = 11;
    g_Characters[11].spriteId = 0x0F;
    g_Characters[11].flags.bits.unk_0 = 2;
    g_Characters[11].flags.bits.element = 1;

    g_Characters[12].charId = 12;
    g_Characters[12].spriteId = 0x4C;
    g_Characters[12].flags.bits.unk_0 = 2;
    g_Characters[12].flags.bits.element = 4;

    g_Characters[13].charId = 13;
    g_Characters[13].spriteId = 0x54;
    g_Characters[13].flags.bits.unk_0 = 2;
    g_Characters[13].flags.bits.element = 5;

    g_Characters[14].charId = 14;
    g_Characters[14].spriteId = 0x52;
    g_Characters[14].flags.bits.unk_0 = 2;
    g_Characters[14].flags.bits.element = 6;
}

void Amigo_InitRecords(void) {
    u16 i;

    Mem_Zero(g_AmigoRecords, sizeof(g_AmigoRecords));
    for (i = 0; i < AMIGO_RECORD_COUNT; i++) {
        Mem_Fill(g_AmigoRecords[i].unk_0C, sizeof(g_AmigoRecords[i].unk_0C), 0xFFFFFFFF);
        Mem_Fill(g_AmigoRecords[i].unk_1C, sizeof(g_AmigoRecords[i].unk_1C), 0xFFFFFFFF);
    }
}

void NewGame_InitMagicSlots(void) {
    Mem_Zero(g_MagicSlots, sizeof(g_MagicSlots));

    g_MagicSlots[0] = (g_MagicSlots[0] & ~0x7C) | (8 << 2);
    g_MagicSlots[1] = (g_MagicSlots[1] & ~0x7C) | (9 << 2);
    g_MagicSlots[2] = (g_MagicSlots[2] & ~0x7C) | (10 << 2);
    g_MagicSlots[3] = (g_MagicSlots[3] & ~0x7C) | (11 << 2);
    g_MagicSlots[4] = (g_MagicSlots[4] & ~0x7C) | (12 << 2);
    g_MagicSlots[5] = (g_MagicSlots[5] & ~0x7C) | (13 << 2);
    g_MagicSlots[6] = (g_MagicSlots[6] & ~0x7C) | (14 << 2);
}

void NewGame_RandomizeHero(void) {
    const u16 *start;
    const u16 *end;

    g_GameState.flags.bits.heroGender = RNG_Next() & 1;
    g_GameState.flags.bits.heroElement = RNG_Next() & 1;
    g_Characters[g_GameState.flags.bits.heroGender + 1].flags.bits.element =
        g_GameState.flags.bits.heroElement + 5;

    Mem_Fill(data_02074de0, 0x10, 0xFFFFFFFF);
    start = NameTable_GetStringPtr(1, (u16)(g_GameState.flags.bits.heroGender + 1));
    end = NameTable_GetStringPtr(1, (u16)(g_GameState.flags.bits.heroGender + 2));
    GlyphStr_CopyRange(data_02074de0, start, end);
}

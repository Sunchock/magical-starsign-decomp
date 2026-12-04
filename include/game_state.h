#ifndef MAGICAL_STARSIGN_GAME_STATE_H
#define MAGICAL_STARSIGN_GAME_STATE_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PARTY_MAX_MEMBERS 6
#define BATTLE_FORMATION_SLOTS 8
#define INVENTORY_MAX_ITEMS 0x200
#define STORY_FLAGS_BYTES 0x100
#define EVENT_VARS_BYTES 0x40
#define PLANET_ORBIT_COUNT 5
#define TRIGGERED_EVENT_LOG_SIZE 50

typedef enum SceneId {
    SCENE_INIT = 0,
    SCENE_FIELD_1 = 1,
    SCENE_FIELD_2 = 2,
    SCENE_FIELD_3 = 3,
    SCENE_FIELD_4 = 4,
    SCENE_FIELD_5 = 5,
    SCENE_FIELD_6 = 6,
    SCENE_FIELD_7 = 7,
    SCENE_BATTLE = 8,
    SCENE_MENU = 9,
    SCENE_TITLE = 10,
    SCENE_MOVIE = 11,
    SCENE_LOBBY = 12,
    SCENE_WIRELESS = 13,
    SCENE_DEMO = 14,
    SCENE_NONE_15 = 15,
    SCENE_AMIGO = 16
} SceneId;

/* Main live game state (0xB40 bytes, g_GameState at 0x02074DA8). */
typedef struct GameState {
    /* 0x000 */ union {
        u32 raw;
        struct {
            u32 heroGender : 2;     /* bits 0..1: hero gender */
            u32 heroElement : 1;    /* bit 2: Light/Dark */
            u32 unk_3 : 4;          /* bits 3..6 */
            u32 unk_7 : 1;          /* bit 7 */
            u32 lightDarkPhase : 1; /* bit 8: cycle phase */
            u32 unk_9 : 1;          /* bit 9 */
            u32 language : 3;       /* bits 10..12: 0..4 (EN/FR/DE/ES/IT) */
            u32 unk_13 : 19;
        } bits;
    } flags;
    /* 0x004 */ u8 partyMemberIds[PARTY_MAX_MEMBERS];
    /* 0x00A */ u16 currentMapId;
    /* 0x00C */ u16 partyPosX[PARTY_MAX_MEMBERS];
    /* 0x018 */ u16 partyPosY[PARTY_MAX_MEMBERS];
    /* 0x024 */ u16 partyDir[PARTY_MAX_MEMBERS];
    /* 0x030 */ u8 battleFormation[BATTLE_FORMATION_SLOTS];
    /* 0x038 */ u16 heroName[8];
    /* 0x048 */ u16 classmateNames[5][8];
    /* 0x098 */ u16 extraNames[7][8];
    /* 0x108 */ u32 playTimeFrames; /* 60 Hz frame counter */
    /* 0x10C */ u32 money;          /* Biras (capped at 999999) */
    /* 0x110 */ u16 inventory[INVENTORY_MAX_ITEMS];
    /* 0x510 */ u32 lightDarkCounter;
    /* 0x514 */ u32 planetOrbitAngles[PLANET_ORBIT_COUNT]; /* fixed-point << 16 */
    /* 0x528 */ u8 storyFlags[STORY_FLAGS_BYTES];          /* 2048 1-bit story flags */
    /* 0x628 */ u8 eventVars[EVENT_VARS_BYTES];            /* 128 4-bit nibble vars */
    /* 0x668 */ u8 auxFlagsB[0x40];
    /* 0x6A8 */ u8 auxFlagsC[0x40];
    /* 0x6E8 */ u8 auxFlagsD[0x80];
    /* 0x768 */ u32 unk_768[4];
    /* 0x778 */ u8 unk_778[0x73];
    /* 0x7EB */ u8 defaultStateTable[800];
    /* 0xB0B */ u8 triggeredEventLog[TRIGGERED_EVENT_LOG_SIZE];
    /* 0xB3D */ u8 pad_B3D;
    /* 0xB3E */ u16 unk_B3E;
} GameState;

STATIC_ASSERT(sizeof(GameState) == 0xB40, GameState_size);

typedef struct EncounterContext {
    u16 mode; /* 0 = random, 1 = fixed, 2 = skip battle */
    u16 mapId;
    u16 areaIdx;
    u16 fixedId;
    u8 unk_08[6];
    u16 groupId;
    u16 subIdx;
    u16 resolvedFixedId;
    u8 entryIdx;
    u8 pad_15[3];
} EncounterContext;

STATIC_ASSERT(sizeof(EncounterContext) == 0x18, EncounterContext_size);

extern u16 g_GameMode;
extern u16 g_SceneSubState;
extern u16 g_BattleResult;
extern u32 g_InitialMapId;
extern u16 g_DemoRequest[2];
extern u16 g_FieldExitReason;
extern u16 g_CurrentSceneId;
extern EncounterContext g_Encounter;
extern u32 g_MagicSlots[7];
extern GameState g_GameState;

void NewGame_Init(void);
void NewGame_RandomizeHero(void);
void NewGame_InitMagicSlots(void);
void GameState_Init(void);

u8 GameState_GetDefaultTableByte(s32 index);
void Flag_RecordTriggeredEvent(u16 eventIndex);
u16 AuxFlagD_GetBit(s32 flagId);
void AuxFlagD_SetBit(s32 flagId, s32 value);
u16 AuxFlagC_GetU16(s32 index);
u8 AuxFlagB_GetByte(s32 index);
u16 StoryFlag_Get(s32 flagId);
void StoryFlag_Set(s32 flagId, s32 value);
u16 EventVar_GetNibble(s32 varId);
void EventVar_SetNibble(s32 varId, s32 value);
void BitFlag_SetAux(s32 flagId, s32 value);
void AuxFlagB_SetByte(s32 index, s32 value);
void AuxFlagC_SetU16(s32 index, s32 value);

s32 Planet_UpdateLightDarkCycle(void);
u16 Planet_GetOrbitAngle(s32 planetIndex);
void Planet_SetOrbitAngle(s32 planetIndex, s32 angle);

u32 RNG_Next(void);
void RNG_Seed(u32 seed);

void Mem_Fill(void *dst, u32 size, u32 value);
void Mem_Zero(void *dst, u32 size);

#ifdef __cplusplus
}
#endif

#endif /* MAGICAL_STARSIGN_GAME_STATE_H */

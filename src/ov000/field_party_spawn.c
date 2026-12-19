/* Reverse emission order for mwccarm 1.2/sp4 */

#include "types.h"
#include "character.h"
#include "game_state.h"
#include "field_core.h"
#include "field_actor.h"

typedef struct Ov000WarpPosEntry {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ struct {
        u16 bits0_4 : 5;
        u16 bits5_13 : 9;
        u16 bits14_15 : 2;
    } flags;
} Ov000WarpPosEntry;

typedef struct Ov000FieldWarpStatePos {
    u8 unk_00[0x78];
    s16 x;
    s16 y;
} Ov000FieldWarpStatePos;

typedef struct Ov000ActorFlagsA8 {
    u32 bit0 : 1;
    u32 bit1 : 1;
    u32 bits2_4 : 3;
    u32 bit5 : 1;
    u32 bits6_9 : 4;
    u32 bit10 : 1;
    u32 bit11 : 1;
    u32 bit12 : 1;
    u32 bit13 : 1;
    u32 bits14_15 : 2;
    u32 bit16 : 1;
    u32 bit17 : 1;
    u32 bit18 : 1;
    u32 bit19 : 1;
    u32 bit20 : 1;
    u32 bit21 : 1;
    u32 bit22 : 1;
    u32 bit23 : 1;
    u32 bit24 : 1;
    u32 bit25 : 1;
    u32 bits26_27 : 2;
    u32 bits28_29 : 2;
    u32 bit30 : 1;
    u32 bit31 : 1;
} Ov000ActorFlagsA8;

typedef struct Ov000ActorFlagsAC {
    u32 bit0 : 1;
    u32 bit1 : 1;
    u32 bits2_3 : 2;
    u32 bit4 : 1;
    u32 rest : 27;
} Ov000ActorFlagsAC;

typedef struct Ov000ActorFlagsB0 {
    u32 bits0_30 : 31;
    u32 bit31 : 1;
} Ov000ActorFlagsB0;

typedef struct Ov000ActorFlagsB4 {
    u32 bit0 : 1;
    u32 bit1 : 1;
    u32 bit2 : 1;
    u32 bits3_22 : 20;
    u32 bit23 : 1;
    u32 bit24 : 1;
    u32 bit25 : 1;
    u32 rest : 6;
} Ov000ActorFlagsB4;

#define ACTOR_A8(a) ((Ov000ActorFlagsA8 *)&(a)->flags_A8)
#define ACTOR_AC(a) ((Ov000ActorFlagsAC *)&(a)->flags_AC)
#define ACTOR_B0(a) ((Ov000ActorFlagsB0 *)(a)->unk_B0)
#define ACTOR_B4(a) ((Ov000ActorFlagsB4 *)&(a)->flags_B4)

extern u8 g_PartyMemberIds[PARTY_MAX_MEMBERS];
extern s16 g_PartyPosX[PARTY_MAX_MEMBERS];
extern s16 g_PartyPosY[PARTY_MAX_MEMBERS];
extern u16 g_PartyDir[PARTY_MAX_MEMBERS];
extern u8 data_021820d8[];
extern u8 data_021820de[PARTY_MAX_MEMBERS];
extern u8 g_PartyStatsCache[];

extern FieldActor *func_ov000_021e8194(u16 index);
extern void func_ov000_021e7fcc(u32, void *);
extern Ov000WarpPosEntry *func_ov000_021ea0c0(u16 index);
extern void Party_AddToBattleFormation(void);
extern s32 Party_InsertMemberId(void);
extern u16 func_ov000_021b859c(void);
extern u32 func_ov000_021e7f20(u16);
extern void func_ov000_021e81a8(FieldActor *);
extern void FieldParty_CopyActorsToBackup(void *);
extern void func_ov000_021ea104(s32);
extern void Party_RecalcAllWarpStats_Thunk(void *);
extern void FieldActor_InitAllGfx(void);

/* 0x021d8fdc */
void Field_SyncLeaderPosToWarpState(void) {
    Ov000FieldWarpStatePos *warp;
    s32 x;
    s32 y;

    func_ov000_021e7fcc((u32)func_ov000_021e8194(0), data_021820d8);
    warp = (Ov000FieldWarpStatePos *)&g_FieldWarpState;
    x = warp->x;
    y = warp->y;
    warp->x = (s16)(x - 8);
    warp->y = (s16)(y - 16);
}

/* 0x021d8f80 */
void Field_SetPartySlotState(s32 slot, s32 charId, u16 dir, const Vec2s *pos) {
    u8 id = (u8)charId;
    g_PartyMemberIds[slot] = id;
    g_PartyPosX[slot] = pos->x;
    g_PartyPosY[slot] = pos->y;
    g_PartyDir[slot] = dir;
    data_021820de[slot] = id;
}

/* 0x021d8bd0 */
void Field_AddPartyMemberActor(s32 charIdx) {
    u16 slot;
    u8 spriteId;
    FieldActor *actor;
    Ov000WarpPosEntry *entry;
    u16 i;

    if (g_FieldWarpState.unk_8C == 6) {
        return;
    }

    data_021820de[g_FieldWarpState.unk_8C] = (u8)charIdx;
    g_PartyMemberIds[g_FieldWarpState.unk_8C] = data_021820de[g_FieldWarpState.unk_8C];
    Party_AddToBattleFormation();

    slot = g_FieldWarpState.unk_8C;
    spriteId = g_Characters[charIdx].spriteId;
    actor = func_ov000_021e8194(slot);
    entry = func_ov000_021ea0c0(slot);

    ACTOR_A8(actor)->bit0 = 1;
    ACTOR_A8(actor)->bit1 = 1;
    *(Ov000WarpPosEntry **)(actor->unk_3C + 4) = entry;
    actor->unk_64 = slot;
    actor->charId = (u16)charIdx;
    actor->unk_6E = spriteId;
    actor->unk_6C = (slot != 0) ? 1 : 0;
    *(u16 *)(actor->unk_7E + 8) = 0;
    actor->unk_72 = (u16)((entry->flags.bits5_13 << 3) + entry->flags.bits0_4);
    *(s16 *)actor->unk_74 = -1;
    *(u32 *)(actor->unk_20 + 4) = 0;
    *(u32 *)(actor->unk_20 + 8) = 0;
    actor->unk_7C = 0;
    actor->unk_76 = 1;
    *(u16 *)actor->unk_78 = 0;

    ACTOR_A8(actor)->bits2_4 = entry->flags.bits0_4;
    ACTOR_A8(actor)->bit5 = 0;
    ACTOR_A8(actor)->bits6_9 = 8;
    ACTOR_B4(actor)->bit25 = 0;
    ACTOR_A8(actor)->bit10 = 0;
    ACTOR_A8(actor)->bit11 = 0;
    ACTOR_A8(actor)->bit12 = 0;
    ACTOR_A8(actor)->bit13 = 0;
    ACTOR_A8(actor)->bit16 = 0;
    ACTOR_A8(actor)->bit17 = 0;
    ACTOR_A8(actor)->bit18 = 0;
    ACTOR_A8(actor)->bit19 = 0;
    ACTOR_A8(actor)->bit20 = 0;
    ACTOR_A8(actor)->bit21 = 0;
    ACTOR_A8(actor)->bit22 = 0;
    ACTOR_A8(actor)->bit23 = 0;
    ACTOR_A8(actor)->bit24 = 0;
    ACTOR_A8(actor)->bit25 = 0;
    ACTOR_A8(actor)->bits26_27 = entry->flags.bits14_15;
    ACTOR_A8(actor)->bits28_29 = func_ov000_021e7f20((u16)ACTOR_A8(actor)->bits26_27);
    ACTOR_A8(actor)->bit30 = 0;
    ACTOR_A8(actor)->bit31 = 0;

    ACTOR_AC(actor)->bit0 = 0;
    ACTOR_AC(actor)->bit1 = 0;
    ACTOR_B4(actor)->bit23 = 0;
    ACTOR_B4(actor)->bit24 = 0;
    ACTOR_AC(actor)->bit4 = 0;
    ACTOR_B0(actor)->bit31 = 0;
    ACTOR_B4(actor)->bit0 = 0;
    ACTOR_B4(actor)->bit1 = 0;
    ACTOR_B4(actor)->bit2 = 0;

    *(u32 *)(actor->unk_20 + 0x10) = 0;
    *(u32 *)(actor->unk_20 + 0x14) = 0;
    actor->unk_38 = 0;

    actor->unk_90 = actor->unk_92 = actor->unk_94 = actor->unk_96 = actor->unk_98 = actor->unk_9A = 0;
    actor->unk_A0 = *(u16 *)(actor->unk_A2 + 0) = *(u16 *)(actor->unk_A2 + 2) = 3;
    *(u16 *)(actor->unk_A2 + 4) = 0;
    actor->unk_54 = NULL;
    actor->flags_48.bit0 = 0;
    *(u16 *)(actor->unk_4A + 4) &= ~1;

    actor->x = entry->x;
    actor->y = entry->y;
    actor->subX = 0;
    actor->subY = 0;
    *(s16 *)(actor->unk_08 + 0) = actor->x;
    *(s16 *)(actor->unk_08 + 2) = actor->y;

    i = 0;
    do {
        actor->unk_5C[i] = -1;
        i++;
    } while (i < 5);

    func_ov000_021e81a8(actor);
    g_FieldWarpState.unk_8C++;
    FieldParty_CopyActorsToBackup(g_PartyStatsCache);
    Party_RecalcAllWarpStats_Thunk(g_PartyStatsCache);
    FieldActor_InitAllGfx();
}

/* 0x021d8794 */
void Field_RespawnPartyActors(void) {
    s32 insertIdx;
    u16 i;
    u16 dir;
    u16 slot;

    if (g_FieldWarpState.unk_8C == 6) {
        return;
    }

    insertIdx = Party_InsertMemberId();
    i = 0;
    do {
        u8 val = g_GameState.battleFormation[i];
        if (val != 0xFF && val >= insertIdx) {
            g_GameState.battleFormation[i] = val + 1;
        }
        i++;
    } while (i < BATTLE_FORMATION_SLOTS);

    Party_AddToBattleFormation();
    dir = func_ov000_021e8194(0)->flags_A8.bits2_4;
    g_FieldWarpState.unk_8C = 0;

    i = 0;
    do {
        u8 charIdx = g_GameState.partyMemberIds[i];
        if (charIdx != 0 && g_Characters[charIdx].charId != 0) {
            u8 spriteId = g_Characters[charIdx].spriteId;
            FieldActor *actor = func_ov000_021e8194(g_FieldWarpState.unk_8C);
            u16 j;

            g_FieldWarpState.unk_8C++;
            ACTOR_A8(actor)->bit0 = 1;
            ACTOR_A8(actor)->bit1 = 1;
            actor->unk_64 = i;
            actor->charId = charIdx;
            actor->unk_6C = (i != 0) ? 1 : 0;
            actor->unk_6E = spriteId;
            *(u16 *)(actor->unk_7E + 8) = 0;
            actor->unk_72 = dir;
            *(s16 *)actor->unk_74 = -1;
            *(u32 *)(actor->unk_20 + 4) = 0;
            *(u32 *)(actor->unk_20 + 8) = 0;
            actor->unk_7C = 0;
            actor->unk_76 = 1;
            *(u16 *)actor->unk_78 = 0;

            ACTOR_A8(actor)->bits2_4 = dir;
            ACTOR_A8(actor)->bit5 = 0;
            ACTOR_A8(actor)->bits6_9 = 8;
            ACTOR_B4(actor)->bit25 = 0;
            ACTOR_A8(actor)->bit10 = 0;
            ACTOR_A8(actor)->bit11 = 0;
            ACTOR_A8(actor)->bit12 = 0;
            ACTOR_A8(actor)->bit13 = 0;
            ACTOR_A8(actor)->bit16 = 0;
            ACTOR_A8(actor)->bit17 = 0;
            ACTOR_A8(actor)->bit18 = 0;
            ACTOR_A8(actor)->bit19 = 0;
            ACTOR_A8(actor)->bit20 = 0;
            ACTOR_A8(actor)->bit21 = 0;
            ACTOR_A8(actor)->bit22 = 0;
            ACTOR_A8(actor)->bit23 = 0;
            ACTOR_A8(actor)->bit24 = 0;
            ACTOR_A8(actor)->bit25 = 0;
            ACTOR_A8(actor)->bits26_27 = func_ov000_021b859c();
            ACTOR_A8(actor)->bits28_29 = func_ov000_021e7f20((u16)ACTOR_A8(actor)->bits26_27);
            ACTOR_A8(actor)->bit30 = 0;
            ACTOR_A8(actor)->bit31 = 0;

            ACTOR_AC(actor)->bit0 = 0;
            ACTOR_AC(actor)->bit1 = 0;
            ACTOR_B4(actor)->bit23 = 0;
            ACTOR_B4(actor)->bit24 = 0;
            ACTOR_AC(actor)->bit4 = 0;
            ACTOR_B0(actor)->bit31 = 0;
            ACTOR_B4(actor)->bit0 = 0;
            ACTOR_B4(actor)->bit1 = 0;
            ACTOR_B4(actor)->bit2 = 0;

            *(u32 *)(actor->unk_20 + 0x10) = 0;
            *(u32 *)(actor->unk_20 + 0x14) = 0;
            actor->unk_38 = 0;

            actor->unk_90 = actor->unk_92 = actor->unk_94 = actor->unk_96 = actor->unk_98 = actor->unk_9A = 0;
            actor->unk_A0 = *(u16 *)(actor->unk_A2 + 0) = *(u16 *)(actor->unk_A2 + 2) = 3;
            *(u16 *)(actor->unk_A2 + 4) = 0;
            actor->unk_54 = NULL;
            actor->flags_48.bit0 = 0;
            *(u16 *)(actor->unk_4A + 4) &= ~1;

            actor->subX = 0;
            actor->subY = 0;

            j = 0;
            do {
                actor->unk_5C[j] = -1;
                j++;
            } while (j < 5);

            func_ov000_021e81a8(actor);
        }
        i++;
    } while (i < PARTY_MAX_MEMBERS);

    for (slot = g_FieldWarpState.unk_8C; slot < PARTY_MAX_MEMBERS; slot++) {
        FieldActor *actor = func_ov000_021e8194(slot);
        actor->unk_64 = slot;
        ACTOR_A8(actor)->bit0 = 0;
        ACTOR_A8(actor)->bit1 = 0;
    }

    FieldParty_CopyActorsToBackup(g_PartyStatsCache);
    func_ov000_021ea104(0);
    Party_RecalcAllWarpStats_Thunk(g_PartyStatsCache);
    Field_SyncLeaderPosToWarpState();
    FieldActor_InitAllGfx();
}

/* Reverse emission order for mwccarm 1.2/sp4 */

#include "arm9_common.h"
#include "character.h"
#include "field_actor.h"
#include "field_core.h"
#include "field_map.h"
#include "game_state.h"
#include "types.h"

typedef struct PartyStatsCache {
    /* 0x000 */ u8 unk_000[0x324];
    /* 0x324 */ u8 unk_324[8];
    /* 0x32C */ u16 memberCount;
    /* 0x32E */ u16 unk_32E;
    /* 0x330 */ u16 unk_330;
    /* 0x332 */ s16 unk_332;
    /* 0x334 */ u16 unk_334;
    /* 0x336 */ u16 unk_336;
    /* 0x338 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 bit4 : 1;
        u16 bit5 : 1;
        u16 bit6 : 1;
        u16 bit7 : 1;
        u16 bit8 : 1;
        u16 bit9 : 1;
        u16 bit10 : 1;
        u16 rest : 5;
    } flags_338;
} PartyStatsCache;

extern PartyStatsCache g_PartyStatsCache;

void Field_SyncLeaderPosToWarpState(void);
void Party_RecalcAllWarpStats_Thunk(PartyStatsCache *cache);
void FieldParty_CopyActors(PartyStatsCache *cache);
void FieldParty_InitActors(PartyStatsCache *cache);
void FieldParty_UpdateActorDirections(PartyStatsCache *cache);
void FieldParty_ResetActorsOnWarp(PartyStatsCache *cache);
void FieldParty_InitFromGameState(PartyStatsCache *cache);
void FieldParty_CopyActorsToBackup(PartyStatsCache *cache);
void FieldParty_BuildActors(PartyStatsCache *cache);
void FieldWarp_UpdateGuestFlags(void);
u16 func_ov000_021b859c(void);
u16 func_ov000_021e7f20(u16 val);
FieldActor *func_ov000_021e8180(u16 index);
FieldActor *func_ov000_021e8194(u16 index);
void func_ov000_021e81a8(FieldActor *actor);
void func_ov000_021e9c28(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_ov000_021ea104(s32 arg0);

/* 0x021da738 */
void FieldParty_SetupAndSync(void) {
    if (g_FieldGfxState.flags_00.bits.bit29) {
        FieldParty_InitFromGameState(&g_PartyStatsCache);
    } else {
        FieldParty_BuildActors(&g_PartyStatsCache);
    }
    FieldParty_CopyActorsToBackup(&g_PartyStatsCache);
    switch (g_SceneSubState) {
    case 0:
    case 4:
    case 6:
        func_ov000_021ea104(1);
        break;
    case 2:
    case 3:
    case 5:
        func_ov000_021e9c28(0, 0, -1, 1);
        break;
    case 1:
    default:
        break;
    }
    Party_RecalcAllWarpStats_Thunk(&g_PartyStatsCache);
    Field_SyncLeaderPosToWarpState();
    FieldWarp_UpdateGuestFlags();
}

/* 0x021da724 */
void FieldParty_ResetSubActors(void) {
    FieldParty_CopyActors(&g_PartyStatsCache);
}

/* 0x021da6c4 */
void FieldParty_WarpEnterAndSync(void) {
    if (g_FieldWarpState.flags_98.bit0) {
        FieldParty_UpdateActorDirections(&g_PartyStatsCache);
    } else {
        FieldParty_ResetActorsOnWarp(&g_PartyStatsCache);
    }
    FieldParty_CopyActors(&g_PartyStatsCache);
    func_ov000_021ea104(1);
    Party_RecalcAllWarpStats_Thunk(&g_PartyStatsCache);
    Field_SyncLeaderPosToWarpState();
    FieldWarp_UpdateGuestFlags();
}

/* 0x021da668 */
void FieldParty_WarpEnterNoCam(void) {
    if (g_FieldWarpState.flags_98.bit0) {
        FieldParty_UpdateActorDirections(&g_PartyStatsCache);
    } else {
        FieldParty_ResetActorsOnWarp(&g_PartyStatsCache);
    }
    FieldParty_CopyActors(&g_PartyStatsCache);
    func_ov000_021ea104(1);
    Party_RecalcAllWarpStats_Thunk(&g_PartyStatsCache);
    Field_SyncLeaderPosToWarpState();
}

/* 0x021da62c */
void FieldParty_ResetAndClear(void) {
    FieldParty_InitActors(&g_PartyStatsCache);
    FieldParty_CopyActors(&g_PartyStatsCache);
    func_ov000_021ea104(0);
    Party_RecalcAllWarpStats_Thunk(&g_PartyStatsCache);
    Field_SyncLeaderPosToWarpState();
    FieldWarp_UpdateGuestFlags();
}

/* 0x021da078 */
void FieldParty_BuildActors(PartyStatsCache *cache) {
    u16 i;
    FieldActor *actor;
    u16 j;
    u16 k;
    u8 memberId;
    Character *ch;
    u16 spriteId;
    u16 dir;

    cache->flags_338.bit1 = 0;
    cache->flags_338.bit3 = 0;
    cache->flags_338.bit4 = 0;
    cache->flags_338.bit2 = 0;
    cache->flags_338.bit6 = 0;
    cache->flags_338.bit7 = 0;
    cache->flags_338.bit8 = 0;
    cache->flags_338.bit9 = 0;
    cache->flags_338.bit10 = 0;
    cache->unk_332 = -1;

    switch (g_SceneSubState) {
    case 0:
    case 2:
    case 4:
    case 6:
        cache->unk_336 = 0;
        break;
    case 1:
    case 3:
    case 5:
    default:
        break;
    }

    if (g_SceneSubState == 0 || g_SceneSubState == 4 || g_SceneSubState == 6) {
        cache->flags_338.bit0 = 0;
        cache->flags_338.bit5 = 0;
        for (i = 0; i < 8; i++) {
            cache->unk_324[i] = 0;
        }
    }

    cache->unk_32E = cache->unk_330 = 0;
    cache->memberCount = 0;

    for (j = 0; j < 6; j++) {
        memberId = g_GameState.partyMemberIds[j];
        if (memberId == 0) {
            continue;
        }
        ch = &g_Characters[memberId];
        if (ch->charId == 0) {
            continue;
        }

        spriteId = ch->spriteId;
        if (j == 0 && *(s16 *)((u8 *)&g_FieldWarpState + 0x94) != -1) {
            spriteId = *(s16 *)((u8 *)&g_FieldWarpState + 0x94);
        }

        actor = func_ov000_021e8194(cache->memberCount);
        dir = g_GameState.partyDir[j];
        cache->memberCount++;

        switch (g_SceneSubState) {
        case 0:
        case 4:
            actor->flags_A8.bit0 = 1;
            actor->unk_72 = dir;
            actor->unk_7C = 0;
            actor->flags_A8.bits2_4 = dir;
            break;
        case 2:
            if (actor->flags_A8.bit0) {
                actor->unk_72 = dir;
                actor->unk_7C = 0;
                actor->flags_A8.bits2_4 = dir;
            }
            /* fallthrough */
        case 3:
        case 5:
            spriteId = actor->unk_6E;
            break;
        case 1:
        default:
            break;
        }

        if (g_SceneSubState == 0 || g_SceneSubState == 4 || g_SceneSubState == 6) {
            actor->flags_A8.bit5 = 0;
            actor->flags_A8.bit10 = 0;
            actor->flags_AC.bit0 = 0;
            *(u16 *)((u8 *)actor + 0x78) = 0;
        }

        actor->unk_64 = j;
        actor->charId = memberId;
        actor->unk_6E = spriteId;
        actor->flags_A8.bit1 = 1;
        actor->unk_6C = (j != 0) ? 1 : 0;
        *(u16 *)((u8 *)actor + 0x86) = 0;
        *(s16 *)((u8 *)actor + 0x74) = -1;
        *(u32 *)((u8 *)actor + 0x24) = 0;
        *(u32 *)((u8 *)actor + 0x28) = 0;
        actor->unk_76 = 1;
        actor->flags_A8.bits6_9 = 8;

        *(u32 *)&actor->flags_B4 &= ~(1u << 25);
        actor->flags_A8.bit11 = 0;
        *(u32 *)&actor->flags_A8 &= ~(1u << 12);
        *(u32 *)&actor->flags_A8 &= ~(1u << 13);
        *(u32 *)&actor->flags_A8 &= ~(1u << 16);
        *(u32 *)&actor->flags_A8 &= ~(1u << 17);
        actor->flags_A8.bit18 = 0;
        *(u32 *)&actor->flags_A8 &= ~(1u << 19);
        *(u32 *)&actor->flags_A8 &= ~(1u << 20);
        *(u32 *)&actor->flags_A8 &= ~(1u << 21);
        *(u32 *)&actor->flags_A8 &= ~(1u << 22);
        *(u32 *)&actor->flags_A8 &= ~(1u << 23);
        actor->flags_A8.bit24 = 0;
        *(u32 *)&actor->flags_A8 &= ~(1u << 25);
        *(u32 *)&actor->flags_A8 &= ~(3u << 26);
        *(u32 *)&actor->flags_A8 |= (func_ov000_021b859c() & 3u) << 26;
        actor->flags_A8.bits28_29 = func_ov000_021e7f20((*(u32 *)&actor->flags_A8 & 0x0FFFFFFFu) >> 26);
        actor->flags_A8.bit30 = 0;
        actor->flags_A8.bit31 = 0;

        *(u32 *)&actor->flags_AC &= ~(1u << 1);
        *(u32 *)&actor->flags_B4 &= ~(1u << 23);
        *(u32 *)&actor->flags_B4 &= ~(1u << 24);
        actor->flags_AC.bit4 = 0;
        *(u32 *)((u8 *)actor + 0xB0) &= ~(1u << 31);
        *(u32 *)&actor->flags_B4 &= ~(1u << 0);
        *(u32 *)&actor->flags_B4 &= ~(1u << 1);
        *(u32 *)&actor->flags_B4 &= ~(1u << 2);

        *(u32 *)((u8 *)actor + 0x30) = 0;
        *(u32 *)((u8 *)actor + 0x34) = 0;
        actor->unk_38 = 0;

        actor->unk_90 = actor->unk_92 = actor->unk_94 = actor->unk_96 = actor->unk_98 = actor->unk_9A = 0;
        actor->unk_A0 = *(u16 *)((u8 *)actor + 0xA2) = *(u16 *)((u8 *)actor + 0xA4) = 3;
        *(u16 *)((u8 *)actor + 0xA6) = 0;
        actor->unk_54 = NULL;
        actor->flags_48.bit0 = 0;
        *(u16 *)((u8 *)actor + 0x4E) &= ~1u;

        actor->x = (s16)(g_GameState.partyPosX[j] << 4);
        actor->y = (s16)(g_GameState.partyPosY[j] << 4);
        actor->subX = 0;
        actor->subY = 0;
        *(s16 *)((u8 *)actor + 0x08) = actor->x;
        *(s16 *)((u8 *)actor + 0x0A) = actor->y;

        for (k = 0; k < 5; k++) {
            actor->unk_5C[k] = -1;
        }
        func_ov000_021e81a8(actor);
    }

    for (j = cache->memberCount; j < 6; j++) {
        actor = func_ov000_021e8194(j);
        actor->unk_64 = j;
        actor->flags_A8.bit0 = 0;
        actor->flags_A8.bit1 = 0;
    }
}

/* 0x021d9ea4 */
void FieldParty_CopyActorsToBackup(PartyStatsCache *cache) {
    FieldActor saved;
    u16 i;
    u16 count;

    if (!g_FieldCtrlState.flags_12C.bits.bit0) {
        return;
    }

    if (g_SceneSubState == 0 || g_SceneSubState == 4 || g_SceneSubState == 6) {
        FieldParty_CopyActors(cache);
        return;
    }

    count = cache->memberCount;
    for (i = 0; i < count; i++) {
        FieldActor *src = func_ov000_021e8194(i);
        FieldActor *dst = func_ov000_021e8180(i);
        Mem_Copy(dst, &saved, sizeof(FieldActor));
        Mem_Copy(src, dst, sizeof(FieldActor));
        if (g_FieldGfxState.flags_00.bits.bits24_25 == 2) {
            dst->flags_A8.bit0 = saved.flags_A8.bit0;
            dst->unk_72 = saved.unk_72;
            dst->unk_7C = saved.unk_7C;
            dst->flags_A8.bits2_4 = saved.flags_A8.bits2_4;
            dst->flags_A8.bit5 = saved.flags_A8.bit5;
            dst->flags_A8.bit10 = saved.flags_A8.bit10;
            dst->flags_AC.bit0 = saved.flags_AC.bit0;
        }
        count = cache->memberCount;
    }

    while (count < 6) {
        FieldActor *dst = func_ov000_021e8180(count);
        dst->unk_64 = count;
        dst->flags_A8.bit0 = 0;
        dst->flags_A8.bit1 = 0;
        count++;
    }
}

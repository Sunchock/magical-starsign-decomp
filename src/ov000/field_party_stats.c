/* Reverse emission order for mwccarm 1.2/sp4 */

#include "arm9_common.h"
#include "character.h"
#include "equip_stats.h"
#include "field_actor.h"
#include "field_core.h"
#include "game_state.h"
#include "item.h"
#include "types.h"

extern s8 data_02036438[];

extern FieldActor *func_ov000_021e8194(u16 index);
extern FieldActor *func_ov000_021e8180(u16 index);
extern void func_ov000_021e81a8(FieldActor *actor);
extern u16 func_ov000_021b859c(void);
extern u16 func_ov000_021e7f20(u16 dir);
extern Character *FieldParty_GetCharacter(s32 slot);
extern EquipTargetStats *Party_GetStatsCache(s32 slot);
extern void Equip_ApplySetBonus(Character *ch, EquipTargetStats *stats);

void FieldParty_UpdateActorDirections(void);
void FieldParty_InitActors(FieldState *state);
void FieldParty_CopyActors(FieldState *state);
void Party_RecalcAllWarpStats_Thunk(void);
void Party_RecalcAllWarpStats(void);
void Party_CalcEquipBonus_Thunk(Character *ch, EquipTargetStats *stats);
void Party_CalcEquipBonus(Character *ch, EquipTargetStats *stats);
void Party_ClampStats(Character *ch, EquipTargetStats *stats);

void FieldParty_UpdateActorDirections(void) {
    u16 i = 0;

    do {
        FieldActor *actor = func_ov000_021e8194(i);
        if (actor->flags_A8.bit0) {
            u32 dir = func_ov000_021b859c();
            *(u32 *)&actor->flags_A8 = (*(u32 *)&actor->flags_A8 & ~0x0C000000) | ((dir & 3) << 26);
            actor->flags_A8.bits28_29 = func_ov000_021e7f20((u16)((*(u32 *)&actor->flags_A8 << 4) >> 30));
        }
        i++;
    } while (i < 6);
}

void FieldParty_InitActors(FieldState *state) {
    u8 *raw = (u8 *)state;
    u16 i;
    FieldActor *actor;
    u16 count;

    *(vu16 *)(raw + 0x338) &= ~0x0002;
    *(vu16 *)(raw + 0x338) &= ~0x0004;
    *(vu16 *)(raw + 0x338) &= ~0x0040;
    *(vu16 *)(raw + 0x338) &= ~0x0080;
    *(vu16 *)(raw + 0x338) &= ~0x0100;
    *(vu16 *)(raw + 0x338) &= ~0x0200;
    *(vu16 *)(raw + 0x338) &= ~0x0400;
    *(u16 *)(raw + 0x330) = *(u16 *)(raw + 0x32E);

    i = 0;
    do {
        u8 charId = g_GameState.partyMemberIds[i];
        if (charId != 0 && g_Characters[charId].charId != 0) {
            u16 j;
            actor = func_ov000_021e8194(i);
            actor->unk_64 = i;
            actor->charId = charId;
            *(s16 *)actor->unk_74 = -1;
            *(u32 *)&actor->unk_20[0x04] = 0;
            *(u32 *)&actor->unk_20[0x08] = 0;
            actor->flags_A8.bits6_9 = 8;
            *(vu32 *)&actor->flags_B4 &= ~0x02000000;
            *(vu32 *)&actor->flags_A8 &= ~0x00000800;
            *(vu32 *)&actor->flags_A8 &= ~0x00001000;
            *(vu32 *)&actor->flags_A8 &= ~0x00002000;
            *(vu32 *)&actor->flags_A8 &= ~0x00010000;
            *(vu32 *)&actor->flags_A8 &= ~0x00020000;
            *(vu32 *)&actor->flags_A8 &= ~0x00040000;
            *(vu32 *)&actor->flags_A8 &= ~0x00080000;
            *(vu32 *)&actor->flags_A8 &= ~0x00100000;
            *(vu32 *)&actor->flags_A8 &= ~0x00200000;
            actor->flags_A8.bits28_29 = func_ov000_021e7f20((u16)((*(u32 *)&actor->flags_A8 << 4) >> 30));
            actor->flags_A8.bit31 = 0;
            actor->flags_AC.bit4 = 0;
            *(vu32 *)&actor->unk_B0[0] &= ~0x80000000;
            *(vu32 *)&actor->flags_B4 &= ~0x00000001;
            *(vu32 *)&actor->flags_B4 &= ~0x00000002;
            *(vu32 *)&actor->flags_B4 &= ~0x00000004;
            *(u32 *)&actor->unk_20[0x10] = 0;
            *(u32 *)&actor->unk_20[0x14] = 0;
            actor->unk_38 = 0;
            actor->unk_90 = actor->unk_92 = actor->unk_94 = actor->unk_96 = actor->unk_98 = actor->unk_9A = 0;
            *(u16 *)&actor->unk_A2[0x04] = 0;
            actor->unk_54 = NULL;
            actor->flags_48.bit0 = 0;
            *(vu16 *)&actor->unk_4A[0x04] &= ~1;
            j = 0;
            do {
                actor->unk_5C[j] = -1;
                j++;
            } while (j < 5);
            func_ov000_021e81a8(actor);
        }
        i++;
    } while (i < 6);

    count = *(u16 *)(raw + 0x32C);
    if (count < 6) {
        do {
            FieldActor *actor = func_ov000_021e8194(count);
            actor->unk_64 = count;
            count++;
            actor->flags_A8.bit0 = 0;
            actor->flags_A8.bit1 = 0;
        } while (count < 6);
    }
}

void FieldParty_CopyActors(FieldState *state) {
    u8 *raw = (u8 *)state;
    u16 i;
    FieldActor *actor;
    u16 count;

    if (!g_FieldCtrlState.flags_12C.bits.bit0) {
        return;
    }

    i = 0;
    count = 0;
    if (*(u16 *)(raw + 0x32C) > 0) {
        do {
            FieldActor *src = func_ov000_021e8194(i);
            FieldActor *dst = func_ov000_021e8180(i);
            Mem_Copy(src, dst, sizeof(FieldActor));
            i++;
            count = *(u16 *)(raw + 0x32C);
        } while (i < count);
    }

    for (; count < 6; count++) {
        FieldActor *actor = func_ov000_021e8180(count);
        actor->unk_64 = count;
        actor->flags_A8.bit0 = 0;
        actor->flags_A8.bit1 = 0;
    }
}

void Party_RecalcAllWarpStats_Thunk(void) {
    ((void (*)(void))Party_RecalcAllWarpStats)();
}

void Party_RecalcAllWarpStats(void) {
    u16 i;

    for (i = 0; i < g_FieldWarpState.unk_8C; i++) {
        Character *ch = FieldParty_GetCharacter(i);
        EquipTargetStats *stats = Party_GetStatsCache(i);
        Party_CalcEquipBonus_Thunk(ch, stats);
        Party_ClampStats(ch, stats);
    }
}

void Party_CalcEquipBonus_Thunk(Character *ch, EquipTargetStats *stats) {
    ((void (*)(Character *, EquipTargetStats *))Party_CalcEquipBonus)(ch, stats);
}

void Party_CalcEquipBonus(Character *ch, EquipTargetStats *stats) {
    u16 i;

    stats->hpBonus = 0;
    stats->mpBonus = 0;
    stats->powerBonus = 0;
    stats->defenseBonus = 0;
    stats->spiritBonus = 0;
    stats->magicDefBonus = 0;
    stats->agilityBonus = 0;
    stats->critBonus = data_02036438[ch->charId * 0x64];

    i = 0;
    do {
        stats->hpBonus += data_0204a300[ch->equip[i]].hpQ4 >> 4;
        stats->mpBonus += data_0204a300[ch->equip[i]].mpQ4 >> 4;
        stats->powerBonus = (u16)stats->powerBonus + ((s16)data_0204a300[ch->equip[i]].powerQ4 >> 4);
        stats->defenseBonus = (u16)stats->defenseBonus + ((s16)data_0204a300[ch->equip[i]].defenseQ4 >> 4);
        stats->spiritBonus = (u16)stats->spiritBonus + ((s16)data_0204a300[ch->equip[i]].spiritQ4 >> 4);
        stats->magicDefBonus = (u16)stats->magicDefBonus + ((s16)data_0204a300[ch->equip[i]].magicDefQ4 >> 4);
        stats->agilityBonus = (u16)stats->agilityBonus + ((s16)data_0204a300[ch->equip[i]].agilityQ4 >> 4);
        stats->critBonus += data_0204a300[ch->equip[i]].crit;
        i++;
    } while (i < 5);

    Equip_ApplySetBonus(ch, stats);
}

void Party_ClampStats(Character *ch, EquipTargetStats *stats) {
    s32 val;

    val = (ch->maxHpQ4 >> 4) + stats->hpBonus;
    if (val >= 9999) {
        val = 9999;
    }
    stats->hp = val;

    val = stats->mpBonus + (ch->maxMpQ4 >> 4);
    if (val >= 999) {
        val = 999;
    }
    stats->mp = val;

    val = (u16)stats->powerBonus + (ch->power >> 4);
    if (val >= 255) {
        val = 255;
    }
    stats->power = val;

    val = (u16)stats->defenseBonus + (ch->defense >> 4);
    if (val >= 255) {
        val = 255;
    }
    stats->defense = val;

    val = (u16)stats->spiritBonus + (ch->spirit >> 4);
    if (val >= 255) {
        val = 255;
    }
    stats->spirit = val;

    val = (u16)stats->magicDefBonus + (ch->magicDef >> 4);
    if (val >= 255) {
        val = 255;
    }
    stats->magicDef = val;

    val = (u16)stats->agilityBonus + (ch->agility >> 4);
    if (val >= 255) {
        val = 255;
    }
    stats->agility = val;

    {
        s16 crit = stats->critBonus;
        if (crit >= 100) {
            crit = 100;
        }
        stats->crit = crit;
    }

    if (stats->hp < 1) {
        stats->hp = 1;
    }
    if (stats->mp < 0) {
        stats->mp = 0;
    }
}

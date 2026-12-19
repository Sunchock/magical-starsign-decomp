/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "character.h"
#include "equip_stats.h"
#include "field_actor.h"
#include "field_core.h"
#include "game_state.h"

typedef struct EquipSetItems {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 itemIds[5];
    /* 0x0C */ u8 pad_0C[0x20];
} EquipSetItems;

typedef struct EquipSetBonusS32 {
    s32 val;
    u8 pad[0x28];
} EquipSetBonusS32;

typedef struct EquipSetBonusS8 {
    s8 val;
    u8 pad[0x2B];
} EquipSetBonusS8;

extern u8 g_PartyMemberIds[PARTY_MAX_MEMBERS];
extern EquipTargetStats g_PartyStatsCache[];
extern EquipSetItems data_02053300[];
extern EquipSetBonusS32 data_0205330c[];
extern EquipSetBonusS32 data_02053310[];
extern EquipSetBonusS32 data_02053314[];
extern EquipSetBonusS32 data_02053318[];
extern EquipSetBonusS32 data_0205331c[];
extern EquipSetBonusS32 data_02053320[];
extern EquipSetBonusS32 data_02053324[];
extern EquipSetBonusS8 data_02053328[];
extern s8 data_02036438[];

extern FieldActor *func_ov000_021e8194(u16 index);

s32 FieldParty_FindMemberSlot(u32 charId);
EquipTargetStats *Party_GetStatsCache(s32 slot);
Character *FieldParty_GetCharacter(s32 slot);
u16 Party_CountEquippedItem(u16 itemId);
void FieldWarp_UpdateGuestFlags(void);
void Equip_ApplySetBonus(Character *ch, EquipTargetStats *stats);
void FieldParty_ApplySlotHpMpDelta(u16 slot, u16 hpDelta, u16 mpDelta);
void FieldParty_ApplyAllHpMpDelta(u16 hpDelta, u16 mpDelta);

void FieldParty_ApplyAllHpMpDelta(u16 hpDelta, u16 mpDelta) {
    u16 i = 0;

    do {
        FieldActor *actor = func_ov000_021e8194(i);
        if (actor->flags_A8.bit0) {
            FieldParty_ApplySlotHpMpDelta(actor->unk_64, hpDelta, mpDelta);
        }
    } while (++i < 6);
}

void FieldParty_ApplySlotHpMpDelta(u16 slot, u16 hpDelta, u16 mpDelta) {
    ((void (*)(u16, u16, u16))FieldParty_GetCharacter)(slot, hpDelta, mpDelta);
}

void Equip_ApplySetBonus(Character *ch, EquipTargetStats *stats) {
    u16 i;

    if (ch->equip[0] == 0x1B9 && ch->equip[1] == 0x1BA && ch->equip[2] == 0x1BB &&
        ch->equip[3] == 0x1BC && ch->equip[4] == 0x1BD) {
        if (StoryFlag_Get(0x45F) != 0) {
            stats->hpBonus = g_Characters[13].level * 10;
        }
        if (StoryFlag_Get(0x460) != 0) {
            stats->mpBonus = g_Characters[14].level * 10;
        }
        if (StoryFlag_Get(0x45B) != 0) {
            stats->powerBonus = g_Characters[10].level;
        }
        if (StoryFlag_Get(0x459) != 0) {
            stats->defenseBonus = g_Characters[8].level;
        }
        if (StoryFlag_Get(0x45D) != 0) {
            stats->spiritBonus = g_Characters[12].level;
        }
        if (StoryFlag_Get(0x45C) != 0) {
            stats->magicDefBonus = g_Characters[11].level;
        }
        if (StoryFlag_Get(0x45A) != 0) {
            stats->agilityBonus = g_Characters[9].level;
        }
        return;
    }

    i = 0;
    do {
        EquipSetItems *entry = &data_02053300[i];
        if (ch->equip[0] == entry->itemIds[0] && ch->equip[1] == entry->itemIds[1] &&
            ch->equip[2] == entry->itemIds[2] && ch->equip[3] == entry->itemIds[3] &&
            ch->equip[4] == entry->itemIds[4]) {
            stats->hpBonus = data_0205330c[i].val;
            stats->mpBonus = data_02053310[i].val;
            stats->powerBonus = data_02053314[i].val;
            stats->defenseBonus = data_02053318[i].val;
            stats->spiritBonus = data_0205331c[i].val;
            stats->magicDefBonus = data_02053320[i].val;
            stats->agilityBonus = data_02053324[i].val;
            stats->critBonus = data_02036438[ch->charId * 100] + data_02053328[i].val;
            return;
        }
    } while (++i < 12);
}

typedef struct FieldWarpFlags98Alias {
    u8 unk_00[0x98];
    struct {
        u16 bits0_7 : 8;
        u16 bit8 : 1;
        u16 bit9 : 1;
        u16 rest : 6;
    } flags_98;
} FieldWarpFlags98Alias;

void FieldWarp_UpdateGuestFlags(void) {
    ((FieldWarpFlags98Alias *)&g_FieldWarpState)->flags_98.bit8 = 0;
    ((FieldWarpFlags98Alias *)&g_FieldWarpState)->flags_98.bit9 = 0;
    if (FieldParty_FindMemberSlot(14) != -1) {
        ((FieldWarpFlags98Alias *)&g_FieldWarpState)->flags_98.bit8 = 1;
    }
    if (FieldParty_FindMemberSlot(13) != -1) {
        ((FieldWarpFlags98Alias *)&g_FieldWarpState)->flags_98.bit9 = 1;
    }
}

u16 Party_CountEquippedItem(u16 itemId) {
    u16 i;
    u16 count = 0;

    for (i = 0; i < g_FieldWarpState.unk_8C; i++) {
        Character *ch = FieldParty_GetCharacter(i);
        u16 j = 0;
        do {
            if (itemId == ch->equip[j]) {
                count++;
            }
        } while (++j < 5);
    }
    return count;
}

Character *FieldParty_GetCharacter(s32 slot) {
    return &g_Characters[g_PartyMemberIds[slot]];
}

EquipTargetStats *Party_GetStatsCache(s32 slot) {
    return &g_PartyStatsCache[slot];
}

s32 FieldParty_FindMemberSlot(u32 charId) {
    u16 i = 0;

    do {
        if (charId == g_GameState.partyMemberIds[i]) {
            return (s16)i;
        }
    } while (++i < PARTY_MAX_MEMBERS);
    return -1;
}

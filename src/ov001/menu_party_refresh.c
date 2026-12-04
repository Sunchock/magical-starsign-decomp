#include "equip_stats.h"
#include "game_state.h"

typedef struct MenuPartyCounter {
    u8 unk_00[0xA2];
    u16 count;
} MenuPartyCounter;

typedef struct MenuPartyList {
    Character *ptrs[PARTY_MAX_MEMBERS];
    u8 unk_18[0x122];
    u16 count;
} MenuPartyList;

extern MenuPartyCounter data_ov001_021e5958;

extern Character *Char_GetPtr(s32 charId);
extern Character *Party_GetCharacter(s32 index);
extern PartyEquipStats *Item_GetDataPtr(s32 partySlot);
extern void Menu_ComputeCurrentEquipBonuses(const Character *ch, EquipTargetStats *stats);
extern void Menu_FinalizeEquipStats(const Character *ch, EquipTargetStats *stats);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_InitPartyList(MenuPartyList *list) {
    u16 i;

    list->count = 0;
    for (i = 0; i < PARTY_MAX_MEMBERS; i++) {
        u8 charId = g_GameState.partyMemberIds[i];
        if (charId != 0) {
            list->ptrs[list->count] = Char_GetPtr(charId);
            list->count++;
        }
    }
}

void Party_RefreshAllEquipStats(void) {
    u16 i;

    for (i = 0; i < data_ov001_021e5958.count; i++) {
        Character *ch = Party_GetCharacter(i);
        PartyEquipStats *stats = Item_GetDataPtr(i);

        stats->savedMaxHp = ch->maxHpQ4 >> 4;
        stats->savedMaxMp = (s16)(ch->maxMpQ4 >> 4);
        Menu_ComputeCurrentEquipBonuses(ch, &stats->base);
        Menu_FinalizeEquipStats(ch, &stats->base);
        if ((ch->hpQ4 >> 4) > stats->base.hp) {
            ch->hpQ4 = stats->base.hp << 4;
        }
        if ((ch->mpQ4 >> 4) > stats->base.mp) {
            ch->mpQ4 = stats->base.mp << 4;
        }
    }
}

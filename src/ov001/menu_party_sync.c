#include "equip_stats.h"
#include "game_state.h"

typedef struct MenuFormationSrc {
    u8 unk_00[0x12888];
    u16 formation[BATTLE_FORMATION_SLOTS];
} MenuFormationSrc;

typedef struct MenuPartyCounter {
    u8 unk_00[0xA2];
    u16 count;
} MenuPartyCounter;

extern MenuFormationSrc data_ov001_021d3158;
extern MenuPartyCounter data_ov001_021e5958;

extern Character *Party_GetCharacter(s32 index);
extern PartyEquipStats *Item_GetDataPtr(s32 partySlot);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Party_ApplyComputedMaxHpMp(void) {
    u16 i;

    for (i = 0; i < data_ov001_021e5958.count; i++) {
        Character *ch = Party_GetCharacter(i);
        PartyEquipStats *stats = Item_GetDataPtr(i);

        ch->maxHpQ4 = stats->savedMaxHp << 4;
        ch->maxMpQ4 = stats->savedMaxMp << 4;
    }
}

void Menu_SyncBattleFormation(void) {
    u16 i;

    for (i = 0; i < BATTLE_FORMATION_SLOTS; i++) {
        g_GameState.battleFormation[i] = (u8)data_ov001_021d3158.formation[i];
    }
}

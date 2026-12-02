#include "character.h"
#include "game_state.h"
#include "types.h"
#include "wireless.h"

extern u16 data_0218e138;
extern u32 data_0218e168;

extern s32 func_02022af0(void (*cb)(void *));

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL func_02007550(void) {
    s32 res;

    if (data_0218e168 != 1) {
        OS_Terminate();
    }
    func_02009388(3);
    res = func_02022af0((void (*)(void *))func_02007ffc);
    if (res == 2) {
        return TRUE;
    }
    func_02009388(9);
    return FALSE;
}

u16 func_02007540(void) {
    return data_0218e138;
}

void Party_ResetInventoryAndStats(void) {
    u16 i;

    for (i = 0; i < INVENTORY_MAX_ITEMS; i++) {
        g_GameState.inventory[i] = 0;
    }
    for (i = 0; i < 0x73; i++) {
        g_GameState.unk_778[i] = 0;
    }
    for (i = 0; i < MAX_CHARACTERS; i++) {
        Char_InitStatsForLevel(&g_Characters[i], g_CharBaseStatsTable[i].initialLevel);
        g_Characters[i].status = 0xFF;
    }
}

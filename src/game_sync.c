#include "game_state.h"
#include "types.h"

extern GameState data_02074268;

/* Reverse emission order for mwccarm 1.2/sp4 */

void GameState_RestoreFieldSnapshot(void) {
    u16 i;

    g_GameState.currentMapId = data_02074268.currentMapId;

    for (i = 0; i < PARTY_MAX_MEMBERS; i++) {
        g_GameState.partyMemberIds[i] = data_02074268.partyMemberIds[i];
        g_GameState.partyPosX[i] = data_02074268.partyPosX[i];
        g_GameState.partyPosY[i] = data_02074268.partyPosY[i];
        g_GameState.partyDir[i] = data_02074268.partyDir[i];
    }

    for (i = 0; i < BATTLE_FORMATION_SLOTS; i++) {
        g_GameState.battleFormation[i] = data_02074268.battleFormation[i];
    }

    g_GameState.flags.bits.lightDarkPhase = data_02074268.flags.bits.lightDarkPhase;
    g_GameState.flags.bits.unk_9 = data_02074268.flags.bits.unk_9;

    g_GameState.lightDarkCounter = data_02074268.lightDarkCounter;
    g_GameState.planetOrbitAngles[0] = data_02074268.planetOrbitAngles[0];
    g_GameState.planetOrbitAngles[1] = data_02074268.planetOrbitAngles[1];
    g_GameState.planetOrbitAngles[2] = data_02074268.planetOrbitAngles[2];
    g_GameState.planetOrbitAngles[3] = data_02074268.planetOrbitAngles[3];
    g_GameState.planetOrbitAngles[4] = data_02074268.planetOrbitAngles[4];
    g_GameState.playTimeFrames = data_02074268.playTimeFrames;
}

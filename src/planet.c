#include "game_state.h"
#include "map_info.h"

#define PLANET_NONE 99
#define LIGHT_DARK_CYCLE_FRAMES 10800

typedef struct UnkSysState {
    u8 unk_00[0x26];
    u16 bit0 : 1;
    u16 unk_26_rest : 15;
} UnkSysState;

extern UnkSysState data_021531ac;

void Planet_SetOrbitAngle(s32 planetIndex, s32 angle) {
    switch (planetIndex) {
    case 0:
        g_GameState.planetOrbitAngles[4] = (u32)(u16)(angle & 0xFF) << 16;
        break;
    case 1:
        g_GameState.planetOrbitAngles[3] = (u32)(u16)(angle & 0xFF) << 16;
        break;
    case 2:
        g_GameState.planetOrbitAngles[2] = (u32)(u16)(angle & 0xFF) << 16;
        break;
    case 3:
        g_GameState.planetOrbitAngles[0] = (u32)(u16)(angle & 0xFF) << 16;
        break;
    case 4:
        g_GameState.planetOrbitAngles[1] = (u32)(u16)(angle & 0xFF) << 16;
        break;
    case 5:
    case 6:
        break;
    }
}

u16 Planet_GetOrbitAngle(s32 planetIndex) {
    u16 angle;

    switch (planetIndex) {
    case 0:
        angle = g_GameState.planetOrbitAngles[4] >> 16;
        break;
    case 1:
        angle = g_GameState.planetOrbitAngles[3] >> 16;
        break;
    case 2:
        angle = g_GameState.planetOrbitAngles[2] >> 16;
        break;
    case 3:
        angle = g_GameState.planetOrbitAngles[0] >> 16;
        break;
    case 4:
        angle = g_GameState.planetOrbitAngles[1] >> 16;
        break;
    case 5:
    case 6:
        return 0;
    default:
        return 0;
    }

    return angle & 0xFF;
}

u16 Map_GetCurrentPlanetId(void) {
    u16 mapId = g_GameState.currentMapId;
    const MapInfo *info = &g_MapInfoTable[mapId];
    u16 planetId = info->planetId;

    if (mapId == 0x1C || mapId == 0x1F || mapId == 0x21) {
        u16 var = EventVar_GetNibble(0x48);
        if (var == 0) {
            return PLANET_NONE;
        }
        planetId = var - 1;
    }
    return planetId;
}

u16 Map_GetPlanetId(s32 mapId) {
    const MapInfo *info = &g_MapInfoTable[mapId];
    u16 planetId = info->planetId;

    if (mapId == 0x1C || mapId == 0x1F || mapId == 0x21) {
        u16 var = EventVar_GetNibble(0x48);
        if (var == 0) {
            return PLANET_NONE;
        }
        planetId = var - 1;
    }
    return planetId;
}

s32 Planet_UpdateLightDarkCycle(void) {
    if (data_021531ac.bit0 != 0) {
        return;
    }
    if (Map_GetCurrentPlanetId() == PLANET_NONE) {
        return;
    }

    g_GameState.lightDarkCounter++;
    if (g_GameState.lightDarkCounter >= LIGHT_DARK_CYCLE_FRAMES) {
        g_GameState.flags.bits.lightDarkPhase = (g_GameState.flags.bits.lightDarkPhase == 0);
        g_GameState.lightDarkCounter = 0;
        return 1;
    }
    return 0;
}

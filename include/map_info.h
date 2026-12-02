#ifndef MAGICAL_STARSIGN_MAP_INFO_H
#define MAGICAL_STARSIGN_MAP_INFO_H

#include "types.h"

/* Map metadata table entry (0x16 bytes, g_MapInfoTable at 0x0202D430). */
typedef struct MapInfo {
    /* 0x00 */ u16 unk_00[10];
    /* 0x14 */ u16 planetId;
} MapInfo;

STATIC_ASSERT(sizeof(MapInfo) == 0x16, MapInfo_size);

extern const MapInfo g_MapInfoTable[];

u16 Map_GetPlanetId(s32 mapId);
u16 Map_GetCurrentPlanetId(void);

#endif /* MAGICAL_STARSIGN_MAP_INFO_H */

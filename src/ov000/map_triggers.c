/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct Rect16 {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
} Rect16;

typedef struct Point16 {
    s16 x;
    s16 y;
} Point16;

typedef struct MapBoxTrigger {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 active : 1;
            u32 unk_1_6 : 6;
            u32 w : 5;
            u32 h : 5;
            u32 unk_17_31 : 15;
        } bits;
    } flags;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 x;
    /* 0x0B */ u8 y;
} MapBoxTrigger;

typedef struct MapBoxTriggerList {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u16 countUsed;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ MapBoxTrigger entries[1];
} MapBoxTriggerList;

typedef struct MapEventTrigger {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 active : 1;
            u32 type : 5;
            u32 w : 5;
            u32 h : 5;
            u32 unk_16_30 : 15;
            u32 disabled : 1;
        } bits;
    } flags;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u16 id;
    /* 0x0A */ u8 x;
    /* 0x0B */ u8 y;
} MapEventTrigger;

typedef struct MapSwitchEntry {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 type : 4;
            u32 unk_5_31 : 27;
        } bits;
    } flags_00;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 tileX;
    /* 0x07 */ u8 tileY;
    /* 0x08 */ u8 unk_08[0x08];
    /* 0x10 */ s16 x;
    /* 0x12 */ s16 y;
    /* 0x14 */ u8 unk_14[0x06];
    /* 0x1A */ struct {
        u16 active : 1;
        u16 enabled : 1;
        u16 unk_2_3 : 2;
        u16 bit4 : 1;
        u16 bit5 : 1;
        u16 bit6 : 1;
        u16 bit7 : 1;
        u16 unk_8_15 : 8;
    } flags_1A;
} MapSwitchEntry;

typedef struct MapMetadataEntry {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
} MapMetadataEntry;

typedef struct MapCurrentInfo {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u16 mapId;
    /* 0x0A */ u16 subMapId;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 unk_0E;
} MapCurrentInfo;

extern MapSwitchEntry data_0217d87c[];
extern MapCurrentInfo data_0217f760;
extern MapEventTrigger data_ov000_021ff348;
extern MapEventTrigger data_ov000_0233b7c4[];
extern MapEventTrigger data_ov000_0233b8f0[];

extern BOOL Rect16_ContainsPoint(const Rect16 *r, const Point16 *pt);
extern void *Heap_Alloc(u32 size);
extern void Heap_Free(void *ptr);
extern void func_02024e68(void *dst, const void *src, s32 size);
extern void func_ov000_021acc9c(u16 arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4, s32 arg5);
extern MapMetadataEntry *func_ov000_021b5b94(u16 mapId);
extern void func_ov000_021b5d7c(void *dst);
extern void func_ov000_021e7fcc(void *actor, Point16 *outPos);
extern void *func_ov000_021e8194(s32 index);

MapBoxTrigger *MapBoxTrigger_FindAtPoint(MapBoxTriggerList *list, u32 unused, s16 x, s16 y, BOOL shrink);
MapEventTrigger *MapTrigger_FindEventAtPoint(u32 unused, s16 x, s16 y, u16 *outIndex);
MapEventTrigger *MapTrigger_FindGlobalEntryById(u16 id);
MapSwitchEntry *MapSwitch_FindAtPoint(u32 unused, s16 x, s16 y);
BOOL MapTrigger_FindType2Pos(u16 id, u16 *outPos);
BOOL MapTrigger_FindType3Pos(u16 id, u16 *outPos);
BOOL func_ov000_021b6af8(u16 mapId);
BOOL func_ov000_021b6aac(void);
BOOL func_ov000_021b6a60(void);
void MapSwitch_TriggerPlayerTileType9(void);
void MapSwitch_SetEnabledByType(u16 type, s32 enable);
s32 MapSwitch_CountFlag5ByType(u16 type);

/* 0x021b6e4c */
MapBoxTrigger *MapBoxTrigger_FindAtPoint(MapBoxTriggerList *list, u32 unused, s16 x, s16 y, BOOL shrink) {
    Rect16 rect;
    Point16 pt;
    MapBoxTrigger *entry;
    u16 i;

    (void)unused;
    pt.x = x;
    pt.y = y;
    entry = list->entries;
    for (i = 0; i < 0x18 - list->countUsed; i++, entry++) {
        if (!entry->flags.bits.active) {
            break;
        }
        rect.x = entry->x << 4;
        rect.y = entry->y << 4;
        rect.w = (entry->flags.bits.w + 1) * 16;
        rect.h = (entry->flags.bits.h + 1) * 16;
        if (shrink) {
            rect.w--;
            rect.h--;
        }
        if (Rect16_ContainsPoint(&rect, &pt)) {
            return entry;
        }
    }
    return NULL;
}

/* 0x021b6d78 */
MapEventTrigger *MapTrigger_FindEventAtPoint(u32 unused, s16 x, s16 y, u16 *outIndex) {
    Rect16 rect;
    Point16 pt;
    MapEventTrigger *entry;
    u16 i;

    (void)unused;
    i = 0;
    entry = data_ov000_0233b8f0;
    pt.x = x;
    pt.y = y;
    do {
        if (!entry->flags.bits.active) {
            break;
        }
        if (!entry->flags.bits.disabled) {
            rect.x = entry->x << 4;
            rect.y = entry->y << 4;
            rect.w = (entry->flags.bits.w + 1) * 16;
            rect.h = (entry->flags.bits.h + 1) * 16;
            if (Rect16_ContainsPoint(&rect, &pt)) {
                if (outIndex != NULL) {
                    *outIndex = i;
                }
                return entry;
            }
        }
        i++;
        entry++;
    } while (i < 0x19);
    return NULL;
}

/* 0x021b6cf4 */
MapEventTrigger *MapTrigger_FindGlobalEntryById(u16 id) {
    MapEventTrigger *buf;
    MapEventTrigger *cur;
    u16 i;

    buf = (MapEventTrigger *)Heap_Alloc(0x5DCC);
    func_ov000_021b5d7c(buf);
    i = 0;
    cur = buf;
    do {
        if (cur->id == id) {
            func_02024e68(&data_ov000_021ff348, cur, 0xC);
            Heap_Free(buf);
            return &data_ov000_021ff348;
        }
        i++;
        cur++;
    } while (i < 2000);
    Heap_Free(buf);
    return NULL;
}

/* 0x021b6c44 */
MapSwitchEntry *MapSwitch_FindAtPoint(u32 unused, s16 x, s16 y) {
    Rect16 rect;
    Point16 pt;
    MapSwitchEntry *entry;
    u16 i;

    (void)unused;
    i = 0;
    entry = data_0217d87c;
    pt.x = x;
    pt.y = y;
    do {
        if (!entry->flags_1A.active) {
            break;
        }
        if (entry->flags_1A.enabled && !entry->flags_1A.bit5) {
            rect.x = entry->x - 8;
            rect.y = entry->y - 16;
            rect.w = 16;
            rect.h = 16;
            if (Rect16_ContainsPoint(&rect, &pt)) {
                return entry;
            }
        }
        i++;
        entry++;
    } while (i < 0x14);
    return NULL;
}

/* 0x021b6bc4 */
BOOL MapTrigger_FindType2Pos(u16 id, u16 *outPos) {
    MapEventTrigger *entry;
    u16 i;

    i = 0;
    entry = data_ov000_0233b7c4;
    do {
        if (!entry->flags.bits.active) {
            break;
        }
        if (entry->flags.bits.type == 2 && entry->id == id) {
            outPos[0] = entry->x;
            outPos[1] = entry->y;
            return TRUE;
        }
        i++;
        entry++;
    } while (i < 0x19);
    return FALSE;
}

/* 0x021b6b44 */
BOOL MapTrigger_FindType3Pos(u16 id, u16 *outPos) {
    MapEventTrigger *entry;
    u16 i;

    i = 0;
    entry = data_ov000_0233b7c4;
    do {
        if (!entry->flags.bits.active) {
            break;
        }
        if (entry->flags.bits.type == 3 && entry->id == id) {
            outPos[0] = entry->x;
            outPos[1] = entry->y;
            return TRUE;
        }
        i++;
        entry++;
    } while (i < 0x19);
    return FALSE;
}

/* 0x021b6af8 */
BOOL func_ov000_021b6af8(u16 mapId) {
    MapMetadataEntry *entry = func_ov000_021b5b94(mapId);

    if (entry->unk_00 == -1 && entry->unk_04 == -1) {
        return FALSE;
    }
    if (entry->unk_06 == -1) {
        return FALSE;
    }
    return TRUE;
}

/* 0x021b6aac */
BOOL func_ov000_021b6aac(void) {
    MapMetadataEntry *entry = func_ov000_021b5b94(data_0217f760.mapId);

    if (data_0217f760.unk_0C == 1 && entry->unk_08 == -1) {
        return FALSE;
    }
    return TRUE;
}

/* 0x021b6a60 */
BOOL func_ov000_021b6a60(void) {
    MapMetadataEntry *entry = func_ov000_021b5b94(data_0217f760.subMapId);

    if (data_0217f760.unk_0E == 1 && entry->unk_08 == -1) {
        return FALSE;
    }
    return TRUE;
}

/* 0x021b6964 */
void MapSwitch_TriggerPlayerTileType9(void) {
    Point16 pos;
    MapSwitchEntry *entry;
    u16 i;

    func_ov000_021e7fcc(func_ov000_021e8194(0), &pos);
    pos.y--;
    pos.x >>= 4;
    pos.y >>= 4;
    i = 0;
    entry = data_0217d87c;
    do {
        if (!entry->flags_1A.active) {
            return;
        }
        if (entry->flags_1A.enabled && !entry->flags_1A.bit4 && entry->flags_00.bits.type == 9 &&
            pos.x == entry->tileX && pos.y == entry->tileY) {
            entry->flags_1A.bit5 = 0;
            entry->flags_1A.bit7 = 1;
            func_ov000_021acc9c(entry->tileX, entry->tileY, 1, 1, 1, 1);
        }
        i++;
        entry++;
    } while (i < 0x14);
}

/* 0x021b67e8 */
void MapSwitch_SetEnabledByType(u16 type, s32 enable) {
    Point16 pos;
    MapSwitchEntry *entry;
    u16 i;

    func_ov000_021e7fcc(func_ov000_021e8194(0), &pos);
    pos.y--;
    pos.x >>= 4;
    pos.y >>= 4;
    i = 0;
    entry = data_0217d87c;
    do {
        if (!entry->flags_1A.active) {
            return;
        }
        if (!entry->flags_1A.bit4 && entry->flags_00.bits.type == type) {
            s16 tx = entry->x - 8;
            s16 ty = entry->y - 16;

            if (pos.x != tx || pos.y != ty) {
                entry->flags_1A.enabled = (u16)enable;
                if (enable != 0) {
                    entry->flags_1A.bit5 = 0;
                    entry->flags_1A.bit7 = 1;
                }
                if (enable != 0) {
                    func_ov000_021acc9c((u16)(tx >> 4), (u16)(ty >> 4), 1, 1, 1, 1);
                } else {
                    func_ov000_021acc9c((u16)(tx >> 4), (u16)(ty >> 4), 1, 1, 1, 0);
                }
            }
        }
        i++;
        entry++;
    } while (i < 0x14);
}

/* 0x021b6774 */
s32 MapSwitch_CountFlag5ByType(u16 type) {
    MapSwitchEntry *entry;
    u16 i;
    u16 count;

    i = 0;
    count = 0;
    entry = data_0217d87c;
    do {
        if (!entry->flags_1A.active) {
            break;
        }
        if (entry->flags_1A.bit5 && entry->flags_00.bits.type == type) {
            count++;
        }
        i++;
        entry++;
    } while (i < 0x14);
    return count;
}

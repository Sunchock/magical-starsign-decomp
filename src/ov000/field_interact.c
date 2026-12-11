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

typedef struct Ov000GfxState {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 mode : 4;
            u32 unk_4_23 : 20;
            u32 bits24_25 : 2;
            u32 bits26_27 : 2;
            u32 rest : 4;
        } bits;
    } flags_00;
    /* 0x04 */ union {
        u16 raw;
        struct {
            u16 bits0_1 : 2;
            u16 bit2 : 1;
            u16 rest : 13;
        } bits;
    } flags_04;
} Ov000GfxState;

typedef struct Ov000FieldWarpState {
    /* 0x000 */ u8 unk_00[0x78];
    /* 0x078 */ s16 targetX;
    /* 0x07A */ s16 targetY;
    /* 0x07C */ u8 unk_7C[0x1A];
    /* 0x096 */ u16 stepCounter;
    /* 0x098 */ union {
        u16 raw;
        struct {
            u16 bits0_5 : 6;
            u16 bit6 : 1;
            u16 bit7 : 1;
            u16 bit8 : 1;
            u16 bit9 : 1;
            u16 rest : 6;
        } bits;
    } flags_98;
} Ov000FieldWarpState;

typedef struct Ov000FieldSaveExt {
    /* 0x000 */ u8 unk_00[0x12C];
    /* 0x12C */ struct {
        u32 bits0_10 : 11;
        u32 bit11 : 1;
        u32 rest : 20;
    } flags_12C;
} Ov000FieldSaveExt;

typedef struct Ov000NpcManager {
    /* 0x00 */ u8 unk_00[0xDC];
    /* 0xDC */ u16 npcCount;
} Ov000NpcManager;

typedef struct Ov000TargetState {
    /* 0x00 */ u8 unk_00[0xAA];
    /* 0xAA */ s16 targetActorIdx;
} Ov000TargetState;

typedef struct Ov000Actor {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ u8 unk_04[0x18];
    /* 0x1C */ u16 width;
    /* 0x1E */ u16 height;
    /* 0x20 */ u8 unk_20[0x88];
    /* 0xA8 */ struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags_A8;
    /* 0xAC */ struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags_AC;
} Ov000Actor;

typedef struct Ov000InteractObj {
    /* 0x00 */ struct {
        u32 bit0 : 1;
        u32 bits1_6 : 6;
        u32 w : 5;
        u32 h : 5;
        u32 rest : 15;
    } flags;
    /* 0x04 */ u8 unk_04[0x04];
    /* 0x08 */ u16 index;
    /* 0x0A */ u8 tileX;
    /* 0x0B */ u8 tileY;
} Ov000InteractObj;

typedef struct Ov000MapTileAttr {
    u16 encounterTier : 2;
    u16 areaIdx : 2;
    u16 bits4_9 : 6;
    u16 bit10 : 1;
    u16 bit11 : 1;
    u16 rest : 4;
} Ov000MapTileAttr;

typedef struct Ov000MapTileData {
    u8 unk_00[8];
} Ov000MapTileData;

extern Ov000GfxState data_02153660;
extern Ov000MapTileData *data_0215f6d0[];
extern Ov000MapTileData *data_0215f6dc[];
extern Ov000FieldSaveExt data_0217f660;
extern const u8 data_ov000_021f8488[];
extern const u8 data_ov000_021f848c[];
extern const u8 data_ov000_021f8490[];
extern const u8 data_ov000_021f8494[];
extern Ov000MapTileData data_ov000_021ff340;
extern Ov000TargetState data_ov000_022d6460;
extern Ov000InteractObj data_ov000_0233b7c4[];

extern BOOL Rect16_ContainsPoint(const Rect16 *rect, const Point16 *pt);
extern u16 Anim_RandU16(void);
extern s32 HW_DivMod(s32 num, s32 den);

extern Ov000MapTileAttr *Map_GetTriggerTilePtr(s32 tileX, s32 tileY);
extern void func_ov000_021e7fcc(Ov000Actor *actor, Point16 *outPos);
extern Ov000Actor *func_ov000_021e8194(s32 index);
extern u32 func_ov000_021e86b4(const Point16 *a, const Point16 *b);

s32 Field_UpdateRandomEncounter(const Point16 *offset);
Ov000MapTileData *Map_GetTileData(s32 layer, s32 y, s32 x);
u16 *MapTile_GetRemappedU16Ptr(const Ov000MapTileAttr *tile, u16 *arr, u32 idx);
u32 MapTile_RemapDir(const Ov000MapTileAttr *tile, u32 idx);
const u8 *MapTile_GetFlipRemapTable(const Ov000MapTileAttr *tile);
void Field_UpdateTargetActorCursor(void);
Ov000Actor *Field_HitTestPartyActor(const Point16 *pt);
Ov000Actor *Field_HitTestNpcActor(const Point16 *pt);
Ov000InteractObj *Field_HitTestInteractObj(const Point16 *pt);
Ov000InteractObj *Field_HitTestInteractObjNext(Ov000InteractObj *obj, const Point16 *pt);
Ov000InteractObj *Field_HitTestInteractObjAt(s32 unused, s16 x, s16 y, BOOL shrink);

s32 Field_UpdateRandomEncounter(const Point16 *offset) {
    Point16 pos;
    Ov000MapTileAttr *tile;
    u16 base;
    u16 range;

    if (!data_02153660.flags_04.bits.bit2 ||
        ((Ov000FieldWarpState *)&data_02182060)->flags_98.bits.bit7) {
        return 0;
    }

    func_ov000_021e7fcc(func_ov000_021e8194(0), &pos);
    pos.y--;
    pos.x += offset->x;
    pos.y += offset->y;

    tile = Map_GetTriggerTilePtr(pos.x >> 4, pos.y >> 4);
    switch (tile->encounterTier) {
    case 0:
        return 0;
    case 1:
        base = 1;
        range = 2;
        break;
    case 2:
        base = 1;
        range = 5;
        break;
    case 3:
        base = 3;
        range = 5;
        break;
    }

    if (((Ov000FieldWarpState *)&data_02182060)->flags_98.bits.bit8) {
        base <<= 1;
        range <<= 1;
    }
    if (((Ov000FieldWarpState *)&data_02182060)->flags_98.bits.bit9) {
        range >>= 1;
        base >>= 1;
    }

    ((Ov000FieldWarpState *)&data_02182060)->stepCounter +=
        base + HW_DivMod(Anim_RandU16(), range);
    if (((Ov000FieldWarpState *)&data_02182060)->stepCounter >= 100) {
        ((Ov000FieldWarpState *)&data_02182060)->stepCounter = 0;
        g_Encounter.areaIdx = tile->areaIdx;
        return 1;
    }
    return 0;
}

Ov000MapTileData *Map_GetTileData(s32 layer, s32 y, s32 x) {
    Ov000MapTileData *table;

    if (data_0217f660.flags_12C.bit11) {
        if (data_02153660.flags_00.bits.bits24_25 == 2) {
            table = data_0215f6dc[layer];
        } else {
            table = data_0215f6d0[layer];
        }
    } else {
        table = data_0215f6d0[layer];
    }

    if (table == NULL) {
        return &data_ov000_021ff340;
    }
    return &table[x + y * 0x40];
}

u16 *MapTile_GetRemappedU16Ptr(const Ov000MapTileAttr *tile, u16 *arr, u32 idx) {
    return &arr[MapTile_RemapDir(tile, idx)];
}

u32 MapTile_RemapDir(const Ov000MapTileAttr *tile, u32 idx) {
    if (tile->bit10 && tile->bit11) {
        return data_ov000_021f8490[idx];
    }
    if (tile->bit10) {
        return data_ov000_021f848c[idx];
    }
    if (tile->bit11) {
        idx = data_ov000_021f8488[idx];
    }
    return idx;
}

const u8 *MapTile_GetFlipRemapTable(const Ov000MapTileAttr *tile) {
    if (tile->bit10 && tile->bit11) {
        return data_ov000_021f8490;
    }
    if (tile->bit10) {
        return data_ov000_021f848c;
    }
    if (tile->bit11) {
        return data_ov000_021f8488;
    }
    return data_ov000_021f8494;
}

void Field_UpdateTargetActorCursor(void) {
    Point16 pos;
    Ov000Actor *actor;

    actor = func_ov000_021e8194((u16)data_ov000_022d6460.targetActorIdx);
    if (!actor->flags_A8.bit0 || actor->flags_AC.bit0) {
        data_ov000_022d6460.targetActorIdx = -1;
        return;
    }
    func_ov000_021e7fcc(actor, &pos);
    {
        Ov000FieldWarpState *warp = (Ov000FieldWarpState *)&data_02182060;
        s16 y = pos.y - 8;
        s16 x = pos.x;
        warp->flags_98.bits.bit6 = 1;
        warp->targetX = x;
        warp->targetY = y;
    }
}

Ov000Actor *Field_HitTestPartyActor(const Point16 *pt) {
    Rect16 rect;
    u16 i;
    Ov000Actor *actor;

    i = 0;
    do {
        actor = func_ov000_021e8194(i);
        if (actor->flags_A8.bit0 && !actor->flags_AC.bit0) {
            rect.x = (actor->x >> 4) - ((u32)actor->width >> 1);
            rect.y = (actor->y >> 4) - actor->height;
            rect.w = actor->width;
            rect.h = actor->height + 8;
            if (Rect16_ContainsPoint(&rect, pt)) {
                return actor;
            }
        }
        i++;
    } while (i < 6);
    return NULL;
}

Ov000Actor *Field_HitTestNpcActor(const Point16 *pt) {
    Ov000Actor *hitActors[20];
    u32 hitDists[20];
    Point16 actorPos;
    Rect16 rect;
    u16 i;
    u16 hitCount;
    Ov000Actor *actor;
    Ov000Actor *bestActor;
    u32 minDist;

    hitCount = 0;
    for (i = 0; i < ((Ov000NpcManager *)&data_02182160)->npcCount; i++) {
        actor = func_ov000_021e8194((u16)(i + 6));
        if (actor->flags_A8.bit0 && !actor->flags_AC.bit0) {
            rect.x = (actor->x >> 4) - ((u32)actor->width >> 1);
            rect.y = (actor->y >> 4) - actor->height;
            rect.w = actor->width;
            rect.h = actor->height + 8;
            if (Rect16_ContainsPoint(&rect, pt)) {
                func_ov000_021e7fcc(actor, &actorPos);
                hitActors[hitCount] = actor;
                hitDists[hitCount] = func_ov000_021e86b4(pt, &actorPos);
                hitCount++;
            }
        }
    }

    if (hitCount == 0) {
        return NULL;
    }
    if (hitCount == 1) {
        return hitActors[0];
    }

    bestActor = NULL;
    minDist = 0xFFFFFFFF;
    for (i = 0; i < hitCount; i++) {
        Ov000Actor *cand = hitActors[i];
        u32 dist = hitDists[i];
        if (dist < minDist) {
            minDist = dist;
            bestActor = cand;
        }
    }
    return bestActor;
}

Ov000InteractObj *Field_HitTestInteractObj(const Point16 *pt) {
    Rect16 rect;
    Ov000InteractObj *obj;
    u16 i;

    obj = data_ov000_0233b7c4;
    for (i = 0; i < 25; i++) {
        if (!obj->flags.bit0) {
            break;
        }
        rect.x = obj->tileX << 4;
        rect.y = obj->tileY << 4;
        rect.w = (obj->flags.w + 1) * 16;
        rect.h = (obj->flags.h + 1) * 16;
        if (Rect16_ContainsPoint(&rect, pt)) {
            return obj;
        }
        obj++;
    }
    return NULL;
}

Ov000InteractObj *Field_HitTestInteractObjNext(Ov000InteractObj *obj, const Point16 *pt) {
    Rect16 rect;
    Ov000InteractObj *next;
    u16 i;

    next = obj + 1;
    for (i = 0; i < 24 - obj->index; i++) {
        if (!next->flags.bit0) {
            break;
        }
        rect.x = next->tileX << 4;
        rect.y = next->tileY << 4;
        rect.w = (next->flags.w + 1) * 16;
        rect.h = (next->flags.h + 1) * 16;
        if (Rect16_ContainsPoint(&rect, pt)) {
            return next;
        }
        next++;
    }
    return NULL;
}

Ov000InteractObj *Field_HitTestInteractObjAt(s32 unused, s16 x, s16 y, BOOL shrink) {
    Rect16 rect;
    Point16 pt;
    Ov000InteractObj *obj;
    u16 i;

    pt.x = x;
    pt.y = y;
    obj = data_ov000_0233b7c4;
    for (i = 0; i < 25; i++) {
        if (!obj->flags.bit0) {
            break;
        }
        rect.x = obj->tileX << 4;
        rect.y = obj->tileY << 4;
        rect.w = (obj->flags.w + 1) * 16;
        rect.h = (obj->flags.h + 1) * 16;
        if (shrink) {
            rect.w--;
            rect.h--;
        }
        if (Rect16_ContainsPoint(&rect, &pt)) {
            return obj;
        }
        obj++;
    }
    return NULL;
}

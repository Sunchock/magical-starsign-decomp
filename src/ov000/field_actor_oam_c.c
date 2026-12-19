/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "gfx.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"

typedef struct Ov000TargetState {
    /* 0x00 */ u8 unk_00[0xAA];
    /* 0xAA */ s16 targetActorIdx;
    /* 0xAC */ u16 dir;
    /* 0xAE */ u8 unk_AE[0x06];
    /* 0xB4 */ u16 animFrame;
    /* 0xB6 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 rest : 12;
    } flags_B6;
} Ov000TargetState;

typedef struct MapEventBEntry {
    /* 0x00 */ struct {
        u32 bit0 : 1;
        u32 bits1_5 : 5;
        u32 widthTilesM1 : 5;
        u32 heightTilesM1 : 5;
        u32 bits16_30 : 15;
        u32 bit31 : 1;
    } flags;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 x;
    /* 0x0B */ u8 y;
} MapEventBEntry;

typedef struct FieldOamCellEntry {
    /* 0x00 */ s8 y;
    /* 0x01 */ s8 x;
    /* 0x02 */ union {
        u16 raw;
        struct {
            u16 tile : 10;
            u16 flip : 2;
            u16 size : 2;
            u16 shape : 2;
        } bits;
    } attr;
    /* 0x04 */ struct {
        u16 pal : 4;
        u16 rest : 12;
    } palBits;
} FieldOamCellEntry;

typedef struct FieldOamCellList {
    /* 0x00 */ u16 count;
    /* 0x02 */ FieldOamCellEntry entries[1];
} FieldOamCellList;

typedef struct FieldOamWorkBuffer {
    /* 0x00000 */ FieldOamSlot slots[128];
    /* 0x00600 */ u8 unk_00600[0x52C28 - 0x600];
    /* 0x52C28 */ u16 count;
} FieldOamWorkBuffer;

typedef struct MapEventSubInfo {
    /* 0x00 */ struct {
        u32 bits0_9 : 10;
        u32 bits10_13 : 4;
        u32 rest : 18;
    } bits;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
} MapEventSubInfo;

extern Ov000TargetState data_ov000_022d6460;
extern FieldPadExtState g_FieldPadState;
extern s32 g_FieldOamActiveBase;
extern MapEventBEntry g_MapEventDataB[];
extern FieldOamWorkBuffer *g_FieldOamActiveWork;
extern void (*g_FieldOamActiveSlots)();

u16 Oam_GetAttrBitSize(s32 shape, s32 size);
FieldActor *func_ov000_021e8194(u16 index);
void func_ov000_021edd20(s32 arg0, u16 arg1, s32 x, s16 y);
void func_ov000_021e7fcc(u32, void *);
void Field_DirGetDelta(s32 dir, s16 *outDx, s16 *outDy);
void func_ov000_021b5da0(s32 index, void *dst);
void MapLayerBankA_GetActiveScrollPos(Vec2s *outPos);
void MapLayerBankB_GetActiveScrollPos(Vec2s *outPos);
BOOL Rect16_Intersects(const FieldRect16 *a, const FieldRect16 *b);
void FieldOam_PushCellType6(const FieldOamCellList *cellList, s32 arg1, u16 tile, u32 attr0Flags, u16 pal, u32 prio, s32 arg6, s32 x, s32 y, s32 flag);
BOOL func_ov000_021e95a0(const FieldOamCellEntry *entry, s32 x, s32 y);

void Field_DrawInteractionIndicatorOam(void);
void Field_DrawVisibleMapEventsB(void);
void Field_DrawMapEventBGridOam(const MapEventBEntry *entry, const FieldRect16 *screenRect, const FieldRect16 *eventRect);
void FieldOam_PushCellListYSelectPrio(const FieldOamCellList *cellList, s32 unused, u16 tile, u32 attr0Flags, u16 pal, const u16 *prioPair, s32 arg6, s16 x, s16 y);
void FieldOam_PushCellList(const FieldOamCellList *cellList, s32 arg1, u16 tile, u32 attr0Flags, u16 pal, u32 prio, s32 arg6, s32 x, s32 y, s32 flag);

void Field_DrawInteractionIndicatorOam(void) {
    Vec2s pos;
    Vec2s scrollPos;
    s16 dx;
    s16 dy;
    u16 animId;

    if (g_FieldGfxState.flags_00.bits.mode != 0) {
        return;
    }
    if (g_FieldWarpState.flags_98.bit5) {
        return;
    }
    if (!g_FieldWarpState.flags_98.bit6) {
        return;
    }

    if (data_ov000_022d6460.targetActorIdx != -1) {
        if (!data_ov000_022d6460.flags_B6.bit2) {
            return;
        }
        if (data_ov000_022d6460.flags_B6.bit0) {
            return;
        }
        animId = 0x14;
    } else {
        if (data_ov000_022d6460.flags_B6.bit3) {
            if (!data_ov000_022d6460.flags_B6.bit2) {
                return;
            }
            if (data_ov000_022d6460.flags_B6.bit0) {
                return;
            }
            animId = 0x14;
        } else {
            if (data_ov000_022d6460.dir == 0) {
                return;
            }
            if (g_FieldPadState.unk_14 == 0) {
                return;
            }
            animId = (u16)(data_ov000_022d6460.dir + 0x14);
        }
    }

    MapLayerBankA_GetActiveScrollPos(&scrollPos);

    if (animId == 0x14) {
        pos.x = *(s16 *)((u8 *)&g_FieldWarpState + 0x78) - scrollPos.x;
        pos.y = *(s16 *)((u8 *)&g_FieldWarpState + 0x7A) - scrollPos.y;
        if (data_ov000_022d6460.flags_B6.bit3) {
            pos.x += 8;
        }
        pos.y -= 8;
        if (pos.x < -0x20 || pos.x > 0x120 || pos.y < -0x20 || pos.y > 0xE0) {
            return;
        }
        func_ov000_021edd20(animId, data_ov000_022d6460.animFrame, pos.x, pos.y);
        data_ov000_022d6460.animFrame++;
        return;
    }

    func_ov000_021e7fcc((u32)func_ov000_021e8194(0), &pos);
    Field_DirGetDelta(data_ov000_022d6460.dir, &dx, &dy);
    pos.x -= scrollPos.x;
    pos.y -= scrollPos.y;
    pos.x += dx * 0x10;
    pos.y += dy * 0x10;

    switch (data_ov000_022d6460.dir) {
    case 5:
        pos.y -= 8;
        break;
    case 3:
    case 7:
        pos.y -= 4;
        break;
    }

    func_ov000_021edd20(animId, data_ov000_022d6460.animFrame, pos.x, pos.y);
    data_ov000_022d6460.animFrame++;
}

void Field_DrawVisibleMapEventsB(void) {
    Vec2s scrollPos;
    FieldRect16 screenRect;
    FieldRect16 eventRect;
    MapEventBEntry *entry;
    u16 i;

    if (!g_FieldGfxState.flags_04.bits.bit3) {
        return;
    }

    entry = g_MapEventDataB;
    if (g_FieldOamActiveBase != 0) {
        MapLayerBankB_GetActiveScrollPos(&scrollPos);
    } else {
        MapLayerBankA_GetActiveScrollPos(&scrollPos);
    }

    screenRect.x = scrollPos.x;
    screenRect.y = scrollPos.y;
    screenRect.w = 0x100;
    screenRect.h = 0xC0;

    i = 0;
    do {
        if (!entry->flags.bit0) {
            return;
        }
        if (!entry->flags.bit31) {
            eventRect.x = entry->x << 4;
            eventRect.y = entry->y << 4;
            eventRect.w = (entry->flags.widthTilesM1 + 1) << 4;
            eventRect.h = (entry->flags.heightTilesM1 + 1) << 4;
            if (Rect16_Intersects(&screenRect, &eventRect)) {
                Field_DrawMapEventBGridOam(entry, &screenRect, &eventRect);
            }
        }
        i++;
        entry++;
    } while (i < 0x19);
}

void Field_DrawMapEventBGridOam(const MapEventBEntry *entry, const FieldRect16 *screenRect, const FieldRect16 *eventRect) {
    s16 y;
    s16 x;
    u16 animId;
    MapEventSubInfo info;
    u16 iy;
    u16 ix;

    (void)eventRect;

    if (g_FieldGfxState.flags_00.bits.mode != 0) {
        return;
    }

    func_ov000_021b5da0(entry->unk_08, &info);
    animId = (u16)(info.bits.bits10_13 + 0x15);
    y = (entry->y << 4) - screenRect->y;

    for (iy = 0; iy < entry->flags.heightTilesM1 + 1; iy++) {
        if (y > screenRect->y + screenRect->h) {
            return;
        }
        x = (entry->x << 4) - screenRect->x;
        for (ix = 0; ix < entry->flags.widthTilesM1 + 1; ix++) {
            if (x > screenRect->x + screenRect->w) {
                break;
            }
            func_ov000_021edd20(animId, 0, (s16)(x + 8), (s16)(y + 0x10));
            x += 0x10;
        }
        y += 0x10;
    }
}

void FieldOam_PushCellListYSelectPrio(const FieldOamCellList *cellList, s32 unused, u16 tile, u32 attr0Flags, u16 pal, const u16 *prioPair, s32 arg6, s16 x, s16 y) {
    u16 count;
    const FieldOamCellEntry *entry;
    u16 i;

    (void)unused;

    count = cellList->count;
    count = (count > 0x10) ? 0x10 : count;
    entry = cellList->entries;
    i = 0;
    if (count == 0) {
        return;
    }
    do {
        FieldOamSlot *slot;
        u32 prio;
        u16 bitSize;

        if (g_FieldOamActiveWork->count >= 0x80) {
            return;
        }
        slot = &g_FieldOamActiveWork->slots[g_FieldOamActiveWork->count];
        if (entry->y >= -0x10) {
            prio = prioPair[1];
        } else {
            prio = prioPair[0];
        }
        *(u32 *)slot = (u16)(attr0Flags << 10)
            | ((entry->y + y) & 0xFF)
            | (entry->attr.bits.shape << 14)
            | (((entry->x + x) & 0x1FF) << 16)
            | ((entry->attr.raw & 0x3C00) << 18);
        slot->attr2 = tile | (prio << 10) | ((pal + entry->palBits.pal) << 12);
        g_FieldOamActiveSlots((s16)(arg6 + (s16)(y - 0xC0)));
        bitSize = Oam_GetAttrBitSize(entry->attr.bits.shape, entry->attr.bits.size);
        if (bitSize == 1) {
            bitSize++;
        }
        tile += (u32)bitSize >> 1;
        i++;
        entry++;
    } while (i < count);
}

void FieldOam_PushCellList(const FieldOamCellList *cellList, s32 arg1, u16 tile, u32 attr0Flags, u16 pal, u32 prio, s32 arg6, s32 x, s32 y, s32 flag) {
    const FieldOamCellEntry *entry;
    u16 count;
    u16 i;
    u32 attr0Bits;
    u32 prioShift;

    if (arg1 == 0xD5) {
        FieldOam_PushCellType6(cellList, arg1, tile, attr0Flags, pal, prio, arg6, x, y, flag);
        return;
    }

    count = cellList->count;
    entry = cellList->entries;
    i = 0;
    count = (count > 0x10) ? 0x10 : count;
    if (count == 0) {
        return;
    }
    attr0Bits = (u16)(attr0Flags << 10);
    prioShift = prio << 10;
    do {
        u16 bitSize;

        if (g_FieldOamActiveWork->count >= 0x80) {
            return;
        }
        if (func_ov000_021e95a0(entry, x, y)) {
            FieldOamSlot *slot = &g_FieldOamActiveWork->slots[g_FieldOamActiveWork->count];
            s32 yOff;
            *(u32 *)slot = attr0Bits
                | ((entry->y + y) & 0xFF)
                | (entry->attr.bits.shape << 14)
                | (((entry->x + x) & 0x1FF) << 16)
                | ((entry->attr.raw & 0x3C00) << 18);
            slot->attr2 = tile | prioShift | ((pal + entry->palBits.pal) << 12);
            if (flag == 0) {
                yOff = (s16)(y - 0xC0);
            } else {
                yOff = -0xC0;
            }
            g_FieldOamActiveSlots((s16)(yOff + arg6), prio);
        }
        bitSize = Oam_GetAttrBitSize(entry->attr.bits.shape, entry->attr.bits.size);
        if (bitSize == 1) {
            bitSize++;
        }
        if (arg1 == 0xBC) {
            if (entry->attr.bits.tile >= 0x40) {
                tile += (u32)bitSize >> 1;
            }
        } else {
            tile += (u32)bitSize >> 1;
        }
        i++;
        entry++;
    } while (i < count);
}

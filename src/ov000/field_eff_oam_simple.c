/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "field_core.h"
#include "field_map.h"

typedef struct CellOamEntry {
    /* 0x00 */ s8 y;
    /* 0x01 */ u8 attr0Hi;
    /* 0x02 */ struct {
        u16 x : 9;
        u16 attr1Hi : 7;
    } attr1;
    /* 0x04 */ union {
        struct {
            u16 tile : 10;
            u16 bits10_11 : 2;
            u16 pal : 4;
        } bits;
        struct {
            u16 animId : 8;
            u16 isAnim : 1;
            u16 rest : 7;
        } sub;
    } attr2;
} CellOamEntry;

STATIC_ASSERT(sizeof(CellOamEntry) == 6, CellOamEntry_size);

typedef struct CellData {
    /* 0x00 */ u16 count;
    /* 0x02 */ CellOamEntry entries[1];
} CellData;

typedef struct OamWorkEntry {
    /* 0x00 */ u16 attr0;
    /* 0x02 */ u16 attr1;
    /* 0x04 */ u16 attr2;
    /* 0x06 */ u8 unk_06[6];
} OamWorkEntry;

STATIC_ASSERT(sizeof(OamWorkEntry) == 0xC, OamWorkEntry_size);

typedef struct AnimSlotWork {
    /* 0x00 */ s16 curFrame;
    /* 0x02 */ u16 subFrames[16];
} AnimSlotWork;

STATIC_ASSERT(sizeof(AnimSlotWork) == 0x22, AnimSlotWork_size);

extern u8 data_ov000_0222f360[];
extern AnimSlotWork data_ov000_0222ff00[];
extern u8 data_ov000_02282b60[];
extern OamWorkEntry data_ov000_0222ff9c[];
extern u8 data_ov000_022d5760[];
extern OamWorkEntry data_ov000_02282bcc[];

u16 AnimSeq4_GetDuration(const void *seq);
void *AnimSeq4_GetEntry(void *bank, u16 idx);
u8 AnimSeq4_SampleFrame(void *bank, u16 idx, u16 time);
void *CellBank_GetEntry(void *bank, u16 idx);
void *func_02004d68(void *hdr);
void *func_02004d74(void *hdr);

void FieldEffOam_GetDimensions(const CellOamEntry *entry, u16 *outSize);
CellData *FieldEffAnim_GetFrameCell(u16 animId, u16 frame, s32 mode);
s32 FieldEff_DrawAffineOamCellMain(CellData *cell, u16 animId, u16 frame, s16 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_ov000_021e55f8(u16 param_0, s32 param_1);
void func_ov000_021e55a4(u16 param_0, s32 param_1);

CellData *FieldEff_SampleAnimSeq4Cell(AnimSlotWork *slot, u16 animId, u16 frameTime, s32 mode);
s32 FieldEff_DrawSubOamSimple(u16 animId, u16 frame, u16 param_2, s32 prio, s16 x, s16 y, u16 mode, s32 wrapX8);

/* 0x021d6738 */
u32 FieldEff_DrawAnimSeq4Nested(u32 slotIdx, u16 animId, u16 time, u16 arg3, s32 arg4, s32 arg5, s32 arg6, u16 mode) {
    AnimSlotWork *slot;
    CellData *cell;
    CellOamEntry *entry;
    u16 i;

    if (slotIdx >= 4) {
        return slotIdx;
    }

    slot = &data_ov000_0222ff00[slotIdx];
    cell = FieldEff_SampleAnimSeq4Cell(slot, animId, time, mode);
    if (cell == NULL) {
        return 1;
    }

    entry = cell->entries;
    for (i = 0; i < cell->count; i++) {
        if (entry->attr2.sub.isAnim) {
            u16 subFrame = slot->subFrames[i];
            CellData *subCell;

            slot->subFrames[i] = subFrame + 1;
            subCell = FieldEffAnim_GetFrameCell(entry->attr2.sub.animId, subFrame, 0);
            if (subCell == NULL) {
                continue;
            }
            FieldEff_DrawAffineOamCellMain(subCell, entry->attr2.sub.animId, subFrame, (s16)arg3, arg4, arg5, arg6);
        }
        entry++;
    }

    return 0;
}

/* 0x021d6654 */
CellData *FieldEff_SampleAnimSeq4Cell(AnimSlotWork *slot, u16 animId, u16 frameTime, s32 mode) {
    void *cellBank = func_02004d74(*(void **)(data_ov000_0222f360 + 0xc2c));
    void *animBank = func_02004d68(*(void **)(data_ov000_0222f360 + 0xc2c));
    u16 duration;
    u8 frameIdx;
    CellData *cell;
    u16 i;

    duration = AnimSeq4_GetDuration(AnimSeq4_GetEntry(animBank, animId));
    switch (mode) {
    case 0:
        break;
    case 1:
        if (frameTime >= duration) {
            frameTime = duration - 1;
        }
        break;
    case 2:
        if (frameTime >= duration) {
            return NULL;
        }
        break;
    }

    frameIdx = AnimSeq4_SampleFrame(animBank, animId, frameTime);
    cell = (CellData *)CellBank_GetEntry(cellBank, frameIdx);
    if (frameIdx != slot->curFrame) {
        i = 0;
        do {
            slot->subFrames[i] = 0;
        } while (++i < 16);
    }
    slot->curFrame = frameIdx;
    return cell;
}

/* 0x021d6490 */
s32 FieldEff_DrawMainOamSimpleEx(u16 animId, u16 frame, u16 param_2, s32 prio, s16 x, s16 y, u16 mode, s32 wrapX8) {
    CellOamEntry *entry;
    u16 i;
    CellData *cell;

    cell = FieldEffAnim_GetFrameCell(animId, frame, mode);
    if (cell == NULL) {
        return 1;
    }

    entry = cell->entries;
    for (i = 0; i < cell->count; i++, entry++) {
        u16 dims[2];
        s32 cellX;
        s32 objY;
        OamWorkEntry *oam;

        if (*(u16 *)(data_ov000_02282b60 + 0x64) >= 0x80) {
            break;
        }

        FieldEffOam_GetDimensions(entry, dims);
        if (wrapX8 != 0) {
            cellX = entry->attr1.x & 0xFF;
        } else {
            cellX = entry->attr1.x;
        }
        objY = entry->y + y;
        if (objY + dims[1] >= 0 && objY < 192) {
            u32 attr2;
            oam = &data_ov000_0222ff9c[*(u16 *)(data_ov000_02282b60 + 0x64)];
            oam->attr0 = (objY & 0xFF) | (entry->attr0Hi << 8);
            oam->attr1 = ((cellX + x) & 0x1FF) | (entry->attr1.attr1Hi << 9);
            attr2 = (prio << 10) | (entry->attr2.bits.tile + 0x200);
            oam->attr2 = attr2 | ((entry->attr2.bits.pal + 0xC) << 12);
            func_ov000_021e55f8(param_2, prio);
        }
    }

    if (g_FieldOverlayFlagB.flags_32.bit1) {
        s16 subY = y + 0xD0;
        if (subY > -64 && subY < 256) {
            FieldEff_DrawSubOamSimple(animId, frame, param_2, prio, x, subY, mode, wrapX8);
        }
    }

    return 0;
}

/* 0x021d6354 */
s32 FieldEff_DrawMainOamSimple(u16 animId, u16 frame, u16 param_2, s32 prio, s16 x, s16 y, u16 mode) {
    CellOamEntry *entry;
    u16 i;
    CellData *cell;

    cell = FieldEffAnim_GetFrameCell(animId, frame, mode);
    if (cell == NULL) {
        return 1;
    }

    entry = cell->entries;
    for (i = 0; i < cell->count; i++) {
        u16 dims[2];
        s32 cellX;
        s32 objY;
        OamWorkEntry *oam;

        if (*(u16 *)(data_ov000_02282b60 + 0x64) >= 0x80) {
            break;
        }

        FieldEffOam_GetDimensions(entry, dims);
        cellX = entry->attr1.x;
        objY = entry->y + y;
        if (objY + dims[1] >= 0 && objY < 192) {
            u32 attr2;
            oam = &data_ov000_0222ff9c[*(u16 *)(data_ov000_02282b60 + 0x64)];
            oam->attr0 = (objY & 0xFF) | (entry->attr0Hi << 8);
            oam->attr1 = ((cellX + x) & 0x1FF) | (entry->attr1.attr1Hi << 9);
            attr2 = (prio << 10) | (entry->attr2.bits.tile + 0x200);
            oam->attr2 = attr2 | ((entry->attr2.bits.pal + 0xC) << 12);
            func_ov000_021e55f8(param_2, prio);
        }
        entry++;
    }

    return 0;
}

/* 0x021d61fc */
s32 FieldEff_DrawSubOamSimple(u16 animId, u16 frame, u16 param_2, s32 prio, s16 x, s16 y, u16 mode, s32 wrapX8) {
    CellOamEntry *entry;
    u16 i;
    CellData *cell;

    cell = FieldEffAnim_GetFrameCell(animId, frame, mode);
    if (cell == NULL) {
        return 1;
    }

    entry = cell->entries;
    for (i = 0; i < cell->count; i++) {
        s32 objY;
        s32 cellX;
        u16 dims[2];
        OamWorkEntry *oam;

        if (*(u16 *)(data_ov000_022d5760 + 0x94) >= 0x80) {
            break;
        }

        FieldEffOam_GetDimensions(entry, dims);
        if (wrapX8 != 0) {
            cellX = entry->attr1.x & 0xFF;
        } else {
            cellX = entry->attr1.x;
        }
        objY = entry->y + y;
        if (objY + dims[1] >= 0 && objY < 192) {
            u32 attr2;
            oam = &data_ov000_02282bcc[*(u16 *)(data_ov000_022d5760 + 0x94)];
            oam->attr0 = (objY & 0xFF) | (entry->attr0Hi << 8);
            oam->attr1 = ((cellX + x) & 0x1FF) | (entry->attr1.attr1Hi << 9);
            attr2 = (prio << 10) | (entry->attr2.bits.tile + 0x200);
            oam->attr2 = attr2 | ((entry->attr2.bits.pal + 0xC) << 12);
            func_ov000_021e55a4(param_2, 0);
            entry++;
        }
    }

    return 0;
}

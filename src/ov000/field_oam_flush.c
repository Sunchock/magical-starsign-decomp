/* Reverse emission order for mwccarm 1.2/sp4 */
#include "field_map.h"
#include "types.h"

typedef struct FieldOamSortEntry {
    /* 0x00 */ u16 priority;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 slotIdx;
} FieldOamSortEntry;

typedef struct FieldMainOamWork {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ u16 count;
} FieldMainOamWork;

typedef struct FieldSubOamWork {
    /* 0x00 */ u8 unk_00[0x94];
    /* 0x94 */ u16 count;
} FieldSubOamWork;

extern FieldOamSortEntry g_FieldMainOamSortTable[];
extern FieldOamSortEntry g_FieldSubOamSortTable[];

/* 0x021e55f8 */
void FieldOam_PushMainSortEntry(u16 priority, u8 unk_02) {
    u16 idx = ((FieldMainOamWork *)g_FieldMainOamWork)->count;

    if (idx < 0x80) {
        FieldOamSortEntry *entry;

        g_FieldMainOamSortTable[idx].priority = priority;
        entry = &g_FieldMainOamSortTable[idx];
        entry->unk_02 = unk_02;
        entry->slotIdx = ((FieldMainOamWork *)g_FieldMainOamWork)->count;
        ((FieldMainOamWork *)g_FieldMainOamWork)->count++;
    }
}

/* 0x021e55a4 */
void FieldOam_PushSubSortEntry(u16 priority, u8 unk_02) {
    u16 idx = ((FieldSubOamWork *)g_FieldSubOamWork)->count;

    if (idx < 0x80) {
        FieldOamSortEntry *entry;

        g_FieldSubOamSortTable[idx].priority = priority;
        entry = &g_FieldSubOamSortTable[idx];
        entry->unk_02 = unk_02;
        entry->slotIdx = ((FieldSubOamWork *)g_FieldSubOamWork)->count;
        ((FieldSubOamWork *)g_FieldSubOamWork)->count++;
    }
}

/* 0x021e5514 */
void FieldOam_SetMainAffineRange(s16 scaleX, s16 scaleY, s16 rotation, BOOL doubleSize, u32 count) {
    u16 i;
    u16 idx;

    if (*(u16 *)(g_FieldMainOamWork + 0x64) == 0) {
        return;
    }
    idx = *(u16 *)(g_FieldMainOamWork + 0x64) - 1;
    i = 0;
    if (i < count) {
        do {
            FieldOamSlot *slot = &g_FieldMainOamSlots[idx];

            slot->scaleX = scaleX;
            slot->scaleY = scaleY;
            slot->rotation = rotation;
            if (doubleSize != 0) {
                slot->attr0 |= 0x300;
            } else {
                slot->attr0 |= 0x100;
            }
            i++;
            idx--;
        } while (i < count);
    }
}

/* 0x021e5484 */
void FieldOam_SetSubAffineRange(s16 scaleX, s16 scaleY, s16 rotation, BOOL doubleSize, u32 count) {
    u16 i;
    u16 idx;

    if (*(u16 *)(g_FieldSubOamWork + 0x94) == 0) {
        return;
    }
    idx = *(u16 *)(g_FieldSubOamWork + 0x94) - 1;
    i = 0;
    if (i < count) {
        do {
            FieldOamSlot *slot = &g_FieldSubOamSlots[idx];

            slot->scaleX = scaleX;
            slot->scaleY = scaleY;
            slot->rotation = rotation;
            if (doubleSize != 0) {
                slot->attr0 |= 0x300;
            } else {
                slot->attr0 |= 0x100;
            }
            i++;
            idx--;
        } while (i < count);
    }
}

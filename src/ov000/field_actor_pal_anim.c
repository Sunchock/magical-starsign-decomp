/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field_core.h"
#include "field_map.h"

typedef struct FieldAffineSortEntry {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
} FieldAffineSortEntry;

STATIC_ASSERT(sizeof(FieldAffineSortEntry) == 0x04, FieldAffineSortEntry_size);

typedef struct FieldPalAnimSlot {
    /* 0x00 */ BgAnimObj base;
    /* 0x20 */ const void *unk_20;
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 rest : 15;
        } bits;
    } flags_26;
} FieldPalAnimSlot;

STATIC_ASSERT(sizeof(FieldPalAnimSlot) == 0x28, FieldPalAnimSlot_size);

typedef struct FieldMapAreaCtrl {
    /* 0x00 */ u8 unk_00[0x4C];
    /* 0x4C */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_4C;
} FieldMapAreaCtrl;

extern FieldPadExtState g_FieldPadState;
extern FieldMapAreaCtrl g_FieldMapAreaCtrl;

extern FieldAffineSortEntry g_FieldMainOamSortTable[];
extern FieldAffineSortEntry g_FieldSubOamSortTable[];
extern FieldPalAnimSlot g_FieldMainPalAnimSlots[];
extern FieldPalAnimSlot g_FieldSubPalAnimSlots[];

void func_02005cfc(BgAnimObj *obj, void *p4, u16 b5, u16 f10, u16 b10);
void FieldPalAnim_StepCopy(FieldPalAnimSlot *slot, const void *palData, u8 unk2, u8 unk3);

FieldPalAnimSlot *FieldPalAnim_FindFreeMainSlot(void);
FieldPalAnimSlot *FieldPalAnim_FindFreeSubSlot(void);

void FieldActor_SortMainEntries(u32 count) {
    FieldAffineSortEntry *arr = g_FieldMainOamSortTable;
    u16 i;
    u16 j;

    for (i = 1; i < count; i++) {
        j = i;
        while (j >= 1 &&
               (arr[j - 1].unk_02 > arr[j].unk_02 ||
                (arr[j - 1].unk_02 == arr[j].unk_02 && arr[j - 1].unk_00 < arr[j].unk_00))) {
            FieldAffineSortEntry tmp = arr[j];
            arr[j] = arr[j - 1];
            arr[j - 1] = tmp;
            j--;
        }
    }
}

void FieldActor_SortSubEntries(u32 count) {
    FieldAffineSortEntry *arr = g_FieldSubOamSortTable;
    u16 i;
    u16 j;

    for (i = 1; i < count; i++) {
        j = i;
        while (j >= 1 &&
               (arr[j - 1].unk_02 > arr[j].unk_02 ||
                (arr[j - 1].unk_02 == arr[j].unk_02 && arr[j - 1].unk_00 < arr[j].unk_00))) {
            FieldAffineSortEntry tmp = arr[j];
            arr[j] = arr[j - 1];
            arr[j - 1] = tmp;
            j--;
        }
    }
}

void FieldPalAnim_ClearSlots(FieldPalAnimSlot *slot) {
    u16 i;

    i = 0;
    do {
        slot->flags_26.bits.bit0 = 0;
        slot->unk_20 = NULL;
        i++;
        slot++;
    } while (i < 4);
}

void FieldPalAnim_AllocMain(u32 unused, u16 param1, u16 param2, u8 param3, u16 param4, u16 param5, const void *param6) {
    FieldPalAnimSlot *slot = FieldPalAnim_FindFreeMainSlot();
    if (slot == NULL) {
        return;
    }
    func_02005cfc(&slot->base, g_FieldMainPalWork, (u16)(param1 + 0x10), param2, param5);
    slot->flags_26.bits.bit0 = 1;
    slot->unk_20 = param6;
    slot->unk_24 = param3;
    slot->unk_25 = (u8)param4;
}

void FieldPalAnim_AllocSub(u32 unused, u16 param1, u16 param2, u8 param3, u16 param4, u16 param5, const void *param6) {
    FieldPalAnimSlot *slot = FieldPalAnim_FindFreeSubSlot();
    if (slot == NULL) {
        return;
    }
    func_02005cfc(&slot->base, g_FieldSubPalWork, (u16)(param1 + 0x10), param2, param5);
    slot->flags_26.bits.bit0 = 1;
    slot->unk_20 = param6;
    slot->unk_24 = param3;
    slot->unk_25 = (u8)param4;
}

FieldPalAnimSlot *FieldPalAnim_FindFreeMainSlot(void) {
    FieldPalAnimSlot *slot = g_FieldMainPalAnimSlots;
    u16 i = 0;

    do {
        if (!slot->flags_26.bits.bit0) {
            return slot;
        }
        i++;
        slot++;
    } while (i < 4);
    return NULL;
}

FieldPalAnimSlot *FieldPalAnim_FindFreeSubSlot(void) {
    FieldPalAnimSlot *slot = g_FieldSubPalAnimSlots;
    u16 i = 0;

    do {
        if (!slot->flags_26.bits.bit0) {
            return slot;
        }
        i++;
        slot++;
    } while (i < 4);
    return NULL;
}

void FieldPalAnim_UpdateMain(void) {
    u16 i;
    FieldPalAnimSlot *slot;

    if (g_FieldPadState.flags_C6.bit0) {
        return;
    }
    if (g_FieldMapAreaCtrl.flags_4C.bit0) {
        return;
    }
    if (g_FieldCtrlState.flags_12C.bits.bit1) {
        return;
    }
    if (g_FieldCtrlState.flags_12C.bits.bit2) {
        return;
    }

    slot = g_FieldMainPalAnimSlots;
    i = 0;
    do {
        if (!slot->flags_26.bits.bit0) {
            return;
        }
        if (slot->base.type_1c == 0xE) {
            FieldPalAnim_StepCopy(slot, slot->unk_20, slot->unk_24, slot->unk_25);
        }
        i++;
        slot++;
    } while (i < 4);
}

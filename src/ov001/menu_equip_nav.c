#include "types.h"

typedef struct EquipNavEntry {
    u32 unk_00 : 20;
    u32 qty    : 5;
    u32 unk_19 : 7;
} EquipNavEntry;

typedef struct EquipNavState {
    u8 unk_00[0xF6];
    u16 count;
    u8 unk_F8[6];
    u16 index;
} EquipNavState;

extern EquipNavEntry data_ov001_021e946c[];
extern EquipNavState data_ov001_021eda58;

s32 Menu_SelectPrevOwnedOrbOrSkill(void) {
    u16 idx;
    EquipNavEntry *entry;

    idx = data_ov001_021eda58.index - 1;
    entry = &data_ov001_021e946c[idx];
    while (1) {
        if (entry->qty != 0) {
            data_ov001_021eda58.index = idx;
            return 1;
        }
        if (idx == 0) {
            break;
        }
        idx--;
        entry--;
    }
    return 0;
}

s32 Menu_SelectNextOwnedOrbOrSkill(void) {
    u16 idx;
    EquipNavEntry *entry;

    idx = data_ov001_021eda58.index + 1;
    entry = &data_ov001_021e946c[idx];
    while (1) {
        if (entry->qty != 0) {
            data_ov001_021eda58.index = idx;
            return 1;
        }
        idx++;
        if (idx >= data_ov001_021eda58.count) {
            break;
        }
        entry++;
    }
    return 0;
}

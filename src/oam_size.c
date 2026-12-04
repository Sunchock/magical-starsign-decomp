#include "types.h"

extern u16 data_02060350[];
extern u16 data_02060358[];
extern u16 data_02060360[];
extern u16 data_02060368[];
extern u16 data_02060370[];
extern u16 data_02060378[];
extern u16 data_02060380[];

/* Reverse emission order for mwccarm 1.2/sp4 */

u16 Oam_GetAttrBitSize(s32 shape, s32 size) {
    switch (shape) {
    case 0:
        return data_02060358[size];
    case 1:
    case 2:
        return data_02060370[size];
    default:
        return 0;
    }
}

void Oam_GetDimensions(s32 shape, s32 size, u16 *width, u16 *height) {
    switch (shape) {
    case 0:
        *height = data_02060360[size];
        *width = *height;
        return;
    case 1:
        *width = data_02060378[size];
        *height = data_02060380[size];
        return;
    case 2:
        *width = data_02060368[size];
        *height = data_02060350[size];
        return;
    default:
        *height = 0;
        *width = *height;
        return;
    }
}

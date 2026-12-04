#include "types.h"

typedef struct GlyphCtrlArgEntry {
    u16 argCount;
    u16 opcode;
} GlyphCtrlArgEntry;

extern GlyphCtrlArgEntry data_ov001_021c78b0[];
extern u16 data_ov001_021edb80[];

/* Reverse emission order for mwccarm 1.2/sp4 */

u16 GlyphStr_ReadCharOrNameSlot(const u16 *str, s32 index) {
    u16 ch = str[index];

    if (ch >= 0xFFF0) {
        u16 slot = (u16)(ch - 0xFFF0);
        if (slot < 8) {
            return data_ov001_021edb80[slot];
        }
        return 0;
    }
    return ch;
}

u16 GlyphCtrl_GetArgCount(u16 opcode) {
    u16 i = 0;

    do {
        u16 entryOp = data_ov001_021c78b0[i].opcode;
        if (entryOp == 0xFFFF) {
            break;
        }
        if (opcode == entryOp) {
            break;
        }
        i++;
    } while (1);
    return data_ov001_021c78b0[i].argCount;
}

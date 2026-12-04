#include "game_state.h"
#include "types.h"

extern u16 data_02074de0[];
extern u16 data_02074df0[];
extern u16 data_02074e40[];
extern u16 data_02079694[];

extern u16 func_02004634(s32 id, u32 arg1, u32 arg2);
extern const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);
extern void GlyphStr_CopyRange(u16 *dst, const u16 *start, const u16 *end);

/* Reverse emission order for mwccarm 1.2/sp4 */

u16 *NameTable_GetPartyOrNpcName(s32 id, u32 arg1, u32 arg2) {
    const u16 *start;
    const u16 *end;

    if (id == 1 && g_GameState.flags.bits.heroGender == 0) {
        start = data_02074de0;
        end = data_02074de0 + 8;
        goto copy;
    }
    if (id == 2 && g_GameState.flags.bits.heroGender == 1) {
        start = data_02074de0;
        end = data_02074de0 + 8;
        goto copy;
    }
    switch (id) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        start = data_02074df0 + (id - 3) * 8;
        end = start + 8;
        break;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        start = data_02074e40 + (id - 8) * 8;
        end = start + 8;
        break;
    default: {
        u16 idx = func_02004634(id, arg1, arg2);
        start = NameTable_GetStringPtr(1, idx);
        end = NameTable_GetStringPtr(1, (u16)(idx + 1));
        break;
    }
    }
copy:
    GlyphStr_CopyRange(data_02079694, start, end);
    return data_02079694;
}

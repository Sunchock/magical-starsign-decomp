#include "types.h"

u16 GlyphStr_LenUntilDelim(const u16 *start, const u16 *end) {
    u16 i;
    u16 count = 0;
    u16 maxLen = (u16)(((u32)end - (u32)start) >> 1);

    for (i = 0; i < maxLen; i++) {
        if (*start++ == 0xFFFF) {
            break;
        }
        count++;
    }
    return count;
}

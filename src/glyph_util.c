#include "types.h"

/* Reverse emission order for mwccarm 1.2/sp4 */

u16 *func_020046d4(u16 *dst, const u16 *src, const u16 *srcEnd, BOOL writeTerminator) {
    u16 count = (u16)(((u32)srcEnd - (u32)src) >> 1);
    u16 i;

    for (i = 0; i < count; i++) {
        if (*src == 0xFFFF) {
            if (writeTerminator) {
                *dst++ = 0xFFFF;
            }
            break;
        }
        *dst++ = *src++;
    }
    return dst;
}

const u16 *func_02004694(const u16 *str, u32 lineIndex) {
    u16 curLine = 0;

    while (curLine < lineIndex) {
        u16 ch;
        do {
            ch = *str++;
        } while (ch != 0xFFFF && ch != 0xFF00);
        curLine++;
    }
    return str;
}

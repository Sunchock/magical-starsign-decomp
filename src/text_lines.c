#include "types.h"

/* Reverse emission order for mwccarm 1.2/sp4 */

s16 GlyphStr_CountLines(const u16 *str) {
    u16 lines = 0;
    u16 ch;

    do {
        ch = *str++;
        if (ch == 0xFF00) {
            lines++;
        }
    } while (ch != 0xFFFF);
    return (s16)(lines + 1);
}

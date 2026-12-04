#include "types.h"

extern const s32 data_02060444[];

extern s32 HW_Div(s32 numer, s32 denom);
extern s32 HW_DivMod(s32 numer, s32 denom);

/* Reverse emission order for mwccarm 1.2/sp4 */

void GlyphStr_FormatDecimal(s16 *out, s32 val, s16 zeroChar, u16 digits) {
    const s32 *pow10 = &data_02060444[digits - 1];
    u16 i = 0;

    if (digits == 0) {
        return;
    }
    do {
        out[i] = (s16)(zeroChar + HW_Div(val, *pow10));
        val = HW_DivMod(val, *pow10);
        i++;
        pow10--;
    } while (i < digits);
}

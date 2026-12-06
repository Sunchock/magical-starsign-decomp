#include "types.h"

extern void GlyphStr_FormatDecimal(u16 *out, s32 val, u16 zeroChar, u16 digits);
extern u16 *Menu_GetMainBg0TilePtr(u16 tileX, u16 tileY);

void Menu_DrawNumber(s32 val, u16 x, u32 y, u32 digits, u16 zeroPad, u16 zeroChar, u16 pal) {
    u16 buf[12];
    u16 tileX;
    s32 started;
    u16 i;
    u16 *p;

    tileX = (u16)(x >> 3);
    GlyphStr_FormatDecimal(buf, val, zeroChar, (u16)digits);
    started = 0;
    p = buf;

    for (i = 0; i < digits; i++, p++) {
        if (!started && i != digits - 1) {
            switch (zeroPad) {
            case 0:
                if (*p == zeroChar) {
                    continue;
                }
                break;
            case 1:
                if (*p == zeroChar) {
                    tileX++;
                    continue;
                }
                break;
            }
        }
        {
            u16 tile = (u16)(zeroChar + (*p - zeroChar) * 2);

            *Menu_GetMainBg0TilePtr(tileX, (u16)(y >> 3)) = (u16)((pal << 12) | tile);
            *Menu_GetMainBg0TilePtr(tileX, (u16)((y >> 3) + 1)) = (u16)((tile + 1) | (pal << 12));
            tileX++;
            started = 1;
        }
    }
}

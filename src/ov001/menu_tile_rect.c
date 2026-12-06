#include "types.h"

typedef struct MenuTileRect {
    /* 0x00 */ u16 baseTile;
    /* 0x02 */ u16 palette;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ u32 strideFlag;
    /* 0x0C */ s16 x;
    /* 0x0E */ s16 y;
} MenuTileRect;

extern u16 *Menu_GetMainBg0TilePtr(u16 tileX, u16 tileY);

void Menu_DrawTileRect(const MenuTileRect *rect) {
    u16 tileX = (u16)(rect->x / 8);
    u16 tileY = (u16)(rect->y / 8);
    u16 tile = rect->baseTile;
    u16 row;

    for (row = 0; row < rect->height; row++) {
        u16 *dst = Menu_GetMainBg0TilePtr(tileX, (u16)(tileY + row));
        u16 rowBase = tile;
        u16 col;

        for (col = 0; col < rect->width; col++) {
            *dst = (u16)(tile | (rect->palette << 12));
            tile++;
            dst++;
        }
        if (rect->strideFlag != 0) {
            tile = (u16)(rowBase + 0x20);
        }
    }
}

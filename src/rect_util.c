#include "types.h"

typedef struct Rect16 {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
} Rect16;

typedef struct Point16 {
    s16 x;
    s16 y;
} Point16;

extern u8 data_02062f54[];

/* Reverse emission order for mwccarm 1.2/sp4 */

u8 Font_GetGlyphWidth(u32 fontId, u32 glyph) {
    switch (fontId) {
    case 0:
        return data_02062f54[glyph];
    case 1:
        return data_02062f54[glyph];
    }
    return 12;
}

BOOL Rect16_ContainsPoint(const Rect16 *r, const Point16 *pt) {
    if (pt->x < r->x || pt->x > r->x + r->w) {
        return FALSE;
    }
    if (pt->y < r->y || pt->y > r->y + r->h) {
        return FALSE;
    }
    return TRUE;
}

BOOL Rect16_Intersects(const Rect16 *a, const Rect16 *b) {
    if (a->x <= b->x + b->w && a->x + a->w >= b->x &&
        a->y <= b->y + b->h && a->y + a->h >= b->y) {
        return TRUE;
    }
    return FALSE;
}

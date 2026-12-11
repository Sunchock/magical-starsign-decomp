/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "gfx.h"

typedef struct MapHdmaWork {
    /* 0x000000 */ u8 unk_000000[0x12F584];
    /* 0x12F584 */ u16 win0H_Sub[192];
    /* 0x12F704 */ u16 win0H_Main[192];
} MapHdmaWork;

extern MapHdmaWork data_ov000_02200360;
extern u16 data_ov000_0232f8e4[192];
extern u16 data_ov000_0232fa64[192];

void MapHdmaWin_SetScanlineA(s16 x1, s16 x2, s16 y);
void MapHdmaWin_SetScanlineDual(s16 x1, s16 x2, s16 y);
void MapHdmaWin_SetScanlineB(s16 x1, s16 x2, s16 y);

void MapHdmaWin_FillBlindsA(s32 param_1, s32 param_2) {
    u16 val;
    u16 down;
    s16 i;
    u16 up;

    if (param_2 == 0) {
        s16 x = param_1;
        val = (x < 0x100) ? ((x << 8) | 0xFF) : 0;
        up = 0x60;
        down = 0x60;
        i = 0x60;
        do {
            if (i & 1) {
                data_ov000_02200360.win0H_Sub[down] = 0xFF;
                data_ov000_02200360.win0H_Sub[up] = data_ov000_02200360.win0H_Sub[down];
            } else {
                data_ov000_02200360.win0H_Sub[down] = val;
                data_ov000_02200360.win0H_Sub[up] = data_ov000_02200360.win0H_Sub[down];
            }
            if (x > 0) {
                x--;
                if (x < 0x100) {
                    val = (x << 8) | 0xFF;
                }
            }
            i++;
            up--;
            down++;
        } while (i < 0xC0);
    } else {
        s16 x = param_1;
        val = (x < 0x100) ? (0x100 - x) : 0;
        up = 0x60;
        down = 0x60;
        i = 0x60;
        do {
            if (i & 1) {
                data_ov000_02200360.win0H_Sub[down] = val;
                data_ov000_02200360.win0H_Sub[up] = data_ov000_02200360.win0H_Sub[down];
            } else {
                data_ov000_02200360.win0H_Sub[down] = 0;
                data_ov000_02200360.win0H_Sub[up] = data_ov000_02200360.win0H_Sub[down];
            }
            if (x > 0) {
                x--;
                if (x < 0x100) {
                    val = 0x100 - x;
                }
            }
            i++;
            up--;
            down++;
        } while (i < 0xC0);
    }
}

void MapHdmaWin_FillBlindsB(s32 param_1, s32 param_2) {
    u16 val;
    u16 down;
    s16 i;
    u16 up;

    if (param_2 == 0) {
        s16 x = param_1;
        val = (x < 0x100) ? (0x100 - x) : 0;
        up = 0x60;
        down = 0x60;
        i = 0x60;
        do {
            if (i & 1) {
                data_ov000_02200360.win0H_Main[down] = 0xFF;
                data_ov000_02200360.win0H_Main[up] = data_ov000_02200360.win0H_Main[down];
            } else {
                data_ov000_02200360.win0H_Main[down] = val;
                data_ov000_02200360.win0H_Main[up] = data_ov000_02200360.win0H_Main[down];
            }
            if (x > 0) {
                x--;
                if (x < 0x100) {
                    val = 0x100 - x;
                }
            }
            i++;
            up--;
            down++;
        } while (i < 0xC0);
    } else {
        s16 x = param_1;
        val = (x < 0x100) ? ((x << 8) | 0xFF) : 0;
        up = 0x60;
        down = 0x60;
        i = 0x60;
        do {
            if (i & 1) {
                data_ov000_02200360.win0H_Main[down] = val;
                data_ov000_02200360.win0H_Main[up] = data_ov000_02200360.win0H_Main[down];
            } else {
                data_ov000_02200360.win0H_Main[down] = 0;
                data_ov000_02200360.win0H_Main[up] = data_ov000_02200360.win0H_Main[down];
            }
            if (x > 0) {
                x--;
                if (x < 0x100) {
                    val = (x << 8) | 0xFF;
                }
            }
            i++;
            up--;
            down++;
        } while (i < 0xC0);
    }
}

void MapHdmaWin_DrawCircleA(const Vec2s *center, s32 radius, s32 shift) {
    s16 d;
    s16 y;
    s16 cx;
    s16 cy;
    s16 x;
    s16 dy;

    if (radius == 0) {
        return;
    }

    d = -(radius * 2) + 3;
    y = radius;
    cx = center->x;
    cy = center->y;
    x = 0;
    while (y >= x) {
        dy = x >> (u16)(shift - 1);
        MapHdmaWin_SetScanlineA(cx - y, cx + y, cy + dy);
        MapHdmaWin_SetScanlineA(cx - y, cx + y, cy - dy);
        dy = y >> (u16)(shift - 1);
        MapHdmaWin_SetScanlineA(cx - x, cx + x, cy + dy);
        MapHdmaWin_SetScanlineA(cx - x, cx + x, cy - dy);
        if (d >= 0) {
            y--;
            d -= y * 4;
        }
        x++;
        d = d + x * 4 + 2;
    }
}

void MapHdmaWin_DrawCircleDual(const Vec2s *center, s32 radius, s32 shift) {
    s16 d;
    s16 y;
    s16 cx;
    s16 cy;
    s16 x;
    s16 dy;

    if (radius == 0) {
        return;
    }

    d = -(radius * 2) + 3;
    y = radius;
    cx = center->x;
    cy = center->y;
    x = 0;
    while (y >= x) {
        dy = x >> (u16)(shift - 1);
        MapHdmaWin_SetScanlineDual(cx - y, cx + y, cy + dy);
        MapHdmaWin_SetScanlineDual(cx - y, cx + y, cy - dy);
        dy = y >> (u16)(shift - 1);
        MapHdmaWin_SetScanlineDual(cx - x, cx + x, cy + dy);
        MapHdmaWin_SetScanlineDual(cx - x, cx + x, cy - dy);
        if (d >= 0) {
            y--;
            d -= y * 4;
        }
        x++;
        d = d + x * 4 + 2;
    }
}

void MapHdmaWin_DrawCircleB(const Vec2s *center, s32 radius, s32 shift) {
    s16 d;
    s16 y;
    s16 cx;
    s16 cy;
    s16 x;
    s16 dy;

    if (radius == 0) {
        return;
    }

    d = -(radius * 2) + 3;
    y = radius;
    cx = center->x;
    cy = center->y;
    x = 0;
    while (y >= x) {
        dy = x >> (u16)(shift - 1);
        MapHdmaWin_SetScanlineB(cx - y, cx + y, cy + dy);
        MapHdmaWin_SetScanlineB(cx - y, cx + y, cy - dy);
        dy = y >> (u16)(shift - 1);
        MapHdmaWin_SetScanlineB(cx - x, cx + x, cy + dy);
        MapHdmaWin_SetScanlineB(cx - x, cx + x, cy - dy);
        if (d >= 0) {
            y--;
            d -= y * 4;
        }
        x++;
        d = d + x * 4 + 2;
    }
}

void MapHdmaWin_SetScanlineA(s16 x1, s16 x2, s16 y) {
    if (y < 0 || y >= 0xC0) {
        return;
    }
    if (x1 < 0) {
        x1 = 0;
    }
    if (x2 >= 0x100) {
        x2 = 0xFF;
    }
    if (x1 <= x2) {
        data_ov000_0232f8e4[y] = (x1 << 8) | x2;
    }
}

void MapHdmaWin_SetScanlineDual(s16 x1, s16 x2, s16 y) {
    if (x1 < 0) {
        x1 = 0;
    }
    if (x2 >= 0x100) {
        x2 = 0xFF;
    }
    if (x1 > x2) {
        return;
    }
    if (y >= 0 && y < 0xC0) {
        data_ov000_0232f8e4[y] = (x1 << 8) | x2;
    }
    if (y < 0 && y > -0xC0) {
        s16 y2 = y + 0xC0;
        if (y2 >= 0 && y2 < 0xC0) {
            data_ov000_0232fa64[y2] = (x1 << 8) | x2;
        }
    }
}

void MapHdmaWin_SetScanlineB(s16 x1, s16 x2, s16 y) {
    if (y < 0 || y >= 0xC0) {
        return;
    }
    if (x1 < 0) {
        x1 = 0;
    }
    if (x2 >= 0x100) {
        x2 = 0xFF;
    }
    if (x1 <= x2) {
        data_ov000_0232fa64[y] = (x1 << 8) | x2;
    }
}

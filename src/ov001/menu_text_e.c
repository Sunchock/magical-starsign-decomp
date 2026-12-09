#include "gfx.h"
#include "menu.h"

typedef struct Rect16 {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
} Rect16;

typedef struct MenuSubBgDirtyState {
    u8 unk_00[0xBD0];
    u32 bg2Dirty; /* +0xBD0 */
} MenuSubBgDirtyState;

extern ScreenBuf data_ov001_021dc220;
extern MenuSubBgDirtyState data_ov001_021e0158;
extern MenuDirtyMoneyState data_ov001_021e5158;
extern MenuLayoutState data_ov001_02233258;

extern void Gx2d_ClearBgRect(ScreenBuf *screen, const void *rect, s32 bg, s32 markDirty);
extern void *Menu_GetSubBg2TilePtr(u32 tx, u32 ty);
extern void *Menu_GetMainBg2TilePtr(u32 tx, u32 ty);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_ClearSubBg2PageArrow(s32 arrowId) {
    Rect16 rect;

    switch (arrowId) {
    case 2:
        rect.x = 0xC0;
        rect.y = 8;
        rect.w = 0x18;
        rect.h = 0x10;
        break;
    case 3:
        rect.x = 0xE0;
        rect.y = 8;
        rect.w = 0x18;
        rect.h = 0x10;
        break;
    default:
        return;
    }

    if (data_ov001_02233258.flags24.bit0 != 0) {
        rect.y += 0xC0;
    } else if (data_ov001_02233258.flags24.bit1 != 0) {
        rect.y += 0x140;
    }
    Gx2d_ClearBgRect(&data_ov001_021dc220, &rect, 2, 0);
}

void Menu_DrawSubBg2RowSlots(u32 x, u32 y, u32 cols, u32 rows, u32 visRows) {
    u16 row;
    u16 col;
    u16 *tilePtr;

    for (row = 0; row < rows; row++) {
        tilePtr = (u16 *)Menu_GetMainBg2TilePtr((u16)(x >> 3), (u16)((y >> 3) + row * 2));
        if (row < visRows) {
            for (col = 0; col < cols; col++) {
                tilePtr[0] = 0x4023;
                tilePtr[0x20] = 0x4026;
                tilePtr++;
            }
            tilePtr[0] = 0x4024;
            tilePtr[0x20] = 0x4027;
        } else {
            for (col = 0; col < cols; col++) {
                tilePtr[0] = 1;
                tilePtr[0x20] = 1;
                tilePtr++;
            }
            tilePtr[0] = 1;
            tilePtr[0x20] = 1;
        }
    }
    data_ov001_021e0158.bg2Dirty = 1;
}

void Menu_DrawMainBg2RowSlots(u32 x, u32 y, u32 cols, u32 rows, u32 visRows) {
    u16 row;
    u16 col;
    u16 *tilePtr;

    for (row = 0; row < rows; row++) {
        tilePtr = (u16 *)Menu_GetSubBg2TilePtr((u16)(x >> 3), (u16)((y >> 3) + row * 2));
        if (row < visRows) {
            for (col = 0; col < cols; col++) {
                tilePtr[0] = 0x4023;
                tilePtr[0x20] = 0x4026;
                tilePtr++;
            }
            tilePtr[0] = 0x4024;
            tilePtr[0x20] = 0x4027;
        } else {
            for (col = 0; col < cols; col++) {
                tilePtr[0] = 1;
                tilePtr[0x20] = 1;
                tilePtr++;
            }
            tilePtr[0] = 1;
            tilePtr[0x20] = 1;
        }
    }
    data_ov001_021e5158.unk_6EC = 1;
}

void Menu_DrawSubBg2WindowGrid(u32 x, u32 y, u32 cols, u32 rows, u32 visRows, s32 topStyle) {
    u16 row;
    u16 col;
    u16 *tilePtr;

    for (row = 0; row < rows; row++) {
        tilePtr = (u16 *)Menu_GetMainBg2TilePtr((u16)(x >> 3), (u16)((y >> 3) + row * 2));
        if (row < visRows) {
            for (col = 0; col < cols; col++) {
                if (col == 0) {
                    if (row == 0) {
                        if (topStyle != 0) {
                            tilePtr[0] = 0x4060;
                        } else {
                            tilePtr[0] = 0x406C;
                        }
                    } else {
                        tilePtr[0] = 0x4066;
                    }
                    tilePtr[0x20] = 0x4063;
                } else {
                    if (row == 0) {
                        if (topStyle != 0) {
                            tilePtr[0] = 0x4061;
                        } else {
                            tilePtr[0] = 0x406D;
                        }
                    } else {
                        tilePtr[0] = 0x4067;
                    }
                    tilePtr[0x20] = 0x4064;
                }
                if (row == 0) {
                    tilePtr[0x40] = 0x406F;
                } else {
                    tilePtr[0x40] = 0x4071;
                }
                tilePtr++;
            }
            if (row == 0) {
                if (topStyle != 0) {
                    tilePtr[0] = 0x4062;
                } else {
                    tilePtr[0] = 0x406E;
                }
            } else {
                tilePtr[0] = 0x4068;
            }
            tilePtr[0x20] = 0x4065;
            tilePtr[0x40] = 0x4071;
        } else {
            for (col = 0; col < cols; col++) {
                if (col == 0) {
                    if (row == 0) {
                        if (topStyle != 0) {
                            tilePtr[0] = 0x406F;
                            tilePtr[0x40] = 0x406F;
                        } else {
                            tilePtr[0] = 0x4071;
                            tilePtr[0x40] = 0x4071;
                        }
                    } else {
                        tilePtr[0] = 0x4071;
                        tilePtr[0x40] = 0x4071;
                    }
                    tilePtr[0x20] = 0x4071;
                } else {
                    if (row == 0) {
                        if (topStyle != 0) {
                            tilePtr[0] = 0x4070;
                        } else {
                            tilePtr[0] = 0x4072;
                        }
                    } else {
                        tilePtr[0] = 0x4072;
                    }
                    tilePtr[0x20] = 0x4072;
                    tilePtr[0x40] = 0x4072;
                }
                tilePtr++;
            }
            tilePtr[0] = 0x4072;
            tilePtr[0x20] = 0x4072;
            tilePtr[0x40] = 0x4072;
        }
    }
    if (visRows != 0) {
        tilePtr = (u16 *)Menu_GetMainBg2TilePtr(x >> 3, (u16)((y >> 3) + visRows * 2));
        for (col = 0; col < cols; col++) {
            if (col == 0) {
                tilePtr[0] = 0x4069;
            } else {
                tilePtr[0] = 0x406A;
            }
            tilePtr++;
        }
        tilePtr[0] = 0x406B;
    }
    data_ov001_021e0158.bg2Dirty = 1;
}

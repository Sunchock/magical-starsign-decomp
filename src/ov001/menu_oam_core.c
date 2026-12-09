#include "gfx.h"
#include "menu.h"

typedef struct MenuOamDrawLayoutState {
    u8 unk_00[0x20];
    s16 slideOffset;        /* +0x20 */
    u16 unk_22;             /* +0x22 */
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 rest : 14;
    } flags24;              /* +0x24 */
} MenuOamDrawLayoutState;

typedef struct MenuCellPart {
    /* 0x00 */ struct {
        s16 dy : 8;
        u16 attr0Mid : 2;
        u16 pad10 : 4;
        u16 shape : 2;
    } attr0;
    /* 0x02 */ struct {
        u16 dx : 9;
        u16 attr1Hi : 7;
    } attr1;
    /* 0x04 */ struct {
        u16 tile : 10;
        u16 pad10 : 2;
        u16 pal : 4;
    } attr2;
} MenuCellPart;

typedef struct MenuCell {
    u16 count;
    MenuCellPart parts[1];
} MenuCell;

extern ScreenBuf data_ov001_021dc220;
extern MenuOamDrawLayoutState data_ov001_02233258;

extern void *Gx2d_AllocOam(void *gx, u16 count);
extern void GlyphStr_FormatDecimal(u16 *out, s32 val, u16 zeroChar, u32 digits);

/* Reverse emission order for mwccarm 1.2/sp4 */

void MenuAnim_EmitMainCellOam(const MenuCell *cell, s32 baseTile, s32 palOverride, s32 basePal,
                         u16 prio, s16 x, s32 y) {
    const MenuCellPart *part;
    u16 i;

    if (data_ov001_02233258.flags24.bit0 != 0) {
        s32 ny = (s16)(y + (0xC0 - data_ov001_02233258.slideOffset));

        if (ny >= 0xC0) {
            ny = 0xC0;
        }
        y = (s16)ny;
    } else if (data_ov001_02233258.flags24.bit1 != 0) {
        y = (s16)(y - (data_ov001_02233258.slideOffset + 0xC0));
        if (y < -0x40) {
            return;
        }
    }

    part = cell->parts;
    for (i = 0; i < cell->count; i++, part++) {
        s16 py = (s16)(part->attr0.dy + y);

        if (py > -0x40 && py < 0xC0) {
            u16 *oam = (u16 *)Gx2d_AllocOam(&data_ov001_021dc220, 1);

            oam[0] = (u16)(((part->attr0.dy + y) & 0xFF) | (part->attr0.attr0Mid << 8) |
                           (part->attr0.shape << 14));
            oam[1] = (u16)(((x + part->attr1.dx) & 0x1FF) | (part->attr1.attr1Hi << 9));
            if (palOverride == -1) {
                oam[2] = (u16)((prio << 10) | (baseTile + part->attr2.tile) |
                               ((basePal + part->attr2.pal) << 12));
            } else {
                oam[2] = (u16)((prio << 10) | (baseTile + part->attr2.tile) |
                               (palOverride << 12));
            }
        }
    }
}

void Menu_DrawOamNumber(s32 val, s16 x, s16 y, u32 digits, u16 zeroPad, u16 zeroChar, u16 pal,
                         u16 shape, u16 size, u16 prio) {
    u16 buf[12];
    s32 started;
    u16 i;
    u16 *p;

    if (data_ov001_02233258.flags24.bit0 != 0) {
        s32 ny = (s16)(y + (0xC0 - data_ov001_02233258.slideOffset));

        if (ny > 0xC8) {
            return;
        }
        if (ny >= 0xC0) {
            ny = 0xC0;
        }
        y = (s16)ny;
    } else if (data_ov001_02233258.flags24.bit1 != 0) {
        y = (s16)(y - (data_ov001_02233258.slideOffset + 0xC0));
        if (y < -8) {
            return;
        }
    }

    GlyphStr_FormatDecimal(buf, val, zeroChar, digits);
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
                    x += 8;
                    continue;
                }
                break;
            }
        }
        {
            u16 *oam = (u16 *)Gx2d_AllocOam(&data_ov001_021dc220, 1);

            oam[0] = (u16)((y & 0xFF) | (shape << 14));
            oam[1] = (u16)((x & 0x1FF) | (size << 14));
            oam[2] = (u16)(*p | (prio << 10) | (pal << 12));
            if (*p == zeroChar + 1) {
                x += 6;
            } else {
                x += 8;
            }
            started = 1;
        }
    }
}

void Menu_DrawOamTile(s16 x, s16 y, u16 tile, u16 pal, u16 shape, u16 size, u16 prio) {
    u16 *oam;

    if (data_ov001_02233258.flags24.bit0 != 0) {
        s32 ny = (s16)(y + (0xC0 - data_ov001_02233258.slideOffset));

        if (ny > 0xC8) {
            return;
        }
        if (ny >= 0xC0) {
            ny = 0xC0;
        }
        y = (s16)ny;
    } else if (data_ov001_02233258.flags24.bit1 != 0) {
        y = (s16)(y - (data_ov001_02233258.slideOffset + 0xC0));
        if (y < -8) {
            return;
        }
    }

    oam = (u16 *)Gx2d_AllocOam(&data_ov001_021dc220, 1);
    oam[0] = (u16)((y & 0xFF) | (shape << 14));
    oam[1] = (u16)((x & 0x1FF) | (size << 14));
    oam[2] = (u16)(tile | (prio << 10) | (pal << 12));
}

#include "gfx.h"
#include "menu.h"

typedef struct MenuSubAnimResState {
    u8 unk_00[0x628];
    const void *unk_628;
    const void *unk_62C;
    const void *unk_630;
    const void *unk_634;
    const void *unk_638;
    const void *unk_63C;
    const void *unk_640;
} MenuSubAnimResState;

typedef struct MenuSubDrawLayoutState {
    u8 unk_00[0x20];
    s16 slideOffset;        /* +0x20 */
    u16 unk_22;             /* +0x22 */
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 rest : 12;
    } flags24;              /* +0x24 */
} MenuSubDrawLayoutState;

typedef struct MenuSubTileRect {
    /* 0x00 */ u16 baseTile;
    /* 0x02 */ u16 palette;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ u32 strideFlag;
    /* 0x0C */ s16 x;
    /* 0x0E */ s16 y;
} MenuSubTileRect;

typedef struct MenuSubCellPart {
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
} MenuSubCellPart;

typedef struct MenuSubCell {
    u16 count;
    MenuSubCellPart parts[1];
} MenuSubCell;

extern ScreenBuf data_ov001_021e0d3c;
extern MenuSubAnimResState data_ov001_02225158;
extern MenuSubDrawLayoutState data_ov001_02233258;
extern const u8 data_ov001_021c5970[];

extern void Mem_Copy(const void *src, void *dst, u32 size);
extern void *Gx2d_GetBgTilePtr(void *gx, s32 bg, u32 tx, u32 ty);
extern void *Gx2d_AllocOam(void *gx, u16 count);
extern const void *func_020049e8(const void *resHandle);
extern const void *func_020049dc(const void *resHandle);
extern u32 AnimSeq6_SampleFrame(const void *bank, s32 seqIdx, s32 frame);
extern const MenuSubCell *func_02004d24(const void *a, u32 b);
extern s32 func_020065a4(void);
extern void GlyphStr_FormatDecimal(u16 *out, s32 val, u16 zeroChar, u32 digits);
extern void Menu_DrawSubSprite(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags);
extern u16 *Menu_GetSubBg1TilePtrWithSlide(u16 tileX, u16 tileY);

void MenuAnim_EmitSubCellOam(const MenuSubCell *cell, s32 baseTile, s32 palOverride, s32 basePal,
                         u16 prio, s32 x, s32 y);
void Menu_DrawSubTileRect(const MenuSubTileRect *rect);
void Menu_DrawSubLabel16(const void *src, u16 x, u16 y);
void Menu_DrawSubNumber(s32 val, u16 x, u32 y, u32 digits, u16 zeroPad, u16 zeroChar, u16 pal);
u16 *Menu_GetSubBg0TilePtr(u16 tileX, u16 tileY);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_DrawSubPackSprite62C(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags) {
    const void *a = func_020049e8(data_ov001_02225158.unk_62C);
    const void *b = func_020049dc(data_ov001_02225158.unk_62C);
    u32 sampled = AnimSeq6_SampleFrame(b, spriteId, frame);
    const MenuSubCell *cell = func_02004d24(a, sampled);

    MenuAnim_EmitSubCellOam(cell, 0x200, -1, 0, flags, x, y);
}

void Menu_DrawSubPackSprite630(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags) {
    const void *a = func_020049e8(data_ov001_02225158.unk_630);
    const void *b = func_020049dc(data_ov001_02225158.unk_630);
    u32 sampled = AnimSeq6_SampleFrame(b, spriteId, frame);
    const MenuSubCell *cell = func_02004d24(a, sampled);

    MenuAnim_EmitSubCellOam(cell, 0x200, -1, 0, flags, x, y);
}

void Menu_DrawSubPackSprite638(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags) {
    const void *a = func_020049e8(data_ov001_02225158.unk_638);
    const void *b = func_020049dc(data_ov001_02225158.unk_638);
    u32 sampled = AnimSeq6_SampleFrame(b, spriteId, frame);
    const MenuSubCell *cell = func_02004d24(a, sampled);

    MenuAnim_EmitSubCellOam(cell, 0x200, -1, 0, flags, x, y);
}

void Menu_DrawSubIconSpritePrio2(s32 spriteId, s32 x, s32 y) {
    const void *a = func_020049e8(data_ov001_02225158.unk_628);
    const void *b = func_020049dc(data_ov001_02225158.unk_628);
    u32 sampled = AnimSeq6_SampleFrame(b, spriteId, 0);
    const MenuSubCell *cell = func_02004d24(a, sampled);

    MenuAnim_EmitSubCellOam(cell, 0, -1, 0, 2, x, y);
}

void Menu_DrawSubAmigoBadge(void) {
    s32 id;
    const void *a;
    const void *b;
    u32 sampled;
    const MenuSubCell *cell;
    u32 savedBit0;
    u32 savedBit1;

    if (data_ov001_02233258.flags24.bit2 != 0 || data_ov001_02233258.flags24.bit3 != 0) {
        return;
    }

    id = func_020065a4();
    if (id == -1) {
        return;
    }

    a = func_020049e8(data_ov001_02225158.unk_640);
    b = func_020049dc(data_ov001_02225158.unk_640);
    sampled = AnimSeq6_SampleFrame(b, (u16)id, 0);
    cell = func_02004d24(a, sampled);

    savedBit0 = data_ov001_02233258.flags24.bit0;
    savedBit1 = data_ov001_02233258.flags24.bit1;
    data_ov001_02233258.flags24.bit1 = 0;
    data_ov001_02233258.flags24.bit0 = data_ov001_02233258.flags24.bit1;

    MenuAnim_EmitSubCellOam(cell, 0x2F0, -1, 0xD, 0, 0xF0, 0);

    data_ov001_02233258.flags24.bit0 = (u16)savedBit0;
    data_ov001_02233258.flags24.bit1 = (u16)savedBit1;
}

void Menu_DrawSubPortraitOam(s16 x, s16 y, s32 idx, u16 flip) {
    u16 *oam = (u16 *)Gx2d_AllocOam(&data_ov001_021e0d3c, 1);
    u16 tile = (u16)((idx * 16 + 0x660) / 2);
    u16 pal = (u16)(idx + 9);

    if (data_ov001_02233258.flags24.bit0 != 0) {
        s32 ny = (s16)(y + (0xC0 - data_ov001_02233258.slideOffset));

        if (ny >= 0xC0) {
            ny = 0xC0;
        }
        y = (s16)ny;
    } else if (data_ov001_02233258.flags24.bit1 != 0) {
        y = (s16)(y - (data_ov001_02233258.slideOffset + 0xC0));
        if (y <= -0x40) {
            return;
        }
    }

    oam[0] = (u16)(y & 0xFF);
    oam[1] = (u16)((x & 0x1FF) | (flip << 12) | 0x8000);
    oam[2] = (u16)(tile | (pal << 12));
}

void Menu_DrawSubBg1TileBlock4x4(s32 x, s32 y, s32 idx) {
    u16 tile = (u16)((idx + 1) * 16);
    u32 palBits = ((u16)(idx + 8)) << 12;
    s16 tileX = (s16)(x / 8);
    s16 tileY = (s16)(y / 8);
    u16 row;

    for (row = 0; row < 4; row++) {
        u16 *dst = Menu_GetSubBg1TilePtrWithSlide((u16)tileX, (u16)(tileY + row));
        u16 col;

        for (col = 0; col < 4; col++) {
            *dst = (u16)(tile | palBits);
            tile++;
            dst++;
        }
    }
}

void Menu_DrawSubPageIndicator(s32 total, s32 index, u16 x, u16 y) {
    u16 curPage = (u16)(HW_Div(index, 6) + 1);
    u16 maxPage = (u16)HW_Div(total, 6);

    if (HW_DivMod(total, 6) > 0) {
        maxPage++;
    }
    if (maxPage < curPage) {
        maxPage = curPage;
    }

    Menu_DrawSubNumber(curPage, (u16)(x + 0x68), (u16)(y + 0x68), 2, 1, 0xC0, 0);
    Menu_DrawSubLabel16(data_ov001_021c5970, (u16)(x + 0x78), (u16)(y + 0x68));
    Menu_DrawSubNumber(maxPage, (u16)(x + 0x80), (u16)(y + 0x68), 2, 0, 0xC0, 0);

    if (maxPage == 1) {
        return;
    }
    if (curPage > 1) {
        Menu_DrawSubSprite(4, 0, 0x70, 0x68, 0);
    }
    if (curPage < maxPage) {
        Menu_DrawSubSprite(6, 0, 0xE8, 0x68, 0);
    }
}

void Menu_DrawSubLabel16(const void *src, u16 x, u16 y) {
    MenuSubTileRect rect;

    Mem_Copy(src, &rect, 0x10);
    rect.x = (s16)x;
    rect.y = (s16)y;
    Menu_DrawSubTileRect(&rect);
}

void Menu_DrawSubTileRect(const MenuSubTileRect *rect) {
    u16 tileX = (u16)(rect->x / 8);
    u16 tileY = (u16)(rect->y / 8);
    u16 tile = rect->baseTile;
    u16 row;

    for (row = 0; row < rect->height; row++) {
        u16 *dst = Menu_GetSubBg0TilePtr(tileX, (u16)(tileY + row));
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

void MenuAnim_EmitSubCellOam(const MenuSubCell *cell, s32 baseTile, s32 palOverride, s32 basePal,
                         u16 prio, s32 x, s32 y) {
    const MenuSubCellPart *part;
    u16 i;

    if (data_ov001_02233258.flags24.bit0 != 0) {
        s32 ny = (s16)(y + (0xC0 - data_ov001_02233258.slideOffset));

        if (ny >= 0xC0) {
            ny = 0xC0;
        }
        y = (s16)ny;
    } else if (data_ov001_02233258.flags24.bit1 != 0) {
        y = (s16)(y - (data_ov001_02233258.slideOffset + 0xC0));
        if (y <= -0x40) {
            return;
        }
    }

    part = cell->parts;
    for (i = 0; i < cell->count; i++, part++) {
        s16 py = (s16)(part->attr0.dy + y);

        if (py > -0x40 && py < 0xC0) {
            u16 *oam = (u16 *)Gx2d_AllocOam(&data_ov001_021e0d3c, 1);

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

void Menu_DrawSubOamNumber(s32 val, s16 x, s16 y, u32 digits, u16 zeroPad, u16 zeroChar, u16 pal,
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
            u16 *oam = (u16 *)Gx2d_AllocOam(&data_ov001_021e0d3c, 1);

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

void Menu_DrawSubOamTile(s16 x, s16 y, u16 tile, u16 pal, u16 shape, u16 size, u16 prio) {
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

    oam = (u16 *)Gx2d_AllocOam(&data_ov001_021e0d3c, 1);
    oam[0] = (u16)((y & 0xFF) | (shape << 14));
    oam[1] = (u16)((x & 0x1FF) | (size << 14));
    oam[2] = (u16)(tile | (prio << 10) | (pal << 12));
}

void Menu_DrawSubNumber(s32 val, u16 x, u32 y, u32 digits, u16 zeroPad, u16 zeroChar, u16 pal) {
    u16 tileX = (u16)(x >> 3);
    u16 buf[12];
    s32 started;
    u16 i;
    u16 *p;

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
                    tileX++;
                    continue;
                }
                break;
            }
        }
        {
            u16 tile = (u16)(zeroChar + (*p - zeroChar) * 2);

            *Menu_GetSubBg0TilePtr(tileX, (u16)(y >> 3)) = (u16)((pal << 12) | tile);
            *Menu_GetSubBg0TilePtr(tileX, (u16)((y >> 3) + 1)) = (u16)((tile + 1) | (pal << 12));
            tileX++;
            started = 1;
        }
    }
}

u16 *Menu_GetSubBg0TilePtr(u16 tileX, u16 tileY) {
    if (data_ov001_02233258.flags24.bit0) {
        tileY += 0x18;
    } else if (data_ov001_02233258.flags24.bit1) {
        tileY += 0x28;
    }
    return (u16 *)Gx2d_GetBgTilePtr(&data_ov001_021e0d3c, 0, tileX, tileY);
}

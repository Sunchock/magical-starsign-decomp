#include "types.h"

typedef struct Rect16 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

extern u8 data_0207851c[];

extern void func_020028d4(void *dst, u32 size);

void *Gx2d_GetBgTilePtr(void *gx, s32 bg, u32 tx, u32 ty);

/* Reverse emission order for mwccarm 1.2/sp4 */

void *Gx2d_AllocOam(u8 *gx, u16 count) {
    void *ptr = gx + 0x4000 + *(u16 *)(gx + 0x4B10) * 8;

    *(u16 *)(gx + 0x4B10) += count;
    if (*(u16 *)(gx + 0x4B10) > 0x80) {
        return data_0207851c;
    }
    return ptr;
}

void Gx2d_OffsetOam(u8 *gx, s32 dx, s32 dy) {
    u32 *oam = (u32 *)(gx + 0x4000);
    u16 i = 0;
    u16 count = 0x80;

    if (*(u16 *)(gx + 0x4B10) < 0x80) {
        count = *(u16 *)(gx + 0x4B10);
    }
    if (count == 0) {
        return;
    }
    do {
        u32 attr = *oam;
        s32 x = (s16)(dx + ((attr << 7) >> 23));
        s32 y;

        if (x >= 0x1C0) {
            *oam = (attr & 0xFE00FFFF) | ((u32)(-x & 0x1FF) << 16);
        } else if (x >= 0x100) {
            *oam = (attr & 0xFE00FFFF) | 0x01000000;
        } else {
            *oam = (attr & 0xFE00FFFF) | ((u32)(x & 0x1FF) << 16);
        }
        y = (s16)(*(u8 *)oam + dy);
        if (y <= -0x40 || y >= 0xC0) {
            *(u8 *)oam = 0xC0;
        } else {
            *(u8 *)oam = (u8)y;
        }
        i++;
        oam += 2;
    } while (i < count);
}

void Gx2d_ClearBgRect(u8 *gx, const Rect16 *rect, s32 bg, s32 markDirty) {
    if (rect != NULL) {
        u16 h = (u16)rect->h;
        u16 w = (u16)rect->w;
        u8 *ptr = (u8 *)Gx2d_GetBgTilePtr(gx, bg, (u16)(rect->x / 8), (u16)(rect->y / 8));
        u16 i = 0;

        if ((u16)(h >> 3) != 0) {
            do {
                func_020028d4(ptr, (u32)(u16)(w >> 3) << 1);
                i++;
                ptr += 0x40;
            } while (i < (u16)(h >> 3));
        }
    } else {
        func_020028d4(Gx2d_GetBgTilePtr(gx, bg, 0, 0), 0x1000);
    }
    if (markDirty != 0) {
        *(u32 *)(gx + bg * 4 + 0x4B00) = 1;
    }
}

void *Gx2d_GetBgTilePtr(void *gx, s32 bg, u32 tx, u32 ty) {
    u8 *base;

    switch (bg) {
    case 0:
        base = (u8 *)gx;
        break;
    case 1:
        base = (u8 *)gx + 0x1000;
        break;
    case 2:
        base = (u8 *)gx + 0x2000;
        break;
    case 3:
        base = (u8 *)gx + 0x3000;
        break;
    default:
        return NULL;
    }
    if (tx >= 0x20) {
        return base + 0x800 + ((tx - 0x20) + ty * 0x20) * 2;
    }
    if (ty >= 0x20) {
        return base + 0x800 + (tx + (ty - 0x20) * 0x20) * 2;
    }
    return base + (tx + ty * 0x20) * 2;
}

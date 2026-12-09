#include "menu.h"

typedef struct MenuTextSelectedState {
    u8 unk_00[0x92];
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags92;          /* +0x92 */
} MenuTextSelectedState;

typedef struct MenuTextSubGlyphCount {
    u8 unk_00[0xA2];
    u16 unk_A2;         /* +0xA2 */
} MenuTextSubGlyphCount;

typedef struct MenuTextMainGlyphCount {
    u8 unk_00[0x0E];
    u16 unk_0E;         /* +0x0E */
} MenuTextMainGlyphCount;

typedef struct MenuTextResetState {
    u8 unk_00[0x848];
    u16 unk_848;        /* +0x848 */
    u16 unk_84A;        /* +0x84A */
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 bit4 : 1;
        u16 rest : 11;
    } flags84C;         /* +0x84C */
} MenuTextResetState;

extern u8 data_ov001_021dc220[];
extern u8 data_ov001_021e0d3c[];
extern MenuTextSelectedState data_ov001_021ed358;
extern u8 data_ov001_021edb98[];
extern MenuTextSubGlyphCount data_ov001_02209758;
extern u8 data_ov001_02209804[];
extern MenuTextMainGlyphCount data_ov001_02225458;
extern MenuLayoutState data_ov001_02233258;

extern void *Gx2d_GetBgTilePtr(void *gx, s32 bg, u32 tx, u32 ty);

extern void MenuText_RenderOamQueueSub(void *ctx);
extern void MenuText_RenderOamQueueMain(void *ctx);
extern void MenuText_WriteSlotTilemapsSub(void *ctx);
extern void MenuText_WriteSlotTilemapsMain(void *ctx);
extern void MenuText_RenderQueuedCellsSub(void *ctx);
extern void MenuText_RenderQueuedCellsMain(void *ctx);
extern void MenuText_PopulateCellsSub(void *ctx);
extern void MenuText_PopulateCellsMain(void *ctx);

/* Reverse emission order for mwccarm 1.2/sp4 */

void *Menu_GetMainBg2TilePtr(u16 tileX, u16 tileY) {
    if (data_ov001_02233258.flags24.bit0) {
        tileY += 0x18;
    } else if (data_ov001_02233258.flags24.bit1) {
        tileY += 0x28;
    }
    return Gx2d_GetBgTilePtr(data_ov001_021dc220, 2, tileX, tileY);
}

void *Menu_GetSubBg2TilePtr(u16 tileX, u16 tileY) {
    if (data_ov001_02233258.flags24.bit0) {
        tileY += 0x18;
    } else if (data_ov001_02233258.flags24.bit1) {
        tileY += 0x28;
    }
    return Gx2d_GetBgTilePtr(data_ov001_021e0d3c, 2, tileX, tileY);
}

void *Menu_GetMainBg1TilePtr_3(u16 tileX, u16 tileY) {
    if (data_ov001_02233258.flags24.bit0) {
        tileY += 0x18;
    } else if (data_ov001_02233258.flags24.bit1) {
        tileY += 0x28;
    }
    return Gx2d_GetBgTilePtr(data_ov001_021dc220, 1, tileX, tileY);
}

void *Menu_GetSubBg1TilePtr_2(u16 tileX, u16 tileY) {
    if (data_ov001_02233258.flags24.bit0) {
        tileY += 0x18;
    } else if (data_ov001_02233258.flags24.bit1) {
        tileY += 0x28;
    }
    return Gx2d_GetBgTilePtr(data_ov001_021e0d3c, 1, tileX, tileY);
}

void *Menu_GetMainBg1TilePtr_2(u16 tileX, u16 tileY) {
    if (data_ov001_02233258.flags24.bit0) {
        tileY += 0x18;
    } else if (data_ov001_02233258.flags24.bit1) {
        tileY += 0x28;
    }
    return Gx2d_GetBgTilePtr(data_ov001_021dc220, 1, tileX, tileY);
}

void *Menu_GetMainBg1TilePtr_1(u16 tileX, u16 tileY) {
    if (data_ov001_02233258.flags24.bit0) {
        tileY += 0x18;
    } else if (data_ov001_02233258.flags24.bit1) {
        tileY += 0x28;
    }
    return Gx2d_GetBgTilePtr(data_ov001_021dc220, 1, tileX, tileY);
}

void *Menu_GetSubBg1TilePtr(u16 tileX, u16 tileY) {
    if (data_ov001_02233258.flags24.bit0) {
        tileY += 0x18;
    } else if (data_ov001_02233258.flags24.bit1) {
        tileY += 0x28;
    }
    return Gx2d_GetBgTilePtr(data_ov001_021e0d3c, 1, tileX, tileY);
}

void MenuLayout_ResetFlags(MenuTextResetState *ctx) {
    ctx->flags84C.bit0 = 0;
    ctx->flags84C.bit1 = 0;
    ctx->flags84C.bit2 = 0;
    ctx->flags84C.bit3 = 0;
    ctx->flags84C.bit4 = 0;
    ctx->unk_848 = 0;
}

void MenuText_FlushSub(void) {
    MenuText_RenderOamQueueMain(data_ov001_021edb98);
    MenuText_PopulateCellsMain(data_ov001_021edb98);
    if (data_ov001_02209758.unk_A2 == 0) {
        return;
    }
    MenuText_RenderQueuedCellsMain(data_ov001_021edb98);
    MenuText_WriteSlotTilemapsMain(data_ov001_021edb98);
}

void MenuText_FlushSubForState(s32 state) {
    MenuText_RenderOamQueueMain(data_ov001_021edb98);
    switch (state) {
    case 2:
        if (data_ov001_021ed358.flags92.bit0) {
            return;
        }
        break;
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
        break;
    default:
        return;
    }
    MenuText_PopulateCellsMain(data_ov001_021edb98);
    if (data_ov001_02209758.unk_A2 == 0) {
        return;
    }
    MenuText_RenderQueuedCellsMain(data_ov001_021edb98);
    MenuText_WriteSlotTilemapsMain(data_ov001_021edb98);
}

void MenuText_FlushMain(void) {
    MenuText_RenderOamQueueSub(data_ov001_02209804);
    MenuText_PopulateCellsSub(data_ov001_02209804);
    if (data_ov001_02225458.unk_0E == 0) {
        return;
    }
    MenuText_RenderQueuedCellsSub(data_ov001_02209804);
    MenuText_WriteSlotTilemapsSub(data_ov001_02209804);
}

void MenuText_FlushMainForState(s32 state) {
    MenuText_RenderOamQueueSub(data_ov001_02209804);
    if (state != 2) {
        return;
    }
    if (!data_ov001_021ed358.flags92.bit0) {
        return;
    }
    MenuText_PopulateCellsSub(data_ov001_02209804);
    if (data_ov001_02225458.unk_0E == 0) {
        return;
    }
    MenuText_RenderQueuedCellsSub(data_ov001_02209804);
    MenuText_WriteSlotTilemapsSub(data_ov001_02209804);
}

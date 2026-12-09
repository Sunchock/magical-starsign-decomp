#include "menu.h"

typedef struct MenuTextFlags16 {
    u16 fixedWidthFlag : 1;
    u16 fontType       : 3;
    u16 bit4           : 1;
    u16 bit5           : 1;
    u16 bit6           : 1;
    u16 bit7           : 1;
    u16 pad            : 8;
} MenuTextFlags16;

typedef struct MenuTextQueueEntry {
    /* 0x000 */ u16 *textPtr;
    /* 0x004 */ u16 buf[350];
    /* 0x2C0 */ u32 unk_2C0;
    /* 0x2C4 */ s16 x;
    /* 0x2C6 */ s16 y;
    /* 0x2C8 */ u16 len;
    /* 0x2CA */ struct {
        u16 color : 4;
        u16 align : 2;
        u16 bit6  : 1;
        u16 bit7  : 1;
        u16 bit8  : 1;
        u16 bit9  : 1;
        u16 bit10 : 1;
        u16 pad   : 5;
    } flags;
} MenuTextQueueEntry;

typedef struct MenuTextQueueCtrl {
    MenuTextQueueEntry *entries;
    u16 count;
    u16 unk_06;
} MenuTextQueueCtrl;

typedef struct MenuTextSlot {
    struct {
        u32 field0 : 12;
        u32 field1 : 4;
        u32 field2 : 10;
        u32 pad    : 6;
    } bits;
    u8 unk_04[0x88];
} MenuTextSlot;

typedef struct MenuTextEngine {
    /* 0x00000 */ u32 cellGrid[600];
    /* 0x00960 */ u32 unk_00960[0x116E8 / 4];
    /* 0x12048 */ u8 unk_12048[0x60];
    /* 0x120A8 */ u8 unk_120A8[0x60];
    /* 0x12108 */ u16 unk_12108;
    /* 0x1210A */ struct {
        u16 bit0 : 1;
        u16 pad  : 15;
    } flags_1210A;
    /* 0x1210C */ u32 unk_1210C;
    /* 0x12110 */ u32 unk_12110;
    /* 0x12114 */ u8 unk_12114[0x8C];
    /* 0x121A0 */ u8 unk_121A0[0x4118];
    /* 0x162B8 */ MenuTextQueueCtrl altQueue;
    /* 0x162C0 */ MenuTextQueueCtrl *altQueuePtr;
    /* 0x162C4 */ MenuTextQueueCtrl queue;
    /* 0x162CC */ MenuTextQueueCtrl *queuePtr;
    /* 0x162D0 */ MenuTextQueueEntry altEntries[16];
    /* 0x18F90 */ MenuTextQueueEntry entries[16];
    /* 0x1BC50 */ u16 unk_1BC50;
    /* 0x1BC52 */ u16 unk_1BC52;
    /* 0x1BC54 */ u8 *fontData;
    /* 0x1BC58 */ u16 fixedWidth;
    /* 0x1BC5A */ u16 lineHeight;
    /* 0x1BC5C */ u8 unk_1BC5C[6];
    /* 0x1BC62 */ u16 unk_1BC62;
    /* 0x1BC64 */ u16 unk_1BC64;
    /* 0x1BC66 */ u16 unk_1BC66;
    /* 0x1BC68 */ MenuTextFlags16 flags_1BC68;
} MenuTextEngine;

typedef struct MenuTextMgrSub {
    u8 unk_00[0xD00];
    MenuTextQueueCtrl *altQueue;
    u8 unk_D04[0x8];
    MenuTextQueueCtrl *queue;
} MenuTextMgrSub;

typedef struct MenuGlyphStateMain {
    u8 unk_00[0x04];
    u16 fixedWidth;
    u16 lineHeight;
    u8 unk_08[0x0C];
    MenuTextFlags16 flags;
} MenuGlyphStateMain;

typedef struct MenuGlyphStateSub {
    u8 unk_00[0x98];
    u16 fixedWidth;
    u16 lineHeight;
    u8 unk_9C[0x0C];
    MenuTextFlags16 flags;
} MenuGlyphStateSub;

typedef struct MenuFontPtrBlock {
    u8 unk_00[0x694];
    u8 *fontData;
} MenuFontPtrBlock;

extern u8 data_02060f54[];
extern u8 data_ov001_021dc220[];
extern u8 data_ov001_021e0d3c[];
extern MenuTextEngine data_ov001_021edb98;
extern MenuTextMgrSub data_ov001_02203158;
extern MenuFontPtrBlock data_ov001_02209158;
extern MenuGlyphStateSub data_ov001_02209758;
extern MenuTextEngine data_ov001_02209804;
extern MenuGlyphStateMain data_ov001_02225458;

extern void Mem_Fill(void *dst, u32 size, u32 value);
extern void Mem_Copy(const void *src, void *dst, u32 size);
extern void Mem_Zero(void *dst, u32 size);
extern void *Gx2d_GetBgTilePtr(void *gx, s32 bg, u32 tx, u32 ty);
extern u8 Font_GetGlyphWidth(u32 fontId, u32 glyph);
extern u16 GlyphStr_LenUntilDelim(const u16 *start, const u16 *end);

void MenuText_SetFont(MenuTextEngine *ctx, u32 fontType);
void MenuText_InitQueues(MenuTextEngine *ctx);
void MenuText_ResetSlots(MenuTextEngine *ctx);
void MenuText_ClearBuffers(MenuTextEngine *ctx, u16 flag);

/* Reverse emission order for mwccarm 1.2/sp4 */

u32 *MenuText_GetSubCellPtr(s32 x, s32 y) {
    return &data_ov001_021edb98.cellGrid[y * 50 + x];
}

u32 *MenuText_GetMainCellPtr(s32 x, s32 y) {
    return &data_ov001_02209804.cellGrid[y * 50 + x];
}

void *MenuText_GetMainVramTilePtr(s32 tileX, s32 tileY) {
    return (void *)(0x06008000 + (tileX * 0x20 + tileY * 0x400));
}

void *MenuText_GetSubVramTilePtr(s32 tileX, s32 tileY) {
    return (void *)(0x06208000 + (tileX * 0x20 + tileY * 0x400));
}

void *MenuText_GetMainBg1TilePtr(u32 tileX, u32 tileY) {
    return Gx2d_GetBgTilePtr(data_ov001_021dc220, 1, tileX, tileY);
}

void *MenuText_GetSubBg1TilePtr(u32 tileX, u32 tileY) {
    return Gx2d_GetBgTilePtr(data_ov001_021e0d3c, 1, tileX, tileY);
}

u8 *MenuText_GetSubGlyphData(u16 ch) {
    if (data_ov001_02209758.flags.fontType == 0) {
        return data_ov001_02209158.fontData + ch * 0x20;
    }
    return NULL;
}

u16 MenuText_GetSubGlyphWidth(u16 ch) {
    if (data_ov001_02209758.flags.fixedWidthFlag) {
        return data_ov001_02209758.fixedWidth;
    }
    return Font_GetGlyphWidth(data_ov001_02209758.flags.fontType, ch);
}

u16 MenuText_GetMainGlyphWidth(u16 ch) {
    if (data_ov001_02225458.flags.fixedWidthFlag) {
        return data_ov001_02225458.fixedWidth;
    }
    return Font_GetGlyphWidth(data_ov001_02225458.flags.fontType, ch);
}

void MenuText_InitEngine(MenuTextEngine *ctx) {
    MenuText_SetFont(ctx, 0);
    MenuText_ClearBuffers(ctx, 1);
    MenuText_ResetSlots(ctx);
    MenuText_InitQueues(ctx);
}

void MenuText_ClearBuffers(MenuTextEngine *ctx, u16 flag) {
    ctx->unk_1BC62 = 0;
    ctx->flags_1BC68.bit4 = flag;
    ctx->flags_1BC68.bit5 = 0;
    ctx->flags_1BC68.bit6 = 0;
    ctx->flags_1BC68.bit7 = 0;
    ctx->flags_1210A.bit0 = 0;
    ctx->unk_12110 = 0;
    Mem_Zero(ctx->cellGrid, sizeof(ctx->cellGrid));
    if (ctx->unk_00960[0] != 0) {
        Mem_Zero(ctx->unk_00960, sizeof(ctx->unk_00960));
    }
    Mem_Zero(ctx->unk_12048, sizeof(ctx->unk_12048));
    Mem_Zero(ctx->unk_120A8, sizeof(ctx->unk_120A8));
}

void MenuText_ResetSlots(MenuTextEngine *ctx) {
    u16 i = 0;
    MenuTextSlot *slots;

    ctx->unk_1BC64 = 0;
    slots = (MenuTextSlot *)ctx->unk_121A0;
    do {
        slots[i].bits.field2 = 0x3FF;
        slots[i].bits.field1 = slots[i].bits.field2;
        slots[i].bits.field0 = slots[i].bits.field1;
        i++;
    } while (i < 0x78);
}

void MenuText_InitQueues(MenuTextEngine *ctx) {
    ctx->altQueue.count = 0;
    ctx->queue.count = 0;
    ctx->altQueue.entries = ctx->altEntries;
    ctx->queue.entries = ctx->entries;
    ctx->altQueuePtr = &ctx->altQueue;
    ctx->queuePtr = &ctx->queue;
}

void MenuText_SetFont(MenuTextEngine *ctx, u32 fontType) {
    ctx->flags_1BC68.fontType = fontType;
    if (fontType != 0) {
        return;
    }
    ctx->flags_1BC68.fixedWidthFlag = 0;
    ctx->fontData = data_02060f54;
    ctx->fixedWidth = 12;
    ctx->lineHeight = 16;
    ctx->unk_1BC50 = 0x3D;
}

void MenuText_QueueRangeAltSub(const u16 *start, const u16 *end, s16 x, s16 y, u16 color) {
    u32 idx = data_ov001_02203158.altQueue->count;
    MenuTextQueueEntry *entry;

    if (idx >= 16) {
        return;
    }
    entry = &data_ov001_02203158.altQueue->entries[idx];
    Mem_Fill(entry->buf, 700, 0xFFFFFFFF);
    Mem_Copy(start, entry->buf, (u32)end - (u32)start);
    entry->textPtr = entry->buf;
    entry->len = GlyphStr_LenUntilDelim(start, end);
    entry->flags.color = color;
    entry->flags.align = 1;
    entry->flags.bit6 = 0;
    entry->flags.bit7 = 0;
    entry->flags.bit8 = 0;
    entry->flags.bit9 = 0;
    entry->flags.bit10 = 0;
    entry->x = x;
    entry->y = y;
    data_ov001_02203158.altQueue->count++;
}

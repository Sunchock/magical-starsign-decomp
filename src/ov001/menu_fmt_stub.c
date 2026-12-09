#include "types.h"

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

typedef struct MenuTextMgrMain {
    u8 unk_00[0x978];
    MenuTextQueueCtrl *queue;
} MenuTextMgrMain;

typedef struct MenuFmtBufBlock {
    u8 unk_00[0x08];
    u16 buf[0x64];      /* +0x08 == 0x021ed418 */
    u16 descBuf[800];   /* +0xD0 == 0x021ed4e0 */
} MenuFmtBufBlock;

extern MenuFmtBufBlock data_ov001_021ed410;
extern MenuTextMgrMain data_ov001_0221f158;

extern void Mem_Fill(void *dst, u32 size, u32 value);
extern u16 GlyphStr_LenUntilDelim(const u16 *start, const u16 *end);
extern void GlyphStr_FormatAndExpand(u16 *dst, const u16 *src);

void MenuText_QueueFormattedMain(const u16 *str, const u16 *unused, s16 x, s16 y, u16 color, u16 align) {
    u32 idx = data_ov001_0221f158.queue->count;
    MenuTextQueueEntry *entry;
    u16 *buf;

    (void)unused;
    if (idx >= 16) {
        return;
    }
    buf = data_ov001_021ed410.buf;
    entry = &data_ov001_0221f158.queue->entries[idx];
    Mem_Fill(buf, 200, 0xFFFFFFFF);
    GlyphStr_FormatAndExpand(buf, str);
    entry->len = GlyphStr_LenUntilDelim(buf, data_ov001_021ed410.descBuf);
    entry->textPtr = buf;
    entry->flags.color = color;
    entry->flags.align = align;
    entry->flags.bit6 = 0;
    entry->flags.bit7 = 0;
    entry->flags.bit8 = 1;
    entry->flags.bit10 = 0;
    entry->x = x;
    entry->y = y;
    data_ov001_0221f158.queue->count++;
}

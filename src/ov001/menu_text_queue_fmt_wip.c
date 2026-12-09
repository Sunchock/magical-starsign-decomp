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

typedef struct MenuTextMgrSub {
    u8 unk_00[0xD0C];
    MenuTextQueueCtrl *queue;
} MenuTextMgrSub;

extern u16 data_ov001_021ed418[];
extern const u16 data_ov001_021ed4e0[];
extern MenuTextMgrSub data_ov001_02203158;

extern void Mem_Fill(void *dst, u32 size, u32 value);
extern u16 GlyphStr_LenUntilDelim(const u16 *start, const u16 *end);
extern void GlyphStr_FormatAndExpand(u16 *dst, const u16 *src);

void MenuText_QueueFormattedSub(const u16 *str, const u16 *unused, s16 x, s16 y, u16 color,
                                u16 align) {
    u32 idx = data_ov001_02203158.queue->count;
    MenuTextQueueEntry *entry;
    u16 *buf;

    (void)unused;
    if (idx >= 16) {
        return;
    }
    buf = data_ov001_021ed418;
    entry = &data_ov001_02203158.queue->entries[idx];
    Mem_Fill(buf, 200, 0xFFFFFFFF);
    GlyphStr_FormatAndExpand(buf, str);
    entry->len = GlyphStr_LenUntilDelim(buf, data_ov001_021ed4e0);
    entry->textPtr = buf;
    entry->flags.color = color;
    entry->flags.align = align;
    entry->flags.bit6 = 0;
    entry->flags.bit7 = 0;
    entry->flags.bit8 = 1;
    entry->flags.bit10 = 0;
    entry->x = x;
    entry->y = y;
    data_ov001_02203158.queue->count++;
}

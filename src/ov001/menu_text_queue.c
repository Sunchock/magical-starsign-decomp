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

typedef struct MenuTextMgrMain {
    u8 unk_00[0x96C];
    MenuTextQueueCtrl *altQueue;
    u8 unk_970[0x8];
    MenuTextQueueCtrl *queue;
} MenuTextMgrMain;

extern MenuTextMgrSub data_ov001_02203158;
extern MenuTextMgrMain data_ov001_0221f158;

extern void Mem_Fill(void *dst, u32 size, u32 value);
extern void Mem_Copy(const void *src, void *dst, u32 size);
extern u16 GlyphStr_LenUntilDelim(const u16 *start, const u16 *end);

/* Reverse emission order for mwccarm 1.2/sp4 */

void MenuText_QueueRangeAltMain(const u16 *start, const u16 *end, s16 x, s16 y, u16 color) {
    u32 idx = data_ov001_0221f158.altQueue->count;
    MenuTextQueueEntry *entry;

    if (idx >= 16) {
        return;
    }
    entry = &data_ov001_0221f158.altQueue->entries[idx];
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
    data_ov001_0221f158.altQueue->count++;
}

void MenuText_QueueRangeSub(const u16 *start, const u16 *end, s16 x, s16 y, u16 color, u16 align) {
    u32 idx = data_ov001_02203158.queue->count;
    MenuTextQueueEntry *entry;

    if (idx >= 16) {
        return;
    }
    entry = &data_ov001_02203158.queue->entries[idx];
    Mem_Fill(entry->buf, 700, 0xFFFFFFFF);
    Mem_Copy(start, entry->buf, (u32)end - (u32)start);
    entry->textPtr = entry->buf;
    entry->len = GlyphStr_LenUntilDelim(start, end);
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

void MenuText_QueueRangeMain(const u16 *start, const u16 *end, s16 x, s16 y, u16 color, u16 align) {
    u32 idx = data_ov001_0221f158.queue->count;
    MenuTextQueueEntry *entry;

    if (idx >= 16) {
        return;
    }
    entry = &data_ov001_0221f158.queue->entries[idx];
    Mem_Fill(entry->buf, 700, 0xFFFFFFFF);
    Mem_Copy(start, entry->buf, (u32)end - (u32)start);
    entry->textPtr = entry->buf;
    entry->len = GlyphStr_LenUntilDelim(start, end);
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

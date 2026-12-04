#include "types.h"

typedef void (*MenuCategoryCollectFn)(u8 *dstBuf, u16 *outCount, u16 categoryIdx);

extern void Mem_Zero(void *dst, u32 size);

extern MenuCategoryCollectFn data_ov001_021c7d08[6];
extern u8 data_ov001_021d3158[];
extern u8 data_ov001_021e5c6c[];
extern u16 data_ov001_021edb38[6];

void Menu_RebuildItemCategories(void) {
    u8 *buf = data_ov001_021e5c6c;
    u16 i;
    u16 *counts;

    Mem_Zero(buf, 0x3000);
    counts = data_ov001_021edb38;
    for (i = 0; i < 6; i++) {
        *(u16 *)(data_ov001_021d3158 + i * 2 + 0x1A9E0) = 0;
        data_ov001_021c7d08[i](buf + i * 0x800, &counts[i], i);
    }
}

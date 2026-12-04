#include "types.h"

extern void Mem_Copy(const void *src, void *dst, u32 size);
extern void func_ov001_0219c7ac(void *entry);

typedef struct MenuLabel16 {
    u8 data[12];
    s16 x;
    s16 y;
} MenuLabel16;

void Menu_DrawLabel16(const void *src, s16 x, s16 y) {
    MenuLabel16 entry;

    Mem_Copy(src, &entry, 0x10);
    entry.x = x;
    entry.y = y;
    func_ov001_0219c7ac(&entry);
}

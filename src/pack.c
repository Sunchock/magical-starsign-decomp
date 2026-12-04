#include "types.h"

void *Pack_GetEntryPtr(const u32 *pack, s32 index);
u32 Pack_GetEntrySize(const u32 *pack, s32 index);

void *Pack_GetEntryPtr(const u32 *pack, s32 index) {
    return (u8 *)pack + pack[index + 1];
}

u32 Pack_GetEntrySize(const u32 *pack, s32 index) {
    u16 skip;
    s32 next;
    u32 start = pack[index + 1];

    if (!start) {
        return 0;
    }

    next = index + 2;
    skip = 0;
    while (!pack[next + skip]) {
        skip++;
    }
    return pack[next + skip] - start;
}

#include "types.h"

void *Pack_GetEntryPtr(const u32 *pack, s32 index);
u32 Pack_GetEntrySize(const u32 *pack, s32 index);

void *Pack_GetEntryPtr(const u32 *pack, s32 index) {
    return (u8 *)pack + pack[index + 1];
}

/* WIP: 98.60% match (r3 <-> lr register swap only) */
u32 Pack_GetEntrySize(const u32 *pack, s32 index) {
    u32 start = pack[index + 1];
    s32 next;
    u16 skip;

    if (!start) {
        return 0;
    }

    next = index + 2;
    skip = 0;
    while (!pack[next + skip]) {
        skip = skip + 1;
    }
    return pack[next + skip] - start;
}

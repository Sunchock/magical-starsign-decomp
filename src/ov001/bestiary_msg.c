#include "types.h"

extern const u32 data_ov001_02242410[];
extern void *Pack_GetEntryPtr(const u32 *pack, s32 index);

const u8 *BestiaryMsg_GetDescPtr(s32 index) {
    const u32 *pack;
    const u32 *offsets;
    const u8 *base;

    pack = data_ov001_02242410;
    offsets = (const u32 *)Pack_GetEntryPtr(pack, 2);
    if (offsets == NULL) {
        return NULL;
    }
    base = (const u8 *)Pack_GetEntryPtr(pack, 3);
    return base + offsets[index];
}

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif
extern const u32 data_0207a6b4[];
extern void *Pack_GetEntryPtr(const u32 *pack, s32 index);
#ifdef __cplusplus
}
#endif

const u16 *NameTable_GetStringPtr(s32 tableId, u16 index) {
    const u16 *offsetTable = (const u16 *)Pack_GetEntryPtr(data_0207a6b4, (u16)(tableId * 2));
    const u8 *strData = (const u8 *)Pack_GetEntryPtr(data_0207a6b4, (u16)(tableId * 2 + 1));

    return (const u16 *)(strData + offsetTable[index]);
}

void GlyphStr_CopyRange(u16 *dst, const u16 *start, const u16 *end) {
    u16 len = ((u32)end - (u32)start) >> 1;
    u16 i;

    for (i = 0; i < len; i++) {
        *dst++ = *start++;
    }
}

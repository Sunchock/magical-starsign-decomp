#include "save.h"

extern void Mem_Zero(void *dst, u32 size);

void SaveHeader_Init(void) {
    SaveHeaderBlock *hdr;

    Mem_Zero(&g_SaveSlotHeaders, sizeof(SaveHeaderBlock));
    hdr = &g_SaveSlotHeaders;
    hdr->version = 1;
    hdr->magic[0] = 'M';
    hdr->magic[1] = 'V';
    hdr->magic[2] = '2';
    hdr->magic[3] = ' ';
    hdr->lastUsedSlot = 0;
}

void Save_InitBufferHeader(SaveHeaderBlock *hdr) {
    hdr->version = 1;
    hdr->magic[0] = 'M';
    hdr->magic[1] = 'V';
    hdr->magic[2] = '2';
    hdr->magic[3] = ' ';
    *(u16 *)((u8 *)hdr + 6) = 0;
}

u16 Save_GetHeaderSector(u32 arg0) {
    return (u16)arg0;
}

u16 Save_GetSharedSector(u16 copy) {
    return (u16)(copy * 3 + 2);
}

u16 Save_GetSlotSector(s16 slot, s16 copy) {
    return (u16)(slot * 8 + 8 + copy * 4);
}

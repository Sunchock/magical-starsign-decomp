#include "save.h"

extern void Mem_Zero(void *dst, u32 size);
extern void SaveHeader_UpdateSlotSummary(SaveHeaderBlock *hdr, s32 slot, u32 isValid, s32 copyLiveData);
extern s32 SaveCard_WriteSectorsSync(u16 sector, const void *src, u16 count);

extern u8 data_ov001_021db158[];

void SaveHeader_WriteBothSectors(u16 sector0, u16 sector1, s32 slot, u32 isValid, s32 copyLiveData) {
    u32 buf = (u32)data_ov001_021db158;

    Mem_Zero((void *)buf, 0x1000);
    Mem_Copy(&g_SaveSlotHeaders, (void *)buf, sizeof(SaveHeaderBlock));
    SaveHeader_UpdateSlotSummary(&g_SaveSlotHeaders, slot, isValid, copyLiveData);
    Mem_Copy(&g_SaveSlotHeaders, (void *)buf, sizeof(SaveHeaderBlock));
    SaveCard_WriteSectorsSync(sector0, (const void *)buf, 1);
    SaveCard_WriteSectorsSync(sector1, (const void *)buf, 1);
}

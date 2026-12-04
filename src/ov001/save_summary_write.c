#include "save.h"

extern void Mem_Zero(void *dst, u32 size);
extern void SaveHeader_UpdateSlotSummary(SaveHeaderBlock *hdr, s32 slot, u32 isValid, s32 copyLiveData);
extern s32 func_ov001_021be164(u16 sector, const void *src, s32 count);

extern u8 data_ov001_021db158[];

void SaveHeader_WriteBothSectors(u16 sector0, u16 sector1, s32 slot, u32 isValid, s32 copyLiveData) {
    u8 *buf;

    buf = data_ov001_021db158;
    Mem_Zero(buf, 0x1000);
    Mem_Copy(&g_SaveSlotHeaders, buf, sizeof(SaveHeaderBlock));
    SaveHeader_UpdateSlotSummary(&g_SaveSlotHeaders, slot, isValid, copyLiveData);
    Mem_Copy(&g_SaveSlotHeaders, buf, sizeof(SaveHeaderBlock));
    func_ov001_021be164(sector0, buf, 1);
    func_ov001_021be164(sector1, buf, 1);
}

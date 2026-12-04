#include "save.h"

extern void Mem_Zero(void *dst, u32 size);
extern s32 SaveCard_ReadSectors(u16 sector, void *dst, s32 count);
extern s32 SaveHeader_VerifyBuffer(const SaveHeaderBlock *hdr);
extern void SaveHeader_Init(void);

extern u8 data_ov001_021db158[];

s32 SaveHeader_LoadFromCard(u16 sector) {
    u32 buf = (u32)data_ov001_021db158;

    Mem_Zero((void *)buf, 0x1000);
    Mem_Zero(&g_SaveSlotHeaders, sizeof(SaveHeaderBlock));
    SaveCard_ReadSectors(sector, (void *)buf, 1);

    if (SaveHeader_VerifyBuffer((const SaveHeaderBlock *)buf) == 0) {
        SaveHeader_Init();
        return 0;
    }
    Mem_Copy((const void *)buf, &g_SaveSlotHeaders, sizeof(SaveHeaderBlock));
    return 1;
}

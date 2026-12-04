#include "save.h"

extern void Mem_Zero(void *dst, u32 size);
extern void Mem_Fill(void *dst, u32 byteSize, u32 value);
extern s32 SaveCard_CheckAndProbe(void);
extern u16 Save_GetSharedSector(u16 copy);
extern s32 Save_LoadSharedFromCard(u16 sector);

s32 Save_InitOrLoadSharedBlock(void) {
    u16 i;

    data_0207326c.flags.bits.sharedDirty = 0;
    if (SaveCard_CheckAndProbe() == 0) {
        return 0;
    }

    if (Save_LoadSharedFromCard(Save_GetSharedSector(0)) != 0) {
        return 1;
    }
    if (Save_LoadSharedFromCard(Save_GetSharedSector(1)) != 0) {
        return 1;
    }

    Mem_Zero(g_AmigoRecords, 0x2C30);
    for (i = 0; i < 0x65; i++) {
        Mem_Fill(g_AmigoRecords[i].name, 0x10, 0xFFFFFFFF);
        Mem_Fill(g_AmigoRecords[i].unk_1C, 0x52, 0xFFFFFFFF);
    }

    data_0207326c.flags.bits.sharedDirty = 1;
    g_AmigoRecords[0].flags.bits.isValid = 1;
    data_0207326c.flags.bits.needsSharedFlush = 1;
    return 1;
}

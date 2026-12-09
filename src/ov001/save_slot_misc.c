#include "save.h"

extern s32 SaveCard_CheckAndProbe(void);
extern void SaveCard_EraseAllSectors(void);
extern u16 Save_GetHeaderSector(u32 arg0);
extern void SaveHeader_Init(void);
extern void SaveHeader_WriteBothSectors(u16 sector0, u16 sector1, s32 slot, u32 isValid, s32 copyLiveData);

extern u8 data_02073078[];
extern u8 data_020758a8[];

s32 Save_ClearSlotSummary(s32 slot) {
    u16 s0;
    u16 s1;

    if (SaveCard_CheckAndProbe() != 0) {
        s0 = Save_GetHeaderSector(0);
        s1 = Save_GetHeaderSector(1);
        SaveHeader_WriteBothSectors(s0, s1, slot, 0, 1);
        return 1;
    }
    return 0;
}

s32 Save_EraseCardAndResetHeader(void) {
    s32 res;

    res = SaveCard_CheckAndProbe();
    if (res != 0) {
        SaveCard_EraseAllSectors();
        SaveHeader_Init();
        return 1;
    }
    return 0;
}

void SaveHeader_SyncActiveSlotFlag(u32 bit) {
    u8 slot;
    SaveSlotSummary *summary;
    u16 s0;
    u16 s1;

    slot = g_SaveSlotHeaders.lastUsedSlot;
    summary = (SaveSlotSummary *)(data_02073078 + (u32)slot * 0x50);
    if (!summary->slotFlags.bits.isValid) {
        return;
    }
    if (summary->unk_14 == *(u16 *)(data_020758a8 + 0x3E)) {
        summary->flags.bits.unk_0 = bit;
        s0 = Save_GetHeaderSector(0);
        s1 = Save_GetHeaderSector(1);
        SaveHeader_WriteBothSectors(s0, s1, slot, 1, 0);
    }
}

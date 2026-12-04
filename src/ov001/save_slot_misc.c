#include "save.h"

extern s32 func_ov001_021be410(void);
extern s32 func_ov001_021bdf34(s32 arg0);
extern u16 func_ov001_021be4dc(u32 arg0);
extern void SaveHeader_Init(void);
extern void SaveHeader_WriteBothSectors(u16 sector0, u16 sector1, s32 slot, u32 isValid, s32 copyLiveData);

extern u8 data_02073078[];
extern u8 data_020758a8[];

s32 Save_ClearSlotSummary(s32 slot) {
    u16 s0;
    u16 s1;

    if (func_ov001_021be410() != 0) {
        s0 = func_ov001_021be4dc(0);
        s1 = func_ov001_021be4dc(1);
        SaveHeader_WriteBothSectors(s0, s1, slot, 0, 1);
        return 1;
    }
    return 0;
}

s32 Save_EraseCardAndResetHeader(void) {
    s32 res;

    res = func_ov001_021be410();
    if (res != 0) {
        func_ov001_021bdf34(res);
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
        s0 = func_ov001_021be4dc(0);
        s1 = func_ov001_021be4dc(1);
        SaveHeader_WriteBothSectors(s0, s1, slot, 1, 0);
    }
}

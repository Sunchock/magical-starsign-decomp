#include "save.h"

extern s32 SaveCard_CheckAndProbe(void);
extern s32 SaveCard_WriteSectors(u16 sector, const void *src, u16 count);
extern u16 Save_GetSlotSector(s32 slot, s32 copy);
extern void Save_PackSharedBuffer(u8 *buf);
extern void SaveHeader_PackSectorBuffer(void *buf, s32 slot, u32 isValid, s32 copyLiveData);

extern u8 data_0218e0c8[];
extern u8 data_ov001_021d3158[];
extern u8 data_ov001_021d4158[];
extern u8 data_ov001_021d5158[2][0x3000];
extern u8 data_ov001_0223329c[];

s32 Save_WriteFullSlot(s32 slot) {
    u16 sector;

    if (SaveCard_CheckAndProbe() == 0) {
        return 0;
    }

    if (!g_SaveSlotHeaders.slots[0].slotFlags.bits.isValid &&
        !g_SaveSlotHeaders.slots[1].slotFlags.bits.isValid &&
        !g_SaveSlotHeaders.slots[2].slotFlags.bits.isValid) {
        data_0207326c.flags.bits.needsSharedFlush = 1;
    }

    *(u32 *)(data_0218e0c8 + 0x18) = 0;
    Mem_Copy(&g_SaveSlotHeaders, data_ov001_0223329c, sizeof(SaveHeaderBlock));

    if (data_0207326c.flags.bits.needsSharedFlush != 0) {
        u32 sharedBuf = (u32)data_ov001_021d5158;
        Save_PackSharedBuffer((u8 *)sharedBuf);
        Mem_Copy((void *)sharedBuf, (void *)(sharedBuf + 0x3000), 0x3000);
        SaveCard_WriteSectors(2, (const void *)sharedBuf, 6);
        data_0207326c.flags.bits.needsSharedFlush = 0;
    }

    Save_PackSlotBuffer(1);
    sector = Save_GetSlotSector(slot, 0);
    SaveCard_WriteSectors(sector, g_SaveBuffer, 4);
    sector = Save_GetSlotSector(slot, 1);
    SaveCard_WriteSectors(sector, g_SaveBuffer, 4);

    SaveHeader_PackSectorBuffer(data_ov001_021d3158, slot, 1, 1);
    Mem_Copy(data_ov001_021d3158, data_ov001_021d4158, 0x1000);
    SaveCard_WriteSectors(0, data_ov001_021d3158, 2);
    return 1;
}

s32 Save_WriteQuickSlot(s32 slot) {
    u16 sector;

    if (SaveCard_CheckAndProbe() == 0) {
        return 0;
    }

    *(u32 *)(data_0218e0c8 + 0x18) = 0;
    Mem_Copy(&g_SaveSlotHeaders, data_ov001_0223329c, sizeof(SaveHeaderBlock));
    SaveHeader_PackSectorBuffer(data_ov001_021d3158, slot, 1, 1);
    Mem_Copy(data_ov001_021d3158, data_ov001_021d4158, 0x1000);

    {
        u32 sharedBuf = (u32)data_ov001_021d5158;
        Save_PackSharedBuffer((u8 *)sharedBuf);
        Mem_Copy((void *)sharedBuf, (void *)(sharedBuf + 0x3000), 0x3000);
        SaveCard_WriteSectors(0, data_ov001_021d3158, 8);
    }

    Save_PackSlotBuffer(0);
    sector = Save_GetSlotSector(slot, 0);
    SaveCard_WriteSectors(sector, g_SaveBuffer, 2);
    sector = Save_GetSlotSector(slot, 1);
    SaveCard_WriteSectors(sector, g_SaveBuffer, 2);
    return 1;
}

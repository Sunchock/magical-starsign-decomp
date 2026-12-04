#include "save.h"

extern void Mem_Zero(void *dst, u32 size);
extern s32 SaveCard_ReadSectors(u16 sector, void *dst, s32 count);
extern s32 Save_VerifyBuffer(const void *buf, u32 byteSize);

extern u8 data_ov001_021d3158[];
extern u8 data_ov001_021d3160[];

s32 SaveHeader_VerifyBuffer(const SaveHeaderBlock *hdr) {
    volatile s32 checksum;

    checksum = Save_CalcChecksum16((const u16 *)hdr, 0x1000);
    if ((s16)checksum != -1) {
        if ((u8)hdr->magic[0] != 'M' && (u8)hdr->magic[1] != 'V' &&
            (u8)hdr->magic[2] != '2' && (u8)hdr->magic[3] != ' ') {
            data_0207326c.flags.bits.headerCorrupt = 1;
        }
        return 0;
    }
    if (hdr->version != 1) {
        return 0;
    }
    if ((u8)hdr->magic[0] != 'M' || (u8)hdr->magic[1] != 'V' ||
        (u8)hdr->magic[2] != '2' || (u8)hdr->magic[3] != ' ') {
        return 0;
    }
    return 1;
}

s32 Save_LoadSharedFromCard(u16 sector) {
    u32 src;
    u16 i;

    src = (u32)data_ov001_021d3160;
    Mem_Zero(data_ov001_021d3158, 0x3000);
    SaveCard_ReadSectors(sector, data_ov001_021d3158, 3);

    if (Save_VerifyBuffer(data_ov001_021d3158, 0x3000) == 0) {
        return 0;
    }
    for (i = 0; i < 0x65; i++) {
        Mem_Copy((const void *)src, &g_AmigoRecords[i], sizeof(AmigoRecord));
        src += 0x78;
    }
    return 1;
}

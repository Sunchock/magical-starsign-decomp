#include "save.h"

extern void Mem_Zero(void *dst, u32 size);
extern void Save_InitBufferHeader(void *buf);
extern s32 SaveCard_WriteSectorsSync(u16 sector, const void *src, u16 count);

extern u8 data_ov001_021d3158[];

void Save_WriteSharedBlock(s16 sector0, s16 sector1) {
    u8 *buf;
    u32 dst;
    u16 i;
    volatile s32 checksum;

    buf = data_ov001_021d3158;
    Mem_Zero(buf, 0x3000);
    Save_InitBufferHeader(buf);
    dst = (u32)(buf + 8);

    for (i = 0; i < 0x65; i++) {
        Mem_Copy(&g_AmigoRecords[i], (void *)dst, sizeof(AmigoRecord));
        dst += 0x78;
    }

    checksum = Save_CalcChecksum16((const u16 *)buf, 0x3000);
    *(u16 *)(buf + 6) = ~checksum;
    SaveCard_WriteSectorsSync((u16)sector0, buf, 3);
    SaveCard_WriteSectorsSync((u16)sector1, buf, 3);
}

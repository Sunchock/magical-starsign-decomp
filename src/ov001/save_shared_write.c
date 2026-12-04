#include "save.h"

extern void Mem_Zero(void *dst, u32 size);
extern void Save_InitBufferHeader(void *buf);
extern s32 SaveCard_WriteSectorsSync(s32 sector, const void *src, u16 count);

typedef struct SaveSharedBuf {
    u8 header[6];
    u16 checksum;
} SaveSharedBuf;

extern u8 data_ov001_021d3158[];
extern u8 data_ov001_021d3160[];

void Save_WriteSharedBlock(u16 sector0, u16 sector1) {
    SaveSharedBuf *hdr;
    u8 *buf;
    u8 *dst;
    u16 i;
    volatile s32 checksum;

    buf = data_ov001_021d3158;
    dst = data_ov001_021d3160;
    Mem_Zero(buf, 0x3000);
    hdr = (SaveSharedBuf *)buf;
    Save_InitBufferHeader(hdr);

    for (i = 0; i < 0x65; i++) {
        Mem_Copy(&g_AmigoRecords[i], dst, sizeof(AmigoRecord));
        dst += 0x78;
    }

    checksum = Save_CalcChecksum16((const u16 *)buf, 0x3000);
    hdr->checksum = ~checksum;
    SaveCard_WriteSectorsSync(sector0, buf, 3);
    SaveCard_WriteSectorsSync(sector1, buf, 3);
}

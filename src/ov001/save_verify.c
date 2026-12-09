#include "save.h"

void Save_UnpackDualBuffersStub(u32 unused) {
}

s32 Save_VerifyBuffer(const SaveHeaderBlock *hdr, u32 byteSize) {
    volatile s32 checksum;

    checksum = Save_CalcChecksum16((const u16 *)hdr, byteSize);
    if ((s16)checksum != -1) {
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

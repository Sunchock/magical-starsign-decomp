#include "types.h"

extern void Mem_Copy(const void *src, void *dst, s32 size);

extern u8 data_02184d4c[];
extern u8 data_0218514c[];

/* Reverse emission order for mwccarm 1.2/sp4 */

void Ov010_PackStub(void) {
}

void Ov010_CopyDualBuffers(u8 *dst) {
    Mem_Copy(data_02184d4c, dst, 0x400);
    Mem_Copy(data_0218514c, dst + 0x400, 0x400);
}

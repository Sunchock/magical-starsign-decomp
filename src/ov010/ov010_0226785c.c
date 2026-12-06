#include "types.h"

extern void Mem_Copy(const void *src, void *dst, s32 size);
extern void func_ov010_02266d6c(void *src);
extern void Ov010_UnpackFieldMiscState(void *src);
extern void Ov010_UnpackWindowState(void *src);
extern void func_ov010_0226679c(void *src);
extern void Ov010_UnpackStub(void *src);

extern u8 data_02184660[];
extern u8 data_02153660[];
extern u8 data_02153664[];

void Ov010_UnpackSnapshot(u16 *src) {
    if (src[0] != 1) {
        return;
    }
    *(u32 *)(data_02184660 + 0xEFC) = *(u32 *)(src + 2);
    Mem_Copy(src + 0xC, data_02153660, 4);
    Mem_Copy(src + 0x14, data_02153664, 2);
    func_ov010_02266d6c(src + 0x1C);
    Ov010_UnpackFieldMiscState((u8 *)src + 0x808);
    Ov010_UnpackWindowState((u8 *)src + 0xB28);
    func_ov010_0226679c((u8 *)src + 0xCB8);
    Ov010_UnpackStub((u8 *)src + 0x14D8);
}

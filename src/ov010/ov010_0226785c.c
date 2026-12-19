#include "types.h"

extern void Mem_Copy(const void *src, void *dst, s32 size);
extern void Ov010_UnpackFieldObjects(void *src);
extern void Ov010_UnpackFieldMiscState(void *src);
extern void Ov010_UnpackWindowState(void *src);
extern void Ov010_UnpackActorStates(void *src);
extern void Ov010_UnpackStub(void *src);

extern u8 g_GameFrameState[];
extern u8 g_FieldGfxState[];
extern u8 data_02153664[];

void Ov010_UnpackSnapshot(u16 *src) {
    if (src[0] != 1) {
        return;
    }
    *(u32 *)(g_GameFrameState + 0xEFC) = *(u32 *)(src + 2);
    Mem_Copy(src + 0xC, g_FieldGfxState, 4);
    Mem_Copy(src + 0x14, data_02153664, 2);
    Ov010_UnpackFieldObjects(src + 0x1C);
    Ov010_UnpackFieldMiscState((u8 *)src + 0x808);
    Ov010_UnpackWindowState((u8 *)src + 0xB28);
    Ov010_UnpackActorStates((u8 *)src + 0xCB8);
    Ov010_UnpackStub((u8 *)src + 0x14D8);
}

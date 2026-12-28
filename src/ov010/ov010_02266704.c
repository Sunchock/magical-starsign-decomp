#include "types.h"

extern void Mem_Copy(const void *src, void *dst, s32 size);
extern void Ov010_PackFieldObjects(void *dst);
extern void Ov010_PackFieldMiscState(void *dst);
extern void Ov010_PackWindowState(void *dst);
extern void Ov010_PackActorStates(void *dst);
extern void Ov010_PackStub(void *dst);

extern u8 g_GameFrameState[];
extern u8 g_FieldGfxState[];
extern u8 data_02153664[];

/* Reverse emission order for mwccarm 1.2/sp4 */

void Ov010_UnpackStub(void) {
}

void Ov010_PackSnapshot(u16 *dst) {
    dst[0] = 1;
    *(u32 *)(dst + 2) = *(u32 *)(g_GameFrameState + 0xEFC);
    Mem_Copy(g_FieldGfxState, dst + 0xC, 4);
    Mem_Copy(data_02153664, dst + 0x14, 2);
    Ov010_PackFieldObjects(dst + 0x1C);
    Ov010_PackFieldMiscState((u8 *)dst + 0x808);
    Ov010_PackWindowState((u8 *)dst + 0xB28);
    Ov010_PackActorStates((u8 *)dst + 0xCB8);
    Ov010_PackStub((u8 *)dst + 0x14D8);
}

#include "types.h"

typedef struct MenuSubIconResState {
    u8 unk_00[0x628];
    u32 resHandle;
} MenuSubIconResState;

extern MenuSubIconResState data_ov001_02225158;

extern u32 func_020049e8(u32 resHandle);
extern u32 func_020049dc(u32 resHandle);
extern u32 AnimSeq6_SampleFrame(u32 bank, s32 seqIdx, s32 frame);
extern u32 func_02004d24(u32 a, u32 b);
extern void MenuAnim_EmitSubCellOam(u32 obj, s32 arg1, s32 arg2, s32 arg3, u16 flags, s32 x, s32 y);

void Menu_DrawSubSprite(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags) {
    u32 a = func_020049e8(data_ov001_02225158.resHandle);
    u32 b = func_020049dc(data_ov001_02225158.resHandle);
    u32 sampled = AnimSeq6_SampleFrame(b, spriteId, frame);
    u32 obj = func_02004d24(a, sampled);

    MenuAnim_EmitSubCellOam(obj, 0, -1, 0, flags, x, y);
}

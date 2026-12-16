#ifndef MAGICAL_STARSIGN_ARM9_COMMON_H
#define MAGICAL_STARSIGN_ARM9_COMMON_H

#include "gfx.h"
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Memory & DMA */
void Mem_Copy(const void *src, void *dst, u32 size);
void Mem_Zero(void *dst, u32 size);
void Mem_Fill(void *dst, u32 size, u32 value);
void func_020028ac(const void *src, void *dst, u32 size);
void func_020029c8(void);
void func_02002a1c(void);
void func_02002a34(void);
void MI_CpuCopy8(const void *src, void *dest, u32 size);
void MI_CpuFill8(void *dest, u8 data, u32 size);
void MIi_CpuClearFast(u32 data, void *dest, u32 size);

/* Heap */
void *Heap_Alloc(u32 size);
void Heap_Free(void *ptr);

/* Math & RNG */
s32 Math_Lerp(s32 a, s32 b, s32 t, s32 tMax);
s32 Math_LerpAlt(s32 a, s32 b, s32 t, s32 tMax);
u16 Anim_RandU16(void);
u16 LCG_Next(void);

/* 2D graphics, palettes & animations */
void *Gx2d_GetBgTilePtr(void *gx, s32 bg, u32 tx, u32 ty);
void Gx2d_ClearBgRect(void *gx, const void *rect, s32 bg, s32 markDirty);
void *Gx2d_AllocOam(void *gx, u16 count);
void Gx2d_OffsetOam(void *gx, s32 dx, s32 dy);
void func_02002f34(void *scr, const void *src, u32 palIdx, u32 size);
void func_02005eb8(BgAnimObj *obj, const void *p0, void *p8, u32 f14, u32 type, u16 f16, u16 f18, u16 f1a);
u8 AnimSeq6_SampleFrame(void *bank, u16 idx, u16 time);
void *func_020049dc(void *hdr);
void *func_020049e8(void *hdr);
void *func_02004d24(void *bank, u16 idx);

/* Text & names */
const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);
void GlyphStr_CopyRange(u16 *dst, const u16 *start, const u16 *end);

/* Audio */
void func_02005f5c(s32 ch, s32 pan);
void func_02005fac(s32 ch, u16 volume);
void func_02006004(s32 ch);
void func_020060fc(s32 ch, s32 seId);

/* Overlays & compression */
void Overlay_LoadMainSlot(s32 overlayIndex);
void LZ_Decompress(const void *src, void *dst);

#ifdef __cplusplus
}
#endif

#endif /* MAGICAL_STARSIGN_ARM9_COMMON_H */

#include "game_state.h"
#include "save.h"

#ifdef __cplusplus
extern "C" {
#endif
extern void func_02019420(u16 data, void *dest, u32 size);
extern void func_02019438(const void *src, void *dest, u32 size);
extern void MIi_CpuClearFast(u32 data, void *dest, u32 size);
extern void func_020194cc(const void *src, void *dest, u32 size);
#ifdef __cplusplus
}
#endif

void Mem_Zero(void *dst, u32 size) {
    if ((size & 0x1F) != 0 || ((u32)dst & 3) != 0) {
        func_02019420(0, dst, size);
    } else {
        MIi_CpuClearFast(0, dst, size);
    }
}

void Mem_Copy(const void *src, void *dst, u32 size) {
    if ((size & 0x1F) != 0 || ((u32)src & 3) != 0 || ((u32)dst & 3) != 0) {
        func_02019438(src, dst, size);
    } else {
        func_020194cc(src, dst, size);
    }
}

void Mem_Fill(void *dst, u32 size, u32 value) {
    if ((size & 0x1F) != 0 || ((u32)dst & 3) != 0) {
        func_02019420((u16)value, dst, size);
    } else {
        MIi_CpuClearFast(value, dst, size);
    }
}

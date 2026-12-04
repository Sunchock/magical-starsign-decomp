#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif
extern void MI_UncompressLZ8(const void *src, void *dst);
extern void func_0201784c(void);
extern void func_020197ac(const void *src, void *dst);
#ifdef __cplusplus
}
#endif

void LZ_Decompress(const void *src, void *dst) {
    MI_UncompressLZ8(src, dst);
    func_0201784c();
}

void LZ_Decompress16(const void *src, void *dst) {
    func_020197ac(src, dst);
}

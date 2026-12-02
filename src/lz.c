#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif
extern void MI_UncompressLZ8(const void *src, void *dst);
extern void func_0201784c(void);
#ifdef __cplusplus
}
#endif

void LZ_Decompress(const void *src, void *dst) {
    MI_UncompressLZ8(src, dst);
    func_0201784c();
}

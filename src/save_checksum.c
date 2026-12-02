#include "save.h"

s32 Save_CalcChecksum16(const u16 *data, u32 byteSize) {
    vu32 sum = 0;
    u32 i;

    for (i = 0; i < (byteSize >> 1); i++) {
        sum += *data;
        data++;
    }
    return sum;
}

#include "save.h"

typedef struct AmigoMenuEntry {
    union {
        u16 raw;
        struct {
            u16 unk_00    : 8;
            u16 recordIdx : 7;
            u16 unk_0F    : 1;
        } bits;
    } flags;
    u8 unk_02[0x72];
} AmigoMenuEntry;

extern void *Heap_Alloc(u32 size);
extern void Heap_Free(void *ptr);
extern void Mem_Zero(void *dst, u32 size);
extern void Mem_Copy(const void *src, void *dst, u32 size);

extern AmigoMenuEntry data_ov001_021ea690[];

void Amigo_DeleteAndCompactRecords(s32 listIdx) {
    AmigoRecord *tmp;
    AmigoRecord *dst;
    u16 i;

    tmp = (AmigoRecord *)Heap_Alloc(0x2C30);
    Mem_Zero(tmp, 0x2C30);

    g_AmigoRecords[data_ov001_021ea690[listIdx].flags.bits.recordIdx].flags.bits.isValid = 0;

    dst = tmp;
    for (i = 0; i < 0x65; i++) {
        if (g_AmigoRecords[i].flags.bits.isValid != 0) {
            Mem_Copy(&g_AmigoRecords[i], dst, sizeof(AmigoRecord));
            dst++;
        }
    }

    Mem_Copy(tmp, g_AmigoRecords, 0x2C30);
    Heap_Free(tmp);
}

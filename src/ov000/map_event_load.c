#include "field.h"

typedef struct MapWeatherFlags {
    u32 unk_0_7 : 8;
    u32 unk_8_11 : 4;
    u32 unk_12_15 : 4;
    u32 unk_16_19 : 4;
    u32 unk_20_23 : 4;
    u32 unk_24_31 : 8;
} MapWeatherFlags;

extern void *Heap_Alloc(u32 size);
extern void Heap_Free(void *ptr);

extern FSFileID data_ov000_0233b69c;
extern FSFileID data_ov000_0233b6a4;
extern FSFileID data_ov000_0233b6ac;
extern FSFileID data_ov000_0233b6bc;
extern FSFileID data_ov000_0233b6c4;

extern const char data_ov000_021f85b8[];
extern const char data_ov000_021f8618[];
extern MapWeatherFlags data_02153660;

BOOL func_ov000_021b5ffc(s32 index, void *dst) {
    u32 *header;
    u32 size;
    u32 offset;

    header = (u32 *)Heap_Alloc(0xC88);
    File_ReadHeader(data_ov000_0233b69c, header, 0xC88);
    offset = header[index + 1];
    size = Pack_GetEntrySize(header, index);
    if (size > 4) {
        File_ReadIdAtOffset(data_ov000_0233b69c, dst, size, offset);
    }
    Heap_Free(header);
    return size > 4;
}

void Map_LoadEventData(u32 mapId, s32 type, void *dst) {
    u32 *header;
    u32 subOffsets[4];
    s32 entryIdx;

    header = (u32 *)Heap_Alloc(0x1908);
    File_ReadHeader(data_ov000_0233b6a4, header, 0x1908);
    entryIdx = (mapId & 0x7FFF) * 2;
    if (type == 4) {
        File_ReadAtOffset(data_ov000_021f85b8, dst, 0x12C, header[(u16)(entryIdx + 1) + 1]);
    } else {
        entryIdx = entryIdx + 1;
        File_ReadAtOffset(data_ov000_021f85b8, subOffsets, 0x10, header[entryIdx]);
        File_ReadAtOffset(data_ov000_021f85b8, dst, 0x12C,
                          header[entryIdx] + 0x10 + subOffsets[data_02153660.unk_8_11]);
    }
    Heap_Free(header);
}

void func_ov000_021b5e7c(s32 index, void *dst) {
    u32 *header;
    u32 subOffsets[4];

    header = (u32 *)Heap_Alloc(0xC88);
    File_ReadHeader(data_ov000_0233b6ac, header, 0xC88);
    File_ReadIdAtOffset(data_ov000_0233b6ac, subOffsets, 0x10, header[index + 1]);
    File_ReadIdAtOffset(data_ov000_0233b6ac, dst, 0x140,
                        header[index + 1] + 0x10 + subOffsets[data_02153660.unk_16_19]);
    Heap_Free(header);
}

void func_ov000_021b5dd4(s32 index, void *dst) {
    u32 *header;
    u32 subOffsets[4];

    header = (u32 *)Heap_Alloc(0xC88);
    File_ReadHeader(data_ov000_0233b6ac, header, 0xC88);
    File_ReadIdAtOffset(data_ov000_0233b6ac, subOffsets, 0x10, header[index + 1]);
    File_ReadIdAtOffset(data_ov000_0233b6ac, dst, 0x140,
                        header[index + 1] + 0x10 + subOffsets[data_02153660.unk_20_23]);
    Heap_Free(header);
}

void func_ov000_021b5da0(s32 index, void *dst) {
    File_ReadIdAtOffset(data_ov000_0233b6bc, dst, 0xC, index * 0xC + 0xC);
}

void func_ov000_021b5d7c(void *dst) {
    File_ReadHeader(data_ov000_0233b6bc, dst, 0x5DCC);
}

void func_ov000_021b5cf4(s32 index, void *dst) {
    u32 *header;
    u32 subOffsets[4];

    header = (u32 *)Heap_Alloc(0xC88);
    File_ReadHeader(data_ov000_0233b6c4, header, 0xC88);
    File_ReadAtOffset(data_ov000_021f8618, subOffsets, 0x10, header[index + 1]);
    File_ReadAtOffset(data_ov000_021f8618, dst, subOffsets[1] - subOffsets[0],
                      header[index + 1] + 0x10 + subOffsets[0]);
    Heap_Free(header);
}

void func_ov000_021b5c6c(s32 index, void *dst) {
    u32 *header;
    u32 subOffsets[4];

    header = (u32 *)Heap_Alloc(0xC88);
    File_ReadHeader(data_ov000_0233b6c4, header, 0xC88);
    File_ReadAtOffset(data_ov000_021f8618, subOffsets, 0x10, header[index + 1]);
    File_ReadAtOffset(data_ov000_021f8618, dst, subOffsets[2] - subOffsets[1],
                      header[index + 1] + 0x10 + subOffsets[1]);
    Heap_Free(header);
}

void func_ov000_021b5be4(s32 index, void *dst) {
    u32 *header;
    u32 subOffsets[4];

    header = (u32 *)Heap_Alloc(0xC88);
    File_ReadHeader(data_ov000_0233b6c4, header, 0xC88);
    File_ReadAtOffset(data_ov000_021f8618, subOffsets, 0x10, header[index + 1]);
    File_ReadAtOffset(data_ov000_021f8618, dst, subOffsets[3] - subOffsets[2],
                      header[index + 1] + 0x10 + subOffsets[2]);
    Heap_Free(header);
}

#include "field.h"
#include "file.h"
#include "game_state.h"

typedef struct MapRenderTimeState {
    u8 unk_00[0x0C];
    u16 unk_0C;
    u16 unk_0E;
} MapRenderTimeState;

typedef struct MapArchiveWork {
    u8 unk_00[0x914];
    const void *unk_914;
} MapArchiveWork;

typedef struct MapPaletteInfo {
    u16 unk_00[3];
    s16 unk_06[4];
} MapPaletteInfo;

extern void *Heap_Alloc(u32 size);
extern void Heap_Free(void *ptr);

extern const void *func_ov000_021b5858(void);
extern void func_ov000_021b5b28(s32 index, void *dst, s32 size);

extern MapRenderTimeState data_0217f760;
extern MapArchiveWork data_ov000_02385360;

extern const char data_ov000_021f84c8[];
extern const char data_ov000_021f84e0[];
extern const char data_ov000_021f84f8[];
extern const char data_ov000_021f8510[];
extern const char data_ov000_021f8528[];
extern const char data_ov000_021f8540[];
extern const char data_ov000_021f8558[];
extern const char data_ov000_021f8570[];
extern const char data_ov000_021f8588[];
extern const char data_ov000_021f85a0[];
extern const char data_ov000_021f85b8[];
extern const char data_ov000_021f85d0[];
extern const char data_ov000_021f85e8[];
extern const char data_ov000_021f8600[];
extern const char data_ov000_021f8618[];
extern const char data_ov000_021f8630[];
extern const char data_ov000_021f8648[];
extern const char data_ov000_021f8664[];
extern const char data_ov000_021f8680[];
extern const char data_ov000_021f869c[];
extern const char data_ov000_021f86b8[];
extern const char data_ov000_021f86d4[];
extern const char data_ov000_021f86f0[];
extern const char data_ov000_021f870c[];
extern const char data_ov000_021f8728[];
extern const char data_ov000_021f8744[];
extern const char data_ov000_021f8760[];

extern u32 data_ov000_0233a4c4[];
extern u32 data_ov000_0233a724[];
extern u32 data_ov000_0233a77c[];
extern u32 data_ov000_0233ac84[];
extern u32 data_ov000_0233b18c[];

extern FSFileID data_ov000_0233b674;
extern FSFileID data_ov000_0233b67c;
extern FSFileID data_ov000_0233b684;
extern FSFileID data_ov000_0233b68c;
extern FSFileID data_ov000_0233b694;
extern FSFileID data_ov000_0233b69c;
extern FSFileID data_ov000_0233b6a4;
extern FSFileID data_ov000_0233b6ac;
extern FSFileID data_ov000_0233b6b4;
extern FSFileID data_ov000_0233b6bc;
extern FSFileID data_ov000_0233b6c4;
extern FSFileID data_ov000_0233b71c;
extern FSFileID data_ov000_0233b724;
extern FSFileID data_ov000_0233b72c;
extern FSFileID data_ov000_0233b734;
extern FSFileID data_ov000_0233b73c;

/* 0x021b642c */
void func_ov000_021b642c(void) {
    const char *path;

    File_OpenHandle(data_ov000_021f8558, &data_ov000_0233b674);
    File_OpenHandle(data_ov000_021f8570, &data_ov000_0233b67c);
    File_OpenHandle(data_ov000_021f8588, &data_ov000_0233b684);
    File_OpenHandle(data_ov000_021f8528, &data_ov000_0233b694);
    File_OpenHandle(data_ov000_021f8630, &data_ov000_0233b69c);
    File_OpenHandle(data_ov000_021f85a0, &data_ov000_0233b68c);
    File_OpenHandle(data_ov000_021f85b8, &data_ov000_0233b6a4);
    File_OpenHandle(data_ov000_021f85d0, &data_ov000_0233b6ac);
    File_OpenHandle(data_ov000_021f85e8, &data_ov000_0233b6b4);
    File_OpenHandle(data_ov000_021f8600, &data_ov000_0233b6bc);
    File_OpenHandle(data_ov000_021f8618, &data_ov000_0233b6c4);
    File_OpenHandle(data_ov000_021f869c, &data_ov000_0233b71c);
    File_ReadHeader(data_ov000_0233b71c, data_ov000_0233a4c4, 0x260);

    switch (g_GameState.flags.bits.language) {
    case 0:
        path = data_ov000_021f8540;
        break;
    case 1:
        path = data_ov000_021f84c8;
        break;
    case 2:
        path = data_ov000_021f84e0;
        break;
    case 3:
        path = data_ov000_021f8510;
        break;
    case 4:
        path = data_ov000_021f84f8;
        break;
    default:
        g_GameState.flags.bits.language = 0;
        path = data_ov000_021f8540;
        break;
    }
    File_OpenHandle(path, &data_ov000_0233b724);
    File_ReadHeader(data_ov000_0233b724, data_ov000_0233a724, 0x58);

    File_OpenHandle(data_ov000_021f8760, &data_ov000_0233b72c);
    File_ReadHeader(data_ov000_0233b72c, data_ov000_0233a77c, 0x508);

    switch (g_GameState.flags.bits.language) {
    case 0:
        path = data_ov000_021f8760;
        break;
    case 1:
        path = data_ov000_021f8664;
        break;
    case 2:
        path = data_ov000_021f8680;
        break;
    case 3:
        path = data_ov000_021f8648;
        break;
    case 4:
        path = data_ov000_021f86b8;
        break;
    default:
        g_GameState.flags.bits.language = 0;
        path = data_ov000_021f8760;
        break;
    }
    File_OpenHandle(path, &data_ov000_0233b734);
    File_ReadHeader(data_ov000_0233b734, data_ov000_0233ac84, 0x508);

    switch (g_GameState.flags.bits.language) {
    case 0:
        path = data_ov000_021f86d4;
        break;
    case 1:
        path = data_ov000_021f870c;
        break;
    case 2:
        path = data_ov000_021f8744;
        break;
    case 3:
        path = data_ov000_021f8728;
        break;
    case 4:
        path = data_ov000_021f86f0;
        break;
    default:
        g_GameState.flags.bits.language = 0;
        path = data_ov000_021f86d4;
        break;
    }
    File_OpenHandle(path, &data_ov000_0233b73c);
    File_ReadHeader(data_ov000_0233b73c, data_ov000_0233b18c, 0x468);

    data_ov000_02385360.unk_914 = func_ov000_021b5858();
}

/* 0x021b636c */
void func_ov000_021b636c(s32 index, void *dst) {
    u32 *table;
    u32 offset;
    u32 size;

    if (index == 0x106) {
        func_ov000_021b5b28(0x7E, dst, -1);
        return;
    }
    if (index == 0x107) {
        func_ov000_021b5b28(0x7F, dst, -1);
        return;
    }
    table = (u32 *)Heap_Alloc(0xFA8);
    File_ReadHeader(data_ov000_0233b674, table, 0xFA8);
    offset = table[index + 1];
    size = Pack_GetEntrySize(table, index);
    File_ReadIdAtOffset(data_ov000_0233b674, dst, size, offset);
    Heap_Free(table);
}

/* 0x021b62f8 */
void func_ov000_021b62f8(s32 index, void *dst) {
    u32 *table;
    u32 offset;
    u32 size;

    table = (u32 *)Heap_Alloc(0x7D8);
    File_ReadHeader(data_ov000_0233b67c, table, 0x7D8);
    offset = table[index + 1];
    size = Pack_GetEntrySize(table, index);
    File_ReadIdAtOffset(data_ov000_0233b67c, dst, size, offset);
    Heap_Free(table);
}

/* 0x021b62a8 */
void func_ov000_021b62a8(const MapPaletteInfo *info, void *dst) {
    if (data_0217f760.unk_0C == 1 && info->unk_06[1] == -1) {
        func_ov000_021b62f8((u16)info->unk_06[0], dst);
        return;
    }
    func_ov000_021b62f8((u16)info->unk_06[data_0217f760.unk_0C], dst);
}

/* 0x021b6258 */
void func_ov000_021b6258(const MapPaletteInfo *info, void *dst) {
    if (data_0217f760.unk_0E == 1 && info->unk_06[1] == -1) {
        func_ov000_021b62f8((u16)info->unk_06[0], dst);
        return;
    }
    func_ov000_021b62f8((u16)info->unk_06[data_0217f760.unk_0E], dst);
}

/* 0x021b61e4 */
void func_ov000_021b61e4(s32 index, s32 tileOffset, s32 tileCount, void *dst) {
    u32 *table;

    table = (u32 *)Heap_Alloc(0x7D8);
    File_ReadHeader(data_ov000_0233b67c, table, 0x7D8);
    File_ReadIdAtOffset(data_ov000_0233b67c, dst, tileCount << 5, table[index + 1] + tileOffset * 0x20);
    Heap_Free(table);
}

/* 0x021b6170 */
void func_ov000_021b6170(s32 index, void *dst) {
    u32 *table;
    u32 offset;
    u32 size;

    table = (u32 *)Heap_Alloc(0x2588);
    File_ReadHeader(data_ov000_0233b684, table, 0x2588);
    offset = table[index + 1];
    size = Pack_GetEntrySize(table, index);
    File_ReadIdAtOffset(data_ov000_0233b684, dst, size, offset);
    Heap_Free(table);
}

/* 0x021b60fc */
void func_ov000_021b60fc(s32 index, void *dst) {
    u32 *table;
    u32 offset;
    u32 size;

    table = (u32 *)Heap_Alloc(0x2588);
    File_ReadHeader(data_ov000_0233b68c, table, 0x2588);
    offset = table[index + 1];
    size = Pack_GetEntrySize(table, index);
    File_ReadIdAtOffset(data_ov000_0233b68c, dst, size, offset);
    Heap_Free(table);
}

/* 0x021b6088 */
void func_ov000_021b6088(s32 index, void *dst) {
    u32 *table;
    u32 offset;
    u32 size;

    table = (u32 *)Heap_Alloc(0xC88);
    File_ReadHeader(data_ov000_0233b694, table, 0xC88);
    offset = table[index + 1];
    size = Pack_GetEntrySize(table, index);
    File_ReadIdAtOffset(data_ov000_0233b694, dst, size, offset);
    Heap_Free(table);
}

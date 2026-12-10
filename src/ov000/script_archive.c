#include "file.h"
#include "script.h"

extern const char data_ov000_021f8df4[];
extern const u32 data_0206ce2c[];
extern u8 data_ov000_0231e664[];
extern u32 data_ov000_02334ce4[];
extern u32 data_ov000_023365f4[];
extern FSFileID data_ov000_0233b6cc;
extern FSFileID data_ov000_0233b6d4;
extern u8 data_ov000_0234c444[];

void Script_InitArchiveHeaders(void) {
    File_OpenHandle(data_ov000_021f8df4, &data_ov000_0233b6cc);
    File_ReadHeader(data_ov000_0233b6cc, data_ov000_02334ce4, 0x1910);
    File_OpenHandle(Dialogue_GetLocalizedFilePath(), &data_ov000_0233b6d4);
    File_ReadHeader(data_ov000_0233b6d4, data_ov000_023365f4, 0x1910);
}

void func_ov000_021cc14c(u8 *dst) {
    u32 *table = data_ov000_02334ce4;
    s32 offset = table[1];
    s32 size;

    data_ov000_02342360.commonBytecodeSize = Pack_GetEntrySize(table, 0);
    size = data_ov000_02342360.commonBytecodeSize + Pack_GetEntrySize(table, 1);
    File_ReadAtOffset(data_ov000_021f8df4, dst, size, offset);
}

void Script_LoadMapBytecode(s32 mapId, u8 *dst) {
    u32 *table = data_ov000_02334ce4;
    s32 idx = (u16)((mapId + 1) * 2);
    s32 offset0 = table[idx + 1];
    s32 size0;
    s32 offset1;
    u32 size1;
    u8 *lzBuf;

    if (offset0 == 0 && table[idx + 2] == 0) {
        data_ov000_02342360.mapBytecodeOffset = 0;
        return;
    }

    size0 = Pack_GetEntrySize(table, (u16)idx);
    data_ov000_02342360.mapBytecodeOffset = size0;
    File_ReadAtOffset(data_ov000_021f8df4, dst, size0, offset0);

    offset1 = table[idx + 2];
    size1 = Pack_GetEntrySize(table, (u16)(idx + 1));
    lzBuf = data_ov000_0231e664;
    File_ReadAtOffset(data_ov000_021f8df4, lzBuf, size1, offset1);
    LZ_Decompress(lzBuf, dst + size0);
}

void func_ov000_021cc01c(u8 *dst) {
    u32 *table = data_ov000_023365f4;
    s32 offset = table[1];
    s32 size;

    data_ov000_02360360.commonMsgSize = Pack_GetEntrySize(table, 0);
    size = data_ov000_02360360.commonMsgSize + Pack_GetEntrySize(table, 1);
    File_ReadAtOffset(Dialogue_GetLocalizedFilePath(), dst, size, offset);
}

void Dialogue_LoadMapMessages(s32 mapId, u8 *dst) {
    u32 *table = data_ov000_023365f4;
    s32 idx = (u16)((mapId + 1) * 2);
    s32 offset0 = table[idx + 1];
    s32 size0;
    s32 offset1;
    u32 size1;
    u8 *lzBuf;

    if (offset0 == 0 && table[idx + 2] == 0) {
        data_ov000_02360360.mapMsgHeaderSize = 0;
        return;
    }

    size0 = Pack_GetEntrySize(table, (u16)idx);
    data_ov000_02360360.mapMsgHeaderSize = size0;
    File_ReadAtOffset(Dialogue_GetLocalizedFilePath(), dst, size0, offset0);

    offset1 = table[idx + 2];
    size1 = Pack_GetEntrySize(table, (u16)(idx + 1));
    lzBuf = data_ov000_0231e664;
    File_ReadAtOffset(Dialogue_GetLocalizedFilePath(), lzBuf, size1, offset1);
    LZ_Decompress(lzBuf, dst + size0);
}

const void *func_ov000_021cbf30(s32 index) {
    return Pack_GetEntryPtr(data_0206ce2c, index);
}

const u8 *func_ov000_021cbf14(s32 entryIndex, s32 subIndex) {
    const u8 *entry = (const u8 *)func_ov000_021cbf30(entryIndex);
    return entry + ((const u16 *)entry)[subIndex + 2];
}

s32 func_ov000_021cbf04(s32 a, s32 b) {
    return b * 10 + a + 10;
}

void Script_GetEventBytecode(s32 eventId, const u8 **outPtr, u16 *outPc) {
    *outPtr = data_ov000_0234c444 + data_ov000_02342360.commonBytecodeSize;
    *outPc = ((u16 *)data_ov000_0234c444)[eventId + 1] & 0x3FFF;
}

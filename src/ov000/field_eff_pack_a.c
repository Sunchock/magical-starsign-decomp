/* Reverse emission order for mwccarm 1.2/sp4 */
#include "arm9_common.h"
#include "file.h"
#include "game_state.h"

extern FSFileID g_FldVfxNcgFile;
extern FSFileID g_FldVfxNclFile;
extern FSFileID g_FldVfxNscFile;
extern FSFileID g_FldVfxNceFile;
extern FSFileID g_FldVfxNmcFile;
extern FSFileID g_FldVfxEffFile;
extern FSFileID g_FldVfxPathFile;
extern FSFileID g_FldPathFile;
extern FSFileID g_AmigoVfxFile;
extern u32 g_AmigoVfxPackHeader[];

/* 0x021d6d88 */
void FieldEff_ReadFldVfxNcgSub(s32 groupIdx, s32 subIdx, void *dst) {
    u32 *header;
    u32 offset;
    u32 size;

    header = (u32 *)Heap_Alloc(0x4b8);
    File_ReadHeader(g_FldVfxNcgFile, header, 0x4b8);
    offset = header[subIdx + (groupIdx * 2 + 0x65)];
    size = Pack_GetEntrySize(header, (u16)(subIdx + (groupIdx * 2 + 100)));
    File_ReadIdAtOffset(g_FldVfxNcgFile, dst, size, offset);
    Heap_Free(header);
}

/* 0x021d6c38 */
void FieldEff_ReadFldVfxNcl(s32 index, void *dst) {
    u32 *header;
    u32 offset;
    u32 size;
    u32 lang;

    if (index == 0x1e && (lang = g_GameState.flags.bits.language) != 0) {
        u16 entryIdx = (lang - 1) * 3 + 1;
        offset = g_AmigoVfxPackHeader[entryIdx + 1];
        size = Pack_GetEntrySize(g_AmigoVfxPackHeader, entryIdx);
        File_ReadIdAtOffset(g_AmigoVfxFile, dst, size, offset);
    } else if (index == 0x1f && (lang = g_GameState.flags.bits.language) != 0) {
        u16 entryIdx = (lang - 1) * 3 + 0xd;
        offset = g_AmigoVfxPackHeader[entryIdx + 1];
        size = Pack_GetEntrySize(g_AmigoVfxPackHeader, entryIdx);
        File_ReadIdAtOffset(g_AmigoVfxFile, dst, size, offset);
        return;
    }

    header = (u32 *)Heap_Alloc(0x4b8);
    File_ReadHeader(g_FldVfxNclFile, header, 0x4b8);
    offset = header[index + 1];
    size = Pack_GetEntrySize(header, index);
    File_ReadIdAtOffset(g_FldVfxNclFile, dst, size, offset);
    Heap_Free(header);
}

/* 0x021d6bac */
void FieldEff_ReadFldVfxNclSub(s32 groupIdx, s32 subIdx, void *dst) {
    u32 *header;
    u32 offset;
    u32 size;

    header = (u32 *)Heap_Alloc(0x4b8);
    File_ReadHeader(g_FldVfxNclFile, header, 0x4b8);
    offset = header[subIdx + (groupIdx * 2 + 0x65)];
    size = Pack_GetEntrySize(header, (u16)(subIdx + (groupIdx * 2 + 100)));
    File_ReadIdAtOffset(g_FldVfxNclFile, dst, size, offset);
    Heap_Free(header);
}

/* 0x021d6b38 */
void FieldEff_ReadFldVfxNsc(s32 index, void *dst) {
    u32 *header;
    u32 offset;
    u32 size;

    header = (u32 *)Heap_Alloc(0xc88);
    File_ReadHeader(g_FldVfxNscFile, header, 0xc88);
    offset = header[index + 1];
    size = Pack_GetEntrySize(header, index);
    File_ReadIdAtOffset(g_FldVfxNscFile, dst, size, offset);
    Heap_Free(header);
}

/* 0x021d69e8 */
void FieldEff_ReadFldVfxNce(s32 index, void *dst) {
    u32 *header;
    u32 offset;
    u32 size;
    u32 lang;

    if (index == 0x1e && (lang = g_GameState.flags.bits.language) != 0) {
        u16 entryIdx = (lang - 1) * 3 + 2;
        offset = g_AmigoVfxPackHeader[entryIdx + 1];
        size = Pack_GetEntrySize(g_AmigoVfxPackHeader, entryIdx);
        File_ReadIdAtOffset(g_AmigoVfxFile, dst, size, offset);
        return;
    }
    if (index == 0x1f && (lang = g_GameState.flags.bits.language) != 0) {
        u16 entryIdx = (lang - 1) * 3 + 0xe;
        offset = g_AmigoVfxPackHeader[entryIdx + 1];
        size = Pack_GetEntrySize(g_AmigoVfxPackHeader, entryIdx);
        File_ReadIdAtOffset(g_AmigoVfxFile, dst, size, offset);
        return;
    }

    header = (u32 *)Heap_Alloc(0x198);
    File_ReadHeader(g_FldVfxNceFile, header, 0x198);
    offset = header[index + 1];
    size = Pack_GetEntrySize(header, index);
    File_ReadIdAtOffset(g_FldVfxNceFile, dst, size, offset);
    Heap_Free(header);
}

/* 0x021d6978 */
void FieldEff_ReadFldVfxNmc(s32 index, void *dst) {
    u32 *header;
    u32 offset;
    u32 size;

    header = (u32 *)Heap_Alloc(0x198);
    File_ReadHeader(g_FldVfxNmcFile, header, 0x198);
    offset = header[index + 1];
    size = Pack_GetEntrySize(header, index);
    File_ReadIdAtOffset(g_FldVfxNmcFile, dst, size, offset);
    Heap_Free(header);
}

/* 0x021d6908 */
void FieldEff_ReadFldVfxEff(s32 index, void *dst) {
    u32 *header;
    u32 offset;
    u32 size;

    header = (u32 *)Heap_Alloc(0x198);
    File_ReadHeader(g_FldVfxEffFile, header, 0x198);
    offset = header[index + 1];
    size = Pack_GetEntrySize(header, index);
    File_ReadIdAtOffset(g_FldVfxEffFile, dst, size, offset);
    Heap_Free(header);
}

/* 0x021d6898 */
void FieldEff_ReadFldVfxPath(s32 index, void *dst) {
    u32 *header;
    u32 offset;
    u32 size;

    header = (u32 *)Heap_Alloc(0x198);
    File_ReadHeader(g_FldVfxPathFile, header, 0x198);
    offset = header[index + 1];
    size = Pack_GetEntrySize(header, index);
    File_ReadIdAtOffset(g_FldVfxPathFile, dst, size, offset);
    Heap_Free(header);
}

/* 0x021d6828 */
void FieldEff_ReadFldPath(s32 index, void *dst) {
    u32 *header;
    u32 offset;
    u32 size;

    header = (u32 *)Heap_Alloc(0x198);
    File_ReadHeader(g_FldPathFile, header, 0x198);
    offset = header[index + 1];
    size = Pack_GetEntrySize(header, index);
    File_ReadIdAtOffset(g_FldPathFile, dst, size, offset);
    Heap_Free(header);
}

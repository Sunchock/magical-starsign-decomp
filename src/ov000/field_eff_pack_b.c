/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "file.h"
#include "game_state.h"

extern const char data_ov000_021f8fc0[];
extern const char data_ov000_021f8fd8[];
extern const char data_ov000_021f8ff0[];
extern const char data_ov000_021f900c[];
extern const char data_ov000_021f9028[];
extern const char data_ov000_021f9044[];
extern const char data_ov000_021f9060[];
extern const char data_ov000_021f907c[];
extern const char data_ov000_021f9098[];
extern const char data_ov000_021f90b4[];
extern const char data_ov000_021f90d0[];
extern const char data_ov000_021f90ec[];
extern const char data_ov000_021f9108[];
extern const char data_ov000_021f9124[];
extern const char data_ov000_021f9140[];
extern const char data_ov000_021f915c[];

extern u32 g_AmigoVfxPackHeader[];

extern FSFileID g_FldEffNcgFile;
extern FSFileID g_FldEffNclFile;
extern FSFileID g_FldEffNscFile;
extern FSFileID g_FldEffNceFile;
extern FSFileID g_FldEffNmcFile;
extern FSFileID g_FldEffEffFile;
extern FSFileID g_FldEffPathFile;
extern FSFileID g_FldVfxNcgFile;
extern FSFileID g_FldVfxNclFile;
extern FSFileID g_FldVfxNscFile;
extern FSFileID g_FldVfxNceFile;
extern FSFileID g_FldVfxNmcFile;
extern FSFileID g_FldVfxEffFile;
extern FSFileID g_FldVfxPathFile;
extern FSFileID g_FldPathFile;
extern FSFileID g_AmigoVfxFile;

static inline void FieldEff_ReadPackEntry(const FSFileID *fileId, s32 headerSize, s32 index, void *dst) {
    u32 *pack = (u32 *)Heap_Alloc(headerSize);
    u32 offset;
    u32 size;

    File_ReadHeader(*fileId, pack, headerSize);
    offset = pack[index + 1];
    size = Pack_GetEntrySize(pack, index);
    File_ReadIdAtOffset(*fileId, dst, size, offset);
    Heap_Free(pack);
}

/* 0x021d7208 */
void FieldEff_OpenArchives(void) {
    File_OpenHandle(data_ov000_021f907c, &g_FldEffNcgFile);
    File_OpenHandle(data_ov000_021f9124, &g_FldEffNclFile);
    File_OpenHandle(data_ov000_021f9108, &g_FldEffNscFile);
    File_OpenHandle(data_ov000_021f90ec, &g_FldEffNceFile);
    File_OpenHandle(data_ov000_021f9028, &g_FldEffNmcFile);
    File_OpenHandle(data_ov000_021f90b4, &g_FldEffEffFile);
    File_OpenHandle(data_ov000_021f915c, &g_FldEffPathFile);
    File_OpenHandle(data_ov000_021f9060, &g_FldVfxNcgFile);
    File_OpenHandle(data_ov000_021f9098, &g_FldVfxNclFile);
    File_OpenHandle(data_ov000_021f9044, &g_FldVfxNscFile);
    File_OpenHandle(data_ov000_021f8ff0, &g_FldVfxNceFile);
    File_OpenHandle(data_ov000_021f900c, &g_FldVfxNmcFile);
    File_OpenHandle(data_ov000_021f90d0, &g_FldVfxEffFile);
    File_OpenHandle(data_ov000_021f9140, &g_FldVfxPathFile);
    File_OpenHandle(data_ov000_021f8fc0, &g_FldPathFile);
    File_OpenHandle(data_ov000_021f8fd8, &g_AmigoVfxFile);
    File_ReadHeader(g_AmigoVfxFile, g_AmigoVfxPackHeader, 0x80);
}

/* 0x021d7198 */
void FieldEff_ReadFldEffNcg(s32 index, void *dst) {
    FieldEff_ReadPackEntry(&g_FldEffNcgFile, 0x328, index, dst);
}

/* 0x021d7128 */
void FieldEff_ReadFldEffNcl(s32 index, void *dst) {
    FieldEff_ReadPackEntry(&g_FldEffNclFile, 0x328, index, dst);
}

/* 0x021d70b8 */
void FieldEff_ReadFldEffNce(s32 index, void *dst) {
    FieldEff_ReadPackEntry(&g_FldEffNceFile, 0x198, index, dst);
}

/* 0x021d7048 */
void FieldEff_ReadFldEffNmc(s32 index, void *dst) {
    FieldEff_ReadPackEntry(&g_FldEffNmcFile, 0x198, index, dst);
}

/* 0x021d6fd8 */
void FieldEff_ReadFldEffEff(s32 index, void *dst) {
    FieldEff_ReadPackEntry(&g_FldEffEffFile, 0x198, index, dst);
}

/* 0x021d6f68 */
void FieldEff_ReadFldEffPath(s32 index, void *dst) {
    FieldEff_ReadPackEntry(&g_FldEffPathFile, 0x198, index, dst);
}

static inline void FieldEff_ReadAmigoLang(u16 base, void *dst) {
    u16 idx = (u16)((g_GameState.flags.bits.language - 1) * 3 + base);
    u32 offset = g_AmigoVfxPackHeader[idx + 1];
    u32 size = Pack_GetEntrySize(g_AmigoVfxPackHeader, idx);

    File_ReadIdAtOffset(g_AmigoVfxFile, dst, size, offset);
}

/* 0x021d6e14 */
void FieldEff_ReadFldVfxNcg(s32 index, void *dst) {
    if (index == 0x1E && g_GameState.flags.bits.language != 0) {
        FieldEff_ReadAmigoLang(0, dst);
        return;
    }
    if (index == 0x1F && g_GameState.flags.bits.language != 0) {
        FieldEff_ReadAmigoLang(0xC, dst);
        return;
    }
    FieldEff_ReadPackEntry(&g_FldVfxNcgFile, 0x4B8, index, dst);
}

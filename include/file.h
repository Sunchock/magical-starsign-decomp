#ifndef MAGICAL_STARSIGN_FILE_H
#define MAGICAL_STARSIGN_FILE_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct FSFileID {
    void *arc;
    u32 fileId;
} FSFileID;

typedef struct FSFile {
    u32 data[0x12];
} FSFile;

STATIC_ASSERT(sizeof(FSFileID) == 0x08, FSFileID_size);
STATIC_ASSERT(sizeof(FSFile) == 0x48, FSFile_size);

/* NitroSDK FS */
void FS_InitFile(FSFile *file);
BOOL FS_OpenFileFast(FSFile *file, FSFileID fileId);
s32 FS_ReadFile(FSFile *file, void *dst, s32 len);
BOOL FS_CloseFile(FSFile *file);
BOOL func_0201c6a0(FSFile *file, s32 offset, s32 mode);
BOOL func_0201c890(FSFile *file, const char *path);
BOOL func_0201c9b4(FSFileID *fileId, const char *path);

/* Game file & archive helpers */
BOOL File_OpenHandle(const char *path, FSFileID *outId);
BOOL File_ReadHeader(FSFileID fileId, void *buf, s32 size);
BOOL File_ReadAtOffset(const char *path, void *buf, s32 size, s32 offset);
BOOL File_ReadIdAtOffset(FSFileID fileId, void *buf, s32 size, s32 offset);

u32 Pack_GetEntrySize(const u32 *pack, s32 index);
const void *Pack_GetEntryPtr(const u32 *pack, s32 index);

void LZ_Decompress(const void *src, void *dst);

#ifdef __cplusplus
}
#endif

#endif /* MAGICAL_STARSIGN_FILE_H */

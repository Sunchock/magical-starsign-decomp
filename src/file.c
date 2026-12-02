#include "types.h"

typedef struct FSFileID {
    void *arc;
    u32 fileId;
} FSFileID;

typedef struct FSFile {
    u32 data[0x12];
} FSFile;

STATIC_ASSERT(sizeof(FSFileID) == 0x08, FSFileID_size);
STATIC_ASSERT(sizeof(FSFile) == 0x48, FSFile_size);

#ifdef __cplusplus
extern "C" {
#endif
extern BOOL func_0201c6a0(FSFile *file, s32 offset, s32 mode);
extern s32 FS_ReadFile(FSFile *file, void *dst, s32 len);
extern BOOL func_0201c890(FSFile *file, const char *path);
extern BOOL FS_OpenFileFast(FSFile *file, FSFileID fileId);
extern BOOL func_0201c9b4(FSFileID *fileId, const char *path);
extern void FS_InitFile(FSFile *file);
#ifdef __cplusplus
}
#endif

BOOL File_ReadHeader(FSFileID fileId, void *buf, s32 size) {
    FSFile file;

    if (buf == NULL || size == 0) {
        return FALSE;
    }

    FS_InitFile(&file);
    if (!FS_OpenFileFast(&file, fileId)) {
        return FALSE;
    }

    if (FS_ReadFile(&file, buf, size) == -1) {
        return FALSE;
    }
    return TRUE;
}

BOOL File_ReadAtOffset(const char *path, void *buf, s32 size, s32 offset) {
    FSFile file;

    if (buf == NULL || size == 0) {
        return FALSE;
    }

    FS_InitFile(&file);
    if (!func_0201c890(&file, path)) {
        return FALSE;
    }
    if (!func_0201c6a0(&file, offset, 0)) {
        return FALSE;
    }

    if (FS_ReadFile(&file, buf, size) == -1) {
        return FALSE;
    }
    return TRUE;
}

BOOL File_ReadIdAtOffset(FSFileID fileId, void *buf, s32 size, s32 offset) {
    FSFile file;

    if (buf == NULL || size == 0) {
        return FALSE;
    }

    FS_InitFile(&file);
    if (!FS_OpenFileFast(&file, fileId)) {
        return FALSE;
    }
    if (!func_0201c6a0(&file, offset, 0)) {
        return FALSE;
    }

    if (FS_ReadFile(&file, buf, size) == -1) {
        return FALSE;
    }
    return TRUE;
}

BOOL File_OpenHandle(const char *path, FSFileID *fileId) {
    return func_0201c9b4(fileId, path) != 0;
}

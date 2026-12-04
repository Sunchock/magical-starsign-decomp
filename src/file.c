#include "file.h"
#include "types.h"

BOOL File_ReadAll(const char *path, void *buf, s32 size) {
    FSFile file;

    if (buf == NULL || size == 0) {
        return FALSE;
    }

    FS_InitFile(&file);
    if (!func_0201c890(&file, path)) {
        return FALSE;
    }

    if (FS_ReadFile(&file, buf, size) == -1) {
        return FALSE;
    }
    return TRUE;
}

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

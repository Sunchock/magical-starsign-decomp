#include "file.h"
#include "nns_res.h"
#include "types.h"

typedef struct FsArcEntryInfo {
    u32 offset;
    u32 size;
} FsArcEntryInfo;

extern FsArcEntryInfo data_0206f424[];
extern char data_02060f1c[];

extern void *func_0202c71c(u32 size);
extern BOOL func_0201c6a0(FSFile *file, s32 offset, s32 origin);
extern BOOL FS_CloseFile(FSFile *file);

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL FsArc_LoadEntry(FsLoaderBase *out, s32 entryId) {
    FSFile file;
    u32 size;
    u32 offset;
    void *buf;

    const FsArcEntryInfo *entry = &data_0206f424[entryId];

    out->fileId = (u16)entryId;
    size = entry->size;
    offset = entry->offset;
    buf = func_0202c71c(size);
    FS_InitFile(&file);
    func_0201c890(&file, data_02060f1c);
    func_0201c6a0(&file, (s32)offset, 0);
    FS_ReadFile(&file, buf, (s32)size);
    FS_CloseFile(&file);
    out->buf = buf;
    out->size = size;
    return TRUE;
}

#include "types.h"

typedef struct FileHandle {
    u32 unk_00;
    u32 unk_04;
} FileHandle;

extern u32 data_020796a4[];
extern FileHandle data_02079684;
extern u32 data_02079eac[];
extern FileHandle data_0207968c;
extern u16 data_0206046c[];

extern u32 Pack_GetEntrySize(const void *pack, u16 index);
extern void File_ReadIdAtOffset(FileHandle handle, void *dst, u32 size, u32 offset);
extern void func_020178b8(void *buf, u32 size);

/* Reverse emission order for mwccarm 1.2/sp4 */

u16 func_02004634(u32 index) {
    if (index < 0x1E) {
        return data_0206046c[index];
    }
    return 0;
}

void func_020045cc(void *dst, u16 id) {
    u16 entryIdx = (u16)(id * 2);
    u32 offset = data_02079eac[entryIdx + 1];
    u32 size = Pack_GetEntrySize(data_02079eac, entryIdx);

    if (size != 0x800) {
        return;
    }
    File_ReadIdAtOffset(data_0207968c, dst, size, offset);
    func_020178b8(dst, size);
}

void func_0200455c(void *dst, u16 id) {
    u16 entryIdx = (u16)(id * 2 + 1);
    u32 offset = data_02079eac[entryIdx + 1];
    u32 size = Pack_GetEntrySize(data_02079eac, entryIdx);

    if (size != 0x20) {
        return;
    }
    File_ReadIdAtOffset(data_0207968c, dst, size, offset);
    func_020178b8(dst, size);
}

void func_020044f4(void *dst, u16 id) {
    u16 entryIdx = (u16)(id * 2);
    u32 offset = data_020796a4[entryIdx + 1];
    u32 size = Pack_GetEntrySize(data_020796a4, entryIdx);

    if (size != 0x200) {
        return;
    }
    File_ReadIdAtOffset(data_02079684, dst, size, offset);
    func_020178b8(dst, size);
}

void func_02004484(void *dst, u16 id) {
    u16 entryIdx = (u16)(id * 2 + 1);
    u32 offset = data_020796a4[entryIdx + 1];
    u32 size = Pack_GetEntrySize(data_020796a4, entryIdx);

    if (size != 0x20) {
        return;
    }
    File_ReadIdAtOffset(data_02079684, dst, size, offset);
    func_020178b8(dst, size);
}

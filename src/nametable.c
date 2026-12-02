#include "game_state.h"
#include "types.h"

typedef struct FileHandle {
    u32 unk_00;
    u32 unk_04;
} FileHandle;

extern char data_02060388[];
extern char data_020603a0[];
extern char data_020603b8[];
extern char data_020603d4[];
extern char data_020603f0[];
extern char data_0206040c[];
extern char data_02060428[];
extern FileHandle data_02079684;
extern FileHandle data_0207968c;
extern u8 data_020796a4[];
extern u8 data_02079eac[];
extern u8 data_0207a6b4[];

extern void File_OpenHandle(const char *path, FileHandle *handle);
extern void File_ReadHeader(FileHandle handle, void *dst, u32 size);
extern void func_02002710(const char *path, void *dst, u32 size);

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_02004970(void) {
    File_OpenHandle(data_02060388, &data_0207968c);
    File_ReadHeader(data_0207968c, data_02079eac, 0x808);
    File_OpenHandle(data_020603a0, &data_02079684);
    File_ReadHeader(data_02079684, data_020796a4, 0x808);
}

void NameTable_LoadLocalized(void) {
    const char *path;

    switch (g_GameState.flags.bits.language) {
    case 0:
        path = data_020603d4;
        break;
    case 1:
        path = data_020603b8;
        break;
    case 2:
        path = data_020603f0;
        break;
    case 3:
        path = data_02060428;
        break;
    case 4:
        path = data_0206040c;
        break;
    default:
        g_GameState.flags.bits.language = 0;
        path = data_020603d4;
        break;
    }
    func_02002710(path, data_0207a6b4, 0x28000);
}

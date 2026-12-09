#include "file.h"
#include "game_state.h"

typedef struct MenuAnimPackHolder {
    u8 unk_00[0x2B4];
    const void *pack_2B4;   /* +0x2B4 */
} MenuAnimPackHolder;

extern const char data_ov001_021c7c90[];
extern const char data_ov001_021c7ca8[];
extern const char data_ov001_021c7cc0[];
extern const char data_ov001_021c7cd8[];
extern const char data_ov001_021c7cf0[];
extern const char data_ov001_021c7d20[];
extern const char data_ov001_021c7d3c[];
extern const char data_ov001_021c7d58[];
extern const char data_ov001_021c7d74[];
extern const char data_ov001_021c7e00[];
extern const char data_ov001_021c7e54[];

extern u32 data_ov001_0223e24c[];
extern u32 data_ov001_0223e3bc[];
extern u32 data_ov001_0223e4b4[];
extern u32 data_ov001_0223e9bc[];

extern FSFileID data_ov001_0223ef04;
extern FSFileID data_ov001_0223ef0c;
extern FSFileID data_ov001_0223ef14;
extern FSFileID data_ov001_0223ef1c;

extern MenuAnimPackHolder data_ov001_02242158;

extern const void *Menu_GetLanguagePackPtr(void);

void Menu_OpenArchives(void) {
    const char *path;

    File_OpenHandle(data_ov001_021c7e00, &data_ov001_0223ef04);
    File_ReadHeader(data_ov001_0223ef04, data_ov001_0223e24c, 0x170);

    switch (g_GameState.flags.bits.language) {
    case 0:
        path = data_ov001_021c7cc0;
        break;
    case 1:
        path = data_ov001_021c7c90;
        break;
    case 2:
        path = data_ov001_021c7cd8;
        break;
    case 3:
        path = data_ov001_021c7ca8;
        break;
    case 4:
        path = data_ov001_021c7cf0;
        break;
    default:
        g_GameState.flags.bits.language = 0;
        path = data_ov001_021c7cc0;
        break;
    }
    File_OpenHandle(path, &data_ov001_0223ef0c);
    File_ReadHeader(data_ov001_0223ef0c, data_ov001_0223e3bc, 0xF8);

    File_OpenHandle(data_ov001_021c7e54, &data_ov001_0223ef14);
    File_ReadHeader(data_ov001_0223ef14, data_ov001_0223e4b4, 0x508);

    switch (g_GameState.flags.bits.language) {
    case 0:
        path = data_ov001_021c7e54;
        break;
    case 1:
        path = data_ov001_021c7d58;
        break;
    case 2:
        path = data_ov001_021c7d74;
        break;
    case 3:
        path = data_ov001_021c7d3c;
        break;
    case 4:
        path = data_ov001_021c7d20;
        break;
    default:
        g_GameState.flags.bits.language = 0;
        path = data_ov001_021c7e54;
        break;
    }
    File_OpenHandle(path, &data_ov001_0223ef1c);
    File_ReadHeader(data_ov001_0223ef1c, data_ov001_0223e9bc, 0x508);

    data_ov001_02242158.pack_2B4 = Menu_GetLanguagePackPtr();
}

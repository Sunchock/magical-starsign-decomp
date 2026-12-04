#include "character.h"
#include "file.h"
#include "game_state.h"

extern void File_ReadAll(const char *path, void *dst, u32 maxSize);
extern void func_020178b8(void *addr, u32 size);

extern Character g_Characters[MAX_CHARACTERS];
extern const char data_ov001_021c7d90[];
extern const char data_ov001_021c7dac[];
extern const char data_ov001_021c7dc8[];
extern const char data_ov001_021c7de4[];
extern const char data_ov001_021c7e1c[];
extern u8 data_ov001_021e58c0[];
extern u8 data_ov001_021e58d8[];
extern u32 data_ov001_0223e24c[];
extern u32 data_ov001_0223e3bc[];
extern u32 data_ov001_0223e4b4[];
extern u32 data_ov001_0223e9bc[];
extern FSFileID data_ov001_0223ef04;
extern FSFileID data_ov001_0223ef0c;
extern FSFileID data_ov001_0223ef14;
extern FSFileID data_ov001_0223ef1c;
extern u32 data_ov001_02242410[];

void Menu_LoadCommonEntry(s32 entryIdx, void *dst, s32 size) {
    s32 offset;

    offset = data_ov001_0223e24c[entryIdx + 1];
    if (size == -1) {
        size = Pack_GetEntrySize(data_ov001_0223e24c, entryIdx);
    }
    File_ReadIdAtOffset(data_ov001_0223ef04, dst, size, offset);
    func_020178b8(dst, size);
}

void Menu_LoadLangEntry(s32 entryIdx, void *dst, s32 size) {
    s32 offset;

    offset = data_ov001_0223e3bc[entryIdx + 1];
    if (size == -1) {
        size = Pack_GetEntrySize(data_ov001_0223e3bc, entryIdx);
    }
    File_ReadIdAtOffset(data_ov001_0223ef0c, dst, size, offset);
    func_020178b8(dst, size);
}

void AreaMap_LoadCommonEntry(s32 entryIdx, void *dst, s32 size) {
    s32 offset;

    offset = data_ov001_0223e4b4[entryIdx + 1];
    if (size == -1) {
        size = Pack_GetEntrySize(data_ov001_0223e4b4, entryIdx);
    }
    File_ReadIdAtOffset(data_ov001_0223ef14, dst, size, offset);
    func_020178b8(dst, size);
}

void AreaMap_LoadLangEntry(s32 entryIdx, void *dst, s32 size) {
    s32 offset;

    offset = data_ov001_0223e9bc[entryIdx + 1];
    if (size == -1) {
        size = Pack_GetEntrySize(data_ov001_0223e9bc, entryIdx);
    }
    File_ReadIdAtOffset(data_ov001_0223ef1c, dst, size, offset);
    func_020178b8(dst, size);
}

Character *Char_GetPtr(s32 index) {
    return &g_Characters[index];
}

const CharBaseStats *Char_GetBaseStatsPtr(s32 charId) {
    switch (charId) {
    case 1:
    case 2:
        return &g_CharBaseStatsTable[g_GameState.flags.bits.heroElement + 1];
    default:
        return &g_CharBaseStatsTable[charId];
    }
}

Character *Party_GetCharacter(s32 index) {
    return ((Character **)data_ov001_021e58c0)[index];
}

void *Item_GetDataPtr(s32 itemId) {
    return data_ov001_021e58d8 + itemId * 0x2C;
}

s32 Party_FindMemberSlot(u32 charId) {
    u16 i;

    for (i = 0; i < PARTY_MAX_MEMBERS; i++) {
        if (charId == g_GameState.partyMemberIds[i]) {
            return (s16)i;
        }
    }
    return -1;
}

void MenuMsg_LoadArchive(void) {
    const char *path;

    switch (g_GameState.flags.bits.language) {
    case 0:
        path = data_ov001_021c7dac;
        break;
    case 1:
        path = data_ov001_021c7de4;
        break;
    case 2:
        path = data_ov001_021c7d90;
        break;
    case 3:
        path = data_ov001_021c7e1c;
        break;
    case 4:
        path = data_ov001_021c7dc8;
        break;
    default:
        g_GameState.flags.bits.language = 0;
        path = data_ov001_021c7dac;
        break;
    }
    File_ReadAll(path, data_ov001_02242410, 0x23000);
}

const u8 *MenuMsg_GetStringPtr(s32 index) {
    const u32 *pack;
    const u16 *offsets;
    const u8 *base;

    pack = data_ov001_02242410;
    offsets = (const u16 *)Pack_GetEntryPtr(pack, 0);
    if (offsets == NULL) {
        return NULL;
    }
    base = (const u8 *)Pack_GetEntryPtr(pack, 1);
    return base + offsets[index];
}

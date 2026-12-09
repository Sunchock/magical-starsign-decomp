#include "character.h"
#include "game_state.h"
#include "save.h"

extern void Mem_Zero(void *dst, u32 size);
extern s32 SaveCard_ReadSectors(s16 sector, void *dst, s16 count);
extern s32 Save_VerifyBuffer(const void *buf, u32 byteSize);
extern void Save_UnpackSnapshotThunk(u32 src);
extern void Save_UnpackDualBuffersStub(u32 src);

extern Character g_Characters[MAX_CHARACTERS];
extern u8 data_0218a0c8[];
extern u8 data_0218c0c8[];

void Save_UnpackCharacters(u32 src);
void Save_UnpackGameState(u32 srcGameState, u32 srcMagicSlots);

s32 Save_LoadSlotFromCard(s16 sector) {
    u16 lang;

    Mem_Zero(g_SaveBuffer, SAVE_BUFFER_SIZE);
    SaveCard_ReadSectors(sector, g_SaveBuffer, 4);

    if (Save_VerifyBuffer(g_SaveBuffer, SAVE_BUFFER_SIZE) == 0) {
        return 0;
    }

    Mem_Copy(data_0218a0c8, data_0218c0c8, 0x2000);
    lang = g_GameState.flags.bits.language;
    Save_UnpackGameState(*(u32 *)((u8 *)&g_SaveSlotHeaders + 0x1F0),
                         *(u32 *)((u8 *)&g_SaveSlotHeaders + 0x1F8));
    Save_UnpackCharacters(*(u32 *)((u8 *)&g_SaveSlotHeaders + 0x1F4));
    Save_UnpackSnapshotThunk(*(u32 *)((u8 *)&g_SaveSlotHeaders + 0x1FC));
    Save_UnpackDualBuffersStub(*(u32 *)((u8 *)&g_SaveSlotHeaders + 0x200));
    g_GameState.flags.bits.language = lang;
    return 1;
}

void Save_UnpackGameState(u32 srcGameState, u32 srcMagicSlots) {
    u16 i;

    Mem_Copy((const void *)srcGameState, &g_GameState, sizeof(GameState));
    for (i = 0; i < 7; i++) {
        Mem_Copy((const void *)srcMagicSlots, &g_MagicSlots[i], 4);
        srcMagicSlots += 0x10;
    }
}

void Save_UnpackCharacters(u32 src) {
    u16 i;

    for (i = 0; i < MAX_CHARACTERS; i++) {
        Mem_Copy((const void *)src, &g_Characters[i], sizeof(Character));
        src += 0x50;
    }
    Mem_Zero(&g_Characters[0], sizeof(Character));
}

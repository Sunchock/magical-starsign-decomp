#include "character.h"
#include "game_state.h"
#include "save.h"

extern void Mem_Zero(void *dst, u32 size);
extern void Save_InitBufferHeader(void *buf);
extern void Save_PackSnapshotThunk(u32 dst);
extern void Save_CopyDualBuffersThunk(u32 dst);

extern Character g_Characters[MAX_CHARACTERS];
extern u8 data_0218a0c8[];
extern u8 data_0218c0c8[];

void Save_PackCharacters(u32 dst);
void Save_PackGameState(u32 dstGameState, u32 dstMagicSlots);

void Save_PackSlotBuffer(s32 fullSave) {
    u8 *buf;
    volatile s32 checksum;

    if (fullSave != 0) {
        Mem_Zero(g_SaveBuffer, SAVE_BUFFER_SIZE);
    } else {
        Mem_Zero(g_SaveBuffer, 0x2000);
    }

    buf = g_SaveBuffer;
    Save_InitBufferHeader(g_SaveBuffer);
    Save_PackGameState(*(u32 *)((u8 *)&g_SaveSlotHeaders + 0x1F0),
                       *(u32 *)((u8 *)&g_SaveSlotHeaders + 0x1F8));
    Save_PackCharacters(*(u32 *)((u8 *)&g_SaveSlotHeaders + 0x1F4));

    if (fullSave != 0) {
        Save_PackSnapshotThunk(*(u32 *)((u8 *)&g_SaveSlotHeaders + 0x1FC));
        Save_CopyDualBuffersThunk(*(u32 *)((u8 *)&g_SaveSlotHeaders + 0x200));
    } else {
        Mem_Copy(data_0218c0c8, data_0218a0c8, 0x2000);
    }

    checksum = Save_CalcChecksum16((const u16 *)g_SaveBuffer, SAVE_BUFFER_SIZE);
    *(u16 *)(buf + 6) = ~checksum;
}

void Save_PackGameState(u32 dstGameState, u32 dstMagicSlots) {
    u16 i;

    Mem_Copy(&g_GameState, (void *)dstGameState, sizeof(GameState));
    for (i = 0; i < 7; i++) {
        Mem_Copy(&g_MagicSlots[i], (void *)dstMagicSlots, 4);
        dstMagicSlots += 0x10;
    }
}

void Save_PackCharacters(u32 dst) {
    u16 i;

    for (i = 0; i < MAX_CHARACTERS; i++) {
        Mem_Copy(&g_Characters[i], (void *)dst, sizeof(Character));
        dst += 0x50;
    }
}

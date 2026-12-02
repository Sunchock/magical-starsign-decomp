#include "game_state.h"

#define AMIGO_RECORD_COUNT 101

typedef struct AmigoRecord {
    /* 0x00 */ u8 unk_00[0x0C];
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ u8 unk_1C[0x52];
    /* 0x6E */ u8 pad_6E[2];
} AmigoRecord;

STATIC_ASSERT(sizeof(AmigoRecord) == 0x70, AmigoRecord_size);

#ifdef __cplusplus
extern "C" {
#endif
extern AmigoRecord g_AmigoRecords[AMIGO_RECORD_COUNT];
#ifdef __cplusplus
}
#endif

void Amigo_InitRecords(void) {
    u16 i;

    Mem_Zero(g_AmigoRecords, sizeof(g_AmigoRecords));
    for (i = 0; i < AMIGO_RECORD_COUNT; i++) {
        Mem_Fill(g_AmigoRecords[i].unk_0C, sizeof(g_AmigoRecords[i].unk_0C), 0xFFFFFFFF);
        Mem_Fill(g_AmigoRecords[i].unk_1C, sizeof(g_AmigoRecords[i].unk_1C), 0xFFFFFFFF);
    }
}

void NewGame_InitMagicSlots(void) {
    Mem_Zero(g_MagicSlots, sizeof(g_MagicSlots));

    g_MagicSlots[0] = (g_MagicSlots[0] & ~0x7C) | (8 << 2);
    g_MagicSlots[1] = (g_MagicSlots[1] & ~0x7C) | (9 << 2);
    g_MagicSlots[2] = (g_MagicSlots[2] & ~0x7C) | (10 << 2);
    g_MagicSlots[3] = (g_MagicSlots[3] & ~0x7C) | (11 << 2);
    g_MagicSlots[4] = (g_MagicSlots[4] & ~0x7C) | (12 << 2);
    g_MagicSlots[5] = (g_MagicSlots[5] & ~0x7C) | (13 << 2);
    g_MagicSlots[6] = (g_MagicSlots[6] & ~0x7C) | (14 << 2);
}

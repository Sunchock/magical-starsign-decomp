#include "character.h"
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
extern u16 data_02074de0[8];

extern const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);
extern void GlyphStr_CopyRange(u16 *dst, const u16 *start, const u16 *end);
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

void NewGame_RandomizeHero(void) {
    const u16 *start;
    const u16 *end;

    g_GameState.flags.bits.heroGender = RNG_Next() & 1;
    g_GameState.flags.bits.heroElement = RNG_Next() & 1;
    g_Characters[g_GameState.flags.bits.heroGender + 1].flags.bits.element =
        g_GameState.flags.bits.heroElement + 5;

    Mem_Fill(data_02074de0, 0x10, 0xFFFFFFFF);
    start = NameTable_GetStringPtr(1, (u16)(g_GameState.flags.bits.heroGender + 1));
    end = NameTable_GetStringPtr(1, (u16)(g_GameState.flags.bits.heroGender + 2));
    GlyphStr_CopyRange(data_02074de0, start, end);
}

#include "enemy.h"
#include "game_state.h"
#include "types.h"

typedef struct EncyclopediaListNavState {
    u8 unk_00[0xF8];
    u16 unk_F8;         /* +0xF8 */
    u16 unk_FA;         /* +0xFA */
    u16 unk_FC;         /* +0xFC */
} EncyclopediaListNavState;

typedef struct EncyclopediaListAuxState {
    u8 unk_00[0x16];
    u16 unk_16;         /* +0x16 */
} EncyclopediaListAuxState;

extern BestiaryEntry data_ov001_021e9930[];
extern BestiaryEntry data_ov001_021e99f8[];
extern BestiaryEntry data_ov001_021e9ac0[];
extern EncyclopediaListNavState data_ov001_021eda58;
extern EncyclopediaListAuxState data_ov001_021edb58;
extern const u16 data_ov001_021c56a0[];

/* Reverse emission order for mwccarm 1.2/sp4 */

void Encyclopedia_BuildOrbsOrItemsList(void) {
    BestiaryEntry *dst;
    u16 i;

    Mem_Zero(data_ov001_021e9930, 0xC8);
    i = 0;
    dst = data_ov001_021e9930;
    data_ov001_021eda58.unk_F8 = 0;

    for (i = 0; i < 0x32; i++) {
        u16 id = data_ov001_021c56a0[i];

        if (StoryFlag_Get((u16)(id + 0x1F4)) != 0) {
            dst->active = 1;
            dst->enemyId = id;
            dst->displayNum = data_ov001_021eda58.unk_F8 + 1;
            data_ov001_021eda58.unk_F8++;
            dst++;
        }
    }
}

void Encyclopedia_BuildSpellsOrSkillsList(void) {
    BestiaryEntry *dst;
    u16 i;

    Mem_Zero(data_ov001_021e99f8, 0xC8);
    i = 0;
    dst = data_ov001_021e99f8;
    data_ov001_021eda58.unk_FA = 0;

    for (i = 0; i < 0x32; i++) {
        u8 id = g_GameState.triggeredEventLog[i];

        if (id != 0xFF && StoryFlag_Get((u16)(id + 0x226)) != 0) {
            dst->active = 1;
            dst->enemyId = id;
            dst->displayNum = data_ov001_021eda58.unk_FA + 1;
            data_ov001_021eda58.unk_FA++;
            dst++;
        }
    }
}

void Encyclopedia_BuildCharsList(void) {
    BestiaryEntry *dst;
    u16 i;

    Mem_Zero(data_ov001_021e9ac0, 0x194);
    data_ov001_021eda58.unk_FC = 0;
    dst = data_ov001_021e9ac0;

    for (i = 0; i < data_ov001_021edb58.unk_16; i++) {
        dst->active = 1;
        dst->enemyId = i;
        dst->displayNum = i;
        data_ov001_021eda58.unk_FC++;
        dst++;
    }
}

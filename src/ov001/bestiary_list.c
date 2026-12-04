#include "enemy.h"
#include "types.h"

typedef struct BestiaryCursorState {
    u8 unk_00[0xF6];
    u16 count;
    u8 unk_F8[6];
    u16 index;
} BestiaryCursorState;

extern BestiaryEntry data_ov001_021e946c[ENEMY_COUNT];
extern BestiaryCursorState data_ov001_021eda58;
extern s16 g_BestiaryOrderTable[];

extern void Mem_Zero(void *dst, u32 size);
extern u8 func_0200dcd8(s32 id);
extern u8 func_0200dcb0(s32 id);
extern u8 func_0200dc88(s32 id);

void Bestiary_BuildEntryList(void) {
    BestiaryEntry *dst;
    u16 i;

    Mem_Zero(data_ov001_021e946c, ENEMY_COUNT * sizeof(BestiaryEntry));
    data_ov001_021eda58.count = 0;
    dst = data_ov001_021e946c;

    for (i = 0; i < ENEMY_COUNT; i++) {
        s16 rawId = g_BestiaryOrderTable[i];
        u16 enemyId;

        if (rawId == -1) {
            return;
        }
        enemyId = (u16)rawId;
        dst->active = 1;
        dst->enemyId = enemyId;
        dst->displayNum = data_ov001_021eda58.count + 1;
        dst->state = 0;
        if (func_0200dcd8(enemyId) != 0) {
            dst->state = 1;
        }
        if (func_0200dcb0(enemyId) != 0) {
            dst->state = 2;
        }
        if (func_0200dc88(enemyId) != 0) {
            dst->state = 3;
        }
        if (dst->state != 0) {
            dst->discovered = 1;
        } else {
            dst->discovered = 0;
        }
        data_ov001_021eda58.count++;
        dst++;
    }
}

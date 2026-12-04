#include "game_state.h"
#include "types.h"

typedef struct SaveHeaderFlags {
    u8 pad_00[8];
    u16 unk_08;
    union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 bit1 : 1;
            u16 bit2 : 1;
            u16 rest : 13;
        } bits;
    } flags;
} SaveHeaderFlags;

extern u16 data_02072ecc;
extern u16 g_CurrentSceneId;
extern u16 data_02072f00;
extern SaveHeaderFlags data_0207326c;

extern void Irq_DisableVBlankAndDisp(void);
extern void GameState_LoadFirmwareLanguage(void);
extern void func_02004970(void);
extern void NameTable_LoadLocalized(void);
extern void RNG_Seed(u32 seed);
extern void Overlay_LoadMainSlot(s32 id);
extern void func_ov001_02197e4c(void);
extern void func_ov001_021bf690(s32 arg);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Game_InitSession(void) {
    g_CurrentSceneId = 10;
    *(u32 *)(&g_CurrentSceneId + 2) = 0;
    data_02072ecc = 0;
    GameState_LoadFirmwareLanguage();
    func_02004970();
    NameTable_LoadLocalized();
    RNG_Seed(0x1105);
}

void Scene_InitFirst(void) {
    Overlay_LoadMainSlot(1);
    func_ov001_021bf690(1);
    if (data_0207326c.flags.bits.bit2 != 0) {
        data_02072f00 = 9;
        func_ov001_02197e4c();
        Irq_DisableVBlankAndDisp();
        func_ov001_021bf690(0);
        return;
    }
    if (data_0207326c.unk_08 == 1 || data_0207326c.unk_08 == 4) {
        data_02072f00 = 11;
        func_ov001_02197e4c();
    }
}

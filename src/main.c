#include "game_state.h"

#define REG_KEYINPUT    (*(vu16 *)0x04000130)
#define HW_BUTTON_XY_BUF (*(vu16 *)0x027FFFA8)
#define PAD_KEY_MASK    0x2FFF
#define PAD_BOOT_RESET  0x030C

typedef struct RtcTimeBuf {
    u32 words[2];
} RtcTimeBuf;

#ifdef __cplusplus
extern "C" {
#endif
extern void func_020034f4(void);
extern void Heap_Init(void);
extern void Arena_InitMainHeap(void);
extern void func_02006e68(void);
extern void func_0200345c(void);
extern void Irq_DisableVBlankAndDisp(void);
extern void Game_InitSession(void);
extern void func_0201e528(void);
extern void func_0201e4d0(RtcTimeBuf *time);
extern void Snd_InitSystem(void);
extern void Scene_InitFirst(void);
extern void Scene_MainLoop(void);
extern void func_02002a34(void);
#ifdef __cplusplus
}
#endif

void NitroMain(void) {
    RtcTimeBuf rtcBuf;

    func_020034f4();
    Heap_Init();
    Arena_InitMainHeap();
    func_02006e68();
    func_0200345c();
    Irq_DisableVBlankAndDisp();
    Game_InitSession();

    if (((u16)(((REG_KEYINPUT | HW_BUTTON_XY_BUF) ^ PAD_KEY_MASK) & PAD_KEY_MASK)) == PAD_BOOT_RESET) {
        ((u32 *)&g_CurrentSceneId)[1] = 1;
    }

    func_0201e528();
    func_0201e4d0(&rtcBuf);
    Snd_InitSystem();
    Scene_InitFirst();
    Scene_MainLoop();
    func_02002a34();
}

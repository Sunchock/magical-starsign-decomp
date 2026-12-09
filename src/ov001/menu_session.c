#include "types.h"

extern void Menu_UpdateSubBg0Text(void);
extern void Menu_UpdateMainBg0Text(void);
extern void Menu_DispatchSubScreenState(void);
extern void Menu_DispatchMainScreenState(void);
extern void Menu_UpdateMainAltText(void);
extern void Menu_UpdateMainBg1AltText(void);
extern void MenuText_FlushSub(void);
extern void MenuText_FlushMain(void);
extern void Menu_FlushBothTextOam(void);
extern void MenuGfx_TeardownIrqs(void);
extern void MenuGfx_EnableVBlankIrq(void);
extern void Menu_UpdateExitAudio(void);
extern void Menu_FadeInSession(void);
extern void Menu_RunMainLoop(void);
extern void Menu_FadeOutSession(void);
extern void MenuGfx_DisableVBlankIrq(void);
extern void func_020029fc(void);
extern void func_020029d4(void);

void Menu_RunSession(void) {
    Menu_UpdateSubBg0Text();
    Menu_UpdateMainBg0Text();
    Menu_DispatchSubScreenState();
    Menu_DispatchMainScreenState();
    Menu_UpdateMainAltText();
    Menu_UpdateMainBg1AltText();
    MenuText_FlushSub();
    MenuText_FlushMain();
    Menu_FlushBothTextOam();
    MenuGfx_TeardownIrqs();
    MenuGfx_EnableVBlankIrq();
    Menu_UpdateExitAudio();
    Menu_FadeInSession();
    Menu_RunMainLoop();
    Menu_FadeOutSession();
    MenuGfx_DisableVBlankIrq();
    func_020029fc();
    func_020029d4();
}

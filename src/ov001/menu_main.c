#include "save.h"

extern u16 data_02072f00;

extern void Heap_Init(void);
extern void func_0200340c(void);
extern void func_02003364(void);
extern void MenuGfx_InitIrqs(void);
extern void Menu_OpenArchives(void);
extern void MenuObj_OpenArchives(void);
extern void MenuMsg_LoadArchive(void);
extern s32 Save_InitOrLoadSharedBlock(void);
extern void Menu_InitAllSubsystems(void);
extern void Menu_StartMainMenuSession(void);
extern void Menu_StartAmigoSession(void);
extern void Menu_StartShopSession(void);
extern void Menu_StartSaveMenuSession(void);
extern void Menu_SyncBattleFormation(void);
extern void Party_ApplyComputedMaxHpMp(void);

void func_ov001_02197e4c(void) {
    Heap_Init();
    func_0200340c();
    func_02003364();
    MenuGfx_InitIrqs();
    Menu_OpenArchives();
    MenuObj_OpenArchives();
    MenuMsg_LoadArchive();

    if (data_02072f00 == 1) {
        if (Save_InitOrLoadSharedBlock() == 0) {
            data_02072f00 = 0xB;
        } else if (data_0207326c.flags.bits.sharedDirty) {
            data_02072f00 = 0xA;
        }
    }

    Menu_InitAllSubsystems();

    switch (data_02072f00) {
    case 0:
        Menu_StartMainMenuSession();
        break;
    case 1:
        Menu_StartAmigoSession();
        break;
    case 2:
        Menu_StartShopSession();
        break;
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        Menu_StartSaveMenuSession();
        break;
    }

    switch (data_02072f00) {
    case 0:
        Menu_SyncBattleFormation();
        Party_ApplyComputedMaxHpMp();
        break;
    case 2:
        Party_ApplyComputedMaxHpMp();
        break;
    }
}

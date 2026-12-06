#include "save.h"

extern u16 data_02072f00;

extern void Heap_Init(void);
extern void func_0200340c(void);
extern void func_02003364(void);
extern void func_ov001_021980b8(void);
extern void func_ov001_021c1b70(void);
extern void func_ov001_021bdbcc(void);
extern void MenuMsg_LoadArchive(void);
extern s32 Save_InitOrLoadSharedBlock(void);
extern void Menu_InitAllSubsystems(void);
extern void func_ov001_02197e24(void);
extern void func_ov001_02197dfc(void);
extern void func_ov001_02197dd4(void);
extern void func_ov001_02197cac(void);
extern void Menu_SyncBattleFormation(void);
extern void Party_ApplyComputedMaxHpMp(void);

void func_ov001_02197e4c(void) {
    Heap_Init();
    func_0200340c();
    func_02003364();
    func_ov001_021980b8();
    func_ov001_021c1b70();
    func_ov001_021bdbcc();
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
        func_ov001_02197e24();
        break;
    case 1:
        func_ov001_02197dfc();
        break;
    case 2:
        func_ov001_02197dd4();
        break;
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        func_ov001_02197cac();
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

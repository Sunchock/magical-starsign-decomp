#include "menu.h"
#include "save.h"

typedef struct MenuSessionLaunchCtx {
    u16 mode;           /* +0x00 */
    u16 saveSlot;       /* +0x02 */
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 rest : 30;
    } flags4;           /* +0x04 */
} MenuSessionLaunchCtx;

extern u16 data_02072f00[];
extern MenuSessionLaunchCtx data_0218e0c8;

extern void StoryFlag_Set(s32 flagId, s32 value);
extern void Menu_RunSession(void);
extern void Menu_EnterRootStateThunk(void);
extern void Menu_EnterState17(void);
extern void Menu_EnterState19(void);
extern void Menu_EnterState22(void);
extern void Menu_EnterState23(void);
extern void Menu_EnterState24(void);
extern void Menu_EnterState25(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_StartMainMenuSession(void) {
    data_0218e0c8.mode = 0;
    Menu_EnterRootStateThunk();
    Menu_RunSession();
}

void Menu_StartAmigoSession(void) {
    data_0218e0c8.mode = 1;
    Menu_EnterState17();
    Menu_RunSession();
}

void Menu_StartShopSession(void) {
    data_0218e0c8.mode = 2;
    Menu_EnterState19();
    Menu_RunSession();
}

void Menu_StartSaveMenuSession(void) {
    data_0218e0c8.mode = 3;
    switch (data_02072f00[0]) {
    case 3:
    case 4:
    case 5:
        Menu_EnterState23();
        break;
    case 7:
        data_0218e0c8.flags4.bit1 = 1;
        data_0218e0c8.saveSlot = g_SaveSlotHeaders.lastUsedSlot;
        StoryFlag_Set(0x69, 0);
        StoryFlag_Set(0x6A, 0);
        StoryFlag_Set(0x6B, 0);
        StoryFlag_Set(0x6C, 0);
        StoryFlag_Set(0x6D, 0);
        StoryFlag_Set(0x6E, 0);
        StoryFlag_Set(0x6F, 0);
        StoryFlag_Set(0x70, 0);
        StoryFlag_Set(0x71, 0);
        StoryFlag_Set(0x72, 0);
        StoryFlag_Set(0x73, 0);
        Menu_EnterState22();
        break;
    case 8:
        Menu_EnterState24();
        break;
    case 9:
    case 10:
    case 11:
        Menu_EnterState25();
        break;
    }
    Menu_RunSession();
}

#include "character.h"
#include "game_state.h"
#include "save.h"

typedef struct LobbyState {
    u8 unk_00[0x78];
    u16 exitCode;
} LobbyState;

typedef struct AmigoState {
    u8 unk_00[0x88];
    u16 unk_88;
} AmigoState;

typedef struct FieldExitInfo {
    u16 reason;
    u16 subCode;
} FieldExitInfo;

#ifdef __cplusplus
extern "C" {
#endif
extern u16 data_02072ec0;
extern u16 data_02072ec4;
extern u16 data_02072ecc;
extern u16 data_02072ed0;
extern u16 data_02072ed8;
extern u16 data_02072edc;
extern u16 data_02072ee4;
extern u16 data_02072f00;
extern LobbyState data_02072f58;
extern AmigoState g_AmigoState;
extern Character data_02073278[MAX_CHARACTERS];
extern GameState data_02074268;

extern void GameState_RestoreFieldSnapshot(void);
extern void Irq_DisableVBlankAndDisp(void);
extern void GameState_LoadFirmwareLanguage(void);
extern void Amigo_SyncSelfRecord(void);
extern void Amigo_InitSelfRecord(void);
extern void Amigo_GenerateProfileId(u32 mapId);
extern void func_02002a34(void);
extern void Arena_InitMainHeap(void);
extern void Overlay_LoadMainSlot(s32 overlayId);
extern void func_02006004(s32 arg);
extern void Snd_ReloadBank(s32 arg);
extern void func_020065e0(void);
extern void func_02017e8c(s32 arg);

extern void Field_Main(void);
extern void func_ov001_02197e4c(void);
extern void SaveHeader_SyncActiveSlotFlag(u32 bit);
extern void Battle_Main(void);
extern void func_ov003_021965e0(void);
extern void func_ov004_021964c0(void);
extern void func_ov005_021972dc(void);
extern void func_ov006_02196d14(void);
extern void func_ov007_02196c00(void);
extern void func_ov008_02196610(void);
extern void func_ov009_021966f4(void);
#ifdef __cplusplus
}
#endif

void Scene_RunAmigo(void);
void Scene_RunCharMake(void);
void Scene_RunDemo(void);
void Scene_RunWireless(void);
void Scene_RunLobby(void);
void Scene_RunMovie(void);
void Scene_RunTitle(void);
void Scene_RunMenu(void);
void Scene_RunBattle(void);
void Scene_RunField(void);
void Scene_MainLoop(void);

void Scene_MainLoop(void) {
    while (1) {
        switch ((u16)g_CurrentSceneId) {
        case SCENE_INIT:
            NewGame_Init();
            if (g_GameMode == 6) {
                StoryFlag_Set(0x449, 1);
                NewGame_RandomizeHero();
            }
            Scene_RunField();
            if (g_GameMode != 6) {
                Scene_RunCharMake();
            }
            Amigo_GenerateProfileId(g_InitialMapId);
            Amigo_InitSelfRecord();
            g_CurrentSceneId = SCENE_FIELD_1;
            g_SceneSubState = 0;
            break;
        case SCENE_FIELD_1:
        case SCENE_FIELD_2:
        case SCENE_FIELD_3:
        case SCENE_FIELD_4:
        case SCENE_FIELD_5:
        case SCENE_FIELD_6:
        case SCENE_FIELD_7:
            Scene_RunField();
            break;
        case SCENE_BATTLE:
            Scene_RunBattle();
            break;
        case SCENE_MENU:
            Scene_RunMenu();
            break;
        case SCENE_TITLE:
            Scene_RunTitle();
            break;
        case SCENE_MOVIE:
            Scene_RunMovie();
            break;
        case SCENE_LOBBY:
            Scene_RunLobby();
            break;
        case SCENE_WIRELESS:
            Scene_RunWireless();
            break;
        case SCENE_DEMO:
            Scene_RunDemo();
            break;
        case SCENE_NONE_15:
            break;
        case SCENE_AMIGO:
            Scene_RunAmigo();
            break;
        }
        Irq_DisableVBlankAndDisp();
    }
}

void Scene_RunField(void) {
    Overlay_LoadMainSlot(0);
    Overlay_LoadMainSlot(11);
    Field_Main();

    switch (((FieldExitInfo *)&g_FieldExitReason)->reason) {
    case 0:
        break;
    case 1:
        g_CurrentSceneId = SCENE_BATTLE;
        break;
    case 2:
        g_CurrentSceneId = SCENE_MENU;
        break;
    case 3:
        g_CurrentSceneId = SCENE_MOVIE;
        break;
    case 4:
        if (((FieldExitInfo *)&g_FieldExitReason)->subCode == 0) {
            g_CurrentSceneId = SCENE_TITLE;
        } else {
            func_02002a34();
        }
        break;
    case 5:
        g_CurrentSceneId = SCENE_DEMO;
        if ((u16)g_DemoRequest[0] == 0) {
            Overlay_LoadMainSlot(1);
            SaveHeader_SyncActiveSlotFlag(1);
        }
        break;
    case 6:
        g_CurrentSceneId = SCENE_AMIGO;
        g_AmigoState.unk_88 = 0;
        break;
    }

    if ((u16)g_CurrentSceneId == SCENE_MENU) {
        func_020065e0();
    }
}

void Scene_RunBattle(void) {
    if ((u16)g_Encounter.mode == 2) {
        g_CurrentSceneId = SCENE_FIELD_3;
        g_SceneSubState = 2;
        return;
    }

    Snd_ReloadBank(1);
    func_02006004(0);
    Overlay_LoadMainSlot(2);
    Battle_Main();

    switch ((u16)g_BattleResult) {
    case 0:
    case 2:
        g_CurrentSceneId = SCENE_FIELD_3;
        g_SceneSubState = 2;
        break;
    case 1:
        if (StoryFlag_Get(0x69) != 0) {
            g_CurrentSceneId = SCENE_FIELD_3;
            g_SceneSubState = 2;
        } else {
            g_DemoRequest[0] = 1;
            g_CurrentSceneId = SCENE_DEMO;
            g_DemoRequest[1] = 1;
        }
        break;
    }

    if ((u16)g_CurrentSceneId == SCENE_FIELD_3) {
        func_020065e0();
    }

    func_02017e8c(0);
    Arena_InitMainHeap();
    Snd_ReloadBank(0);
}

void Scene_RunMenu(void) {
    switch (data_02072f00) {
    case 7:
        Mem_Copy(&data_02074268, &g_GameState, sizeof(GameState));
        Mem_Copy(data_02073278, g_Characters, sizeof(g_Characters));
        break;
    case 6:
        GameState_RestoreFieldSnapshot();
        data_02072f00 = 7;
        break;
    }

    Overlay_LoadMainSlot(1);
    Overlay_LoadMainSlot(10);
    func_ov001_02197e4c();

    switch (data_02072f00) {
    case 4:
    case 5:
        Mem_Copy(&g_GameState, &data_02074268, sizeof(GameState));
        Mem_Copy(g_Characters, data_02073278, sizeof(g_Characters));
        break;
    }

    switch (data_02072ec0) {
    case 0:
        g_CurrentSceneId = SCENE_FIELD_4;
        g_SceneSubState = 3;
        break;
    case 1:
        g_CurrentSceneId = SCENE_FIELD_4;
        g_SceneSubState = 4;
        break;
    case 5:
        if (data_02072f00 == 7) {
            func_02002a34();
        }
        g_CurrentSceneId = SCENE_TITLE;
        data_02072ecc = 1;
        break;
    case 2:
        g_CurrentSceneId = SCENE_FIELD_2;
        g_SceneSubState = 1;
        break;
    case 3:
        g_CurrentSceneId = SCENE_LOBBY;
        data_02072ed8 = 0;
        break;
    case 4:
        g_CurrentSceneId = SCENE_WIRELESS;
        data_02072ee4 = 0;
        break;
    }

    switch ((u16)g_CurrentSceneId) {
    case SCENE_FIELD_4:
        func_020065e0();
        break;
    case SCENE_FIELD_2:
    case SCENE_LOBBY:
    case SCENE_WIRELESS:
        Amigo_SyncSelfRecord();
        GameState_LoadFirmwareLanguage();
        break;
    }
}

void Scene_RunTitle(void) {
    Overlay_LoadMainSlot(3);
    func_ov003_021965e0();

    switch ((u16)g_GameMode) {
    case 0:
        g_CurrentSceneId = SCENE_INIT;
        g_SceneSubState = 7;
        break;
    case 1:
        g_CurrentSceneId = SCENE_MENU;
        data_02072f00 = 3;
        break;
    case 2:
        g_CurrentSceneId = SCENE_MENU;
        data_02072f00 = 5;
        break;
    case 3:
        g_CurrentSceneId = SCENE_MENU;
        data_02072f00 = 4;
        break;
    case 4:
        g_CurrentSceneId = SCENE_MENU;
        data_02072f00 = 1;
        break;
    case 5:
        g_CurrentSceneId = SCENE_MENU;
        data_02072f00 = 8;
        break;
    }
}

void Scene_RunMovie(void) {
    Overlay_LoadMainSlot(4);
    func_ov004_021964c0();

    if (data_02072ec4 == 0) {
        g_CurrentSceneId = SCENE_FIELD_5;
        g_SceneSubState = 5;
    }
}

void Scene_RunLobby(void) {
    Overlay_LoadMainSlot(5);
    func_ov005_021972dc();

    switch (data_02072f58.exitCode) {
    case 0:
        g_CurrentSceneId = SCENE_FIELD_6;
        g_SceneSubState = 6;
        break;
    case 1:
        func_02002a34();
        break;
    }

    if ((u16)g_CurrentSceneId == SCENE_FIELD_6) {
        func_020065e0();
    }
}

void Scene_RunWireless(void) {
    Overlay_LoadMainSlot(6);
    func_ov006_02196d14();

    switch (data_02072edc) {
    case 0:
        g_CurrentSceneId = SCENE_MENU;
        data_02072f00 = 7;
        break;
    case 1:
        func_02002a34();
        break;
    }
}

void Scene_RunDemo(void) {
    Overlay_LoadMainSlot(7);
    func_ov007_02196c00();

    if (data_02072ed0 == 0) {
        g_CurrentSceneId = SCENE_TITLE;
        data_02072ecc = 0;
    }
}

void Scene_RunCharMake(void) {
    Overlay_LoadMainSlot(8);
    Overlay_LoadMainSlot(12);
    func_ov008_02196610();

    g_CurrentSceneId = SCENE_FIELD_7;
    g_SceneSubState = 3;
    func_02017e8c(0);
    Arena_InitMainHeap();
}

void Scene_RunAmigo(void) {
    Overlay_LoadMainSlot(9);
    Overlay_LoadMainSlot(12);
    func_ov009_021966f4();

    g_AmigoState.unk_88 = 0;
    g_CurrentSceneId = SCENE_MENU;
    data_02072f00 = 6;
}

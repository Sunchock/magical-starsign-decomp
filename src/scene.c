#include "game_state.h"

typedef struct LobbyState {
    u8 unk_00[0x78];
    u16 exitCode;
} LobbyState;

typedef struct AmigoState {
    u8 unk_00[0x88];
    u16 unk_88;
} AmigoState;

#ifdef __cplusplus
extern "C" {
#endif
extern u16 data_02072ec4;
extern u16 data_02072ecc;
extern u16 data_02072ed0;
extern u16 data_02072edc;
extern u16 data_02072f00;
extern LobbyState data_02072f58;
extern AmigoState g_AmigoState;

extern void Overlay_LoadMainSlot(s32 overlayId);
extern void func_02002a34(void);
extern void func_020054f0(void);
extern void func_020065e0(void);
extern void func_02017e8c(s32 arg);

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
    func_020054f0();
}

void Scene_RunAmigo(void) {
    Overlay_LoadMainSlot(9);
    Overlay_LoadMainSlot(12);
    func_ov009_021966f4();

    g_AmigoState.unk_88 = 0;
    g_CurrentSceneId = SCENE_MENU;
    data_02072f00 = 6;
}

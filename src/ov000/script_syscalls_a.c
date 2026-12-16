#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

extern u8 g_FieldMainPalBackup[];
extern u8 g_FieldSubPalBackup[];
extern u16 g_FieldHdmaWork[];
extern u8 data_ov000_02200428[];
extern u8 g_FieldMainPalWork[];
extern u8 data_ov000_02204f44[];
extern u8 g_FieldSubPalWork[];
extern u16 g_FieldPadState[];

extern void Mem_Copy(const void *src, void *dst, s32 size);
extern void func_020028f0(void *screen);
extern void func_02002928(void *screen);
extern u16 Anim_RandU16(void);
extern s32 HW_DivMod(s32 num, s32 den);

extern void Field_WarpTransition(s32 arg0);
extern void func_ov000_021b3fa0(void);
extern void func_ov000_021b41d4(void);
extern FieldMapEntry *func_ov000_021b5bbc(u16 mapId);
extern void func_ov000_021b5da0(u16 warpId, FieldWarpEntry *dst);
extern void Field_ApplyLightDarkTransition(void);
extern u16 func_ov000_021b8588(u16 index);
extern void Field_PrepareMainWarp(u16 mapId, u16 arg1, u16 posX, u16 posY, u16 dir, u16 arg5, u16 arg6);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern void func_ov000_021bbec0(s32 *args, s32 index, s32 val);
extern void func_ov000_021ccca0(void);
extern void func_ov000_021ccd20(void);
extern u16 func_ov000_021e7f78(void *actor);
extern void *func_ov000_021e8194(s32 index);

s32 func_ov000_021bd018(s32 *args);
s32 ScriptSys_GetSceneMode(void);
s32 ScriptSys_GetFadeParams(s32 *args);
s32 ScriptSys_GetMapBytecodeOffset(void);
s32 func_ov000_021bced0(void);
s32 ScriptSys_RandRange(s32 *args);
s32 func_ov000_021bce70(s32 *args);
s32 func_ov000_021bcd78(s32 *args);
s32 func_ov000_021bcca8(s32 *args);
s32 ScriptSys_WarpToCoords(s32 *args);
s32 ScriptSys_WarpById(s32 *args);

/* Reverse emission order for mwccarm 1.2/sp4 */

s32 func_ov000_021bd018(s32 *args) {
    g_FieldGfxState.flags_04.bits.bit0 = (func_ov000_021bbe8c(args, 2) == 0);
    g_FieldGfxState.flags_04.bits.bit2 = func_ov000_021bbe8c(args, 1);
    g_FieldGfxState.flags_04.bits.bit3 = func_ov000_021bbe8c(args, 0);
    return 0;
}

s32 ScriptSys_GetSceneMode(void) {
    if (g_FieldState.flags_CB0.bits.bit31) {
        func_ov000_021bbe98(3);
    } else {
        switch (g_SceneSubState) {
        case 0:
        case 1:
            func_ov000_021bbe98(0);
            break;
        case 2:
            func_ov000_021bbe98(1);
            break;
        case 3:
        case 4:
            func_ov000_021bbe98(2);
            break;
        case 5:
            func_ov000_021bbe98(4);
            break;
        case 6:
            func_ov000_021bbe98(5);
            break;
        }
    }

    return 0;
}

s32 ScriptSys_GetFadeParams(s32 *args) {
    func_ov000_021bbec0(args, 3, g_FieldFadeState.unk_0E);
    func_ov000_021bbec0(args, 2, g_FieldFadeState.unk_10);
    func_ov000_021bbec0(args, 1, g_FieldFadeState.unk_12);
    func_ov000_021bbec0(args, 0, g_FieldFadeState.unk_14);
    return 0;
}

s32 ScriptSys_GetMapBytecodeOffset(void) {
    func_ov000_021bbe98(*(u16 *)&g_FieldScriptArchiveState.mapBytecodeOffset);
    return 0;
}

s32 func_ov000_021bced0(void) {
    func_ov000_021bbe98(g_FieldPadState[1]);
    return 0;
}

s32 ScriptSys_RandRange(s32 *args) {
    s32 max = func_ov000_021bbe8c(args, 0);
    func_ov000_021bbe98((u16)HW_DivMod(Anim_RandU16(), max));
    return 0;
}

s32 func_ov000_021bce70(s32 *args) {
    func_ov000_021bbe8c(args, 0);
    g_FieldGfxState.flags_00.raw |= 0x10;
    return 0;
}

s32 func_ov000_021bcd78(s32 *args) {
    u16 savedMode;

    if (g_FieldTransitionState.unk_F0 == 1) {
        return 0;
    }
    Mem_Copy(g_FieldMainPalBackup, g_FieldMainPalWork, 0x400);
    Mem_Copy(g_FieldSubPalBackup, g_FieldSubPalWork, 0x400);
    savedMode = g_FieldGfxState.flags_00.bits.mode;
    g_FieldGfxState.flags_00.bits.mode = 3;
    g_FieldFadeState.flags_1A.raw |= 8;
    g_FieldHdmaWork[0x1C] = 0;
    g_FieldHdmaWork[0x1E] = 0;
    g_FieldHdmaWork[0x1D] = 0;
    g_FieldHdmaWork[0] = *(u16 *)&g_FieldCtrlState.unk_EC;
    g_FieldHdmaWork[1] = *(u16 *)&g_FieldCtrlState.unk_EE;
    g_FieldHdmaWork[2] = *(u16 *)&g_FieldCtrlState.unk_F0;
    g_FieldTransitionState.unk_F8 = func_ov000_021bbe8c(args, 0);
    func_ov000_021b41d4();
    g_FieldGfxState.flags_00.bits.mode = savedMode;
    return 0;
}

s32 func_ov000_021bcca8(s32 *args) {
    u16 savedMode;

    if (g_FieldTransitionState.unk_F2 == 1) {
        return 0;
    }
    Mem_Copy(g_FieldMainPalWork, g_FieldMainPalBackup, 0x400);
    Mem_Copy(g_FieldSubPalWork, g_FieldSubPalBackup, 0x400);
    savedMode = g_FieldGfxState.flags_00.bits.mode;
    g_FieldGfxState.flags_00.bits.mode = 4;
    g_FieldFadeState.flags_1A.raw |= 8;
    g_FieldTransitionState.unk_F8 = func_ov000_021bbe8c(args, 0);
    func_ov000_021b3fa0();
    g_FieldGfxState.flags_00.bits.mode = savedMode;
    return 0;
}

s32 ScriptSys_WarpToCoords(s32 *args) {
    u16 mapId;
    u16 arg1;
    s32 dir;
    s16 posX;
    s16 posY;
    BOOL flagB;
    u16 arg5;
    u16 storyFlag;
    BOOL flagA;

    mapId = func_ov000_021bbe8c(args, 3);
    posX = func_ov000_021bbe8c(args, 2);
    posY = func_ov000_021bbe8c(args, 1);
    dir = func_ov000_021bbe8c(args, 0);
    arg1 = func_ov000_021b8588(func_ov000_021b5bbc(mapId)->unk_24_25);

    if (dir == -1) {
        dir = func_ov000_021e7f78(func_ov000_021e8194(0));
    }

    if (mapId > 0x320) {
        return 0;
    }

    flagB = FALSE;
    if (g_FieldMapState.mapId == 0x1F && g_FieldTransitionState.unk_F2 == 7) {
        flagB = TRUE;
    }
    if (mapId == 0x1F && g_FieldTransitionState.unk_F2 == 3) {
        flagB = TRUE;
    }

    arg5 = g_FieldTransitionState.unk_F0;
    if (arg5 != 2) {
        arg5 = 0;
    }

    Field_PrepareMainWarp(mapId, arg1, (s16)(posX + 8), posY, dir, arg5, 0);
    storyFlag = StoryFlag_Get(0x46C);
    g_FieldState.flags_CB0.raw |= 2;
    Field_ApplyLightDarkTransition();
    flagA = FALSE;
    if (g_FieldMapState.mapId == 0x1F && g_FieldWorkState.flags_910.bits.bit0 && storyFlag != 0) {
        flagA = TRUE;
    }

    Field_WarpTransition(0);
    func_ov000_021ccd20();
    if (!flagA) {
        func_ov000_021ccca0();
    }
    if (flagB) {
        func_02002928(data_ov000_02200428);
        func_020028f0(data_ov000_02204f44);
    }
    return 1;
}

s32 ScriptSys_WarpById(s32 *args) {
    FieldWarpEntry entry;
    u16 warpId;
    u16 arg5;
    u16 posX;
    u16 posY;

    warpId = func_ov000_021bbe8c(args, 0);
    func_ov000_021b5da0(warpId, &entry);

    posX = entry.x * 16 + ((entry.bits.xOff + 1) * 16 >> 1);
    posY = entry.y * 16 + 8 + ((entry.bits.yOff + 1) * 16 >> 1);

    arg5 = g_FieldTransitionState.unk_F0;
    if (arg5 != 2) {
        arg5 = entry.bits.arg5;
    }

    Field_PrepareMainWarp(entry.mapId, entry.bits.arg1, posX, posY, entry.bits.dir, arg5, entry.bits.arg6);
    g_FieldFadeState.unk_10 = warpId;
    g_FieldState.flags_CB0.raw |= 2;
    Field_ApplyLightDarkTransition();
    Field_WarpTransition(0);
    func_ov000_021ccd20();
    func_ov000_021ccca0();
    return 1;
}

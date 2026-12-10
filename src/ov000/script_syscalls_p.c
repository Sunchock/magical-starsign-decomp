/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000Unk217F760 {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u16 mapId;
} Ov000Unk217F760;

extern u16 g_Inventory[];
extern Ov000Unk217F760 data_0217f760;

extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern void func_ov000_021dada8(u16 itemId, s32 delta);
extern void func_ov000_021dadec(s32 delta);

s32 ScriptSys_SetAuxFlagB(s32 *args);
s32 ScriptSys_SetAuxFlagC(s32 *args);
s32 ScriptSys_GetStoryFlag(s32 *args);
s32 ScriptSys_GetEventVar(s32 *args);
s32 ScriptSys_GetAuxFlagB(s32 *args);
s32 ScriptSys_GetAuxFlagC(s32 *args);
s32 ScriptSys_SetSavedMapId(s32 *args);
s32 ScriptSys_GetCurrentMapId(s32 *args);
s32 ScriptSys_AddMoney(s32 *args);
s32 ScriptSys_GetMoney(s32 *args);
s32 ScriptSys_AddItem(s32 *args);
s32 ScriptSys_GetItemCount(s32 *args);

s32 ScriptSys_SetAuxFlagB(s32 *args) {
    u16 index = func_ov000_021bbe8c(args, 1);
    u16 value = func_ov000_021bbe8c(args, 0) & 0xFF;

    if (index < 0x40) {
        AuxFlagB_SetByte(index, value);
    }
    return 0;
}

s32 ScriptSys_SetAuxFlagC(s32 *args) {
    u16 index = func_ov000_021bbe8c(args, 1);
    u16 value = func_ov000_021bbe8c(args, 0);

    if (index < 0x20) {
        AuxFlagC_SetU16(index, value);
    }
    return 0;
}

s32 ScriptSys_GetStoryFlag(s32 *args) {
    u16 flagId = func_ov000_021bbe8c(args, 0);

    if (flagId < 0x800) {
        func_ov000_021bbe98(StoryFlag_Get(flagId));
    }
    return 0;
}

s32 ScriptSys_GetEventVar(s32 *args) {
    u16 varId = func_ov000_021bbe8c(args, 0);

    if (varId < 0x80) {
        func_ov000_021bbe98(EventVar_GetNibble(varId));
    }
    return 0;
}

s32 ScriptSys_GetAuxFlagB(s32 *args) {
    u16 index = func_ov000_021bbe8c(args, 0);

    if (index < 0x40) {
        func_ov000_021bbe98(AuxFlagB_GetByte(index));
    }
    return 0;
}

s32 ScriptSys_GetAuxFlagC(s32 *args) {
    u16 index = func_ov000_021bbe8c(args, 0);

    if (index < 0x20) {
        func_ov000_021bbe98(AuxFlagC_GetU16(index));
    }
    return 0;
}

s32 ScriptSys_SetSavedMapId(s32 *args) {
    u16 mapId = func_ov000_021bbe8c(args, 0);

    if (mapId < 800 && g_SceneSubState == 7) {
        g_GameState.currentMapId = mapId;
    }
    return 0;
}

s32 ScriptSys_GetCurrentMapId(s32 *args) {
    (void)args;
    func_ov000_021bbe98(data_0217f760.mapId);
    return 0;
}

s32 ScriptSys_AddMoney(s32 *args) {
    func_ov000_021dadec(func_ov000_021bbe8c(args, 0));
    return 0;
}

s32 ScriptSys_GetMoney(s32 *args) {
    (void)args;
    func_ov000_021bbe98(g_GameState.money);
    return 0;
}

s32 ScriptSys_AddItem(s32 *args) {
    u16 itemId = func_ov000_021bbe8c(args, 1);
    s16 delta = func_ov000_021bbe8c(args, 0);

    func_ov000_021dada8(itemId, delta);
    return 0;
}

s32 ScriptSys_GetItemCount(s32 *args) {
    u16 itemId = func_ov000_021bbe8c(args, 0);
    u16 count = g_Inventory[itemId];

    if (count >= 99) {
        count = 99;
    }
    func_ov000_021bbe98(count);
    return 0;
}

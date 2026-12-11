#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef union Ov000GfxState {
    u32 raw;
    struct {
        u32 mode : 4;
        u32 unk_4 : 25;
        u32 bit29 : 1;
        u32 unk_30 : 2;
    } bits;
} Ov000GfxState;

typedef struct Ov000FieldFlagsBit0 {
    u32 bit0 : 1;
    u32 rest : 31;
} Ov000FieldFlagsBit0;

typedef struct Ov000ActorSub {
    /* 0x00 */ u8 unk_00[0x04];
    /* 0x04 */ s16 unk_04;
} Ov000ActorSub;

typedef struct Ov000Actor {
    /* 0x00 */ u8 unk_00[0x54];
    /* 0x54 */ Ov000ActorSub *unk_54;
    /* 0x58 */ u8 unk_58[0x16];
    /* 0x6E */ u16 unk_6E;
} Ov000Actor;

typedef struct Ov000MapTileAttr {
    u16 unk_0 : 2;
    u16 areaIdx : 2;
    u16 rest : 12;
} Ov000MapTileAttr;

extern Ov000GfxState data_02153660;
extern u16 data_02072ef0[];
extern u16 data_02072f00[];

extern void func_02002a34(void);
extern s16 func_02005f48(s32 ch);
extern u16 func_02005f98(s32 ch);
extern void func_02006004(s32 ch);

extern void Field_RequestExit(s32 arg0);
extern Ov000MapTileAttr *Map_GetTriggerTilePtr(s32 tileX, s32 tileY);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern void func_ov000_021cc490(void);
extern void func_ov000_021cc870(u32 ch, s32 arg1, s32 pan, u32 frames);
extern void func_ov000_021cdf90(s32 encId, s16 arg1);
extern void func_ov000_021e7fcc(void *actor, s16 *outPos);
extern Ov000Actor *func_ov000_021e80b4(s32 index);
extern void *func_ov000_021e8194(s32 index);

s32 ScriptSys_GetSndVolume(s32 *args);
s32 ScriptSys_GetSndTrackId(s32 *args);
s32 ScriptSys_StopSndChannel(s32 *args);
s32 ScriptSys_StopSndChannelDefault4(s32 *args);
s32 ScriptSys_SetSndPan(s32 *args);
s32 ScriptSys_SetDefaultTableByte(s32 *args);
s32 ScriptSys_GetDefaultTableByteDirect(s32 *args);
s32 func_ov000_021bd368(s32 *args);
s32 ScriptSys_GetDefaultTableByte(s32 *args);
s32 ScriptSys_StartBattle(s32 *args);
s32 ScriptSys_GetBattleResult(void);
s32 func_ov000_021bd1c8(s32 *args);
s32 ScriptSys_OpenShop(s32 *args);
s32 ScriptSys_StartSubScene(s32 *args);
s32 func_ov000_021bd0b8(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

s32 ScriptSys_GetSndVolume(s32 *args) {
    u16 ch = func_ov000_021bbe8c(args, 0);
    func_ov000_021bbe98(func_02005f98(ch));
    return 0;
}

s32 ScriptSys_GetSndTrackId(s32 *args) {
    u16 ch = func_ov000_021bbe8c(args, 0);
    s32 val = func_02005f48(ch);
    if (val != -1) {
        func_ov000_021bbe98(val);
    } else {
        func_ov000_021bbe98(0);
    }
    return 0;
}

s32 ScriptSys_StopSndChannel(s32 *args) {
    s16 ch = func_ov000_021bbe8c(args, 0);
    if (ch == -1) {
        func_02006004(0);
    } else {
        func_02006004((u16)ch);
    }
    return 0;
}

s32 ScriptSys_StopSndChannelDefault4(s32 *args) {
    s16 ch = func_ov000_021bbe8c(args, 0);
    if (ch == -1) {
        func_02006004(4);
    } else {
        func_02006004((u16)ch);
    }
    return 0;
}

s32 ScriptSys_SetSndPan(s32 *args) {
    u16 ch = func_ov000_021bbe8c(args, 3);
    s16 arg1 = func_ov000_021bbe8c(args, 2);
    s16 pan = func_ov000_021bbe8c(args, 1);
    u16 frames = func_ov000_021bbe8c(args, 0);
    func_ov000_021cc870(ch, arg1, pan, frames);
    return 0;
}

s32 ScriptSys_SetDefaultTableByte(s32 *args) {
    u16 idx = func_ov000_021bbe8c(args, 1);
    u8 val = func_ov000_021bbe8c(args, 0);
    if (idx < 800) {
        g_GameState.defaultStateTable[idx] = val;
    }
    return 0;
}

s32 ScriptSys_GetDefaultTableByteDirect(s32 *args) {
    u16 idx = func_ov000_021bbe8c(args, 0);
    if (idx < 800) {
        func_ov000_021bbe98(g_GameState.defaultStateTable[idx]);
    }
    return 0;
}

s32 func_ov000_021bd368(s32 *args) {
    u16 val = func_ov000_021bbe8c(args, 0);
    if (val == 1) {
        ((Ov000FieldFlagsBit0 *)&data_02181660.flags_CB4)->bit0 = 0;
    } else if (val == 0) {
        ((Ov000FieldFlagsBit0 *)&data_02181660.flags_CB4)->bit0 = 1;
    }
    return 0;
}

s32 ScriptSys_GetDefaultTableByte(s32 *args) {
    u16 idx = func_ov000_021bbe8c(args, 0);
    if (idx < 800) {
        func_ov000_021bbe98(GameState_GetDefaultTableByte(idx));
    }
    return 0;
}

s32 ScriptSys_StartBattle(s32 *args) {
    s16 encId;
    u16 arg0;
    s16 pos[2];
    Ov000Actor *actor;

    encId = func_ov000_021bbe8c(args, 1);
    arg0 = func_ov000_021bbe8c(args, 0);
    if (data_02153660.bits.bit29) {
        encId = 0x39;
        actor = func_ov000_021e80b4(-1);
        if (actor != NULL && actor->unk_54 != NULL) {
            encId = actor->unk_54->unk_04;
        }
    } else if (encId == -1) {
        func_ov000_021e7fcc(func_ov000_021e8194(0), pos);
        pos[1]--;
        g_Encounter.areaIdx = Map_GetTriggerTilePtr(pos[0] >> 4, pos[1] >> 4)->areaIdx;
    }
    func_ov000_021cdf90(encId, arg0);
    Field_RequestExit(1);
    data_02181660.flags_CB0 |= 2;
    return 1;
}

s32 ScriptSys_GetBattleResult(void) {
    func_ov000_021bbe98(g_BattleResult);
    return 0;
}

s32 func_ov000_021bd1c8(s32 *args) {
    u16 val = func_ov000_021bbe8c(args, 0);
    if (val == 1) {
        *(u16 *)&data_02182060.unk_90[8] &= ~0x80;
    } else if (val == 0) {
        *(u16 *)&data_02182060.unk_90[8] |= 0x80;
    }
    return 0;
}

s32 ScriptSys_OpenShop(s32 *args) {
    s16 npcId;
    Ov000Actor *actor;

    func_ov000_021cc490();
    npcId = func_ov000_021bbe8c(args, 0);
    if (npcId == -1) {
        actor = func_ov000_021e80b4(-1);
        if (actor != NULL) {
            data_02072f00[2] = actor->unk_6E;
        } else {
            data_02072f00[2] = 0;
        }
    } else {
        data_02072f00[2] = npcId;
    }
    data_02072f00[0] = 2;
    data_02072f00[1] = func_ov000_021bbe8c(args, 1);
    data_02153660.bits.mode = 10;
    Field_RequestExit(2);
    return 1;
}

s32 ScriptSys_StartSubScene(s32 *args) {
    func_ov000_021cc490();
    data_02072ef0[0] = 0;
    data_02072ef0[1] = func_ov000_021bbe8c(args, 0);
    data_02153660.bits.mode = 10;
    Field_RequestExit(3);
    return 1;
}

s32 func_ov000_021bd0b8(void) {
    func_02002a34();
    return 1;
}

#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000PosPair {
    u16 x;
    u16 y;
} Ov000PosPair;

extern u8 data_02184bcc[];
extern u8 data_ov000_022003c4[];
extern u8 data_ov000_022098c4[];
extern s32 data_ov000_022e1554[];

extern void Mem_Copy(const void *src, void *dst, s32 size);
extern u16 func_02005f98(s32 ch);
extern void func_02005fac(s32 ch, u16 vol);
extern void func_02006078(s32 ch, s32 frames);
extern void func_020060b0(s32 ch, s32 frames);
extern void func_020060fc(s32 ch, u16 seId);
extern void func_020063b0(u16 bgmId);

extern void Field_RequestExit(s32 arg0);
extern void func_ov000_021988dc(s32 *arg0);
extern void func_ov000_02199b4c(u16 mapId);
extern void func_ov000_0219be3c(void *arg0, s32 arg1);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void Field_SyncAllPalettes(void);
extern void Field_StartBlendOut(void);
extern void func_ov000_021cc69c(u16 arg0);
extern void Field_StartSndVolFade(s32 ch, u16 curVol, u16 targetVol, u16 frames);
extern void Field_PalLoadSubActor(s32 actor);
extern void Field_PalLoadMainActor(s32 actor);
extern void func_ov000_021d2dd4(u16 arg0);
extern void func_ov000_021d77ec(u16 arg0);
extern s32 func_ov000_021e7fe8(s32 arg0);
extern s32 func_ov000_021e80b4(s32 arg0);
extern void func_ov000_021f2e5c(u16 arg0, Ov000PosPair *pos);

s32 func_ov000_021bdce8(s32 *args);
s32 func_ov000_021bdb58(s32 *args);
s32 func_ov000_021bdacc(s32 *args);
s32 func_ov000_021bd994(s32 *args);
s32 func_ov000_021bd96c(s32 *args);
s32 ScriptSys_StartDemo(s32 *args);
s32 ScriptSys_RefreshActorPalette(s32 *args);
s32 ScriptSys_PlayBGM(s32 *args);
s32 ScriptSys_PlaySE(s32 *args);
s32 func_ov000_021bd700(s32 *args);
s32 func_ov000_021bd694(s32 *args);
s32 ScriptSys_FadeSoundVolume(s32 *args);

/* Reverse emission order for mwccarm 1.2/sp4 */

s32 func_ov000_021bdce8(s32 *args) {
    u16 val = func_ov000_021bbe8c(args, 0);
    if (val == 0x14) {
        g_FieldOverlayFlagB.flags_30.raw = val;
        g_FieldOverlayFlagB.flags_32.bit0 = 1;
    }
    func_ov000_021d2dd4(val);
    return 0;
}

s32 func_ov000_021bdb58(s32 *args) {
    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        g_FieldState.flags_CB0.bits.bit15 = 1;
        g_FieldEventState.unk_76 = func_ov000_021bbe8c(args, 3);
        g_FieldState.flags_CB0.bits.bits18_19 = 3;
        g_FieldEventState.unk_72 = func_ov000_021bbe8c(args, 2);
        g_FieldEventState.unk_6C = func_ov000_021bbe8c(args, 1);
        g_FieldEventState.unk_6E = func_ov000_021bbe8c(args, 0);
    } else {
        g_FieldState.flags_CB0.bits.bit14 = 1;
        g_FieldEventState.unk_74 = func_ov000_021bbe8c(args, 3);
        g_FieldState.flags_CB0.bits.bits16_17 = 3;
        g_FieldEventState.unk_70 = func_ov000_021bbe8c(args, 2);
        g_FieldEventState.unk_68 = func_ov000_021bbe8c(args, 1);
        g_FieldEventState.unk_6A = func_ov000_021bbe8c(args, 0);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            g_FieldState.flags_CB0.bits.bit15 = 1;
            g_FieldState.flags_CB0.bits.bits18_19 =
                g_FieldState.flags_CB0.bits.bits16_17;
            g_FieldEventState.unk_76 = g_FieldEventState.unk_74;
            g_FieldEventState.unk_72 = g_FieldEventState.unk_70;
            g_FieldEventState.unk_6C = g_FieldEventState.unk_68;
            g_FieldEventState.unk_6E = g_FieldEventState.unk_6A;
        }
    }
    return 0;
}

s32 func_ov000_021bdacc(s32 *args) {
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    s32 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg1 == -1) {
        arg1 = g_GameState.flags.bits.heroGender + 1;
    }
    if (arg0 == 1) {
        func_ov000_021cc69c((u16)arg1);
        func_ov000_0219be3c(data_ov000_022003c4, 5);
    } else if (arg0 == 0) {
        Field_StartBlendOut();
    }
    return 0;
}

s32 func_ov000_021bd994(s32 *args) {
    Ov000PosPair pos;
    s16 arg2;

    if (g_FieldGfxState.flags_00.bits.bits26_27 != 1) {
        return 0;
    }
    arg2 = func_ov000_021bbe8c(args, 2);
    pos.x = func_ov000_021bbe8c(args, 1);
    pos.y = func_ov000_021bbe8c(args, 0);
    if (arg2 == -1) {
        if (data_02183660.flags_C4.bit0 && !data_02183660.flags_C4.bit2) {
            data_02183660.unk_C2 = 0;
            data_02183660.flags_C4.bit2 = 1;
        }
    } else {
        func_ov000_021f2e5c((u16)arg2, &pos);
        if (g_FieldFadeState.flags_1A.bits.bit3 && g_FieldFadeState.flags_1A.bits.bit5) {
            g_FieldMapRenderState.flags_1F4 |= 0x20;
            g_FieldMapSubState.unk_FE = (u16)arg2;
            func_ov000_021988dc(data_ov000_022e1554);
            Mem_Copy(data_ov000_022098c4, data_02184bcc, 0x20);
            Mem_Zero(data_ov000_022098c4, 0x20);
        }
    }
    return 0;
}

s32 func_ov000_021bd96c(s32 *args) {
    func_ov000_021d77ec((u16)func_ov000_021bbe8c(args, 0));
    return 0;
}

s32 ScriptSys_StartDemo(s32 *args) {
    Field_SyncAllPalettes();
    g_DemoRequest[0] = func_ov000_021bbe8c(args, 0);
    g_DemoRequest[1] = 0;
    g_FieldGfxState.flags_00.bits.mode = SCENE_TITLE;
    Field_RequestExit(5);
    return 0;
}

s32 ScriptSys_RefreshActorPalette(s32 *args) {
    s32 arg0 = func_ov000_021bbe8c(args, 0);
    s32 actor;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        actor = func_ov000_021e7fe8(arg0);
        if (actor == 0) {
            return 0;
        }
        Field_PalLoadMainActor(actor);
    } else {
        actor = func_ov000_021e80b4(arg0);
        if (actor == 0) {
            return 0;
        }
        Field_PalLoadMainActor(actor);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            actor = func_ov000_021e7fe8(arg0);
            if (actor == 0) {
                return 0;
            }
            Field_PalLoadSubActor(actor);
        }
    }
    return 0;
}

s32 ScriptSys_PlayBGM(s32 *args) {
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    s16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg1 == -1) {
        func_ov000_02199b4c(g_FieldMapState.mapId);
    } else {
        func_020063b0((u16)arg1);
    }
    if (arg0 != -1) {
        func_02005fac(0, (u16)arg0);
    }
    return 0;
}

s32 ScriptSys_PlaySE(s32 *args) {
    u16 arg2 = func_ov000_021bbe8c(args, 2);
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    s16 arg0 = func_ov000_021bbe8c(args, 0);

    func_020060fc((u16)arg1, arg2);
    if (arg0 != -1) {
        func_02005fac((u16)arg1, (u16)arg0);
    }
    return 0;
}

s32 func_ov000_021bd700(s32 *args) {
    u16 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg2 == 0) {
        func_020060b0(arg1, arg0);
    } else {
        func_02006078(arg1, arg0);
    }
    return 0;
}

s32 func_ov000_021bd694(s32 *args) {
    u16 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg2 == 0) {
        func_020060b0(arg1, arg0);
    } else {
        func_02006078(arg1, arg0);
    }
    return 0;
}

s32 ScriptSys_FadeSoundVolume(s32 *args) {
    s16 arg2 = func_ov000_021bbe8c(args, 2);
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg1 == -1) {
        arg1 = 0x7F;
    }
    switch (arg2) {
    case -1:
        Field_StartSndVolFade(0, func_02005f98(0), (u16)arg1, arg0);
        break;
    case -2:
        Field_StartSndVolFade(4, func_02005f98(4), (u16)arg1, arg0);
        break;
    default: {
        u16 ch = (u16)arg2;
        Field_StartSndVolFade(ch, func_02005f98(ch), (u16)arg1, arg0);
        break;
    }
    }
    return 0;
}

#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000GfxState {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 mode : 4;
            u32 unk_4 : 20;
            u32 bits24_25 : 2;
            u32 bits26_27 : 2;
            u32 rest : 4;
        } bits;
    } flags_00;
} Ov000GfxState;

typedef struct Ov000FieldFadeState {
    /* 0x00 */ u8 unk_00[0x1A];
    /* 0x1A */ struct {
        u16 bits0_2 : 3;
        u16 bit3 : 1;
        u16 bit4 : 1;
        u16 bit5 : 1;
        u16 rest : 10;
    } flags_1A;
} Ov000FieldFadeState;

typedef struct Ov000Unk217F660 {
    /* 0x000 */ u8 unk_00[0x12C];
    /* 0x12C */ struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags_12C;
} Ov000Unk217F660;

typedef struct Ov000Unk217F760 {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u16 mapId;
} Ov000Unk217F760;

typedef struct Ov000FieldStateCB0 {
    /* 0x000 */ u8 unk_00[0xCB0];
    /* 0xCB0 */ struct {
        u32 bits0_13 : 14;
        u32 bit14 : 1;
        u32 bit15 : 1;
        u32 bits16_17 : 2;
        u32 bits18_19 : 2;
        u32 rest : 12;
    } flags_CB0;
} Ov000FieldStateCB0;

typedef struct Ov000Unk2182260 {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ s16 unk_68;
    /* 0x6A */ s16 unk_6A;
    /* 0x6C */ s16 unk_6C;
    /* 0x6E */ s16 unk_6E;
    /* 0x70 */ u16 unk_70;
    /* 0x72 */ u16 unk_72;
    /* 0x74 */ s16 unk_74;
    /* 0x76 */ s16 unk_76;
} Ov000Unk2182260;

typedef struct Ov000Unk2183660 {
    /* 0x00 */ u8 unk_00[0xC2];
    /* 0xC2 */ u16 unk_C2;
    /* 0xC4 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 rest : 13;
    } flags_C4;
} Ov000Unk2183660;

typedef struct ScriptVMContextBits {
    /* 0x00 */ u8 unk_00[0x9A];
    /* 0x9A */ u16 state : 3;
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6_8 : 3;
    u16 b9 : 1;
    u16 rest : 6;
} ScriptVMContextBits;

typedef struct Ov000Unk222FF60 {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ u16 bit0 : 1;
} Ov000Unk222FF60;

typedef struct Ov000Unk22E1360 {
    /* 0x000 */ u8 unk_00[0x1F4];
    /* 0x1F4 */ u32 flags_1F4;
} Ov000Unk22E1360;

typedef struct Ov000Unk22E1460 {
    /* 0x00 */ u8 unk_00[0xFE];
    /* 0xFE */ u16 unk_FE;
} Ov000Unk22E1460;

typedef struct Ov000PosPair {
    u16 x;
    u16 y;
} Ov000PosPair;

extern Ov000GfxState data_02153660;
extern Ov000FieldFadeState data_0217d860;
extern Ov000Unk217F660 data_0217f660;
extern Ov000Unk217F760 data_0217f760;
extern Ov000Unk2183660 data_02183660;
extern u8 data_02184bcc[];
extern u8 data_ov000_022003c4[];
extern u8 data_ov000_022098c4[];
extern Ov000Unk222FF60 data_ov000_0222ff60;
extern Ov000Unk22E1360 data_ov000_022e1360;
extern Ov000Unk22E1460 data_ov000_022e1460;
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
extern void func_ov000_021cc490(void);
extern void func_ov000_021cc674(void);
extern void func_ov000_021cc69c(u16 arg0);
extern void func_ov000_021cc8dc(s32 ch, u16 curVol, u16 targetVol, u16 frames);
extern void func_ov000_021ccb50(s32 actor);
extern void func_ov000_021ccbb0(s32 actor);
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
        data_ov000_0222ff60.unk_30 = val;
        data_ov000_0222ff60.bit0 = 1;
    }
    func_ov000_021d2dd4(val);
    return 0;
}

s32 func_ov000_021bdb58(s32 *args) {
    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        ((Ov000FieldStateCB0 *)&data_02181660)->flags_CB0.bit15 = 1;
        ((Ov000Unk2182260 *)data_02182260)->unk_76 = func_ov000_021bbe8c(args, 3);
        ((Ov000FieldStateCB0 *)&data_02181660)->flags_CB0.bits18_19 = 3;
        ((Ov000Unk2182260 *)data_02182260)->unk_72 = func_ov000_021bbe8c(args, 2);
        ((Ov000Unk2182260 *)data_02182260)->unk_6C = func_ov000_021bbe8c(args, 1);
        ((Ov000Unk2182260 *)data_02182260)->unk_6E = func_ov000_021bbe8c(args, 0);
    } else {
        ((Ov000FieldStateCB0 *)&data_02181660)->flags_CB0.bit14 = 1;
        ((Ov000Unk2182260 *)data_02182260)->unk_74 = func_ov000_021bbe8c(args, 3);
        ((Ov000FieldStateCB0 *)&data_02181660)->flags_CB0.bits16_17 = 3;
        ((Ov000Unk2182260 *)data_02182260)->unk_70 = func_ov000_021bbe8c(args, 2);
        ((Ov000Unk2182260 *)data_02182260)->unk_68 = func_ov000_021bbe8c(args, 1);
        ((Ov000Unk2182260 *)data_02182260)->unk_6A = func_ov000_021bbe8c(args, 0);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            ((Ov000FieldStateCB0 *)&data_02181660)->flags_CB0.bit15 = 1;
            ((Ov000FieldStateCB0 *)&data_02181660)->flags_CB0.bits18_19 =
                ((Ov000FieldStateCB0 *)&data_02181660)->flags_CB0.bits16_17;
            ((Ov000Unk2182260 *)data_02182260)->unk_76 = ((Ov000Unk2182260 *)data_02182260)->unk_74;
            ((Ov000Unk2182260 *)data_02182260)->unk_72 = ((Ov000Unk2182260 *)data_02182260)->unk_70;
            ((Ov000Unk2182260 *)data_02182260)->unk_6C = ((Ov000Unk2182260 *)data_02182260)->unk_68;
            ((Ov000Unk2182260 *)data_02182260)->unk_6E = ((Ov000Unk2182260 *)data_02182260)->unk_6A;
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
        func_ov000_021cc674();
    }
    return 0;
}

s32 func_ov000_021bd994(s32 *args) {
    Ov000PosPair pos;
    s16 arg2;

    if (data_02153660.flags_00.bits.bits26_27 != 1) {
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
        if (data_0217d860.flags_1A.bit3 && data_0217d860.flags_1A.bit5) {
            data_ov000_022e1360.flags_1F4 |= 0x20;
            data_ov000_022e1460.unk_FE = (u16)arg2;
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
    func_ov000_021cc490();
    g_DemoRequest[0] = func_ov000_021bbe8c(args, 0);
    g_DemoRequest[1] = 0;
    data_02153660.flags_00.bits.mode = SCENE_TITLE;
    Field_RequestExit(5);
    return 0;
}

s32 ScriptSys_RefreshActorPalette(s32 *args) {
    s32 arg0 = func_ov000_021bbe8c(args, 0);
    s32 actor;

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        actor = func_ov000_021e7fe8(arg0);
        if (actor == 0) {
            return 0;
        }
        func_ov000_021ccbb0(actor);
    } else {
        actor = func_ov000_021e80b4(arg0);
        if (actor == 0) {
            return 0;
        }
        func_ov000_021ccbb0(actor);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            actor = func_ov000_021e7fe8(arg0);
            if (actor == 0) {
                return 0;
            }
            func_ov000_021ccb50(actor);
        }
    }
    return 0;
}

s32 ScriptSys_PlayBGM(s32 *args) {
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    s16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg1 == -1) {
        func_ov000_02199b4c(data_0217f760.mapId);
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
        func_ov000_021cc8dc(0, func_02005f98(0), (u16)arg1, arg0);
        break;
    case -2:
        func_ov000_021cc8dc(4, func_02005f98(4), (u16)arg1, arg0);
        break;
    default: {
        u16 ch = (u16)arg2;
        func_ov000_021cc8dc(ch, func_02005f98(ch), (u16)arg1, arg0);
        break;
    }
    }
    return 0;
}

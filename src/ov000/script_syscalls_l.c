/* Reverse emission order for mwccarm 1.2/sp4 */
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
            u32 bit28 : 1;
            u32 bit29 : 1;
            u32 rest : 2;
        } bits;
    } flags_00;
} Ov000GfxState;

typedef struct Ov000FieldFadeState {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u16 unk_08;
} Ov000FieldFadeState;

typedef struct Ov000Unk217D760 {
    /* 0x00 */ u8 unk_00[0xF0];
    /* 0xF0 */ u16 unk_F0;
} Ov000Unk217D760;

typedef struct Ov000Unk217D732Entry {
    /* 0x00 */ u16 bit0 : 1;
    u16 bit1 : 1;
    u16 bit2 : 1;
    u16 rest : 13;
    /* 0x02 */ u8 unk_02[0x36];
} Ov000Unk217D732Entry;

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
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 unk_0E;
} Ov000Unk217F760;

typedef struct Ov000Unk2182260 {
    /* 0x00 */ u8 unk_00[0x9E];
    /* 0x9E */ u16 unk_9E;
    /* 0xA0 */ u16 unk_A0;
    /* 0xA2 */ u16 unk_A2;
} Ov000Unk2182260;

typedef struct Ov000Unk2183660 {
    /* 0x00 */ u8 unk_00[0xC6];
    /* 0xC6 */ u16 unk_C6;
} Ov000Unk2183660;

typedef struct Ov000Unk2183760 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ struct {
        u16 bits0_5 : 6;
        u16 bit6 : 1;
        u16 rest : 9;
    } flags_14;
} Ov000Unk2183760;

typedef struct Ov000Unk22E1360 {
    /* 0x000 */ u8 unk_00[0x1E4];
    /* 0x1E4 */ u32 flags_1E4;
} Ov000Unk22E1360;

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

typedef struct Ov000MapEntry {
    /* 0x00 */ u32 unk_0_23 : 24;
    /* 0x00 */ u32 unk_24_25 : 2;
    /* 0x00 */ u32 unk_26_31 : 6;
} Ov000MapEntry;

typedef struct Ov000ActorData {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x04];
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u8 unk_08[0x04];
    /* 0x0C */ u16 unk_0C;
} Ov000ActorData;

typedef struct Ov000Actor {
    /* 0x00 */ u8 unk_00[0x54];
    /* 0x54 */ Ov000ActorData *unk_54;
} Ov000Actor;

typedef struct Ov000PosPair {
    s16 x;
    s16 y;
} Ov000PosPair;

extern u16 g_Inventory[];
extern Ov000GfxState data_02153660;
extern u8 data_0215367c[];
extern Ov000Unk217D732Entry data_0217d732[];
extern Ov000Unk217D760 data_0217d760;
extern Ov000Unk217D732Entry data_0217d7da[];
extern Ov000FieldFadeState data_0217d860;
extern Ov000Unk217F660 data_0217f660;
extern Ov000Unk217F760 data_0217f760;
extern Ov000Unk2183660 data_02183660;
extern Ov000Unk2183760 data_02183760;
extern u8 data_0218494c[];
extern u8 data_ov000_02204f44[];
extern u8 data_ov000_02209644[];
extern Ov000Unk22E1360 data_ov000_022e1360;
extern s32 data_ov000_022e1554[];

extern void Mem_Copy(const void *src, void *dst, s32 size);
extern void func_020028f0(void *screen);
extern void func_02024e68(void *dst, const void *src, s32 size);

extern void Field_OpenOverlaySubMenu(void);
extern void Field_EnterMenu(void);
extern void func_ov000_0219736c(s32 arg0);
extern void func_ov000_021988dc(s32 *arg0);
extern Ov000MapEntry *func_ov000_021b5bbc(u16 mapId);
extern u16 Map_GetEffectiveLightDarkPhase(void);
extern void Field_ApplyLightDarkTransition(void);
extern u16 func_ov000_021b8588(u16 index);
extern void MapLayerBankA_GetActiveScrollPos(Ov000PosPair *outPos);
extern void Field_PrepareSubWarp(u16 mapId, u16 arg1, u16 posX, u16 posY, u16 dir, u16 arg5, u16 arg6);
extern void Field_PrepareMainWarp(u16 mapId, u16 arg1, u16 posX, u16 posY, u16 dir, u16 arg5, u16 arg6);
extern void MapLayerBankB_SetEnabled(u16 index, s32 arg1);
extern void MapLayerBankA_SetEnabled(u16 index, s32 arg1);
extern void MapLayerBankB_SetEnabledAll(s32 arg0);
extern void MapLayerBankA_SetEnabledAll(s32 arg0);
extern void MapLayerBankB_SetScrollAll(Ov000PosPair *pos);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern s32 ScriptSys_WarpToCoords(s32 *args);
extern void func_ov000_021ccca0(void);
extern void func_ov000_021ccd20(void);
extern u16 func_ov000_021e7f78(void *actor);
extern Ov000Actor *func_ov000_021e80b4(s32 index);
extern void *func_ov000_021e8194(s32 index);
extern u16 func_ov000_021f2e18(u16 arg0);
extern void func_ov000_021f3768(u16 arg0, s32 arg1, s32 arg2);
extern void func_ov000_021f3bcc(void);
extern void func_ov000_021f409c(void);
extern void func_ov000_021f42b8(void);
extern s32 func_ov000_021f5b90(u16 arg0);
extern void func_ov000_021f63c8(u16 arg0);
extern void func_ov000_021f6400(u16 arg0, u16 arg1, u16 arg2);
extern void func_ov000_021f6440(u16 arg0, u16 arg1);
extern void func_ov000_021f647c(u16 arg0, u16 arg1);
extern void func_ov000_021f64b8(u16 arg0);

s32 func_ov000_021c4a90(void);
s32 func_ov000_021c4a74(void);
s32 func_ov000_021c4a58(void);
s32 func_ov000_021c49d0(void);
s32 func_ov000_021c4950(s32 *args);
s32 func_ov000_021c4938(void);
s32 func_ov000_021c4910(s32 *args);
s32 func_ov000_021c478c(s32 *args);
s32 func_ov000_021c4498(s32 *args);
s32 func_ov000_021c4184(s32 *args);
s32 func_ov000_021c3f38(s32 *args);

s32 func_ov000_021c4a90(void) {
    func_ov000_021bbe98(func_ov000_021cbdb4());
    return 0;
}

s32 func_ov000_021c4a74(void) {
    func_ov000_021bbe98(func_ov000_021cbd90());
    return 0;
}

s32 func_ov000_021c4a58(void) {
    func_ov000_021f42b8();
    func_ov000_021f409c();
    return 0;
}

s32 func_ov000_021c49d0(void) {
    s32 result;
    u16 unk9E = ((Ov000Unk2182260 *)data_02182260)->unk_9E;

    if (unk9E != 0) {
        u16 count = g_Inventory[unk9E];
        if (count >= 99) {
            count = 99;
        }
        result = ((s32)count >= 99);
    } else if (((Ov000Unk2182260 *)data_02182260)->unk_A2 != 0) {
        if (g_GameState.money >= 999999) {
            result = 3;
        } else {
            result = 2;
        }
    } else {
        result = 4;
    }
    func_ov000_021bbe98(result);
    return 0;
}

s32 func_ov000_021c4950(s32 *args) {
    Ov000Actor *actor = func_ov000_021e80b4(func_ov000_021bbe8c(args, 0));
    Ov000ActorData *data;
    s32 res;

    if (actor == NULL) {
        func_ov000_021bbe98(-1);
        return 0;
    }
    data = actor->unk_54;
    if (data != NULL && data->unk_06 != 1) {
        func_ov000_021bbe98(-1);
        return 0;
    }
    res = func_ov000_021f5b90(data->unk_0C);
    if (res != -1) {
        func_ov000_021bbe98(res);
    } else {
        func_ov000_021bbe98(actor->unk_54->unk_0C);
    }
    return 0;
}

s32 func_ov000_021c4938(void) {
    func_ov000_021f3bcc();
    return 1;
}

s32 func_ov000_021c4910(s32 *args) {
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    func_ov000_021f64b8(arg0);
    return 0;
}

s32 func_ov000_021c478c(s32 *args) {
    u16 arg3;
    u16 arg2;
    u16 arg1;
    u16 arg0;
    Ov000Actor *actor;

    if (!data_02153660.flags_00.bits.bit29) {
        return 0;
    }
    if (data_02183760.flags_14.bit6) {
        data_02183760.flags_14.bit6 = 0;
        return 0;
    }

    arg3 = func_ov000_021bbe8c(args, 3);
    arg2 = func_ov000_021bbe8c(args, 2);
    arg1 = func_ov000_021bbe8c(args, 1);
    arg0 = func_ov000_021bbe8c(args, 0);

    switch (arg3) {
    case 0:
        actor = func_ov000_021e80b4(arg2);
        if (actor != NULL && actor->unk_54 != NULL) {
            func_ov000_021f647c(actor->unk_54->unk_00, arg1);
        }
        break;
    case 1:
        if (arg1 == 0) {
            func_ov000_021f6440(arg2, 0);
        } else {
            actor = func_ov000_021e80b4(arg2);
            if (actor != NULL && actor->unk_54 != NULL) {
                func_ov000_021f6440(actor->unk_54->unk_00, arg1);
            }
        }
        break;
    case 2:
        func_ov000_021f6400(arg2, arg1, arg0);
        break;
    case 3:
        func_ov000_021f63c8(arg2);
        break;
    }

    (*data_02182660.pcPtr)--;
    data_02182340[data_02183260.sp] = data_02182340[data_02183260.sp - 4];
    data_02183260.sp += 4;
    return 1;
}

s32 func_ov000_021c4498(s32 *args) {
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000PosPair pos1;
    Ov000PosPair pos2;
    u16 savedBits26_27;

    switch (arg1) {
    case 0:
        arg1 = 4;
        /* fallthrough */
    case 3:
    case 4:
    case 5:
        data_02153660.flags_00.bits.bits24_25 = 0;
        data_0217f660.flags_12C.bit0 = 0;
        data_0217f760.unk_0E = Map_GetEffectiveLightDarkPhase();
        func_ov000_021f3768(arg1 - 3, 0, 0);
        if (((ScriptVMContextBits *)&data_02183260)->state == 4) {
            func_ov000_021988dc(data_ov000_022e1554);
            Mem_Copy(data_ov000_02209644, data_0218494c, 0x400);
        }
        break;
    case 1:
        savedBits26_27 = data_02153660.flags_00.bits.bits26_27;
        data_02153660.flags_00.bits.bits24_25 = arg1;
        data_02153660.flags_00.bits.bits26_27 = 3;
        data_0217f660.flags_12C.bit0 = 1;
        data_0217f760.unk_0A = data_0217f760.mapId;
        data_0217f760.unk_0E = Map_GetEffectiveLightDarkPhase();
        func_02024e68(data_0215367c, func_ov000_021b5bbc(data_0217f760.unk_0A), 0x14);
        if (((ScriptVMContextBits *)&data_02183260)->state == 4) {
            data_0217d860.unk_08 = data_0217f760.unk_0A;
            MapLayerBankA_GetActiveScrollPos(&pos1);
            pos2.y = pos1.y - 0xD0;
            if (pos1.y < 0) {
                pos1.y = 0;
            }
            pos2.x = pos1.x;
            MapLayerBankB_SetScrollAll(&pos2);
            data_02181660.flags_CB0 |= 2;
            Field_OpenOverlaySubMenu();
            data_02181660.flags_CB0 &= ~2;
            func_ov000_021ccca0();
        } else if (((ScriptVMContextBits *)&data_02183260)->state == 1) {
            if (savedBits26_27 != 3) {
                Mem_Zero(data_ov000_02209644, 0x400);
                func_020028f0(data_ov000_02204f44);
            }
        }
        break;
    case 2:
        data_02153660.flags_00.bits.bits24_25 = arg1;
        data_02153660.flags_00.bits.bits26_27 = 3;
        data_0217f660.flags_12C.bit0 = 1;
        data_0217f760.unk_0A = arg0;
        data_0217f760.unk_0E = Map_GetEffectiveLightDarkPhase();
        func_02024e68(data_0215367c, func_ov000_021b5bbc(data_0217f760.unk_0A), 0x14);
        if (((ScriptVMContextBits *)&data_02183260)->state == 4) {
            data_0217d860.unk_08 = data_0217f760.unk_0A;
            pos2.x = 0;
            pos2.y = 0;
            MapLayerBankB_SetScrollAll(&pos2);
            data_02181660.flags_CB0 |= 2;
            Field_OpenOverlaySubMenu();
            data_02181660.flags_CB0 &= ~2;
            func_ov000_021ccca0();
        }
        break;
    }
    return 0;
}

s32 func_ov000_021c4184(s32 *args) {
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    u16 i;
    u32 f1;
    u32 f2;
    u32 f3;
    u32 f4;

    if (arg1 == -1) {
        if (((ScriptVMContextBits *)&data_02183260)->b9) {
            MapLayerBankB_SetEnabledAll(arg0);
        } else {
            MapLayerBankA_SetEnabledAll(arg0);
            if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
                i = 0;
                do {
                    data_0217d7da[i].bit0 = data_0217d732[i].bit0;
                    data_0217d7da[i].bit1 = data_0217d732[i].bit1;
                    data_0217d7da[i].bit2 = data_0217d732[i].bit2;
                } while (++i < 3);
            }
        }
    } else {
        if (((ScriptVMContextBits *)&data_02183260)->b9) {
            MapLayerBankB_SetEnabled((u16)arg1, arg0);
        } else {
            MapLayerBankA_SetEnabled((u16)arg1, arg0);
            if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
                data_0217d7da[arg1].bit0 = data_0217d732[arg1].bit0;
                data_0217d7da[arg1].bit1 = data_0217d732[arg1].bit1;
                data_0217d7da[arg1].bit2 = data_0217d732[arg1].bit2;
            }
        }
    }

    f1 = 0;
    f2 = 0;
    f3 = 0;
    f4 = 0;
    i = 0;
    do {
        f1 |= data_0217d732[i].bit1;
        f2 |= data_0217d732[i].bit2;
        f3 |= data_0217d7da[i].bit1;
        f4 |= data_0217d7da[i].bit2;
    } while (++i < 3);

    if (f1 != 0 && f2 != 0) {
        func_ov000_0219736c(1);
    } else if (f1 != 0) {
        func_ov000_0219736c(2);
    } else if (f2 != 0) {
        func_ov000_0219736c(3);
    }

    if (f3 != 0 && f4 != 0) {
        func_ov000_0219736c(6);
    } else if (f3 != 0) {
        func_ov000_0219736c(7);
    } else if (f4 != 0) {
        func_ov000_0219736c(8);
    }

    if (f1 == 0 && f2 == 0 && f3 == 0 && f4 == 0) {
        data_ov000_022e1360.flags_1E4 |= 0x40000;
    }
    return 0;
}

s32 func_ov000_021c3f38(s32 *args) {
    u16 mapId;
    u16 arg1;
    s32 dir;
    s16 posX;
    s16 posY;
    u16 arg5;

    mapId = func_ov000_021bbe8c(args, 3);
    posX = func_ov000_021bbe8c(args, 2);
    posY = func_ov000_021bbe8c(args, 1);
    dir = func_ov000_021bbe8c(args, 0);

    if (data_02153660.flags_00.bits.bits26_27 == 1) {
        if (data_02183660.unk_C6 != func_ov000_021f2e18(mapId)) {
            return ScriptSys_WarpToCoords(args);
        }
        if (data_0217f760.mapId == mapId && g_GameState.flags.bits.unk_9) {
            return ScriptSys_WarpToCoords(args);
        }
    }

    arg1 = func_ov000_021b8588(func_ov000_021b5bbc(mapId)->unk_24_25);
    if (dir == -1) {
        dir = func_ov000_021e7f78(func_ov000_021e8194(0));
    }
    if (mapId > 0x320) {
        return 0;
    }

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        arg5 = data_0217d760.unk_F0;
        if (arg5 != 2) {
            arg5 = 0;
        }
        Field_PrepareSubWarp(mapId, arg1, (s16)(posX + 8), posY, dir, arg5, 0);
        data_02181660.flags_CB0 |= 2;
        Field_OpenOverlaySubMenu();
        data_02181660.flags_CB0 &= ~2;
        func_ov000_021ccca0();
        return 0;
    } else {
        arg5 = data_0217d760.unk_F0;
        if (arg5 != 2) {
            arg5 = 0;
        }
        Field_PrepareMainWarp(mapId, arg1, (s16)(posX + 8), posY, dir, arg5, 0);
        data_02181660.flags_CB0 |= 2;
        Field_ApplyLightDarkTransition();
        Field_EnterMenu();
        func_ov000_021ccd20();
        return 1;
    }
}

/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000GfxBlendBits {
    union {
        u32 raw;
        struct {
            u32 bits0_23 : 24;
            u32 bits24_25 : 2;
            u32 bit26 : 1;
            u32 rest : 5;
        } bits;
    };
} Ov000GfxBlendBits;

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
    /* 0x04 */ u32 flags_04;
    /* 0x08 */ Ov000GfxBlendBits flags_08;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ Ov000GfxBlendBits flags_1C;
} Ov000GfxState;

typedef struct Ov000FieldFadeState {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s16 unk_10;
} Ov000FieldFadeState;

typedef struct Ov000Unk217D760 {
    /* 0x00 */ u8 unk_00[0xF0];
    /* 0xF0 */ u16 unk_F0;
} Ov000Unk217D760;

typedef struct Ov000Unk217F660 {
    /* 0x000 */ u8 unk_00[0x12C];
    /* 0x12C */ struct {
        u32 bit0 : 1;
        u32 bits1_8 : 8;
        u32 bit9 : 1;
        u32 bit10 : 1;
        u32 rest : 21;
    } flags_12C;
} Ov000Unk217F660;

typedef struct Ov000Unk217F760 {
    /* 0x00 */ u8 unk_00[0x26];
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ s16 unk_28;
} Ov000Unk217F760;

typedef struct Ov000Unk2183660 {
    /* 0x00 */ u8 unk_00[0xC6];
    /* 0xC6 */ u16 unk_C6;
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

typedef struct Ov000WarpEntry {
    /* 0x00 */ struct {
        u32 xOff : 5;
        u32 yOff : 5;
        u32 dir : 4;
        u32 arg1 : 2;
        u32 arg5 : 5;
        u32 arg6 : 5;
        u32 rest : 6;
    } bits;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u16 mapId;
    /* 0x0A */ u8 x;
    /* 0x0B */ u8 y;
} Ov000WarpEntry;

typedef struct Ov000Actor {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ u16 unk_64;
} Ov000Actor;

typedef struct Ov000PosPair {
    s16 x;
    s16 y;
} Ov000PosPair;

extern Ov000GfxState data_02153660;
extern Ov000Unk217D760 data_0217d760;
extern Ov000FieldFadeState data_0217d860;
extern Ov000Unk217F660 data_0217f660;
extern Ov000Unk217F760 data_0217f760;
extern Ov000Unk2183660 data_02183660;

extern void Field_OpenOverlaySubMenu(void);
extern void Field_EnterMenu(void);
extern s32 ScriptSys_WarpById(s32 *args);

extern void func_ov000_021a70ec(Ov000PosPair *pos, s32 arg1);
extern void func_ov000_021a7178(Ov000PosPair *pos, s32 arg1);
extern void func_ov000_021a7218(Ov000PosPair *pos, u16 x, u16 y);
extern void func_ov000_021ab56c(void);
extern void func_ov000_021ab7b0(void);
extern void func_ov000_021af964(s16 arg0, s16 arg1);
extern void func_ov000_021af9e4(s16 arg0, s16 arg1);
extern void func_ov000_021afadc(u16 arg0, u16 arg1, u32 arg2, u16 arg3, u16 arg4);
extern void func_ov000_021afcd8(u16 arg0, u16 arg1, u32 arg2, u16 arg3, u16 arg4);
extern void func_ov000_021b5da0(u16 warpId, Ov000WarpEntry *dst);
extern void Field_ApplyLightDarkTransition(void);
extern void Field_PrepareSubWarp(u16 mapId, u16 arg1, u16 posX, u16 posY, u16 dir, u16 arg5, u16 arg6);
extern void Field_PrepareMainWarp(u16 mapId, u16 arg1, u16 posX, u16 posY, u16 dir, u16 arg5, u16 arg6);
extern void MapSlotBankB_SetLayerScrollParams(u16 arg0, u16 arg1, u16 arg2, s16 arg3);
extern void MapSlotBankA_SetLayerScrollParams(u16 arg0, u16 arg1, u16 arg2, s16 arg3);
extern void MapSlotBankB_SetAllLayerScrollParams(u16 arg0, u16 arg1, s16 arg2);
extern void MapSlotBankA_SetAllLayerScrollParams(u16 arg0, u16 arg1, s16 arg2);
extern void MapLayerBankB_SetScrollClamped(u16 arg0, Ov000PosPair *pos);
extern void MapLayerBankA_SetScrollClamped(u16 arg0, Ov000PosPair *pos);
extern void MapLayerBankB_SetScrollAll(Ov000PosPair *pos);
extern void MapLayerBankA_SetScrollAll(Ov000PosPair *pos);
extern void MapLayerBankB_SetScrollAllThunk(Ov000PosPair *pos);
extern void MapLayer_SetScrollBoth(Ov000PosPair *pos);
extern void MapLayerBankB_StartScrollInterpRel(u16 arg0, u16 arg1, Ov000PosPair *pos);
extern void MapLayerBankA_StartScrollInterpRel(u16 arg0, u16 arg1, Ov000PosPair *pos);
extern void MapLayerBankB_StartScrollInterpAbs(u16 arg0, u16 arg1, Ov000PosPair *pos);
extern void MapLayerBankA_StartScrollInterpAbs(u16 arg0, u16 arg1, Ov000PosPair *pos);
extern void MapLayerBankB_StartDirectionalScroll(u16 arg0, u16 arg1, u16 arg2, u16 arg3);
extern void MapLayerBankA_StartDirectionalScroll(u16 arg0, u16 arg1, u16 arg2, u16 arg3);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021ccca0(void);
extern void func_ov000_021ccd20(void);
extern void func_ov000_021e7fcc(void *actor, s16 *outPos);
extern void *func_ov000_021e7fe8(s32 index);
extern void *func_ov000_021e80b4(s32 index);
extern u32 func_ov000_021f2e18(u16 mapId);

s32 func_ov000_021c3d10(s32 *args);
s32 func_ov000_021c3bf8(s32 *args);
s32 func_ov000_021c3a4c(s32 *args);
s32 func_ov000_021c3800(s32 *args);
s32 func_ov000_021c3590(s32 *args);
s32 func_ov000_021c339c(s32 *args);
s32 func_ov000_021c3214(s32 *args);
s32 func_ov000_021c312c(s32 *args);
s32 func_ov000_021c308c(s32 *args);
s32 func_ov000_021c2f90(s32 *args);
s32 func_ov000_021c2ed0(s32 *args);

s32 func_ov000_021c3d10(s32 *args) {
    Ov000WarpEntry entry;
    u16 warpId;
    u16 arg5;
    u16 posX;
    u16 posY;

    warpId = func_ov000_021bbe8c(args, 0);
    func_ov000_021b5da0(warpId, &entry);

    if (data_02153660.flags_00.bits.bits26_27 == 1) {
        if (data_02183660.unk_C6 != func_ov000_021f2e18(entry.mapId)) {
            return ScriptSys_WarpById(args);
        }
    }

    posX = entry.x * 16 + ((entry.bits.xOff + 1) * 16 >> 1);
    posY = entry.y * 16 + 8 + ((entry.bits.yOff + 1) * 16 >> 1);

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        arg5 = data_0217d760.unk_F0;
        if (arg5 != 2) {
            arg5 = entry.bits.arg5;
        }
        Field_PrepareSubWarp(entry.mapId, entry.bits.arg1, posX, posY, entry.bits.dir, arg5, entry.bits.arg6);
        data_02181660.flags_CB0 |= 2;
        Field_OpenOverlaySubMenu();
        data_02181660.flags_CB0 &= ~2;
        func_ov000_021ccca0();
        return 0;
    }

    arg5 = data_0217d760.unk_F0;
    if (arg5 != 2) {
        arg5 = entry.bits.arg5;
    }
    Field_PrepareMainWarp(entry.mapId, entry.bits.arg1, posX, posY, entry.bits.dir, arg5, entry.bits.arg6);
    data_0217d860.unk_10 = warpId;
    data_02181660.flags_CB0 |= 2;
    Field_ApplyLightDarkTransition();
    Field_EnterMenu();
    func_ov000_021ccd20();
    return 1;
}

s32 func_ov000_021c3bf8(s32 *args) {
    u16 arg2 = func_ov000_021bbe8c(args, 2) + 1;
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    u16 i;

    if (arg2 < 9 && arg1 < 6) {
        i = 0;
        do {
            if (i != 0 || data_02153660.flags_08.bits.bit26) {
                if (((ScriptVMContextBits *)&data_02183260)->b9) {
                    MapLayerBankB_StartDirectionalScroll(i, arg2, arg1, arg0);
                } else {
                    MapLayerBankA_StartDirectionalScroll(i, arg2, arg1, arg0);
                    if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
                        MapLayerBankB_StartDirectionalScroll(i, arg2, arg1, arg0);
                    }
                }
            }
        } while (++i < 3);
    }
    return 0;
}

s32 func_ov000_021c3a4c(s32 *args) {
    s32 arg3 = func_ov000_021bbe8c(args, 3);
    Ov000PosPair pos;
    s32 arg0;

    pos.x = func_ov000_021bbe8c(args, 2);
    pos.y = func_ov000_021bbe8c(args, 1);
    arg0 = func_ov000_021bbe8c(args, 0);

    if (arg3 == -1) {
        u16 i = 0;
        do {
            if (i != 0 || data_02153660.flags_08.bits.bit26) {
                if (((ScriptVMContextBits *)&data_02183260)->b9) {
                    MapLayerBankB_StartScrollInterpRel(i, (u16)arg0, &pos);
                } else {
                    MapLayerBankA_StartScrollInterpRel(i, (u16)arg0, &pos);
                    if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
                        MapLayerBankB_StartScrollInterpRel(i, (u16)arg0, &pos);
                    }
                }
            }
        } while (++i < 3);
    } else if (((ScriptVMContextBits *)&data_02183260)->b9) {
        MapLayerBankB_StartScrollInterpRel((u16)arg3, (u16)arg0, &pos);
    } else {
        MapLayerBankA_StartScrollInterpRel((u16)arg3, (u16)arg0, &pos);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            MapLayerBankB_StartScrollInterpRel((u16)arg3, (u16)arg0, &pos);
        }
    }
    return 0;
}

s32 func_ov000_021c3800(s32 *args) {
    s16 arg2 = func_ov000_021bbe8c(args, 2);
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000PosPair pos;
    Ov000PosPair pos2;

    func_ov000_021a7218(&pos, (s16)(arg2 + 8), (s16)(arg1 + 8));
    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        func_ov000_021a70ec(&pos, -1);
        switch (((ScriptVMContextBits *)&data_02183260)->state) {
        case 2:
        case 3:
            MapLayerBankB_SetScrollAllThunk(&pos);
            func_ov000_021ab56c();
            break;
        case 4:
            if (arg0 == -1) {
                MapLayerBankB_SetScrollAllThunk(&pos);
                func_ov000_021ab56c();
            } else {
                u16 i = 0;
                do {
                    if (i != 0 || data_02153660.flags_08.bits.bit26) {
                        MapLayerBankB_StartScrollInterpAbs(i, arg0, &pos);
                    }
                } while (++i < 3);
            }
            break;
        }
    } else {
        func_ov000_021a7178(&pos, -1);
        switch (((ScriptVMContextBits *)&data_02183260)->state) {
        case 2:
        case 3:
            MapLayer_SetScrollBoth(&pos);
            func_ov000_021ab7b0();
            break;
        case 4:
            if (arg0 == -1) {
                MapLayer_SetScrollBoth(&pos);
                func_ov000_021ab7b0();
            } else {
                u16 i;
                pos2.x = pos.x;
                pos2.y = pos.y - 0xD0;
                i = 0;
                do {
                    if (i != 0 || data_02153660.flags_08.bits.bit26) {
                        MapLayerBankA_StartScrollInterpAbs(i, arg0, &pos);
                        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
                            MapLayerBankB_StartScrollInterpAbs(i, arg0, &pos2);
                        }
                    }
                } while (++i < 3);
            }
            break;
        }
    }
    return 0;
}

s32 func_ov000_021c3590(s32 *args) {
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    s32 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000PosPair actorPos;
    Ov000PosPair pos;
    Ov000PosPair pos2;
    void *actor;

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        actor = func_ov000_021e7fe8(arg1);
        if (actor == NULL) {
            return 0;
        }
        func_ov000_021e7fcc(actor, (s16 *)&actorPos);
        func_ov000_021a7218(&pos, (u16)actorPos.x, (u16)actorPos.y);
        func_ov000_021a70ec(&pos, -1);
        switch (((ScriptVMContextBits *)&data_02183260)->state) {
        case 2:
        case 3:
            MapLayerBankB_SetScrollAllThunk(&pos);
            func_ov000_021ab56c();
            break;
        case 4:
            if (arg0 == -1) {
                MapLayerBankB_SetScrollAllThunk(&pos);
                func_ov000_021ab56c();
            } else {
                u16 i = 0;
                do {
                    if (i != 0 || data_02153660.flags_08.bits.bit26) {
                        MapLayerBankB_StartScrollInterpAbs(i, (u16)arg0, &pos);
                    }
                } while (++i < 3);
            }
            break;
        }
    } else {
        actor = func_ov000_021e80b4(arg1);
        if (actor == NULL) {
            return 0;
        }
        func_ov000_021e7fcc(actor, (s16 *)&actorPos);
        func_ov000_021a7218(&pos, (u16)actorPos.x, (u16)actorPos.y);
        func_ov000_021a7178(&pos, -1);
        switch (((ScriptVMContextBits *)&data_02183260)->state) {
        case 2:
        case 3:
            MapLayer_SetScrollBoth(&pos);
            func_ov000_021ab7b0();
            break;
        case 4:
            if (arg0 == -1) {
                MapLayer_SetScrollBoth(&pos);
                func_ov000_021ab7b0();
            } else {
                u16 i;
                pos2.x = pos.x;
                pos2.y = pos.y - 0xD0;
                i = 0;
                do {
                    if (i != 0 || data_02153660.flags_08.bits.bit26) {
                        MapLayerBankA_StartScrollInterpAbs(i, (u16)arg0, &pos);
                        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
                            MapLayerBankB_StartScrollInterpAbs(i, (u16)arg0, &pos2);
                        }
                    }
                } while (++i < 3);
            }
            break;
        }
    }
    return 0;
}

s32 func_ov000_021c339c(s32 *args) {
    s32 arg2 = func_ov000_021bbe8c(args, 2);
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    s16 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000PosPair pos;
    Ov000PosPair pos2;

    func_ov000_021a7218(&pos, (u16)arg1, (u16)arg0);
    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        if (arg2 == -1) {
            if (data_02153660.flags_00.bits.bits24_25 == 2) {
                func_ov000_021a70ec(&pos, data_02153660.flags_1C.bits.bits24_25);
            } else {
                func_ov000_021a70ec(&pos, data_02153660.flags_08.bits.bits24_25);
            }
            MapLayerBankB_SetScrollAll(&pos);
        } else {
            func_ov000_021a70ec(&pos, (s16)arg2);
            MapLayerBankB_SetScrollClamped((u16)arg2, &pos);
        }
        func_ov000_021ab56c();
    } else {
        if (arg2 == -1) {
            func_ov000_021a7178(&pos, data_02153660.flags_08.bits.bits24_25);
            MapLayerBankA_SetScrollAll(&pos);
            if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
                pos2.x = pos.x;
                pos2.y = pos.y - 0xD0;
                MapLayerBankB_SetScrollAll(&pos2);
            }
        } else {
            func_ov000_021a7178(&pos, (s16)arg2);
            MapLayerBankA_SetScrollClamped((u16)arg2, &pos);
            if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
                pos2.x = pos.x;
                pos2.y = pos.y - 0xD0;
                MapLayerBankB_SetScrollClamped((u16)arg2, &pos2);
            }
        }
        func_ov000_021ab7b0();
    }
    return 0;
}

s32 func_ov000_021c3214(s32 *args) {
    s32 arg3 = func_ov000_021bbe8c(args, 3);
    u16 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    s32 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        if (arg3 == -1) {
            MapSlotBankB_SetAllLayerScrollParams(arg2, arg1, arg0);
        } else {
            MapSlotBankB_SetLayerScrollParams((u16)arg3, arg2, arg1, arg0);
        }
    } else if (arg3 == -1) {
        MapSlotBankA_SetAllLayerScrollParams(arg2, arg1, arg0);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            MapSlotBankB_SetAllLayerScrollParams(arg2, arg1, arg0);
        }
    } else {
        MapSlotBankA_SetLayerScrollParams((u16)arg3, arg2, arg1, arg0);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            MapSlotBankB_SetLayerScrollParams((u16)arg3, arg2, arg1, arg0);
        }
    }
    return 0;
}

s32 func_ov000_021c312c(s32 *args) {
    s32 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        if (arg0 == -3) {
            data_0217f760.unk_28 = -1;
        }
    } else if (arg0 == -3) {
        data_0217f760.unk_26 = -1;
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            data_0217f760.unk_28 = -1;
        }
    } else {
        Ov000Actor *actor = func_ov000_021e80b4(arg0);
        if (actor != NULL) {
            data_0217f760.unk_26 = actor->unk_64;
            if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
                data_0217f760.unk_28 = actor->unk_64;
            }
        }
    }
    return 0;
}

s32 func_ov000_021c308c(s32 *args) {
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    switch (arg0) {
    case 0:
        data_0217f660.flags_12C.bit9 = 1;
        break;
    case 1:
        data_0217f660.flags_12C.bit10 = 1;
        break;
    case 2:
        data_0217f660.flags_12C.bit9 = 1;
        data_0217f660.flags_12C.bit10 = 1;
        break;
    case 3:
        data_0217f660.flags_12C.bit9 = 0;
        data_0217f660.flags_12C.bit10 = 0;
        break;
    }
    return 0;
}

s32 func_ov000_021c2f90(s32 *args) {
    u16 arg3 = func_ov000_021bbe8c(args, 3);
    u16 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        func_ov000_021afadc(arg3, arg2, 0, arg1, arg0);
    } else {
        func_ov000_021afcd8(arg3, arg2, 0, arg1, arg0);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            func_ov000_021afadc(arg3, arg2, 0, arg1, arg0);
        }
    }
    return 0;
}

s32 func_ov000_021c2ed0(s32 *args) {
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    s32 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        func_ov000_021af964(arg1, arg0);
    } else {
        func_ov000_021af9e4(arg1, arg0);
        if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            func_ov000_021af964(arg1, arg0);
        }
    }
    return 0;
}

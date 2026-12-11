/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000BlendConfig {
    u32 mode : 2;
    u32 eva : 5;
    u32 evb : 5;
    u32 evy : 4;
    u32 b16 : 1;
    u32 b17 : 1;
    u32 b18 : 1;
    u32 b19 : 1;
    u32 b20 : 1;
    u32 b21 : 1;
    u32 b22 : 1;
    u32 b23 : 1;
    u32 rest : 8;
} Ov000BlendConfig;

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
    /* 0x08 */ Ov000BlendConfig mainBlend;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ Ov000BlendConfig subBlend;
} Ov000GfxState;

typedef struct Ov000FieldStateCB0 {
    /* 0x000 */ u8 unk_00[0xCB0];
    /* 0xCB0 */ struct {
        u32 unk_0_19 : 20;
        u32 bit20 : 1;
        u32 bit21 : 1;
        u32 rest : 10;
    } flags_CB0;
} Ov000FieldStateCB0;

typedef struct Ov000Unk217F660 {
    /* 0x000 */ u8 unk_00[0xEC];
    /* 0x0EC */ vu16 unk_EC;
    /* 0x0EE */ vu16 unk_EE;
    /* 0x0F0 */ vu16 unk_F0;
    /* 0x0F2 */ vu16 unk_F2;
    /* 0x0F4 */ vu16 unk_F4;
    /* 0x0F6 */ vu16 unk_F6;
    /* 0x0F8 */ u8 unk_F8[0x34];
    /* 0x12C */ union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 unk_1_6 : 6;
            u32 bit7 : 1;
            u32 bit8 : 1;
            u32 rest : 23;
        } bits;
    } flags_12C;
} Ov000Unk217F660;

typedef struct Ov000FieldFadeState {
    /* 0x00 */ u8 unk_00[0x1A];
    /* 0x1A */ struct {
        u16 bits0_5 : 6;
        u16 bit6 : 1;
        u16 rest : 9;
    } flags_1A;
} Ov000FieldFadeState;

typedef struct Ov000Unk217D760 {
    /* 0x00 */ u8 unk_00[0xF4];
    /* 0xF4 */ u16 unk_F4;
    /* 0xF6 */ u8 unk_F6[0x06];
    /* 0xFC */ s16 unk_FC;
    /* 0xFE */ s16 unk_FE;
} Ov000Unk217D760;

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

typedef struct Ov000CamPos {
    s16 x;
    s16 y;
} Ov000CamPos;

typedef struct Ov000ActorCam {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ u16 unk_64;
} Ov000ActorCam;

extern Ov000GfxState data_02153660;
extern Ov000Unk217D760 data_0217d760;
extern Ov000FieldFadeState data_0217d860;
extern Ov000Unk217F660 data_0217f660;
extern vu16 data_ov000_02200360[];

extern void MapLayerBankB_GetActiveScrollPos(Ov000CamPos *outPos);
extern void MapLayerBankA_GetActiveScrollPos(Ov000CamPos *outPos);
extern void MapLayerBankB_DisableAutoScroll(void);
extern void MapLayerBankA_DisableAutoScroll(void);
extern void MapLayerBankB_EnableAutoScroll(s16 arg0, u16 arg1, u16 arg2, u16 arg3);
extern void MapLayerBankA_EnableAutoScroll(s16 arg0, u16 arg1, u16 arg2, u16 arg3);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021ccac0(u16 arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4);
extern void func_ov000_021ccb08(u16 arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4);
extern void func_ov000_021d2e68(u16 arg0, u16 arg1, Ov000CamPos *pos);
extern void func_ov000_021d7900(u16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void func_ov000_021d7ca4(u16 arg0);
extern void func_ov000_021d7d28(u16 arg0);
extern Ov000ActorCam *func_ov000_021e7fe8(s32 index);
extern Ov000ActorCam *func_ov000_021e80b4(s32 index);

s32 func_ov000_021be9d4(void);
s32 func_ov000_021be824(s32 *args);
s32 func_ov000_021be7b4(void);
s32 ScriptSys_SetCameraOffset(s32 *args);
s32 ScriptSys_SetCameraTargetActor(s32 *args);
s32 ScriptSys_FadeBlendAlpha(s32 *args);
s32 ScriptSys_SetBlendControl(s32 *args);
s32 ScriptSys_SetBlendAlpha(s32 *args);
void ScriptSys_SetBlendBrightness(s32 *args);
s32 func_ov000_021bde74(s32 *args);
s32 func_ov000_021bddc4(s32 *args);
s32 func_ov000_021bdd34(s32 *args);

s32 func_ov000_021be9d4(void) {
    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        data_02181660.flags_CB0 &= ~0x200000;
    } else {
        data_02181660.flags_CB0 &= ~0x100000;
        if (data_0217f660.flags_12C.bits.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            data_02181660.flags_CB0 &= ~0x200000;
        }
    }
    return 0;
}

s32 func_ov000_021be824(s32 *args) {
    s32 arg3 = func_ov000_021bbe8c(args, 3);
    u16 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg2 >= 10) {
        if (arg2 >= 30) {
            arg2 -= 30;
            data_0217f660.flags_12C.bits.bit7 = 0;
            data_0217f660.flags_12C.bits.bit8 = 1;
        } else if (arg2 >= 20) {
            arg2 -= 20;
            data_0217f660.flags_12C.bits.bit7 = 1;
            data_0217f660.flags_12C.bits.bit8 = 0;
        } else {
            arg2 -= 10;
            data_0217f660.flags_12C.bits.bit7 = 1;
            data_0217f660.flags_12C.bits.bit8 = 1;
        }
    } else {
        data_0217f660.flags_12C.bits.bit7 = 0;
        data_0217f660.flags_12C.bits.bit8 = 0;
    }

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        if (arg2 < 3) {
            MapLayerBankB_EnableAutoScroll((s16)arg3, arg2, arg1, arg0);
        }
    } else {
        if (arg2 < 3) {
            MapLayerBankA_EnableAutoScroll((s16)arg3, arg2, arg1, arg0);
            if (data_0217f660.flags_12C.bits.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
                MapLayerBankB_EnableAutoScroll((s16)arg3, arg2, arg1, arg0);
            }
        }
    }
    return 0;
}

s32 func_ov000_021be7b4(void) {
    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        MapLayerBankB_DisableAutoScroll();
    } else {
        MapLayerBankA_DisableAutoScroll();
        if (data_0217f660.flags_12C.bits.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            MapLayerBankB_DisableAutoScroll();
        }
    }
    return 0;
}

s32 ScriptSys_SetCameraOffset(s32 *args) {
    Ov000CamPos pos;
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    s16 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        MapLayerBankB_GetActiveScrollPos(&pos);
    } else if (data_0217f660.flags_12C.bits.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
        MapLayerBankB_GetActiveScrollPos(&pos);
    } else {
        MapLayerBankA_GetActiveScrollPos(&pos);
    }
    data_0217d760.unk_FC = arg1 - pos.x;
    data_0217d760.unk_FE = arg0 - pos.y;
    data_0217d860.flags_1A.bit6 = 1;
    return 0;
}

s32 ScriptSys_SetCameraTargetActor(s32 *args) {
    s32 arg0 = func_ov000_021bbe8c(args, 0);
    Ov000ActorCam *actor;

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        actor = func_ov000_021e7fe8(arg0);
        if (actor == NULL) {
            return 0;
        }
    } else {
        actor = func_ov000_021e80b4(arg0);
        if (actor == NULL) {
            return 0;
        }
    }
    data_0217d760.unk_F4 = actor->unk_64;
    data_0217d860.flags_1A.bit6 = 0;
    return 0;
}

s32 ScriptSys_FadeBlendAlpha(s32 *args) {
    s32 val3;
    s32 val2;
    s32 val1;
    s32 val0;
    u16 arg4 = func_ov000_021bbe8c(args, 4);
    s16 arg3 = func_ov000_021bbe8c(args, 3);
    s16 arg2 = func_ov000_021bbe8c(args, 2);
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    s16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg3 == -1) {
        if (((ScriptVMContextBits *)&data_02183260)->b9) {
            val3 = data_02153660.subBlend.eva;
        } else {
            val3 = data_02153660.mainBlend.eva;
        }
    } else {
        val3 = (s16)((arg3 >= 0x10) ? 0x10 : arg3);
    }

    if (arg2 == -1) {
        if (((ScriptVMContextBits *)&data_02183260)->b9) {
            val2 = data_02153660.subBlend.evb;
        } else {
            val2 = data_02153660.mainBlend.evb;
        }
    } else {
        val2 = (s16)((arg2 >= 0x10) ? 0x10 : arg2);
    }

    if (arg1 == -1) {
        if (((ScriptVMContextBits *)&data_02183260)->b9) {
            val1 = data_02153660.subBlend.eva;
        } else {
            val1 = data_02153660.mainBlend.eva;
        }
    } else {
        val1 = (s16)((arg1 >= 0x10) ? 0x10 : arg1);
    }

    if (arg0 == -1) {
        if (((ScriptVMContextBits *)&data_02183260)->b9) {
            val0 = data_02153660.subBlend.evb;
        } else {
            val0 = data_02153660.mainBlend.evb;
        }
    } else {
        val0 = (s16)((arg0 >= 0x10) ? 0x10 : arg0);
    }

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        func_ov000_021ccac0(arg4, (u16)val3, (u16)val2, (u16)val1, (u16)val0);
    } else {
        u16 a3 = val3;
        u16 a2 = val2;
        u16 a1 = val1;
        u16 a0 = val0;
        func_ov000_021ccb08(arg4, a3, a2, a1, a0);
        if (data_0217f660.flags_12C.bits.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            func_ov000_021ccac0(arg4, a3, a2, a1, a0);
        }
    }
    return 0;
}

s32 ScriptSys_SetBlendControl(s32 *args) {
    s16 arg2 = func_ov000_021bbe8c(args, 2);
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    s16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg2 == -1) {
        if (((ScriptVMContextBits *)&data_02183260)->b9) {
            arg2 = data_02153660.subBlend.mode << 6;
        } else {
            arg2 = data_02153660.mainBlend.mode << 6;
        }
    } else {
        arg2 &= 3;
    }

    if (arg1 == -1) {
        if (((ScriptVMContextBits *)&data_02183260)->b9) {
            arg1 = (data_02153660.subBlend.b16 << 1) |
                   (data_02153660.subBlend.b17 << 2) |
                   (data_02153660.subBlend.b18 << 3) |
                   (data_02153660.subBlend.b19 << 4);
        } else {
            arg1 = (data_02153660.mainBlend.b16 << 1) |
                   (data_02153660.mainBlend.b17 << 2) |
                   (data_02153660.mainBlend.b18 << 3) |
                   (data_02153660.mainBlend.b19 << 4);
        }
    } else if (arg1 != -2) {
        arg1 &= 0x3F;
    }

    if (arg0 == -1) {
        if (((ScriptVMContextBits *)&data_02183260)->b9) {
            arg0 = (data_02153660.subBlend.b20 << 9) |
                   (data_02153660.subBlend.b21 << 10) |
                   (data_02153660.subBlend.b22 << 11) |
                   (data_02153660.subBlend.b23 << 12);
        } else {
            arg0 = (data_02153660.mainBlend.b20 << 9) |
                   (data_02153660.mainBlend.b21 << 10) |
                   (data_02153660.mainBlend.b22 << 11) |
                   (data_02153660.mainBlend.b23 << 12);
        }
    } else {
        arg0 &= 0x3F;
    }

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        data_0217f660.unk_F2 = arg1 | (arg2 << 6) | (arg0 << 8);
        data_ov000_02200360[0x32] = data_0217f660.unk_F2;
    } else {
        data_0217f660.unk_EC = arg1 | (arg2 << 6) | (arg0 << 8);
        data_ov000_02200360[0] = data_0217f660.unk_EC;
        if (data_0217f660.flags_12C.bits.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            data_0217f660.unk_F2 = data_ov000_02200360[0];
            data_ov000_02200360[0x32] = data_0217f660.unk_F2;
        }
    }
    return 0;
}

s32 ScriptSys_SetBlendAlpha(s32 *args) {
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    s16 arg0 = func_ov000_021bbe8c(args, 0);
    s32 val1;
    s32 val0;

    if (arg1 == -1) {
        if (((ScriptVMContextBits *)&data_02183260)->b9) {
            val1 = data_02153660.subBlend.eva;
        } else {
            val1 = data_02153660.mainBlend.eva;
        }
    } else {
        val1 = (s16)((arg1 >= 0x10) ? 0x10 : arg1);
    }

    if (arg0 == -1) {
        if (((ScriptVMContextBits *)&data_02183260)->b9) {
            val0 = data_02153660.subBlend.evb;
        } else {
            val0 = data_02153660.mainBlend.evb;
        }
    } else {
        val0 = (s16)((arg0 >= 0x10) ? 0x10 : arg0);
    }

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        data_0217f660.unk_F4 = val1 | (val0 << 8);
        data_ov000_02200360[0x33] = data_0217f660.unk_F4;
    } else {
        data_0217f660.unk_EE = val1 | (val0 << 8);
        data_ov000_02200360[1] = data_0217f660.unk_EE;
        if (data_0217f660.flags_12C.bits.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
            data_0217f660.unk_F4 = data_ov000_02200360[1];
            data_ov000_02200360[0x33] = data_0217f660.unk_F4;
        }
    }
    return 0;
}

void ScriptSys_SetBlendBrightness(s32 *args) {
    s32 val;
    s16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg0 == -1) {
        if (((ScriptVMContextBits *)&data_02183260)->b9) {
            val = data_02153660.subBlend.evy;
        } else {
            val = data_02153660.mainBlend.evy;
        }
    } else {
        val = (s16)((arg0 >= 0x10) ? 0x10 : arg0);
    }

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        data_0217f660.unk_F6 = val;
        data_ov000_02200360[0x34] = data_0217f660.unk_F6;
        return;
    }
    data_0217f660.unk_F0 = val;
    data_ov000_02200360[2] = data_0217f660.unk_F0;
    if (!data_0217f660.flags_12C.bits.bit0) {
        return;
    }
    if (data_02153660.flags_00.bits.bits24_25 == 1) {
        data_0217f660.unk_F6 = data_ov000_02200360[2];
        data_ov000_02200360[0x34] = data_0217f660.unk_F6;
    }
}

s32 func_ov000_021bde74(s32 *args) {
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&data_02183260)->b9) {
        func_ov000_021d7ca4(arg0);
    } else {
        func_ov000_021d7d28(arg0);
    }
    return 0;
}

s32 func_ov000_021bddc4(s32 *args) {
    Ov000CamPos pos;
    Ov000CamPos camPos;
    u16 arg3;
    u16 arg0;

    MapLayerBankA_GetActiveScrollPos(&camPos);
    arg3 = func_ov000_021bbe8c(args, 3);
    pos.x = func_ov000_021bbe8c(args, 2);
    pos.y = func_ov000_021bbe8c(args, 1);
    arg0 = func_ov000_021bbe8c(args, 0);
    switch (arg0) {
    case 1:
        pos.x -= camPos.x;
        pos.y -= camPos.y;
        break;
    case 2:
        pos.y -= 0xD0;
        break;
    }
    func_ov000_021d2e68(arg3, arg0, &pos);
    return 0;
}

s32 func_ov000_021bdd34(s32 *args) {
    u16 arg5 = func_ov000_021bbe8c(args, 5);
    s32 arg4 = func_ov000_021bbe8c(args, 4);
    s32 arg3 = func_ov000_021bbe8c(args, 3);
    s32 arg2 = func_ov000_021bbe8c(args, 2);
    s32 arg1 = func_ov000_021bbe8c(args, 1);
    s32 arg0 = func_ov000_021bbe8c(args, 0);

    func_ov000_021d7900(arg5, arg4, arg3, arg2, arg1, arg0);
    return 0;
}

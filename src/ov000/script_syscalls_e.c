/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "field_dialog.h"
#include "script.h"
#include "game_state.h"



extern u8 g_FieldMainPalWork[];
extern u8 g_FieldSubPalWork[];
extern u8 data_ov000_02311564[];
extern u8 data_ov000_02311964[];
extern u8 data_ov000_0231dd64[];
extern u8 data_ov000_0231e164[];

extern void func_ov000_021ab328(void);
extern void func_ov000_021ab474(void);
extern void func_ov000_021b62f8(s32 index, void *dst);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void Field_PalLoadSubBg(void);
extern void Field_PalLoadMainBg(void);
extern void Field_ApplySubPalBlend(s32 kind, u16 arg1);
extern void Field_ApplyMainPalBlend(s32 kind, u16 arg1);
extern void Field_StartSubPalFade(s32 mode, s32 kind, u16 arg2, u16 arg3);
extern void Field_StartMainPalFade(s32 mode, s32 kind, u16 arg2, u16 arg3);
extern FieldActor *func_ov000_021e7fe8(s32 index);
extern FieldActor *func_ov000_021e80b4(s32 index);
extern void func_ov000_021eb070(FieldActor *actor);
extern void func_ov000_021eb0a4(FieldActor *actor, u16 arg1);

s32 func_ov000_021bfa08(s32 *args);
s32 func_ov000_021bf8d4(s32 *args);
s32 func_ov000_021bf74c(s32 *args);
s32 func_ov000_021bf618(s32 *args);
s32 func_ov000_021bf4d4(s32 *args);
s32 func_ov000_021bf3e4(s32 *args);
s32 func_ov000_021bf1dc(s32 *args);
s32 func_ov000_021bf070(s32 *args);
s32 func_ov000_021beea0(s32 *args);
s32 func_ov000_021bedbc(s32 *args);
s32 func_ov000_021bec0c(s32 *args);
s32 func_ov000_021beb90(s32 *args);
s32 func_ov000_021bea50(s32 *args);

s32 func_ov000_021bfa08(s32 *args) {
    s32 kind;
    u16 arg5 = func_ov000_021bbe8c(args, 5);
    u16 arg4 = func_ov000_021bbe8c(args, 4);
    u16 arg3 = func_ov000_021bbe8c(args, 3);

    if (arg5 == 0 || arg5 == 2) {
        kind = 6;
    } else {
        kind = 7;
    }
    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        g_FieldEventState.unk_3C = func_ov000_021bbe8c(args, 2);
        g_FieldEventState.unk_3E = func_ov000_021bbe8c(args, 1);
        g_FieldEventState.unk_40 = func_ov000_021bbe8c(args, 0);
        Field_StartSubPalFade(arg5, kind, arg4, arg3);
    } else {
        g_FieldEventState.unk_0C = func_ov000_021bbe8c(args, 2);
        g_FieldEventState.unk_0E = func_ov000_021bbe8c(args, 1);
        g_FieldEventState.unk_10 = func_ov000_021bbe8c(args, 0);
        Field_StartMainPalFade(arg5, kind, arg4, arg3);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            g_FieldEventState.unk_3C = g_FieldEventState.unk_0C;
            g_FieldEventState.unk_3E = g_FieldEventState.unk_0E;
            g_FieldEventState.unk_40 = g_FieldEventState.unk_10;
            Field_StartSubPalFade(arg5, kind, arg4, arg3);
        }
    }
    return 0;
}

s32 func_ov000_021bf8d4(s32 *args) {
    u16 arg3 = func_ov000_021bbe8c(args, 3);

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        g_FieldEventState.unk_3C = func_ov000_021bbe8c(args, 2);
        g_FieldEventState.unk_3E = func_ov000_021bbe8c(args, 1);
        g_FieldEventState.unk_40 = func_ov000_021bbe8c(args, 0);
        Field_ApplySubPalBlend(6, arg3);
    } else {
        g_FieldEventState.unk_0C = func_ov000_021bbe8c(args, 2);
        g_FieldEventState.unk_0E = func_ov000_021bbe8c(args, 1);
        g_FieldEventState.unk_10 = func_ov000_021bbe8c(args, 0);
        Field_ApplyMainPalBlend(6, arg3);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            g_FieldEventState.unk_3C = g_FieldEventState.unk_0C;
            g_FieldEventState.unk_3E = g_FieldEventState.unk_0E;
            g_FieldEventState.unk_40 = g_FieldEventState.unk_10;
            Field_ApplySubPalBlend(6, arg3);
        }
    }
    return 0;
}

s32 func_ov000_021bf74c(s32 *args) {
    s32 kind;
    u16 arg5 = func_ov000_021bbe8c(args, 5);
    u16 arg4 = func_ov000_021bbe8c(args, 4);
    u16 arg3 = func_ov000_021bbe8c(args, 3);

    if (arg5 == 0 || arg5 == 2) {
        kind = 10;
    } else {
        kind = 11;
    }
    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        g_FieldEventState.unk_3C = func_ov000_021bbe8c(args, 2);
        g_FieldEventState.unk_3E = func_ov000_021bbe8c(args, 1);
        g_FieldEventState.unk_40 = func_ov000_021bbe8c(args, 0);
        Field_StartSubPalFade(arg5, kind, arg4, arg3);
    } else {
        g_FieldEventState.unk_0C = func_ov000_021bbe8c(args, 2);
        g_FieldEventState.unk_0E = func_ov000_021bbe8c(args, 1);
        g_FieldEventState.unk_10 = func_ov000_021bbe8c(args, 0);
        Field_StartMainPalFade(arg5, kind, arg4, arg3);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            g_FieldEventState.unk_3C = g_FieldEventState.unk_0C;
            g_FieldEventState.unk_3E = g_FieldEventState.unk_0E;
            g_FieldEventState.unk_40 = g_FieldEventState.unk_10;
            Field_StartSubPalFade(arg5, kind, arg4, arg3);
        }
    }
    return 0;
}

s32 func_ov000_021bf618(s32 *args) {
    u16 arg3 = func_ov000_021bbe8c(args, 3);

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        g_FieldEventState.unk_3C = func_ov000_021bbe8c(args, 2);
        g_FieldEventState.unk_3E = func_ov000_021bbe8c(args, 1);
        g_FieldEventState.unk_40 = func_ov000_021bbe8c(args, 0);
        Field_ApplySubPalBlend(10, arg3);
    } else {
        g_FieldEventState.unk_0C = func_ov000_021bbe8c(args, 2);
        g_FieldEventState.unk_0E = func_ov000_021bbe8c(args, 1);
        g_FieldEventState.unk_10 = func_ov000_021bbe8c(args, 0);
        Field_ApplyMainPalBlend(10, arg3);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            g_FieldEventState.unk_3C = g_FieldEventState.unk_0C;
            g_FieldEventState.unk_3E = g_FieldEventState.unk_0E;
            g_FieldEventState.unk_40 = g_FieldEventState.unk_10;
            Field_ApplySubPalBlend(10, arg3);
        }
    }
    return 0;
}

s32 func_ov000_021bf4d4(s32 *args) {
    void *buf;
    s32 kind;
    u16 arg3 = func_ov000_021bbe8c(args, 3);
    u16 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg3 == 0 || arg3 == 2) {
        kind = 8;
    } else {
        kind = 9;
    }
    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        buf = data_ov000_0231e164;
        func_ov000_021b62f8(arg0, buf);
        g_FieldState.unk_C38 = buf;
        Field_StartSubPalFade(arg3, kind, arg2, arg1);
    } else {
        buf = data_ov000_0231dd64;
        func_ov000_021b62f8(arg0, buf);
        g_FieldState.unk_C08 = buf;
        Field_StartMainPalFade(arg3, kind, arg2, arg1);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            g_FieldState.unk_C38 = g_FieldState.unk_C08;
            Field_StartSubPalFade(arg3, kind, arg2, arg1);
        }
    }
    return 0;
}

s32 func_ov000_021bf3e4(s32 *args) {
    void *buf;
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        buf = data_ov000_0231e164;
        func_ov000_021b62f8(arg0, buf);
        g_FieldState.unk_C38 = buf;
        Field_ApplySubPalBlend(8, arg1);
    } else {
        buf = data_ov000_0231dd64;
        func_ov000_021b62f8(arg0, buf);
        g_FieldState.unk_C08 = buf;
        Field_ApplyMainPalBlend(8, arg1);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            g_FieldState.unk_C38 = g_FieldState.unk_C08;
            Field_ApplySubPalBlend(8, arg1);
        }
    }
    return 0;
}

s32 func_ov000_021bf1dc(s32 *args) {
    s16 arg0 = func_ov000_021bbe8c(args, 0);

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        if (arg0 != -1) {
            func_ov000_021b62f8((u16)arg0, data_ov000_02311964);
        }
        g_FieldGfxState.unk_34 = data_ov000_02311964;
        Field_PalLoadSubBg();
    } else {
        if (arg0 != -1) {
            func_ov000_021b62f8((u16)arg0, data_ov000_02311564);
        }
        g_FieldGfxState.unk_30 = data_ov000_02311564;
        Field_PalLoadMainBg();
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            g_FieldGfxState.unk_34 = g_FieldGfxState.unk_30;
            Field_PalLoadSubBg();
        }
    }
    if (((ScriptVMContextBits *)&g_ScriptVM)->b6) {
        switch (((ScriptVMContextBits *)&g_ScriptVM)->state) {
        case 2:
        case 3:
            if (g_FieldTransitionState.unk_F0 == 2) {
                if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
                    Mem_Fill(g_FieldSubPalWork, 0x400, 0xFFFFFFFF);
                } else {
                    Mem_Fill(g_FieldMainPalWork, 0x400, 0xFFFFFFFF);
                    if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
                        Mem_Fill(g_FieldSubPalWork, 0x400, 0xFFFFFFFF);
                    }
                }
            } else {
                if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
                    Mem_Zero(g_FieldSubPalWork, 0x400);
                } else {
                    Mem_Zero(g_FieldMainPalWork, 0x400);
                    if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
                        Mem_Zero(g_FieldSubPalWork, 0x400);
                    }
                }
            }
            break;
        }
    }
    return 0;
}

s32 func_ov000_021bf070(s32 *args) {
    s32 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    s16 arg0 = func_ov000_021bbe8c(args, 0);
    FieldActor *actor2 = NULL;
    FieldActor *actor1;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        actor1 = func_ov000_021e7fe8(arg2);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg2);
        if (actor1 == NULL) {
            return 0;
        }
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            actor2 = func_ov000_021e7fe8(arg2);
            if (actor2 == NULL) {
                return 0;
            }
        }
    }
    func_ov000_021eb0a4(actor1, arg1);
    if (arg0 == 0) {
        actor1->flags_48.bit1 = 1;
    } else if (arg0 == 1) {
        actor1->flags_48.bit2 = 1;
    }
    if (actor2 != NULL) {
        func_ov000_021eb0a4(actor2, arg1);
        actor2->flags_48.bit2 = actor1->flags_48.bit2;
        actor2->flags_48.bit1 = actor1->flags_48.bit1;
    }
    g_FieldMapRenderState.flags_1E4.bits.bit10 = 1;
    return 0;
}

s32 func_ov000_021beea0(s32 *args) {
    s32 arg4 = func_ov000_021bbe8c(args, 4);
    u16 arg3 = func_ov000_021bbe8c(args, 3);
    s16 arg2 = func_ov000_021bbe8c(args, 2);
    u16 arg1 = func_ov000_021bbe8c(args, 1);
    u16 arg0 = func_ov000_021bbe8c(args, 0);
    FieldActor *actor2 = NULL;
    FieldActor *actor1;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        actor1 = func_ov000_021e7fe8(arg4);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg4);
        if (actor1 == NULL) {
            return 0;
        }
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            actor2 = func_ov000_021e7fe8(arg4);
            if (actor2 == NULL) {
                return 0;
            }
        }
    }
    func_ov000_021eb0a4(actor1, arg3);
    if (arg2 == 1) {
        actor1->flags_48.bit2 = 1;
    } else if (arg2 == 2) {
        actor1->flags_48.bit1 = 1;
    }
    actor1->unk_46 = arg1;
    actor1->flags_48.bits8_9 = arg0;
    if (actor2 != NULL) {
        func_ov000_021eb0a4(actor2, arg3);
        actor2->flags_48.bit2 = actor1->flags_48.bit2;
        actor2->flags_48.bit1 = actor1->flags_48.bit1;
        actor2->unk_46 = actor1->unk_46;
        actor2->flags_48.bits8_9 = actor1->flags_48.bits8_9;
    }
    g_FieldMapRenderState.flags_1E4.bits.bit10 = 1;
    return 0;
}

s32 func_ov000_021bedbc(s32 *args) {
    s32 arg0 = func_ov000_021bbe8c(args, 0);
    FieldActor *actor2 = NULL;
    FieldActor *actor1;

    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        actor1 = func_ov000_021e7fe8(arg0);
        if (actor1 == NULL) {
            return 0;
        }
    } else {
        actor1 = func_ov000_021e80b4(arg0);
        if (actor1 == NULL) {
            return 0;
        }
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            actor2 = func_ov000_021e7fe8(arg0);
            if (actor2 == NULL) {
                return 0;
            }
        }
    }
    func_ov000_021eb070(actor1);
    if (actor2 != NULL) {
        func_ov000_021eb070(actor2);
    }
    g_FieldMapRenderState.flags_1E4.bits.bit9 = g_FieldOverlayFlagA.flags_8C.bit0;
    return 0;
}

s32 func_ov000_021bec0c(s32 *args) {
    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        g_FieldState.flags_CB0.bits.bit15 = 1;
        g_FieldEventState.unk_76 = -3;
        g_FieldState.flags_CB0.bits.bits18_19 =
            func_ov000_021bbe8c(args, 3);
        g_FieldEventState.unk_72 = func_ov000_021bbe8c(args, 2);
        g_FieldEventState.unk_6C = func_ov000_021bbe8c(args, 1);
        g_FieldEventState.unk_6E = func_ov000_021bbe8c(args, 0);
        func_ov000_021ab328();
    } else {
        g_FieldState.flags_CB0.bits.bit14 = 1;
        g_FieldEventState.unk_74 = -3;
        g_FieldState.flags_CB0.bits.bits16_17 =
            func_ov000_021bbe8c(args, 3);
        g_FieldEventState.unk_70 = func_ov000_021bbe8c(args, 2);
        g_FieldEventState.unk_68 = func_ov000_021bbe8c(args, 1);
        g_FieldEventState.unk_6A = func_ov000_021bbe8c(args, 0);
        func_ov000_021ab474();
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            g_FieldState.flags_CB0.bits.bit15 = 1;
            g_FieldState.flags_CB0.bits.bits18_19 =
                g_FieldState.flags_CB0.bits.bits16_17;
            g_FieldEventState.unk_76 = -1;
            g_FieldEventState.unk_72 = g_FieldEventState.unk_70;
            g_FieldEventState.unk_6C = g_FieldEventState.unk_68;
            g_FieldEventState.unk_6E = g_FieldEventState.unk_6A;
            func_ov000_021ab328();
        }
    }
    return 0;
}

s32 func_ov000_021beb90(s32 *args) {
    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        g_FieldState.flags_CB0.raw &= ~0x8000;
    } else {
        g_FieldState.flags_CB0.raw &= ~0x4000;
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            g_FieldState.flags_CB0.raw &= ~0x8000;
        }
    }
    return 0;
}

s32 func_ov000_021bea50(s32 *args) {
    if (((ScriptVMContextBits *)&g_ScriptVM)->b9) {
        g_FieldState.flags_CB0.raw |= 0x200000;
        g_FieldEventState.unk_82 = 0;
        g_FieldEventState.unk_80 = func_ov000_021bbe8c(args, 2);
        g_FieldEventState.unk_84 = func_ov000_021bbe8c(args, 1);
        g_FieldEventState.unk_86 = func_ov000_021bbe8c(args, 0);
    } else {
        g_FieldState.flags_CB0.raw |= 0x100000;
        g_FieldEventState.unk_7A = 0;
        g_FieldEventState.unk_78 = func_ov000_021bbe8c(args, 2);
        g_FieldEventState.unk_7C = func_ov000_021bbe8c(args, 1);
        g_FieldEventState.unk_7E = func_ov000_021bbe8c(args, 0);
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            u16 v7E = g_FieldEventState.unk_7E;
            u16 v7C = g_FieldEventState.unk_7C;
            u16 v78 = g_FieldEventState.unk_78;
            g_FieldState.flags_CB0.raw |= 0x200000;
            g_FieldEventState.unk_82 = 0;
            g_FieldEventState.unk_80 = v78;
            g_FieldEventState.unk_84 = v7C;
            g_FieldEventState.unk_86 = v7E;
        }
    }
    return 0;
}

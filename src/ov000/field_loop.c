#include "field_core.h"
#include "arm9_common.h"
#include "field_map.h"
#include "field_actor.h"
#include "field_dialog.h"
#include "game_state.h"
#include "gfx.h"

typedef struct Ov000Unk220B960 {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ u16 unk_60;
} Ov000Unk220B960;

typedef struct Ov000Unk2225B60 {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 rest : 15;
        } bits;
    } flags_78;
} Ov000Unk2225B60;

extern vu16 g_FieldHdmaWork[];
extern PadState g_FieldPadState;
extern TouchState g_FieldTouchState;
extern Ov000Unk220B960 g_FieldDialogQueue;
extern Ov000Unk2225B60 data_ov000_02225b60;
extern u8 data_ov000_022e1544[];

extern void func_02002a44(PadState *pad);
extern void Touch_UpdateState(TouchState *touch);
extern void func_02002da8(PadState *pad);

extern void func_ov000_021989f4(void *arg0);
extern void func_ov000_02199abc(void);
extern void func_ov000_0219b424(void);
extern void func_ov000_0219c318(u16 arg0);
extern void func_ov000_0219c3a4(u16 arg0);
extern void func_ov000_0219c614(u16 arg0);
extern void func_ov000_0219e6bc(void);
extern void func_ov000_021a020c(void);
extern void func_ov000_021a02dc(void);
extern void func_ov000_021a49f8(PadState *pad, TouchState *touch);
extern void func_ov000_021a5018(PadState *pad, TouchState *touch);
extern void func_ov000_021a60f4(PadState *pad, TouchState *touch);
extern void func_ov000_021ac5d0(void);
extern void func_ov000_021ac710(void);
extern void func_ov000_021b3fa0(void);
extern void func_ov000_021b41d4(void);
extern void DialogBubble_UpdateActive(void);
extern void Dialog_UpdateLines(void);
extern void Field_UpdateDialogueFrame(void);
extern void Field_PalResetSub(void);
extern void Field_PalResetMain(void);
extern void Field_ClearWarpExitFlags(void);
extern void Field_SetupPartyWarpExit(void);
extern void Field_StartWarpWalkOut(void);
extern void FieldEff_UpdateAllSystems(void);
extern s32 FieldParty_FindMemberSlot(s32 arg0);
extern void FieldOam_RenderSub(void);
extern void FieldOam_RenderMain(void);
extern void FieldOam_CommitSubSlots(void);
extern void FieldOam_CommitMainSlots(void);
extern void FieldOam_ResetCounts(void);
extern void func_ov000_021edca4(PadState *pad, TouchState *touch);
extern void func_ov000_021ee504(void);
extern void func_ov000_021ef4c0(void);
extern void func_ov000_021f02c4(PadState *pad);
extern void func_ov000_021f0844(void);
extern void func_ov000_021f08cc(u16 arg0);
extern void func_ov000_021f2c08(void);
extern void func_ov000_021f2ed8(void);
extern void func_ov000_021f3b94(void);
extern void func_ov000_021f5220(void);

void Field_WarpTransition(s32 arg0);
void Field_EnterMenu(void);
void Field_OpenOverlaySubMenu(void);
void Field_FadeOutToWhiteAndClear(void);
void Field_WaitDialogueEnd(void);
void Field_UpdateFrame(void);
void func_ov000_02196768(PadState *pad);
void func_ov000_02196764(PadState *pad);
void Field_DispatchInput(PadState *pad, TouchState *touch);
void func_ov000_021965b4(void);
void Field_UpdateSubsystems(void);
void Field_RequestExit(s32 reason);
void func_ov000_021964c0(void);

static inline u16 Field_DisableIrq(void) {
    u16 prev = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 0;
    return prev;
}

static inline u16 Field_EnableIrq(void) {
    u16 prev = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    return prev;
}

/* Reverse emission order for mwccarm 1.2/sp4 */

void Field_WarpTransition(s32 arg0) {
    u32 flagD8;
    u32 flag910;
    s32 flagA;
    u16 savedMode;

    Field_WaitDialogueEnd();
    savedMode = g_FieldGfxState.flags_00.bits.mode;
    if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
        flagA = 1;
    } else {
        flagA = 0;
    }
    flagD8 = 0;
    flag910 = g_FieldWorkState.flags_910.bits.bit0;
    if (arg0 != 0) {
        Field_StartWarpWalkOut();
        func_ov000_021f08cc(g_FieldFadeState.unk_06);
        flagD8 = g_FieldFadeState.flags_1A.bits.bit5;
        g_FieldGfxState.flags_00.bits.mode = 4;
        func_ov000_021b3fa0();
        if (!g_FieldWorkState.flags_910.bits.bit0) {
            func_020029c8();
            func_ov000_02199abc();
        }
        if (g_FieldGfxState.flags_00.bits.bit29) {
            Field_WaitDialogueEnd();
        }
    } else {
        func_ov000_021f0844();
    }

    func_ov000_0219c614(g_FieldFadeState.unk_06);
    g_FieldHdmaWork[0] = g_FieldCtrlState.unk_EC;
    g_FieldHdmaWork[1] = g_FieldCtrlState.unk_EE;
    g_FieldHdmaWork[2] = g_FieldCtrlState.unk_F0;
    if (g_FieldCtrlState.flags_12C.bits.bit0) {
        g_FieldHdmaWork[0x32] = g_FieldCtrlState.unk_F2;
        g_FieldHdmaWork[0x33] = g_FieldCtrlState.unk_F4;
        g_FieldHdmaWork[0x34] = g_FieldCtrlState.unk_F6;
    }

    if (g_FieldWorkState.flags_910.bits.bit0) {
        func_ov000_021f2ed8();
        g_FieldWorkState.flags_910.bits.bit1 = 0;
        g_FieldWorkState.flags_910.bits.bit0 = g_FieldWorkState.flags_910.bits.bit1;
    }

    if (g_FieldState.flags_CB0.bits.bit0 && savedMode != 1) {
        Field_PalResetMain();
        g_FieldCtrlState.flags_12C.bits.bit2 = 1;
        if (g_FieldCtrlState.flags_12C.bits.bit0) {
            Field_PalResetSub();
            g_FieldCtrlState.flags_12C.bits.bit4 = 1;
        }
        if (StoryFlag_Get(1135) != 0) {
            if (flag910 != 0) {
                StoryFlag_Set(1135, 0);
                flagD8 = 0;
            } else if (flagA && FieldParty_FindMemberSlot(10) != -1) {
                switch (g_FieldMapState.mapId) {
                case 0x4D:
                case 0x5D:
                case 0x90:
                case 0x12E:
                case 0x13C:
                case 0x142:
                case 0x1F8:
                case 0x202:
                    g_FieldCtrlState.flags_12C.bits.bit13 = 1;
                    Field_PalResetSub();
                    g_FieldCtrlState.flags_12C.bits.bit4 = 1;
                    break;
                }
            }
        }
        if (flag910 != 0) {
            g_GameState.lightDarkCounter = 0;
        }
        if (g_FieldGfxState.flags_00.bits.bits26_27 == 1 && flagD8 != 0) {
            Field_PalResetSub();
            g_FieldCtrlState.flags_12C.bits.bit4 = 1;
        }
    } else if (!g_FieldState.flags_CB0.bits.bit0 && arg0 != 0) {
        Field_SetupPartyWarpExit();
        g_FieldGfxState.flags_00.bits.mode = 3;
        func_ov000_021b41d4();
    }

    Field_ClearWarpExitFlags();
    if (g_FieldState.flags_CB0.bits.bit0) {
        g_FieldGfxState.flags_00.bits.mode = 1;
    } else {
        g_FieldGfxState.flags_00.bits.mode = savedMode;
    }
}

void Field_EnterMenu(void) {
    func_ov000_0219c3a4(g_FieldFadeState.unk_06);
    g_FieldHdmaWork[0] = g_FieldCtrlState.unk_EC;
    g_FieldHdmaWork[1] = g_FieldCtrlState.unk_EE;
    g_FieldHdmaWork[2] = g_FieldCtrlState.unk_F0;
    if (g_FieldWorkState.flags_910.bits.bit0) {
        if (g_FieldFadeState.unk_06 != 0x1F) {
            g_FieldWorkState.flags_910.bits.bit1 = 1;
        }
        func_ov000_021f2ed8();
        if (g_FieldWorkState.flags_910.bits.bit1) {
            g_FieldMapRenderState.flags_1F4 &= ~8U;
        }
        g_FieldWorkState.flags_910.bits.bit1 = 0;
        g_FieldWorkState.flags_910.bits.bit0 = g_FieldWorkState.flags_910.bits.bit1;
    }
    g_FieldGfxState.flags_00.bits.mode = 1;
}

void Field_OpenOverlaySubMenu(void) {
    func_ov000_0219c318(g_FieldFadeState.unk_08);
    g_FieldHdmaWork[0x32] = g_FieldCtrlState.unk_F2;
    g_FieldHdmaWork[0x33] = g_FieldCtrlState.unk_F4;
    g_FieldHdmaWork[0x34] = g_FieldCtrlState.unk_F6;
}

void Field_FadeOutToWhiteAndClear(void) {
    volatile u32 savedIE;
    volatile u16 savedDispstat;
    u16 savedMode;
    u16 i;

    Field_DisableIrq();
    savedIE = *(vu32 *)0x04000210;
    savedDispstat = *(vu16 *)0x04000004;
    Field_EnableIrq();

    savedMode = g_FieldGfxState.flags_00.bits.mode;
    func_ov000_0219b424();
    g_FieldGfxState.flags_00.bits.mode = 2;
    g_FieldCtrlState.flags_12C.bits.bit2 = 1;
    g_FieldDialogMiscState.flags_F8.bits.bit4 = 1;
    for (i = 0; i < g_FieldDialogQueue.unk_60; i++) {
        Field_UpdateFrame();
        func_020029c8();
        func_ov000_02199abc();
    }
    Mem_Zero((void *)0x06000000, 0x8000);
    Mem_Zero((void *)0x06020000, 0x800);
    g_FieldGfxState.flags_00.bits.mode = savedMode;
    g_FieldDialogMiscState.flags_F8.bits.bit4 = 0;
    g_FieldMapRenderState.flags_1E4.raw = (g_FieldMapRenderState.flags_1E4.raw & ~1U) | 1;
    func_ov000_021989f4(data_ov000_022e1544);

    Field_DisableIrq();
    *(vu32 *)0x04000210 = savedIE;
    *(vu16 *)0x04000004 = savedDispstat;
    Field_EnableIrq();
}

void Field_WaitDialogueEnd(void) {
    if (!g_FieldState.flags_CB0.bits.bit0) {
        return;
    }
    if (g_FieldState.flags_CB0.bits.bit1) {
        return;
    }
    g_FieldSubState.flags_A64.bits.bit3 = 1;
    do {
        Field_UpdateFrame();
        func_020029c8();
        func_ov000_02199abc();
    } while (g_FieldState.flags_CB0.bits.bit0);
    g_FieldSubState.flags_A64.bits.bit3 = 0;
}

void Field_UpdateFrame(void) {
    func_ov000_021965b4();
    func_02002da8(&g_FieldPadState);
    Touch_UpdateState(&g_FieldTouchState);
    func_ov000_021f3b94();
    if (g_FieldGfxState.flags_00.bits.mode == 2) {
        g_FieldGfxState.flags_08.raw |= 0x100;
        Dialog_UpdateLines();
        func_ov000_0219e6bc();
    }
    func_ov000_02196764(&g_FieldPadState);
    if (g_FieldGfxState.flags_00.bits.bit4 && !g_FieldGfxState.flags_00.bits.bit6) {
        return;
    }
    Field_UpdateDialogueFrame();
    func_ov000_021f5220();
    DialogBubble_UpdateActive();
    if (g_FieldGfxState.flags_00.bits.bit29 && g_FieldSubState.flags_A64.bits.bit0) {
        Field_UpdateSubsystems();
        return;
    }
    if (g_FieldSubState.flags_A64.bits.bit1) {
        Field_DispatchInput(&g_FieldPadState, &g_FieldTouchState);
    }
    Field_UpdateSubsystems();
    func_ov000_02196768(&g_FieldPadState);
    func_ov000_021964c0();
}

void func_ov000_02196768(PadState *pad) {
}

void func_ov000_02196764(PadState *pad) {
}

void Field_DispatchInput(PadState *pad, TouchState *touch) {
    if (g_FieldSubState.flags_A64.bits.bit2 && g_FieldGfxState.flags_00.bits.mode == 0) {
        func_ov000_021a60f4(pad, touch);
        return;
    }
    func_02002a44(pad);
    switch (g_FieldGfxState.flags_00.bits.mode) {
    case 0:
        func_ov000_021a60f4(pad, touch);
        break;
    case 1:
        func_ov000_021a5018(pad, touch);
        break;
    case 3:
        if (!g_FieldState.flags_CB0.bits.bit4 &&
            !g_FieldState.flags_CB0.bits.bit26) {
            break;
        }
        func_ov000_021a5018(pad, touch);
        break;
    case 4:
        if (!g_FieldState.flags_CB0.bits.bit4 &&
            !g_FieldState.flags_CB0.bits.bit25) {
            break;
        }
        func_ov000_021a5018(pad, touch);
        break;
    case 7:
        func_ov000_021a49f8(pad, touch);
        break;
    case 13:
        func_ov000_021edca4(pad, touch);
        break;
    case 14:
        func_ov000_021f02c4(pad);
        break;
    }
}

void func_ov000_021965b4(void) {
    g_FieldGfxState.flags_00.bits.bit6 = 0;
    g_FieldDialogRenderState.unk_7A = 0;
    FieldOam_ResetCounts();
}

void Field_UpdateSubsystems(void) {
    if (g_FieldDialogMiscState.flags_F8.bits.bit0 | data_ov000_02225b60.flags_78.bits.bit0) {
        g_FieldGfxState.flags_08.raw |= 0x100;
    }
    func_ov000_021ac710();
    func_ov000_021ac5d0();
    FieldOam_RenderMain();
    FieldOam_RenderSub();
    func_ov000_021ee504();
    func_ov000_021f2c08();
    func_ov000_021ef4c0();
    FieldEff_UpdateAllSystems();
    func_ov000_021a02dc();
    func_ov000_021a020c();
    FieldOam_CommitMainSlots();
    FieldOam_CommitSubSlots();
}

void Field_RequestExit(s32 reason) {
    g_FieldSubState.flags_A64.bits.bit0 = 1;
    ((vu16 *)&g_FieldExitReason)[0] = (u16)reason;
    ((vu16 *)&g_FieldExitReason)[1] = g_FieldGfxState.flags_00.bits.bit29;
    if (reason != 2 && reason != 4 && reason != 6) {
        return;
    }
    g_FieldTransitionState.unk_F2 = 0;
    g_FieldTransitionState.unk_F8 = 0xF;
}

void func_ov000_021964c0(void) {
}

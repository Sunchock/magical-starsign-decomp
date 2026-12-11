#include "field.h"
#include "game_state.h"
#include "gfx.h"

typedef union Ov000GfxFlags00 {
    u32 raw;
    struct {
        u32 mode : 4;
        u32 bit4 : 1;
        u32 bit5 : 1;
        u32 bit6 : 1;
        u32 unk_7_23 : 17;
        u32 unk_24_25 : 2;
        u32 unk_26_27 : 2;
        u32 bit28 : 1;
        u32 bit29 : 1;
        u32 unk_30_31 : 2;
    } bits;
} Ov000GfxFlags00;

typedef struct Ov000GfxState {
    /* 0x00 */ Ov000GfxFlags00 flags_00;
    /* 0x04 */ u32 flags_04;
    /* 0x08 */ u32 flags_08;
} Ov000GfxState;

typedef union Ov000FieldFlagsCB0 {
    u32 raw;
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 unk_2_3 : 2;
        u32 bit4 : 1;
        u32 unk_5_24 : 20;
        u32 bit25 : 1;
        u32 bit26 : 1;
        u32 unk_27_31 : 5;
    } bits;
} Ov000FieldFlagsCB0;

typedef union Ov000SubFlagsA64 {
    u32 raw;
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bit2 : 1;
        u32 bit3 : 1;
        u32 rest : 28;
    } bits;
} Ov000SubFlagsA64;

typedef struct Ov000SubState {
    /* 0x000 */ u8 unk_00[0xA64];
    /* 0xA64 */ volatile Ov000SubFlagsA64 flags_A64;
} Ov000SubState;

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
            u32 bit1 : 1;
            u32 bit2 : 1;
            u32 bit3 : 1;
            u32 bit4 : 1;
            u32 unk_5_12 : 8;
            u32 bit13 : 1;
            u32 unk_14_31 : 18;
        } bits;
    } flags_12C;
} Ov000Unk217F660;

typedef struct Ov000Unk217F760 {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u16 mapId;
} Ov000Unk217F760;

typedef struct Ov000FieldFadeState {
    /* 0x00 */ u8 unk_00[0x06];
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 unk_0A[0x10];
    /* 0x1A */ union {
        u16 raw;
        struct {
            u16 unk_0_4 : 5;
            u16 bit5 : 1;
            u16 rest : 10;
        } bits;
    } flags_1A;
} Ov000FieldFadeState;

typedef struct Ov000Unk217D760 {
    /* 0x00 */ u8 unk_00[0xF2];
    /* 0xF2 */ u16 unk_F2;
    /* 0xF4 */ u8 unk_F4[0x04];
    /* 0xF8 */ u16 unk_F8;
} Ov000Unk217D760;

typedef struct Ov000WorkState {
    /* 0x000 */ u8 unk_00[0x910];
    /* 0x910 */ union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 bit1 : 1;
            u32 rest : 30;
        } bits;
    } flags_910;
} Ov000WorkState;

typedef struct Ov000MapRenderState {
    /* 0x000 */ u8 unk_00[0x1E4];
    /* 0x1E4 */ u32 flags_1E4;
    /* 0x1E8 */ u8 unk_1E8[0x0C];
    /* 0x1F4 */ u32 flags_1F4;
} Ov000MapRenderState;

typedef struct Ov000Unk220B960 {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ u16 unk_60;
} Ov000Unk220B960;

typedef struct Ov000Unk2217660 {
    /* 0x00 */ u8 unk_00[0x7A];
    /* 0x7A */ u16 unk_7A;
} Ov000Unk2217660;

typedef struct Ov000Unk2225A60 {
    /* 0x00 */ u8 unk_00[0xF8];
    /* 0xF8 */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 unk_1_3 : 3;
            u16 bit4 : 1;
            u16 rest : 11;
        } bits;
    } flags_F8;
} Ov000Unk2225A60;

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

extern Ov000GfxState data_02153660;
extern Ov000Unk217D760 data_0217d760;
extern Ov000FieldFadeState data_0217d860;
extern Ov000Unk217F660 data_0217f660;
extern Ov000Unk217F760 data_0217f760;
extern Ov000SubState data_02187660;
extern vu16 data_ov000_02200360[];
extern PadState data_ov000_02209a60;
extern TouchState data_ov000_02209a70;
extern Ov000Unk220B960 data_ov000_0220b960;
extern Ov000Unk2217660 data_ov000_02217660;
extern Ov000Unk2225A60 data_ov000_02225a60;
extern Ov000Unk2225B60 data_ov000_02225b60;
extern Ov000MapRenderState data_ov000_022e1360;
extern u8 data_ov000_022e1544[];
extern Ov000WorkState data_ov000_02385360;

extern void func_020029c8(void);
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
extern void func_ov000_021ccca0(void);
extern void func_ov000_021ccd20(void);
extern void func_ov000_021ce198(void);
extern void func_ov000_021ce1fc(void);
extern void func_ov000_021ce37c(void);
extern void func_ov000_021d3f04(void);
extern s32 func_ov000_021da7e4(s32 arg0);
extern void func_ov000_021e4710(void);
extern void func_ov000_021e47e4(void);
extern void func_ov000_021e4e74(void);
extern void func_ov000_021e5084(void);
extern void func_ov000_021e52b0(void);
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
    savedMode = data_02153660.flags_00.bits.mode;
    if (data_0217f660.flags_12C.bits.bit0 && data_02153660.flags_00.bits.unk_24_25 == 1) {
        flagA = 1;
    } else {
        flagA = 0;
    }
    flagD8 = 0;
    flag910 = data_ov000_02385360.flags_910.bits.bit0;
    if (arg0 != 0) {
        func_ov000_021ce37c();
        func_ov000_021f08cc(data_0217d860.unk_06);
        flagD8 = data_0217d860.flags_1A.bits.bit5;
        data_02153660.flags_00.bits.mode = 4;
        func_ov000_021b3fa0();
        if (!data_ov000_02385360.flags_910.bits.bit0) {
            func_020029c8();
            func_ov000_02199abc();
        }
        if (data_02153660.flags_00.bits.bit29) {
            Field_WaitDialogueEnd();
        }
    } else {
        func_ov000_021f0844();
    }

    func_ov000_0219c614(data_0217d860.unk_06);
    data_ov000_02200360[0] = data_0217f660.unk_EC;
    data_ov000_02200360[1] = data_0217f660.unk_EE;
    data_ov000_02200360[2] = data_0217f660.unk_F0;
    if (data_0217f660.flags_12C.bits.bit0) {
        data_ov000_02200360[0x32] = data_0217f660.unk_F2;
        data_ov000_02200360[0x33] = data_0217f660.unk_F4;
        data_ov000_02200360[0x34] = data_0217f660.unk_F6;
    }

    if (data_ov000_02385360.flags_910.bits.bit0) {
        func_ov000_021f2ed8();
        data_ov000_02385360.flags_910.bits.bit1 = 0;
        data_ov000_02385360.flags_910.bits.bit0 = data_ov000_02385360.flags_910.bits.bit1;
    }

    if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit0 && savedMode != 1) {
        func_ov000_021ccd20();
        data_0217f660.flags_12C.bits.bit2 = 1;
        if (data_0217f660.flags_12C.bits.bit0) {
            func_ov000_021ccca0();
            data_0217f660.flags_12C.bits.bit4 = 1;
        }
        if (StoryFlag_Get(1135) != 0) {
            if (flag910 != 0) {
                StoryFlag_Set(1135, 0);
                flagD8 = 0;
            } else if (flagA && func_ov000_021da7e4(10) != -1) {
                switch (data_0217f760.mapId) {
                case 0x4D:
                case 0x5D:
                case 0x90:
                case 0x12E:
                case 0x13C:
                case 0x142:
                case 0x1F8:
                case 0x202:
                    data_0217f660.flags_12C.bits.bit13 = 1;
                    func_ov000_021ccca0();
                    data_0217f660.flags_12C.bits.bit4 = 1;
                    break;
                }
            }
        }
        if (flag910 != 0) {
            g_GameState.lightDarkCounter = 0;
        }
        if (data_02153660.flags_00.bits.unk_26_27 == 1 && flagD8 != 0) {
            func_ov000_021ccca0();
            data_0217f660.flags_12C.bits.bit4 = 1;
        }
    } else if (!((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit0 && arg0 != 0) {
        func_ov000_021ce1fc();
        data_02153660.flags_00.bits.mode = 3;
        func_ov000_021b41d4();
    }

    func_ov000_021ce198();
    if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit0) {
        data_02153660.flags_00.bits.mode = 1;
    } else {
        data_02153660.flags_00.bits.mode = savedMode;
    }
}

void Field_EnterMenu(void) {
    func_ov000_0219c3a4(data_0217d860.unk_06);
    data_ov000_02200360[0] = data_0217f660.unk_EC;
    data_ov000_02200360[1] = data_0217f660.unk_EE;
    data_ov000_02200360[2] = data_0217f660.unk_F0;
    if (data_ov000_02385360.flags_910.bits.bit0) {
        if (data_0217d860.unk_06 != 0x1F) {
            data_ov000_02385360.flags_910.bits.bit1 = 1;
        }
        func_ov000_021f2ed8();
        if (data_ov000_02385360.flags_910.bits.bit1) {
            data_ov000_022e1360.flags_1F4 &= ~8U;
        }
        data_ov000_02385360.flags_910.bits.bit1 = 0;
        data_ov000_02385360.flags_910.bits.bit0 = data_ov000_02385360.flags_910.bits.bit1;
    }
    data_02153660.flags_00.bits.mode = 1;
}

void Field_OpenOverlaySubMenu(void) {
    func_ov000_0219c318(data_0217d860.unk_08);
    data_ov000_02200360[0x32] = data_0217f660.unk_F2;
    data_ov000_02200360[0x33] = data_0217f660.unk_F4;
    data_ov000_02200360[0x34] = data_0217f660.unk_F6;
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

    savedMode = data_02153660.flags_00.bits.mode;
    func_ov000_0219b424();
    data_02153660.flags_00.bits.mode = 2;
    data_0217f660.flags_12C.bits.bit2 = 1;
    data_ov000_02225a60.flags_F8.bits.bit4 = 1;
    for (i = 0; i < data_ov000_0220b960.unk_60; i++) {
        Field_UpdateFrame();
        func_020029c8();
        func_ov000_02199abc();
    }
    Mem_Zero((void *)0x06000000, 0x8000);
    Mem_Zero((void *)0x06020000, 0x800);
    data_02153660.flags_00.bits.mode = savedMode;
    data_ov000_02225a60.flags_F8.bits.bit4 = 0;
    data_ov000_022e1360.flags_1E4 = (data_ov000_022e1360.flags_1E4 & ~1U) | 1;
    func_ov000_021989f4(data_ov000_022e1544);

    Field_DisableIrq();
    *(vu32 *)0x04000210 = savedIE;
    *(vu16 *)0x04000004 = savedDispstat;
    Field_EnableIrq();
}

void Field_WaitDialogueEnd(void) {
    if (!((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit0) {
        return;
    }
    if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit1) {
        return;
    }
    data_02187660.flags_A64.bits.bit3 = 1;
    do {
        Field_UpdateFrame();
        func_020029c8();
        func_ov000_02199abc();
    } while (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit0);
    data_02187660.flags_A64.bits.bit3 = 0;
}

void Field_UpdateFrame(void) {
    func_ov000_021965b4();
    func_02002da8(&data_ov000_02209a60);
    Touch_UpdateState(&data_ov000_02209a70);
    func_ov000_021f3b94();
    if (data_02153660.flags_00.bits.mode == 2) {
        data_02153660.flags_08 |= 0x100;
        Dialog_UpdateLines();
        func_ov000_0219e6bc();
    }
    func_ov000_02196764(&data_ov000_02209a60);
    if (data_02153660.flags_00.bits.bit4 && !data_02153660.flags_00.bits.bit6) {
        return;
    }
    Field_UpdateDialogueFrame();
    func_ov000_021f5220();
    DialogBubble_UpdateActive();
    if (data_02153660.flags_00.bits.bit29 && data_02187660.flags_A64.bits.bit0) {
        Field_UpdateSubsystems();
        return;
    }
    if (data_02187660.flags_A64.bits.bit1) {
        Field_DispatchInput(&data_ov000_02209a60, &data_ov000_02209a70);
    }
    Field_UpdateSubsystems();
    func_ov000_02196768(&data_ov000_02209a60);
    func_ov000_021964c0();
}

void func_ov000_02196768(PadState *pad) {
}

void func_ov000_02196764(PadState *pad) {
}

void Field_DispatchInput(PadState *pad, TouchState *touch) {
    if (data_02187660.flags_A64.bits.bit2 && data_02153660.flags_00.bits.mode == 0) {
        func_ov000_021a60f4(pad, touch);
        return;
    }
    func_02002a44(pad);
    switch (data_02153660.flags_00.bits.mode) {
    case 0:
        func_ov000_021a60f4(pad, touch);
        break;
    case 1:
        func_ov000_021a5018(pad, touch);
        break;
    case 3:
        if (!((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit4 &&
            !((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit26) {
            break;
        }
        func_ov000_021a5018(pad, touch);
        break;
    case 4:
        if (!((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit4 &&
            !((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit25) {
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
    data_02153660.flags_00.bits.bit6 = 0;
    data_ov000_02217660.unk_7A = 0;
    func_ov000_021e52b0();
}

void Field_UpdateSubsystems(void) {
    if (data_ov000_02225a60.flags_F8.bits.bit0 | data_ov000_02225b60.flags_78.bits.bit0) {
        data_02153660.flags_08 |= 0x100;
    }
    func_ov000_021ac710();
    func_ov000_021ac5d0();
    func_ov000_021e47e4();
    func_ov000_021e4710();
    func_ov000_021ee504();
    func_ov000_021f2c08();
    func_ov000_021ef4c0();
    func_ov000_021d3f04();
    func_ov000_021a02dc();
    func_ov000_021a020c();
    func_ov000_021e5084();
    func_ov000_021e4e74();
}

void Field_RequestExit(s32 reason) {
    data_02187660.flags_A64.bits.bit0 = 1;
    ((vu16 *)&g_FieldExitReason)[0] = (u16)reason;
    ((vu16 *)&g_FieldExitReason)[1] = data_02153660.flags_00.bits.bit29;
    if (reason != 2 && reason != 4 && reason != 6) {
        return;
    }
    data_0217d760.unk_F2 = 0;
    data_0217d760.unk_F8 = 0xF;
}

void func_ov000_021964c0(void) {
}

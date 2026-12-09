#include "game_state.h"
#include "gfx.h"
#include "menu.h"

typedef struct Rect16 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

typedef struct MenuFadeGx2d {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 pad_06;
    volatile u32 dispCnt;
    u32 bgCnt[4];
    u16 bgHofs[4];
    u16 bgVofs[4];
    u8 unk_2C[0x38];
} MenuFadeGx2d;

typedef struct MenuFadeLaunchState {
    u16 unk_00;         /* +0x00 */
    u16 pad_02;
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 rest : 30;
    } flags4;           /* +0x04 */
    u8 unk_08[0x10];
    u32 unk_18;         /* +0x18 */
    u16 unk_1C;         /* +0x1C */
    u16 unk_1E;         /* +0x1E */
    u8 unk_20[0x04];
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bit2 : 1;
        u32 bit3 : 1;
        u32 bit4 : 1;
        u32 bit5 : 1;
        u32 bit6 : 1;
        u32 rest : 25;
    } flags24;          /* +0x24 */
} MenuFadeLaunchState;

typedef struct MenuFadeDirtyFlags {
    u8 unk_00[0xDE];
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_DE;         /* +0xDE */
    u8 unk_E0[0x10];
    u32 unk_F0;         /* +0xF0 */
    u32 unk_F4;         /* +0xF4 */
    u16 unk_F8;         /* +0xF8 */
    u16 unk_FA;         /* +0xFA */
    u8 unk_FC[0x2C];
    struct {
        u32 bit0  : 1;
        u32 unk_1 : 6;
        u32 bit7  : 1;
        u32 bit8  : 1;
        u32 unk_9 : 1;
        u32 bit10 : 1;
        u32 unk_B : 6;
        u32 bit17 : 1;
        u32 bit18 : 1;
        u32 unk_13 : 2;
        u32 bit21 : 1;
        u32 bit22 : 1;
        u32 unk_17 : 1;
        u32 bit24 : 1;
        u32 rest  : 7;
    } flags_128;        /* +0x128 */
    u8 unk_12C[0x10];
    struct {
        u32 bit0  : 1;
        u32 unk_1 : 1;
        u32 bit2  : 1;
        u32 unk_3 : 1;
        u32 bit4  : 1;
        u32 unk_5 : 4;
        u32 bit9  : 1;
        u32 bit10 : 1;
        u32 bit11 : 1;
        u32 bit12 : 1;
        u32 bit13 : 1;
        u32 rest  : 18;
    } flags_13C;        /* +0x13C */
} MenuFadeDirtyFlags;

typedef struct MenuFadeLayoutState {
    u8 unk_00[0x1C];
    u16 unk_1C;         /* +0x1C */
    u16 unk_1E;         /* +0x1E */
    s16 slideOffset;    /* +0x20 */
    u16 unk_22;         /* +0x22 */
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 bit4 : 1;
        u16 rest : 11;
    } flags24;          /* +0x24 */
    u8 unk_26[0x0C];
    u16 unk_32;         /* +0x32 */
    u16 unk_34;         /* +0x34 */
    u16 unk_36;         /* +0x36 */
    u16 unk_38;         /* +0x38 */
    u16 unk_3A;         /* +0x3A */
    u8 unk_3C[0x04];
    u16 unk_40;         /* +0x40 */
    u16 unk_42;         /* +0x42 */
} MenuFadeLayoutState;

typedef struct MenuFadeUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00 : 2;
        u32 bit2   : 1;
        u32 bit3   : 1;
        u32 rest   : 28;
    } flagsA24;         /* +0xA24 */
} MenuFadeUiFlags;

typedef struct MenuFadeSelectedState {
    u8 unk_00[0x92];
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags92;          /* +0x92 */
} MenuFadeSelectedState;

typedef struct MenuFadeNavState {
    u8 unk_00[0xC8];
    u16 state;          /* +0xC8 */
    u16 subState;       /* +0xCA */
    u16 unk_CC;         /* +0xCC */
    s16 unk_CE;         /* +0xCE */
    s16 unk_D0;         /* +0xD0 */
    u8 unk_D2[0x1C];
    u16 unk_EE;         /* +0xEE */
    u16 unk_F0;         /* +0xF0 */
} MenuFadeNavState;

typedef struct MenuFadeMainOamTail {
    u8 unk_00[0xD8];
    volatile u16 unk_D8; /* +0xD8 */
} MenuFadeMainOamTail;

typedef struct MenuFadeSubOamTail {
    u8 unk_00[0xF4];
    u16 unk_F4;         /* +0xF4 */
} MenuFadeSubOamTail;

typedef struct MenuFadeAuxState {
    u16 unk_00;         /* +0x00 */
    u8 unk_02[0x20];
    u16 unk_22;         /* +0x22 */
} MenuFadeAuxState;

typedef struct MenuFadeAmigoIcon {
    u8 unk_00[0x4C8];
    struct {
        u32 unk_00 : 21;
        u32 icon   : 4;
        u32 unk_19 : 7;
    } bits4C8;          /* +0x4C8 */
} MenuFadeAmigoIcon;

typedef struct MenuFadeCounter69C {
    u8 unk_00[0x69C];
    u32 unk_69C;        /* +0x69C */
} MenuFadeCounter69C;

typedef struct MenuFadeCounterA0 {
    u8 unk_00[0xA0];
    u16 unk_A0;         /* +0xA0 */
} MenuFadeCounterA0;

typedef struct MenuFadeCounter308 {
    u8 unk_00[0x308];
    u32 unk_308;        /* +0x308 */
} MenuFadeCounter308;

typedef struct MenuFadeCounter0C {
    u8 unk_00[0x0C];
    u16 unk_0C;         /* +0x0C */
} MenuFadeCounter0C;

extern u16 data_02072ec0;
extern u16 data_02072f00;
extern MenuFadeLaunchState data_0218e0c8;

extern u8 data_ov001_021d3158[];
extern MenuFadeGx2d data_ov001_021dc158[2];
extern ScreenBuf data_ov001_021dc220;
extern u8 data_ov001_021e0220[];
extern u8 data_ov001_021e0920[];
extern MenuFadeMainOamTail data_ov001_021e0c58;
extern ScreenBuf data_ov001_021e0d3c;
extern u8 data_ov001_021e4d3c[];
extern u8 data_ov001_021e543c[];
extern MenuFadeSubOamTail data_ov001_021e5758;
extern u8 data_ov001_021e5858[];
extern u8 data_ov001_021e5878[];
extern PadState data_ov001_021e5898;
extern TouchState data_ov001_021e58a8;
extern s16 data_ov001_021e5a00[];
extern u8 data_ov001_021e5c5c[];
extern MenuFadeAmigoIcon data_ov001_021ea158;
extern MenuFadeUiFlags data_ov001_021ed158;
extern MenuFadeSelectedState data_ov001_021ed358;
extern u8 data_ov001_021ed3e4[];
extern MenuFadeNavState data_ov001_021eda58;
extern MenuFadeAuxState data_ov001_021edb58;
extern MenuFadeCounter69C data_ov001_02209158;
extern MenuFadeCounterA0 data_ov001_02209758;
extern MenuFadeCounter308 data_ov001_02225158;
extern MenuFadeCounter0C data_ov001_02225458;
extern u8 data_ov001_02232a30[];
extern u8 data_ov001_02232e30[];
extern MenuFadeDirtyFlags data_ov001_02233158;
extern u8 data_ov001_02233230[];
extern u8 data_ov001_02233238[];
extern MenuFadeLayoutState data_ov001_02233258;
extern u8 data_ov001_02233280[];
extern u8 data_ov001_02233294[];
extern u8 data_ov001_0223b48c[];
extern u8 data_ov001_0223b88c[];

extern void Mem_Zero(void *dst, u32 size);
extern void Mem_Copy(const void *src, void *dst, u32 size);
extern void func_020029c8(void);
extern void func_02002cfc(TouchState *tp);
extern void func_02002d00(TouchState *tp);
extern void func_02002da8(PadState *pad);
extern void Touch_UpdateState(TouchState *tp);
extern void func_02005eb8(void *obj, void *p0, void *p8, u16 f14, u16 type, u16 f16, u16 f18, u16 f1a);
extern void func_02006078(s32 ch, s32 frames);
extern s32 Math_Lerp(s32 a, s32 b, s32 t, s32 tMax);
extern void func_02024e68(const void *src, void *dst, u32 size);
extern void Gx2d_OffsetOam(void *gx, s32 dx, s16 dy);
extern void Gx2d_ClearBgRect(ScreenBuf *screen, const Rect16 *rect, s32 bg, s32 markDirty);

extern void Menu_StepFrameAndFlushDisplay(void);
extern void Menu_ProcessMainGfxDirtyReqs(void *flags);
extern void Menu_ProcessSubGfxDirtyReqs(void *flags);
extern void Pal_StepFadeSlotB(void *state, u16 startPal, s32 count);
extern void Pal_StepFadeSlotA(void *state, u16 startPal, s32 count);
extern void MenuAnim_ResetOamCounters(void);
extern void MenuAnim_HideUnusedMainOam(void);
extern void MenuAnim_HideUnusedSubOam(void);
extern void MenuAnim_LoadBankEntry(u16 idx);
extern void Menu_UpdateSubBg0Text(void);
extern void Menu_UpdateMainBg0Text(void);
extern void Menu_UpdateMainAltText(void);
extern void Menu_DispatchSubScreenState(void);
extern void Menu_DispatchMainScreenState(void);
extern void MenuText_FlushSub(void);
extern void MenuText_FlushMain(void);
extern void MenuText_FlushSubForState(s32 state);
extern void MenuText_FlushMainForState(s32 state);
extern void Menu_DispatchSubBg0PreviewState(s32 state);
extern void Menu_DispatchMainBg0PreviewState(s32 state);
extern void Menu_DispatchSubBg1PreviewState(s32 state);
extern void Menu_DispatchMainBg1AltPreviewState(s32 state);
extern void Menu_SetupSubBg_PreviewState(u32 state);
extern void Menu_SetupMainBg_PreviewState(u32 state);
extern void Menu_EnterState0B(void);
extern void Menu_EnterState0C(void);
extern void Menu_EnterState0D(void);
extern void Menu_EnterState0F(void);
extern void Menu_EnterState14(void);
extern void Menu_EnterState15_NameInput(void);
extern void Menu_EnterState17(void);
extern void Menu_EnterState18_NameInput(void);
extern void Encyclopedia_LoadCharProfileDesc(u16 id, u16 page);
extern void Menu_HandleLidSleep(void);
extern void Menu_DispatchTouchInput(PadState *pad, TouchState *touch);

void Menu_RestoreSlideOamSnapshot(s32 offset);
void Menu_BeginSlideTransition(s32 state, s32 dir);
void Menu_EndSlideTransition(void);
void Menu_StepTransitionFrame(void);
void Menu_ResetTransitionOamFlags(void);
void Menu_UpdateAllScreens(void);
void Menu_TransitionNoOp(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_RunMainLoop(void) {
    data_0218e0c8.flags24.bit1 = 1;
    func_02002d00(&data_ov001_021e58a8);
    while (!data_0218e0c8.flags24.bit0) {
        Menu_StepTransitionFrame();
        func_020029c8();
        Menu_StepFrameAndFlushDisplay();
    }
    func_02002cfc(&data_ov001_021e58a8);
    data_0218e0c8.flags24.bit1 = 0;
}

void Menu_FadeInSession(void) {
    s16 offset;
    u16 t;
    s32 state;
    u16 i;

    MenuAnim_ResetOamCounters();
    MenuAnim_HideUnusedMainOam();
    MenuAnim_HideUnusedSubOam();
    data_ov001_02233258.flags24.bit4 = 1;
    state = data_ov001_021eda58.state;
    Menu_BeginSlideTransition(state, 0);
    Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 2, 0);
    data_ov001_021eda58.unk_CE = -1;
    data_ov001_021eda58.unk_D0 = -1;
    Menu_SetupSubBg_PreviewState(state);
    Menu_SetupMainBg_PreviewState(state);
    Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 0, 0);
    Gx2d_ClearBgRect(&data_ov001_021e0d3c, NULL, 0, 0);
    Mem_Copy(data_ov001_021e0920, data_ov001_0223b48c, 0x400);
    Mem_Copy(data_ov001_021e543c, data_ov001_0223b88c, 0x400);
    Mem_Zero(data_ov001_021e0920, 0x400);
    Mem_Zero(data_ov001_021e543c, 0x400);
    func_02005eb8(data_ov001_021e5858, data_ov001_0223b48c, NULL, 0x10, 0, 0, 0, 0);
    func_02005eb8(data_ov001_021e5878, data_ov001_0223b88c, NULL, 0x10, 0, 0, 0, 0);

    for (t = 0; t < 0x10; t++) {
        offset = (s16)Math_Lerp(0, 0xC0, t, 0x10);
        Menu_RestoreSlideOamSnapshot(offset);
        data_ov001_02233258.slideOffset = offset;
        MenuAnim_ResetOamCounters();
        Menu_DispatchSubBg0PreviewState(state);
        Menu_DispatchMainBg0PreviewState(state);
        MenuText_FlushSubForState(state);
        MenuText_FlushMainForState(state);
        data_ov001_021dc158[0].dispCnt |= 0x1F00;
        data_ov001_021dc158[1].dispCnt |= 0x1F00;
        for (i = 0; i < 3; i++) {
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x901C) =
                *(u16 *)(data_ov001_021d3158 + i * 2 + 0x600FC);
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x9024) =
                (u16)(offset + *(u16 *)(data_ov001_021d3158 + i * 2 + 0x60104));
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x9080) =
                *(u16 *)(data_ov001_021d3158 + i * 2 + 0x6010C);
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x9088) =
                (u16)(offset + *(u16 *)(data_ov001_021d3158 + i * 2 + 0x60114));
        }
        if (data_0218e0c8.unk_00 == 1) {
            data_ov001_021dc158[0].bgVofs[1] = (u16)(offset + 0x140);
        }
        func_020029c8();
        Menu_StepFrameAndFlushDisplay();
        Pal_StepFadeSlotB(data_ov001_021e5858, 0, 0x20);
        Pal_StepFadeSlotA(data_ov001_021e5878, 0, 0x20);
    }

    Mem_Copy(data_ov001_0223b48c, data_ov001_021e0920, 0x400);
    Mem_Copy(data_ov001_0223b88c, data_ov001_021e543c, 0x400);
    Menu_EndSlideTransition();
    data_ov001_021eda58.subState = 0x15;
    data_ov001_021eda58.unk_CE = -1;
    Menu_DispatchSubScreenState();
}

void Menu_FadeOutSession(void) {
    Rect16 rect;
    s16 offset;
    u16 t;
    u16 i;

    Menu_BeginSlideTransition(0, 1);
    rect.x = 0;
    rect.y = 0xC0;
    rect.w = 0x100;
    rect.h = 0x140;
    Gx2d_ClearBgRect(&data_ov001_021dc220, &rect, 2, 1);
    if (data_02072ec0 == 1) {
        rect.x = 0;
        rect.y = 0xC0;
        rect.w = 0x100;
        rect.h = 0x140;
        Gx2d_ClearBgRect(&data_ov001_021e0d3c, NULL, 2, 1);
    }
    switch (data_0218e0c8.unk_00) {
    case 0:
    case 1:
    case 2:
    case 3:
        func_02006078(1, 0x10);
        break;
    }
    Mem_Copy(data_ov001_021e0920, data_ov001_0223b48c, 0x400);
    Mem_Copy(data_ov001_021e543c, data_ov001_0223b88c, 0x400);
    func_02005eb8(data_ov001_021e5858, data_ov001_0223b48c, NULL, 0x10, 1, 0, 0, 0);
    func_02005eb8(data_ov001_021e5878, data_ov001_0223b88c, NULL, 0x10, 1, 0, 0, 0);

    for (t = 0; t < 0x10; t++) {
        offset = (s16)Math_Lerp(0, -0xC0, t, 0x20);
        Menu_RestoreSlideOamSnapshot(offset);
        data_ov001_021dc158[0].dispCnt |= 0x1F00;
        data_ov001_021dc158[1].dispCnt |= 0x1F00;
        for (i = 0; i < 3; i++) {
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x901C) =
                *(u16 *)(data_ov001_021d3158 + i * 2 + 0x600FC);
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x9024) =
                (u16)(offset + *(u16 *)(data_ov001_021d3158 + i * 2 + 0x60104));
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x9080) =
                *(u16 *)(data_ov001_021d3158 + i * 2 + 0x6010C);
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x9088) =
                (u16)(offset + *(u16 *)(data_ov001_021d3158 + i * 2 + 0x60114));
        }
        func_020029c8();
        Menu_StepFrameAndFlushDisplay();
        Pal_StepFadeSlotB(data_ov001_021e5858, 0, 0x20);
        Pal_StepFadeSlotA(data_ov001_021e5878, 0, 0x20);
    }

    Menu_EndSlideTransition();
}

void Menu_SlideInState(s32 state) {
    u16 t;
    u16 i;
    s16 offset;

    Menu_BeginSlideTransition(state, 0);
    data_ov001_021dc158[0].dispCnt |= 0x1F00;
    data_ov001_021dc158[1].dispCnt |= 0x1F00;
    func_020029c8();
    Menu_StepFrameAndFlushDisplay();
    Menu_DispatchSubBg1PreviewState(state);
    Menu_DispatchMainBg1AltPreviewState(state);
    Menu_SetupSubBg_PreviewState(state);
    Menu_SetupMainBg_PreviewState(state);

    for (t = 0; t < 0x20; t++) {
        offset = (s16)Math_Lerp(0, 0xC0, t, 0x20);
        Menu_RestoreSlideOamSnapshot(offset);
        data_ov001_02233258.slideOffset = offset;
        Menu_DispatchSubBg0PreviewState(state);
        Menu_DispatchMainBg0PreviewState(state);
        MenuText_FlushSubForState(state);
        MenuText_FlushMainForState(state);
        data_ov001_021dc158[0].dispCnt |= 0x1F00;
        data_ov001_021dc158[1].dispCnt |= 0x1F00;
        for (i = 0; i < 3; i++) {
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x901C) =
                *(u16 *)(data_ov001_021d3158 + i * 2 + 0x600FC);
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x9024) =
                (u16)(offset + *(u16 *)(data_ov001_021d3158 + i * 2 + 0x60104));
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x9080) =
                *(u16 *)(data_ov001_021d3158 + i * 2 + 0x6010C);
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x9088) =
                (u16)(offset + *(u16 *)(data_ov001_021d3158 + i * 2 + 0x60114));
        }
        switch (state) {
        case 2:
            if (data_ov001_021ed358.flags92.bit0 != 0) {
                data_ov001_021dc158[1].bgHofs[1] = 0xFFFE;
                data_ov001_021dc158[1].bgVofs[1] = 0xFFF6;
                data_ov001_021dc158[1].bgVofs[1] += offset + 0x140;
            } else {
                data_ov001_021dc158[0].bgHofs[1] = 0xFFFE;
                data_ov001_021dc158[0].bgVofs[1] = 0xFFF6;
                data_ov001_021dc158[0].bgVofs[1] += offset + 0x140;
            }
            break;
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
            data_ov001_021dc158[0].bgVofs[1] = (u16)(offset + 0x140);
            break;
        }
        func_020029c8();
        Menu_StepFrameAndFlushDisplay();
    }

    if (state == 0xA) {
        Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 2, 1);
    }
    Menu_EndSlideTransition();
    Menu_ResetTransitionOamFlags();
}

void Menu_SlideOutState(s32 state) {
    u16 t;
    u16 i;
    s16 offset;
    s32 clearedB;
    s32 clearedA;

    if (state == 0 && data_0218e0c8.flags4.bit0 != 0) {
        state = 1;
    }
    Menu_BeginSlideTransition(state, 1);
    data_ov001_021dc158[0].dispCnt |= 0x1F00;
    data_ov001_021dc158[1].dispCnt |= 0x1F00;
    switch (state) {
    case 0xB: {
        Rect16 rect;
        rect.x = 0;
        rect.y = 0xC0;
        rect.w = 0x100;
        rect.h = 0x100;
        Gx2d_ClearBgRect(&data_ov001_021e0d3c, &rect, 1, 1);
        break;
    }
    case 0xD:
        data_ov001_021dc158[0].dispCnt &= ~0x200;
        break;
    }

    func_020029c8();
    Menu_StepFrameAndFlushDisplay();
    Menu_SetupSubBg_PreviewState(state);
    Menu_SetupMainBg_PreviewState(state);

    clearedA = 0;
    clearedB = 0;
    for (t = 0; t < 0x20; t++) {
        offset = (s16)Math_Lerp(0, -0xC0, t, 0x20);
        Menu_RestoreSlideOamSnapshot(offset);
        data_ov001_02233258.slideOffset = offset;
        Menu_DispatchSubBg0PreviewState(state);
        Menu_DispatchMainBg0PreviewState(state);
        MenuText_FlushSubForState(state);
        MenuText_FlushMainForState(state);
        data_ov001_021dc158[0].dispCnt |= 0x1F00;
        data_ov001_021dc158[1].dispCnt |= 0x1F00;
        for (i = 0; i < 3; i++) {
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x901C) =
                *(u16 *)(data_ov001_021d3158 + i * 2 + 0x600FC);
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x9024) =
                (u16)(offset + *(u16 *)(data_ov001_021d3158 + i * 2 + 0x60104));
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x9080) =
                *(u16 *)(data_ov001_021d3158 + i * 2 + 0x6010C);
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x9088) =
                (u16)(offset + *(u16 *)(data_ov001_021d3158 + i * 2 + 0x60114));
        }
        switch (state) {
        case 0:
        case 1:
            if (!clearedA && data_ov001_021eda58.state == 0x10 &&
                (s16)data_ov001_021dc158[1].bgVofs[2] <= -0xB4) {
                Gx2d_ClearBgRect(&data_ov001_021e0d3c, NULL, 2, 1);
                Gx2d_ClearBgRect(&data_ov001_021e0d3c, NULL, 0, 1);
                clearedA = 1;
            }
            break;
        case 0xA:
            if (!clearedB && (s16)data_ov001_021dc158[0].bgVofs[1] <= -0xA0) {
                Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 1, 1);
                clearedB = 1;
            }
            break;
        case 0xB:
            if (!clearedB && (s16)data_ov001_021dc158[1].bgVofs[1] <= -0xB4) {
                Gx2d_ClearBgRect(&data_ov001_021e0d3c, NULL, 1, 1);
                clearedB = 1;
            }
            break;
        case 0xD:
            data_ov001_021dc158[0].bgVofs[1] = (u16)offset;
            data_ov001_021dc158[0].bgHofs[1] = 0;
            break;
        }
        func_020029c8();
        Menu_StepFrameAndFlushDisplay();
    }

    Menu_EndSlideTransition();
    Menu_ResetTransitionOamFlags();
}

void Menu_RestoreSlideOamSnapshot(s32 offset) {
    data_ov001_021e0c58.unk_D8 = data_ov001_02233258.unk_1C;
    data_ov001_021e5758.unk_F4 = data_ov001_02233258.unk_1E;
    Mem_Copy(data_ov001_02232a30, data_ov001_021e0220, 0x400);
    Mem_Copy(data_ov001_02232e30, data_ov001_021e4d3c, 0x400);
    offset = -offset;
    Gx2d_OffsetOam(&data_ov001_021dc220, 0, (s16)offset);
    Gx2d_OffsetOam(&data_ov001_021e0d3c, 0, (s16)offset);
    data_ov001_02209158.unk_69C = data_ov001_02233158.unk_F0;
    data_ov001_02209758.unk_A0 = data_ov001_02233158.unk_F8;
    data_ov001_02225458.unk_0C = data_ov001_02233158.unk_FA;
    data_ov001_02225158.unk_308 = data_ov001_02233158.unk_F4;
}

void Menu_BeginSlideTransition(s32 state, s32 dir) {
    u16 i;

    data_ov001_02233258.unk_22 = (u16)state;
    if (dir == 0) {
        data_ov001_02233258.flags24.bit2 = 1;
    } else {
        data_ov001_02233258.flags24.bit3 = 1;
    }
    if (!data_ov001_02233258.flags24.bit4) {
        MenuAnim_ResetOamCounters();
        MenuAnim_HideUnusedMainOam();
        MenuAnim_HideUnusedSubOam();
        Menu_UpdateSubBg0Text();
        Menu_UpdateMainBg0Text();
        MenuText_FlushSub();
        MenuText_FlushMain();
    }
    if (dir == 0) {
        data_ov001_02233258.flags24.bit0 = 1;
        data_ov001_02233258.flags24.bit1 = 0;
    } else {
        data_ov001_02233258.flags24.bit0 = 0;
        data_ov001_02233258.flags24.bit1 = 1;
    }
    data_ov001_02233258.flags24.bit3 = 0;
    data_ov001_02233258.flags24.bit2 = data_ov001_02233258.flags24.bit3;
    data_ov001_02233258.slideOffset = 0;
    data_ov001_02233258.unk_1C = data_ov001_021e0c58.unk_D8;
    data_ov001_02233258.unk_1E = data_ov001_021e5758.unk_F4;
    Mem_Copy(data_ov001_021e0220, data_ov001_02232a30, 0x400);
    Mem_Copy(data_ov001_021e4d3c, data_ov001_02232e30, 0x400);
    data_ov001_02233158.unk_F0 = data_ov001_02209158.unk_69C;
    data_ov001_02233158.unk_F8 = data_ov001_02209758.unk_A0;
    data_ov001_02233158.unk_F4 = data_ov001_02225158.unk_308;
    data_ov001_02233158.unk_FA = data_ov001_02225458.unk_0C;
    data_ov001_021e5a00[state * 8] = -1;
    func_02024e68(data_ov001_021ed3e4, data_ov001_02233230, 8);
    func_02024e68(data_ov001_021e5c5c, data_ov001_02233238, 0x10);
    for (i = 0; i < 4; i++) {
        *(u16 *)(data_ov001_021d3158 + i * 2 + 0x600FC) =
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x901C);
        *(u16 *)(data_ov001_021d3158 + i * 2 + 0x60104) =
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x9024);
        *(u16 *)(data_ov001_021d3158 + i * 2 + 0x6010C) =
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x9080);
        *(u16 *)(data_ov001_021d3158 + i * 2 + 0x60114) =
            *(u16 *)(data_ov001_021d3158 + i * 2 + 0x9088);
    }
}

void Menu_EndSlideTransition(void) {
    data_ov001_02233258.flags24.bit0 = 0;
    data_ov001_02233158.flags_DE.bit0 = 0;
    data_ov001_02233258.flags24.bit1 = 0;
    data_ov001_02233258.flags24.bit4 = 0;
}

void Menu_WaitFramesOrTouch(u32 frames) {
    u16 savedBit1;
    u16 touchLimit;
    s32 waitTouch;

    Menu_UpdateAllScreens();
    Menu_TransitionNoOp();
    func_020029c8();
    Menu_StepFrameAndFlushDisplay();
    savedBit1 = (u16)data_0218e0c8.flags24.bit1;
    data_0218e0c8.flags24.bit1 = 0;
    data_0218e0c8.flags24.bit3 = 1;
    switch (frames) {
    case 0xFFFE:
    case 0xFFFF:
        touchLimit = (u16)(0x10000 - frames);
        data_0218e0c8.unk_1C = 0xFFFF;
        data_0218e0c8.unk_1E = 0;
        waitTouch = 1;
        break;
    default:
        waitTouch = 0;
        touchLimit = 0;
        data_0218e0c8.unk_1C = 0;
        data_0218e0c8.unk_1E = 0;
        break;
    }

    do {
        Menu_StepTransitionFrame();
        func_020029c8();
        Menu_StepFrameAndFlushDisplay();
        if (waitTouch) {
            Touch_UpdateState(&data_ov001_021e58a8);
            if (*(u16 *)(data_ov001_021e5858 + 0x54) != 0) {
                data_0218e0c8.unk_1E++;
                touchLimit--;
                if (touchLimit == 0) {
                    break;
                }
            }
        } else {
            frames = (u16)(frames - 1);
            if (frames != 0) {
                data_0218e0c8.unk_1C++;
            } else {
                break;
            }
        }
    } while (1);

    data_0218e0c8.flags24.bit1 = savedBit1;
    data_0218e0c8.flags24.bit3 = 0;
    Menu_ResetTransitionOamFlags();
}

void Menu_WaitWirelessSync(void) {
    u16 savedBit1;

    Menu_UpdateAllScreens();
    Menu_TransitionNoOp();
    func_020029c8();
    Menu_StepFrameAndFlushDisplay();
    savedBit1 = (u16)data_0218e0c8.flags24.bit1;
    data_0218e0c8.flags24.bit1 = 0;
    data_0218e0c8.flags24.bit4 = 1;
    while (!data_0218e0c8.flags24.bit6) {
        Menu_StepTransitionFrame();
        func_020029c8();
        Menu_StepFrameAndFlushDisplay();
        data_0218e0c8.unk_18++;
    }
    data_0218e0c8.flags24.bit1 = savedBit1;
    data_0218e0c8.flags24.bit4 = 0;
    data_0218e0c8.flags24.bit5 = 0;
    data_0218e0c8.flags24.bit6 = 0;
    data_ov001_021edb58.unk_22 = 0x78;
    Menu_ResetTransitionOamFlags();
}

void Menu_FadeTransitionToState(s32 state, s32 fadeSub) {
    u16 savedBit1;
    u16 i;
    u16 j;

    Menu_UpdateAllScreens();
    Menu_TransitionNoOp();
    func_020029c8();
    Menu_StepFrameAndFlushDisplay();
    Mem_Copy(data_ov001_021e0920, data_ov001_0223b48c, 0x400);
    func_02005eb8(data_ov001_021e5858, data_ov001_0223b48c, NULL, 0x10, 1, 0, 0, 0);
    if (fadeSub != 0) {
        Mem_Copy(data_ov001_021e543c, data_ov001_0223b88c, 0x400);
        func_02005eb8(data_ov001_021e5878, data_ov001_0223b88c, NULL, 0x10, 1, 0, 0, 0);
    }

    savedBit1 = (u16)data_0218e0c8.flags24.bit1;
    data_0218e0c8.flags24.bit1 = 0;
    for (i = 0; i < 0x10; i++) {
        Menu_StepTransitionFrame();
        func_020029c8();
        Menu_StepFrameAndFlushDisplay();
        Pal_StepFadeSlotB(data_ov001_021e5858, 0, 0x20);
        if (fadeSub != 0) {
            Pal_StepFadeSlotA(data_ov001_021e5878, 0, 0x20);
        }
    }

    switch (state) {
    case 0xB: {
        Rect16 rect;
        Menu_EnterState0B();
        Menu_UpdateMainAltText();
        data_ov001_02233258.unk_32 = data_ov001_021eda58.unk_EE;
        data_ov001_02233158.flags_128.bit7 = 1;
        if (data_ov001_02233258.unk_32 == 1 && StoryFlag_Get(0x44A) != 0) {
            data_ov001_02233258.unk_32 = 7;
        }
        rect.x = 0;
        rect.y = 0;
        rect.w = 0x100;
        rect.h = 0x100;
        Gx2d_ClearBgRect(&data_ov001_021e0d3c, &rect, 1, 1);
        data_ov001_021eda58.subState = 0x15;
        data_ov001_021eda58.unk_CE = -1;
        break;
    }
    case 0xC:
        Menu_EnterState0C();
        Menu_UpdateMainAltText();
        data_ov001_02233258.unk_40 = data_ov001_021eda58.unk_EE;
        data_ov001_02233158.flags_128.bit8 = 1;
        data_ov001_02233258.unk_34 = data_ov001_021eda58.unk_F0;
        data_ov001_02233158.flags_13C.bit4 = 1;
        if (data_ov001_02233258.unk_40 == 1 && StoryFlag_Get(0x44A) != 0) {
            data_ov001_02233258.unk_40 = 7;
        }
        break;
    case 0xD:
        Menu_EnterState0D();
        Menu_UpdateMainAltText();
        data_ov001_02233158.flags_128.bit10 = 1;
        data_ov001_02233158.flags_128.bit18 = 1;
        break;
    case 0xF:
        Menu_EnterState0F();
        Menu_UpdateMainAltText();
        data_ov001_02233158.flags_128.bit17 = 1;
        MenuAnim_LoadBankEntry(data_ov001_02233258.unk_38);
        Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 1, 1);
        break;
    case 0x14:
        Menu_EnterState14();
        Encyclopedia_LoadCharProfileDesc(0, data_ov001_021edb58.unk_00);
        Menu_UpdateMainAltText();
        data_ov001_02233158.flags_13C.bit0 = 1;
        data_ov001_02233158.flags_128.bit0 = 1;
        data_ov001_02233258.unk_3A = data_ov001_021ea158.bits4C8.icon;
        data_ov001_02233158.flags_13C.bit2 = 1;
        data_ov001_02233158.flags_13C.bit11 = 1;
        if (data_0218e0c8.flags4.bit0 != 0) {
            data_ov001_02233158.flags_13C.bit12 = 1;
        }
        data_ov001_02233158.flags_128.bit21 = 1;
        Gx2d_ClearBgRect(&data_ov001_021e0d3c, NULL, 1, 1);
        break;
    case 0x15:
        Menu_EnterState15_NameInput();
        Menu_UpdateMainAltText();
        data_ov001_02233158.flags_13C.bit10 = 1;
        data_ov001_02233158.flags_128.bit22 = data_ov001_02233158.flags_13C.bit10;
        data_ov001_02233158.flags_13C.bit9 = 1;
        data_ov001_02233258.unk_42 = data_ov001_021ea158.bits4C8.icon;
        if (data_0218e0c8.flags4.bit0 != 0) {
            data_ov001_02233158.flags_13C.bit12 = 1;
        }
        break;
    case 0x17:
        Menu_EnterState17();
        Encyclopedia_LoadCharProfileDesc(0, data_ov001_021edb58.unk_00);
        Menu_UpdateMainAltText();
        data_ov001_02233158.flags_13C.bit0 = 1;
        data_ov001_02233158.flags_128.bit0 = data_ov001_02233158.flags_13C.bit0;
        data_ov001_02233158.flags_13C.bit2 = 1;
        data_ov001_02233158.flags_128.bit21 = 1;
        data_ov001_02233258.unk_3A = data_ov001_021ea158.bits4C8.icon;
        Gx2d_ClearBgRect(&data_ov001_021e0d3c, NULL, 1, 1);
        break;
    case 0x18:
        Menu_EnterState18_NameInput();
        Menu_UpdateMainAltText();
        data_ov001_02233158.flags_13C.bit10 = 1;
        data_ov001_02233158.flags_128.bit22 = data_ov001_02233158.flags_13C.bit10;
        data_ov001_02233158.flags_13C.bit9 = 1;
        data_ov001_02233258.unk_42 = data_ov001_021ea158.bits4C8.icon;
        break;
    }

    data_ov001_02233158.flags_128.bit24 = 1;
    Menu_ProcessMainGfxDirtyReqs(data_ov001_02233280);
    if (fadeSub != 0) {
        data_ov001_02233158.flags_13C.bit13 = 1;
        Menu_ProcessSubGfxDirtyReqs(data_ov001_02233294);
    }

    Mem_Zero(data_ov001_021e0920, 0x400);
    func_02005eb8(data_ov001_021e5858, data_ov001_0223b48c, NULL, 0x10, 0, 0, 0, 0);
    if (fadeSub != 0) {
        Mem_Zero(data_ov001_021e543c, 0x400);
        func_02005eb8(data_ov001_021e5878, data_ov001_0223b88c, NULL, 0x10, 0, 0, 0, 0);
    }

    for (j = 0; j < 0x10; j++) {
        Menu_StepTransitionFrame();
        func_020029c8();
        Menu_StepFrameAndFlushDisplay();
        Pal_StepFadeSlotB(data_ov001_021e5858, 0, 0x20);
        if (fadeSub != 0) {
            Pal_StepFadeSlotA(data_ov001_021e5878, 0, 0x20);
        }
    }

    Mem_Copy(data_ov001_0223b48c, data_ov001_021e0920, 0x400);
    if (fadeSub != 0) {
        Mem_Copy(data_ov001_0223b88c, data_ov001_021e543c, 0x400);
    }
    data_0218e0c8.flags24.bit1 = savedBit1;
    Menu_ResetTransitionOamFlags();
}

void Menu_StepTransitionFrame(void) {
    Menu_ResetTransitionOamFlags();
    func_02002da8(&data_ov001_021e5898);
    Touch_UpdateState(&data_ov001_021e58a8);
    if (!data_0218e0c8.flags24.bit4) {
        Menu_HandleLidSleep();
    }
    if (data_0218e0c8.flags24.bit1 && !data_0218e0c8.flags24.bit2) {
        Menu_DispatchTouchInput(&data_ov001_021e5898, &data_ov001_021e58a8);
    }
    Menu_UpdateAllScreens();
    Menu_TransitionNoOp();
}

void Menu_ResetTransitionOamFlags(void) {
    data_ov001_021ed158.flagsA24.bit2 = 0;
    data_ov001_021ed158.flagsA24.bit3 = 0;
    MenuAnim_ResetOamCounters();
}

void Menu_UpdateAllScreens(void) {
    Menu_UpdateSubBg0Text();
    Menu_UpdateMainBg0Text();
    Menu_DispatchSubScreenState();
    Menu_DispatchMainScreenState();
    MenuText_FlushSub();
    MenuText_FlushMain();
    MenuAnim_HideUnusedMainOam();
    MenuAnim_HideUnusedSubOam();
}

void Menu_TransitionNoOp(void) {
}

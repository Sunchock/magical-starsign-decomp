#include "game_state.h"
#include "menu.h"

typedef struct Rect16 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

typedef struct MenuSubUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00 : 15;
        u32 bit15  : 1;
        u32 unk_10 : 16;
    } flagsA24;
} MenuSubUiFlags;

typedef struct MenuSubSelectedState {
    u8 unk_00[0x92];
    struct {
        u16 bit0   : 1;
        u16 unk_01 : 15;
    } flags92;
} MenuSubSelectedState;

typedef struct MenuSubTabState {
    u8 unk_00[0x10];
    s16 tabIndex;
} MenuSubTabState;

extern MenuState data_ov001_021eda58;
extern MenuStateDesc data_ov001_021e59fc[];
extern MenuLaunchCtx data_0218e0c8;
extern MenuLayoutState data_ov001_02233258;
extern MenuStateFunc data_ov001_021c7a64[];
extern MenuSubUiFlags data_ov001_021ed158;
extern MenuSubSelectedState data_ov001_021ed358;
extern MenuSubTabState data_ov001_021e5c58;
extern u8 data_ov001_021e0d3c[];

extern void Gx2d_ClearBgRect(u8 *gx, const Rect16 *rect, s32 bg, s32 markDirty);
extern u16 Menu_ClampAddU16(s32 cur, s32 max, u16 delta);
extern void Menu_DrawMainBg2RowSlots(s32 x, s32 y, s32 cols, s32 rows, u16 visRows);
extern void Menu_ClearMainBg2UnusedPartySlots(s32 mode);
extern void Menu_ClearMainBg2Layout(void);
extern void Menu_LoadMainBg3LangLayoutOnce(s32 layoutId);
extern void Menu_LoadMainBg1CommonLayoutCached(s32 entryIdx);
extern void Menu_LoadMainBg2LangLayoutCached(s32 layoutId);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_SetupMainBg_PreviewState(u32 state) {
    u16 prev = data_ov001_021eda58.unk_CC;

    data_ov001_021eda58.unk_CC = 0x13;
    if (state < 0x26) {
        data_ov001_021c7a64[state]();
    }
    data_ov001_021eda58.unk_CC = prev;
    data_ov001_021eda58.unk_D0 = -1;
}

void Menu_SetupMainBg_State00(void) {
    if (data_ov001_021eda58.unk_CC == 0) {
        return;
    }
    if (data_ov001_02233258.flags24.bit1) {
        Rect16 rect;

        rect.x = 0;
        rect.y = 0xC0;
        rect.w = 0x100;
        rect.h = 0x140;
        Gx2d_ClearBgRect(data_ov001_021e0d3c, &rect, 2, 1);
    } else {
        Gx2d_ClearBgRect(data_ov001_021e0d3c, NULL, 2, 1);
    }
    data_ov001_021eda58.unk_D0 = -1;
    Menu_LoadMainBg3LangLayoutOnce(2);
    data_ov001_021eda58.unk_CC = 0;
}

void Menu_SetupMainBg_State01(void) {
    if (data_ov001_021eda58.unk_CC == 0) {
        return;
    }
    if (data_ov001_02233258.flags24.bit1) {
        Rect16 rect;

        rect.x = 0;
        rect.y = 0xC0;
        rect.w = 0x100;
        rect.h = 0x140;
        Gx2d_ClearBgRect(data_ov001_021e0d3c, &rect, 2, 1);
    } else {
        Gx2d_ClearBgRect(data_ov001_021e0d3c, NULL, 2, 1);
    }
    data_ov001_021eda58.unk_D0 = -1;
    Menu_LoadMainBg3LangLayoutOnce(2);
    data_ov001_021eda58.unk_CC = 0;
}

void Menu_SetupMainBg_State02(void) {
    if (data_ov001_021eda58.unk_CC == 2) {
        return;
    }
    if (data_ov001_021ed358.flags92.bit0) {
        Menu_LoadMainBg2LangLayoutCached(5);
    } else if (data_0218e0c8.flags4.bit0 != 0) {
        Menu_LoadMainBg2LangLayoutCached(0x16);
    } else {
        Menu_LoadMainBg2LangLayoutCached(4);
        Menu_ClearMainBg2UnusedPartySlots(4);
    }
    data_ov001_021eda58.unk_CC = 2;
}

void Menu_SetupMainBg_State03(void) {
    if (data_ov001_021eda58.unk_CC == 3) {
        return;
    }
    if (data_0218e0c8.flags4.bit0 != 0) {
        Menu_LoadMainBg2LangLayoutCached(0x16);
    } else {
        Menu_LoadMainBg2LangLayoutCached(4);
        Menu_ClearMainBg2UnusedPartySlots(4);
    }
    data_ov001_021eda58.unk_CC = 3;
}

void Menu_SetupMainBg_State04(void) {
    if (data_ov001_021eda58.unk_CC == 4) {
        return;
    }
    if (data_ov001_021ed358.flags92.bit0) {
        MenuStateDesc *desc;

        Menu_LoadMainBg2LangLayoutCached(0xA);
        desc = &data_ov001_021e59fc[data_ov001_021e5c58.tabIndex];
        Menu_DrawMainBg2RowSlots(0x78, 8, 0xC, 6, Menu_ClampAddU16(desc->unk_08, desc->unk_02, 6));
    } else if (data_0218e0c8.flags4.bit0 != 0) {
        Menu_LoadMainBg2LangLayoutCached(0x16);
    } else {
        Menu_LoadMainBg2LangLayoutCached(4);
        Menu_ClearMainBg2UnusedPartySlots(4);
    }
    data_ov001_021eda58.unk_CC = 4;
}

void Menu_SetupMainBg_State05(void) {
    if (data_ov001_021eda58.unk_CC == 5) {
        return;
    }
    Menu_LoadMainBg2LangLayoutCached(4);
    Menu_ClearMainBg2UnusedPartySlots(4);
    data_ov001_021eda58.unk_CC = 5;
}

void Menu_SetupMainBg_State06(void) {
    if (data_ov001_021eda58.unk_CC == 6) {
        return;
    }
    Menu_ClearMainBg2Layout();
    data_ov001_021eda58.unk_CC = 6;
}

void Menu_SetupMainBg_State07(void) {
    u16 entry;

    if (data_ov001_021eda58.unk_CC == 7) {
        return;
    }
    if (data_ov001_021eda58.unk_EE == 1 && StoryFlag_Get(0x44A) != 0) {
        entry = 0x15;
    } else {
        entry = (u16)(data_ov001_021eda58.unk_EE * 3);
    }
    Menu_LoadMainBg1CommonLayoutCached((u16)(entry + 2));
    data_ov001_021eda58.unk_CC = 7;
}

void Menu_SetupMainBg_State08(void) {
    if (data_ov001_021eda58.unk_CC == 8) {
        return;
    }
    if (data_ov001_021ed358.flags92.bit0) {
        Menu_LoadMainBg2LangLayoutCached(6);
    } else {
        Menu_LoadMainBg2LangLayoutCached(4);
        Menu_ClearMainBg2UnusedPartySlots(4);
    }
    data_ov001_021eda58.unk_CC = 8;
}

void Menu_SetupMainBg_State09(void) {
    if (data_ov001_021eda58.unk_CC == 9) {
        return;
    }
    if (data_ov001_021ed158.flagsA24.bit15 == 0) {
        Menu_LoadMainBg2LangLayoutCached(0x14);
    } else {
        Menu_LoadMainBg2LangLayoutCached(0x15);
    }
    data_ov001_021eda58.unk_CC = 9;
}

#include "enemy.h"
#include "game_state.h"
#include "gfx.h"
#include "menu.h"
#include "save.h"

typedef struct MenuTouchInput {
    u16 unk_00;         /* +0x00 */
    u16 unk_02;         /* +0x02 */
    u16 held;           /* +0x04 */
    u16 unk_06;         /* +0x06 */
    s16 x;              /* +0x08 */
    s16 y;              /* +0x0A */
} MenuTouchInput;

typedef struct MenuScrollbar {
    s16 x;              /* +0x00 */
    s16 y;              /* +0x02 */
    s16 dragX;          /* +0x04 */
    s16 dragY;          /* +0x06 */
    u16 step;           /* +0x08 */
    u16 maxScroll;      /* +0x0A */
    u16 minY;           /* +0x0C */
    u16 maxY;           /* +0x0E */
    struct {
        u16 bit0     : 1;
        u16 dragging : 1;
        u16 rest     : 14;
    } flags;            /* +0x10 */
} MenuScrollbar;

typedef struct MenuListScrollState {
    u8 unk_00[0xCA];
    u16 subState;       /* +0xCA */
    u16 unk_CC;         /* +0xCC */
    s16 unk_CE;         /* +0xCE */
    u8 unk_D0[0x2C];
    u16 unk_FC;         /* +0xFC */
    u16 unk_FE;         /* +0xFE */
} MenuListScrollState;

typedef struct MenuListScrollUiFlags {
    u8 unk_00[0x2A4];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags_2A4;        /* +0x2A4 */
} MenuListScrollUiFlags;

typedef struct MenuListScrollSelectedState {
    u8 unk_00[0x98];
    s16 unk_98;         /* +0x98 */
    s16 unk_9A;         /* +0x9A */
    u16 unk_9C;         /* +0x9C */
    u16 unk_9E;         /* +0x9E */
    u16 unk_A0;         /* +0xA0 */
} MenuListScrollSelectedState;

typedef struct MenuListScrollLaunchCtx {
    u16 unk_00;         /* +0x00 */
} MenuListScrollLaunchCtx;

typedef struct MenuListScrollDescA58 {
    u8 unk_00[0xE6];
    u16 unk_E6;         /* +0xE6 */
} MenuListScrollDescA58;

typedef struct MenuListScrollDescB58 {
    u8 unk_00[0x16];
    u16 unk_16;         /* +0x16 */
} MenuListScrollDescB58;

typedef struct MenuListScrollAux {
    u16 unk_00;         /* +0x00 */
    u8 unk_02[0x20];
    u16 unk_22;         /* +0x22 */
} MenuListScrollAux;

typedef struct MenuListScrollGlobalFlags {
    u8 unk_00[0x128];
    u32 flags;          /* +0x128 */
} MenuListScrollGlobalFlags;

typedef struct MenuListScrollCharEntry {
    u32 raw;            /* +0x00 */
    u8 unk_04[0x70];
} MenuListScrollCharEntry;

extern MenuListScrollState data_ov001_021eda58;
extern MenuListScrollUiFlags data_ov001_021ed158;
extern MenuListScrollSelectedState data_ov001_021ed358;
extern MenuListScrollLaunchCtx data_0218e0c8;
extern MenuListScrollDescA58 data_ov001_021e5a58;
extern MenuListScrollDescB58 data_ov001_021e5b58;
extern MenuStateDesc data_ov001_021e5c2c;
extern BestiaryEntry data_ov001_021e9ac0[];
extern MenuListScrollCharEntry data_ov001_021ea620[];
extern MenuListScrollAux data_ov001_021edb58;
extern u8 data_ov001_021edb98[];
extern Gx2dState data_ov001_021dc158;
extern ScreenBuf data_ov001_021dc220;
extern MenuListScrollGlobalFlags data_ov001_02233158;
extern MenuLayoutState data_ov001_02233258;

extern void func_02002a1c(void);
extern void Gx2d_ClearBgRect(void *gx, const void *rect, s32 bg, s32 markDirty);
extern void func_020060fc(s32 ch, s16 seId);
extern void Menu_WaitFramesOrTouch(u32 frames);
extern void Menu_SyncBattleFormation(void);
extern void Menu_ApplyMainBgCntPreset(Gx2dState *gx, s32 preset);
extern void Menu_UpdateMainAltText(void);
extern void Encyclopedia_LoadCharProfileDesc(u16 id, u16 page);
extern void MenuText_ResetSlots(void *p);
extern void Menu_OpenSubWindow(MenuStateDesc *desc, s32 mode);
extern void Menu_InitScrollbar(u32 totalCount, u32 visibleCount);
extern void Menu_RequestExit(s32 exitCode);
extern s32 Save_ClearSlotSummary(s32 slot);
extern s32 Save_WriteFullSlot(s32 slot);
extern s32 Save_LoadFullSlot(s32 slot);
extern void PlanetMap_ApplyWarpDestination(s32 arg);
extern void Amigo_DeleteAndCompactRecords(s32 listIdx);
extern void Amigo_InitAndBuildList(void);
extern void Encyclopedia_BuildCharsList(void);

void Menu_Scrollbar_UpdateThumbPos(MenuStateDesc *desc, MenuScrollbar *scrollbar);
void Menu_Scrollbar_UpdateDragState(MenuTouchInput *touch, MenuScrollbar *scrollbar);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_Popup_SaveSlotAction(void) {
    switch (data_ov001_021ed358.unk_9A) {
    case 0:
        func_020060fc(4, 0x65);
        Menu_OpenSubWindow(&data_ov001_021e5c2c, 1);
        break;
    case 1:
        func_020060fc(4, 0x65);
        data_ov001_021ed358.unk_9E = 0x40;
        Menu_OpenSubWindow(NULL, 2);
        break;
    case 2:
        func_020060fc(4, 0x66);
        data_ov001_021ed158.flags_2A4.bit0 = 0;
        break;
    }
}

void Menu_Popup_LoadSaveSlot(void) {
    switch (data_ov001_021ed358.unk_9A) {
    case 0:
        func_020060fc(4, 0x65);
        data_ov001_021ed358.unk_9E = 0x34;
        Menu_OpenSubWindow(NULL, 6);
        Menu_WaitFramesOrTouch(1);
        if (Save_LoadFullSlot(data_ov001_021ed358.unk_A0) != 0) {
            if (data_0207326c.flags.bits.sharedDirty != 0) {
                func_020060fc(4, 0x67);
                data_ov001_021ed358.unk_9E = 0x4F;
                Menu_OpenSubWindow(NULL, 6);
                return;
            }
            data_ov001_021ed158.flags_2A4.bit0 = 0;
            Menu_RequestExit(2);
            return;
        }
        func_020060fc(4, 0x67);
        if (data_0207326c.lastError == 0) {
            data_ov001_021ed358.unk_9E = 0x47;
            Menu_OpenSubWindow(NULL, 6);
        } else {
            data_ov001_021ed358.unk_9E = 0x4A;
            Menu_OpenSubWindow(NULL, 6);
            Menu_WaitFramesOrTouch(1);
            func_02002a1c();
        }
        break;
    case 1:
        func_020060fc(4, 0x66);
        data_ov001_021ed158.flags_2A4.bit0 = 0;
        break;
    }
}

void Menu_Popup_EraseSaveSlot(void) {
    switch (data_ov001_021ed358.unk_9A) {
    case 0:
        func_020060fc(4, 0x65);
        if (data_ov001_021ed358.unk_9E == 0x40) {
            data_ov001_021ed358.unk_9E = 0x41;
            return;
        }
        data_ov001_021ed358.unk_9E = 0x38;
        Menu_OpenSubWindow(NULL, 6);
        Menu_WaitFramesOrTouch(1);
        if (Save_ClearSlotSummary(data_ov001_021ed358.unk_A0) != 0) {
            data_ov001_021ed158.flags_2A4.bit0 = 0;
            return;
        }
        func_020060fc(4, 0x67);
        if (data_0207326c.lastError == 0) {
            data_ov001_021ed358.unk_9E = 0x47;
            Menu_OpenSubWindow(NULL, 6);
        } else {
            data_ov001_021ed358.unk_9E = 0x4B;
            Menu_OpenSubWindow(NULL, 6);
            Menu_WaitFramesOrTouch(1);
            func_02002a1c();
        }
        break;
    case 1:
        func_020060fc(4, 0x66);
        data_ov001_021ed158.flags_2A4.bit0 = 0;
        break;
    }
}

void Menu_Popup_SaveSlot(void) {
    switch (data_ov001_021ed358.unk_9A) {
    case 0:
        func_020060fc(4, 0x65);
        data_ov001_021ed358.unk_9E = 0x30;
        Menu_OpenSubWindow(NULL, 6);
        Menu_WaitFramesOrTouch(1);
        Menu_SyncBattleFormation();
        if (Save_WriteFullSlot(data_ov001_021ed358.unk_A0) != 0) {
            func_020060fc(4, 0xB7);
            data_ov001_021ed158.flags_2A4.bit0 = 0;
            return;
        }
        func_020060fc(4, 0x67);
        if (data_0207326c.lastError == 0) {
            data_ov001_021ed358.unk_9E = 0x48;
            Menu_OpenSubWindow(NULL, 6);
        } else {
            data_ov001_021ed358.unk_9E = 0x49;
            Menu_OpenSubWindow(NULL, 6);
            Menu_WaitFramesOrTouch(1);
            func_02002a1c();
        }
        break;
    case 1:
        func_020060fc(4, 0x66);
        data_ov001_021ed158.flags_2A4.bit0 = 0;
        data_ov001_021edb58.unk_22 = 0;
        break;
    }
}

void Menu_Popup_ConfirmExitAction(void) {
    switch (data_ov001_021ed358.unk_9A) {
    case 0:
        func_020060fc(4, 0x65);
        data_ov001_021ed158.flags_2A4.bit0 = 0;
        StoryFlag_Set(0x66, 1);
        PlanetMap_ApplyWarpDestination(data_ov001_021ed358.unk_A0);
        Menu_RequestExit(1);
        Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 2, 1);
        break;
    case 1:
        func_020060fc(4, 0x66);
        data_ov001_021ed158.flags_2A4.bit0 = 0;
        Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 2, 1);
        break;
    }
    Menu_ApplyMainBgCntPreset(&data_ov001_021dc158, 0);
}

void Menu_Popup_DeleteAmigoRecord(void) {
    u16 idx;
    BestiaryEntry *table;

    switch (data_ov001_021ed358.unk_9A) {
    case 0:
        func_020060fc(4, 0x65);
        data_ov001_021ed158.flags_2A4.bit0 = 0;
        Amigo_DeleteAndCompactRecords(data_ov001_021ed358.unk_A0);
        data_0207326c.flags.bits.needsSharedFlush = 1;
        Amigo_InitAndBuildList();
        Encyclopedia_BuildCharsList();
        if (data_0218e0c8.unk_00 == 1) {
            data_ov001_021e5b58.unk_16 = data_ov001_021eda58.unk_FC;
            Menu_InitScrollbar(data_ov001_021e5b58.unk_16, 8);
        } else {
            data_ov001_021e5a58.unk_E6 = data_ov001_021eda58.unk_FC;
            Menu_InitScrollbar(data_ov001_021e5a58.unk_E6, 8);
        }
        table = data_ov001_021e9ac0;
        if (data_ov001_021eda58.unk_FE != 0) {
            data_ov001_021eda58.unk_FE--;
        }
        idx = data_ov001_021eda58.unk_FE;
        Encyclopedia_LoadCharProfileDesc((u16)table[idx].enemyId, data_ov001_021edb58.unk_00);
        data_ov001_021eda58.subState = 0x15;
        data_ov001_021eda58.unk_CE = -1;
        Menu_UpdateMainAltText();
        data_ov001_02233158.flags |= 0x200000;
        data_ov001_02233258.unk_3A =
            (u16)((data_ov001_021ea620[table[idx].enemyId].raw << 7) >> 0x1C);
        MenuText_ResetSlots(data_ov001_021edb98);
        break;
    case 1:
        func_020060fc(4, 0x66);
        data_ov001_021ed158.flags_2A4.bit0 = 0;
        data_ov001_021eda58.subState = 0x15;
        data_ov001_021eda58.unk_CE = -1;
        Menu_UpdateMainAltText();
        break;
    }
    Menu_ApplyMainBgCntPreset(&data_ov001_021dc158, 0);
}

void Menu_Scrollbar_HandleDrag(MenuTouchInput *touch, MenuStateDesc *desc, MenuScrollbar *scrollbar) {
    if (!scrollbar->flags.dragging) {
        Menu_Scrollbar_UpdateDragState(touch, scrollbar);
        return;
    }
    scrollbar->y += touch->y - scrollbar->dragY;
    if (scrollbar->y > scrollbar->maxY) {
        scrollbar->y = scrollbar->maxY;
    } else if (scrollbar->y < scrollbar->minY) {
        scrollbar->y = scrollbar->minY;
    }
    if (scrollbar->y == scrollbar->minY) {
        desc->unk_08 = 0;
    } else if (scrollbar->y == scrollbar->maxY) {
        desc->unk_08 = scrollbar->maxScroll;
    } else {
        u16 offset = (u16)(((u16)(scrollbar->y - scrollbar->minY) * scrollbar->step) >> 6);
        if (offset < scrollbar->maxScroll) {
            desc->unk_08 = offset;
        }
    }
    data_ov001_021eda58.unk_FE = desc->unk_08;
    Menu_UpdateMainAltText();
    Menu_Scrollbar_UpdateDragState(touch, scrollbar);
}

void Menu_Scrollbar_UpdateDragState(MenuTouchInput *touch, MenuScrollbar *scrollbar) {
    if (touch->held == 0) {
        scrollbar->flags.dragging = 0;
        return;
    }
    scrollbar->flags.dragging = 1;
    scrollbar->dragX = touch->x;
    scrollbar->dragY = touch->y;
}

void Menu_Scrollbar_UpdateThumbPos(MenuStateDesc *desc, MenuScrollbar *scrollbar) {
    if (desc->unk_08 == 0) {
        scrollbar->y = scrollbar->minY;
        return;
    }
    if (desc->unk_08 == scrollbar->maxScroll) {
        scrollbar->y = scrollbar->maxY;
        return;
    }
    scrollbar->y = scrollbar->minY + (u16)((s32)(desc->unk_08 << 6) / scrollbar->step);
    if (scrollbar->y > scrollbar->maxY) {
        scrollbar->y = scrollbar->maxY;
    }
}

void Menu_Scrollbar_PageStep(MenuTouchInput *touch, MenuStateDesc *desc, MenuScrollbar *scrollbar) {
    if (touch->y < scrollbar->y) {
        if (desc->unk_08 > 8) {
            func_020060fc(4, 0x65);
            desc->unk_08 -= 8;
        } else {
            if (desc->unk_08 == 0) {
                return;
            }
            func_020060fc(4, 0x65);
            desc->unk_08 = 0;
        }
    } else {
        s32 maxOffset = desc->unk_02 - 8;
        if ((s32)desc->unk_08 < maxOffset) {
            func_020060fc(4, 0x65);
            desc->unk_08 += 8;
            if (desc->unk_02 - desc->unk_08 < 8) {
                desc->unk_08 = (u16)(desc->unk_02 - 8);
            }
        } else if ((s32)desc->unk_08 > maxOffset) {
            func_020060fc(4, 0x65);
            desc->unk_08 = (u16)(desc->unk_02 - 8);
        } else {
            return;
        }
    }
    data_ov001_021eda58.unk_FE = desc->unk_08;
    Menu_UpdateMainAltText();
    Menu_Scrollbar_UpdateThumbPos(desc, scrollbar);
    Menu_Scrollbar_UpdateDragState(touch, scrollbar);
}

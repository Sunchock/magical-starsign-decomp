#include "character.h"
#include "game_state.h"
#include "gfx.h"
#include "menu.h"
#include "save.h"

typedef struct Rect16 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

typedef struct MenuPopupDesc {
    s16 unk_00;         /* +0x00 */
    s16 unk_02;         /* +0x02 */
    u16 unk_04;         /* +0x04 */
    u16 unk_06;         /* +0x06 */
    Vec2s buttonPos[2]; /* +0x08 */
    u16 unk_10;         /* +0x10 */
    s16 unk_12;         /* +0x12 */
} MenuPopupDesc;

typedef struct MenuTouchLaunchCtx {
    u8 unk_00[4];
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 rest : 30;
    } flags4;           /* +0x04 */
} MenuTouchLaunchCtx;

typedef struct MenuTouchWorkspace {
    u8 unk_00[0xA4];
    MenuStateDesc stateDescs[0x26]; /* +0xA4 */
} MenuTouchWorkspace;

typedef struct MenuTouchUiFlags {
    u8 unk_00[0x294];
    MenuPopupDesc *unk_294; /* +0x294 */
    u8 unk_298[0x0C];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags_2A4;        /* +0x2A4 */
    u8 unk_2A8[0x77C];
    struct {
        u32 unk_00 : 10;
        u32 bit10  : 1;
        u32 unk_0B : 4;
        u32 bit15  : 1;
        u32 rest   : 16;
    } flagsA24;         /* +0xA24 */
} MenuTouchUiFlags;

typedef struct MenuTouchSelectedState {
    u8 unk_00[0x9A];
    s16 unk_9A;         /* +0x9A */
    u16 unk_9C;         /* +0x9C */
    u16 unk_9E;         /* +0x9E */
} MenuTouchSelectedState;

typedef struct MenuTouchAuxState {
    u8 unk_00[0x20];
    u16 unk_20;         /* +0x20 */
} MenuTouchAuxState;

typedef struct MenuTouchDirtyFlags {
    u8 unk_00[0xD8];
    u16 unk_D8;         /* +0xD8 */
    u16 unk_DA;         /* +0xDA */
    u16 unk_DC;         /* +0xDC */
    struct {
        u16 bit0      : 1;
        u16 equipSlot : 3;
        u16 rest      : 12;
    } flagsDE;          /* +0xDE */
    u16 unk_E0;         /* +0xE0 */
    u16 unk_E2;         /* +0xE2 */
    s16 unk_E4;         /* +0xE4 */
    u16 unk_E6;         /* +0xE6 */
    u16 unk_E8;         /* +0xE8 */
    u16 unk_EA;         /* +0xEA */
    u16 unk_EC;         /* +0xEC */
    u8 unk_EE[0x3A];
    struct {
        u32 unk_00 : 2;
        u32 bit2   : 1;
        u32 bit3   : 1;
        u32 unk_04 : 5;
        u32 bit9   : 1;
        u32 unk_0A : 2;
        u32 bit12  : 1;
        u32 unk_0D : 13;
        u32 bit26  : 1;
        u32 rest   : 5;
    } flags_128;        /* +0x128 */
} MenuTouchDirtyFlags;

extern MenuTouchLaunchCtx data_0218e0c8;
extern Gx2dState data_ov001_021dc158;
extern ScreenBuf data_ov001_021dc220;
extern MenuTouchWorkspace data_ov001_021e5958;
extern MenuTouchUiFlags data_ov001_021ed158;
extern MenuTouchSelectedState data_ov001_021ed358;
extern MenuState data_ov001_021eda58;
extern MenuTouchAuxState data_ov001_021edb58;
extern u8 data_ov001_021edb98[];
extern MenuTouchDirtyFlags data_ov001_02233158;

extern void func_02002a1c(void);
extern void Gx2d_ClearBgRect(ScreenBuf *screen, const void *rect, s32 bg, s32 markDirty);
extern s32 Rect16_ContainsPoint(const Rect16 *rect, const void *point);
extern void func_020060fc(s32 ch, s16 seId);
extern void Menu_WaitFramesOrTouch(u32 frames);
extern void Menu_SlideOutState(s32 a);
extern void Menu_SlideInState(s32 a);
extern void Menu_InitMagicSlotSprites(void);
extern void PartyOrder_SnapActiveSprites(void);
extern void Menu_ApplyMainBgCntPreset(Gx2dState *gx, s32 preset);
extern void Menu_UpdateMainAltText(void);
extern void Menu_UpdateMainBg1AltText(void);
extern void MenuText_ResetSlots(void *ctx);
extern void Menu_OpenSubWindow(MenuStateDesc *param, s32 mode);
extern void Menu_EnterState21(void);
extern void Menu_EnterState16(void);
extern void Menu_EnterState10_Encyclopedia(void);
extern void Menu_EnterState0D(void);
extern void Menu_EnterState0A(void);
extern void Menu_EnterState_InvTab(u16 state);
extern void Menu_EnterState03(void);
extern void Menu_EnterState02(void);
extern void Menu_EnterRootState(void);
extern void Menu_RequestExit(s32 exitCode);
extern void Menu_Popup_DeleteAmigoRecord(void);
extern void Menu_Popup_ConfirmExitAction(void);
extern void Menu_Popup_SaveSlot(void);
extern void Menu_Popup_EraseSaveSlot(void);
extern void Menu_Popup_LoadSaveSlot(void);
extern void MenuPartySprites_SetAnimSeqAll(s32 a);
extern s32 Save_BackupSharedBlock(void);
extern Character *Party_GetCharacter(s32 index);
extern void Menu_BuildUnlockedPlanetsList(void);
extern void ItemCat_BuildEquipListForSlot(const Character *ch, s32 slot, s32 includeEmpty);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_TouchPopup_LoadSaveSlot(void *unused, TouchState *touch) {
    MenuPopupDesc *desc = data_ov001_021ed158.unk_294;
    Vec2s *pt;
    u16 i;

    (void)unused;
    data_ov001_021ed358.unk_9A = -1;
    pt = desc->buttonPos;
    i = 0;
    do {
        Rect16 rect;

        rect.x = pt->x;
        rect.y = pt->y;
        rect.w = 0x28;
        rect.h = 0x10;
        if (Rect16_ContainsPoint(&rect, &touch->unk_08) != 0) {
            if (touch->flags.bits.bit2) {
                data_ov001_021ed358.unk_9A = (s16)i;
                Menu_Popup_LoadSaveSlot();
                return;
            }
            if (touch->unk_04 != 0) {
                data_ov001_021ed358.unk_9A = (s16)i;
            }
            return;
        }
        i++;
        pt++;
    } while (i < 2);
}

void Menu_TouchPopup_EraseSaveSlot(void *unused, TouchState *touch) {
    MenuPopupDesc *desc = data_ov001_021ed158.unk_294;
    Vec2s *pt;
    u16 i;

    (void)unused;
    data_ov001_021ed358.unk_9A = -1;
    pt = desc->buttonPos;
    i = 0;
    do {
        Rect16 rect;

        rect.x = pt->x;
        rect.y = pt->y;
        rect.w = 0x28;
        rect.h = 0x10;
        if (Rect16_ContainsPoint(&rect, &touch->unk_08) != 0) {
            if (touch->flags.bits.bit2) {
                data_ov001_021ed358.unk_9A = (s16)i;
                Menu_Popup_EraseSaveSlot();
                return;
            }
            if (touch->unk_04 != 0) {
                data_ov001_021ed358.unk_9A = (s16)i;
            }
            return;
        }
        i++;
        pt++;
    } while (i < 2);
}

void Menu_TouchPopup_SaveSlot(void *unused, TouchState *touch) {
    MenuPopupDesc *desc = data_ov001_021ed158.unk_294;
    Vec2s *pt;
    u16 i;

    (void)unused;
    data_ov001_021ed358.unk_9A = -1;
    pt = desc->buttonPos;
    i = 0;
    do {
        Rect16 rect;

        rect.x = pt->x;
        rect.y = pt->y;
        rect.w = 0x28;
        rect.h = 0x10;
        if (Rect16_ContainsPoint(&rect, &touch->unk_08) != 0) {
            if (touch->flags.bits.bit2) {
                data_ov001_021ed358.unk_9A = (s16)i;
                Menu_Popup_SaveSlot();
                return;
            }
            if (touch->unk_04 != 0) {
                data_ov001_021ed358.unk_9A = (s16)i;
            }
            return;
        }
        i++;
        pt++;
    } while (i < 2);
}

void Menu_TouchPopup_ConfirmExitAction(void *unused, TouchState *touch) {
    MenuPopupDesc *desc = data_ov001_021ed158.unk_294;
    Vec2s *pt;
    u16 i;

    (void)unused;
    data_ov001_021ed358.unk_9A = -1;
    pt = desc->buttonPos;
    i = 0;
    do {
        Rect16 rect;

        rect.x = pt->x;
        rect.y = pt->y;
        rect.w = 0x28;
        rect.h = 0x10;
        if (Rect16_ContainsPoint(&rect, &touch->unk_08) != 0) {
            if (touch->flags.bits.bit2) {
                data_ov001_021ed358.unk_9A = (s16)i;
                Menu_Popup_ConfirmExitAction();
                return;
            }
            if (touch->unk_04 != 0) {
                data_ov001_021ed358.unk_9A = (s16)i;
            }
            return;
        }
        i++;
        pt++;
    } while (i < 2);
}

void Menu_TouchPopup_DeleteAmigoRecord(void *unused, TouchState *touch) {
    MenuPopupDesc *desc = data_ov001_021ed158.unk_294;
    Vec2s *pt;
    u16 i;

    (void)unused;
    data_ov001_021ed358.unk_9A = -1;
    pt = desc->buttonPos;
    i = 0;
    do {
        Rect16 rect;

        rect.x = pt->x;
        rect.y = pt->y;
        rect.w = 0x28;
        rect.h = 0x10;
        if (Rect16_ContainsPoint(&rect, &touch->unk_08) != 0) {
            if (touch->flags.bits.bit2) {
                data_ov001_021ed358.unk_9A = (s16)i;
                Menu_Popup_DeleteAmigoRecord();
                return;
            }
            if (touch->unk_04 != 0) {
                data_ov001_021ed358.unk_9A = (s16)i;
            }
            return;
        }
        i++;
        pt++;
    } while (i < 2);
}

void Menu_TouchPopup_DismissMessage(void *unused, TouchState *touch) {
    (void)unused;
    data_ov001_021ed358.unk_9A = -1;
    if (!touch->flags.bits.bit2) {
        return;
    }
    func_020060fc(4, 0x65);
    data_ov001_021ed158.flags_2A4.bit0 = 0;
    switch (data_ov001_021ed358.unk_9E) {
    case 0x1A:
    case 0x1B:
        Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 2, 1);
        break;
    case 0x47:
        data_ov001_021ed358.unk_9E = 0x40;
        Menu_OpenSubWindow(NULL, 2);
        break;
    case 0x4F:
        data_ov001_021ed158.flags_2A4.bit0 = 1;
        data_ov001_021ed358.unk_9E = 0x3C;
        Menu_WaitFramesOrTouch(1);
        if (Save_BackupSharedBlock() != 0) {
            func_020060fc(4, 0xB7);
            Menu_RequestExit(2);
        } else {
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
        }
        break;
    }
    if (data_0218e0c8.flags4.bit1 && data_ov001_021ed358.unk_9E == 0x49) {
        Menu_RequestExit(5);
    }
    Menu_ApplyMainBgCntPreset(&data_ov001_021dc158, 0);
}

void Menu_HandleRootFullAction(MenuStateDesc *param) {
    func_020060fc(4, 0x65);
    switch (param->unk_04) {
    case 0:
        Menu_SlideInState(3);
        Menu_EnterState03();
        Menu_UpdateMainAltText();
        return;
    case 1:
        if (StoryFlag_Get(0x44D) == 0) {
            func_020060fc(4, 0x67);
            param->unk_04 = -1;
            return;
        }
        Menu_SlideInState(0xA);
        Menu_EnterState0A();
        Menu_UpdateMainAltText();
        return;
    case 2:
        data_ov001_021ed158.flagsA24.bit15 = 0;
        Menu_BuildUnlockedPlanetsList();
        data_ov001_02233158.flags_128.bit9 = 1;
        Menu_SlideInState(0xD);
        Menu_EnterState0D();
        Menu_InitMagicSlotSprites();
        Menu_UpdateMainAltText();
        return;
    case 3:
        data_ov001_02233158.flags_128.bit3 = 1;
        Menu_SlideInState(0x10);
        Menu_EnterState10_Encyclopedia();
        Menu_UpdateMainAltText();
        return;
    case 4:
        data_ov001_02233158.flags_128.bit12 = 1;
        data_ov001_021ed158.flagsA24.bit10 = 1;
        MenuPartySprites_SetAnimSeqAll(0);
        PartyOrder_SnapActiveSprites();
        Menu_SlideInState(0x16);
        Menu_EnterState16();
        Menu_UpdateMainAltText();
        return;
    case 5:
        data_ov001_02233158.flags_128.bit2 = 1;
        Menu_SlideInState(0x21);
        Menu_EnterState21();
        Menu_UpdateMainAltText();
        return;
    case 6:
        Menu_RequestExit(0);
        return;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    default:
        return;
    }
    data_ov001_021eda58.unk_CE = param->unk_04 - 7;
    data_ov001_021e5958.stateDescs[2].unk_0E = data_ov001_021eda58.unk_CE;
    Menu_SlideInState(2);
    Menu_EnterState02();
    Menu_UpdateMainAltText();
}

void Menu_HandleRootBasicAction(MenuStateDesc *param) {
    func_020060fc(4, 0x65);
    switch (param->unk_04) {
    case 0:
        Menu_SlideInState(3);
        Menu_EnterState03();
        Menu_UpdateMainAltText();
        break;
    case 1:
        data_ov001_02233158.flags_128.bit3 = 1;
        Menu_SlideInState(0x10);
        Menu_EnterState10_Encyclopedia();
        Menu_UpdateMainAltText();
        break;
    case 2:
        Menu_RequestExit(0);
        break;
    case 3:
        data_ov001_021eda58.unk_CE = 0;
        data_ov001_021e5958.stateDescs[2].unk_0E = data_ov001_021eda58.unk_CE;
        Menu_SlideInState(2);
        Menu_EnterState02();
        Menu_UpdateMainAltText();
        break;
    }
}

void Menu_HandleEquipSlotSelect(MenuStateDesc *param) {
    Character *ch;
    u16 slot;

    ch = Party_GetCharacter(param->unk_0A);
    slot = (u16)(param->unk_04 - 1);
    if (ch->equip[slot] == 0) {
        ItemCat_BuildEquipListForSlot(ch, slot, 0);
        if (data_ov001_021eda58.shopItemCount == 0) {
            func_020060fc(4, 0x67);
            return;
        }
    } else {
        ItemCat_BuildEquipListForSlot(ch, slot, 1);
    }

    func_020060fc(4, 0x65);
    data_ov001_02233158.flagsDE.bit0 = 1;
    data_ov001_021edb58.unk_20 = 6;
    data_ov001_02233158.unk_D8 = (u16)(slot + 1);
    data_ov001_02233158.unk_DC = param->unk_0A;
    data_ov001_02233158.unk_DA = 0;
    data_ov001_02233158.flagsDE.equipSlot = slot;
    data_ov001_02233158.unk_E4 = -1;
    data_ov001_02233158.unk_EA = param->unk_0A;
    data_ov001_02233158.unk_EC = param->scrollOffset;
    data_ov001_02233158.unk_E2 = data_ov001_021eda58.shopItemCount;
    data_ov001_02233158.unk_E8 = 0;
    Menu_SlideInState(data_ov001_021eda58.state);
    data_ov001_021eda58.subState = 0x15;
    data_ov001_021eda58.unk_CC = 0x13;
    Menu_UpdateMainAltText();
    Menu_UpdateMainBg1AltText();
    MenuText_ResetSlots(data_ov001_021edb98);
}

void Menu_HandleBackToRootAction(MenuStateDesc *param) {
    if (param->unk_04 != 0) {
        return;
    }
    func_020060fc(4, 0x66);
    data_ov001_021e5958.stateDescs[0].unk_04 = -1;
    Menu_SlideOutState(0);
    Menu_EnterRootState();
    Menu_UpdateMainAltText();
}

void Menu_HandleInvTabAction(MenuStateDesc *param) {
    switch (param->unk_04) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        func_020060fc(4, 0x65);
        Menu_EnterState_InvTab((u16)(param->unk_04 + 4));
        Menu_UpdateMainAltText();
        MenuText_ResetSlots(data_ov001_021edb98);
        break;
    case 6:
        func_020060fc(4, 0x66);
        Menu_SlideOutState(0);
        Menu_EnterRootState();
        Menu_UpdateMainAltText();
        data_ov001_02233158.flags_128.bit26 = 1;
        break;
    }
}

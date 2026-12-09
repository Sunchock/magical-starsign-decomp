#include "game_state.h"
#include "gfx.h"
#include "map_info.h"
#include "menu.h"
#include "menu_item_collect.h"

typedef struct ItemFieldStride {
    s32 val;
    u8 pad[0x44];
} ItemFieldStride;

typedef struct MenuSlotCoord {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
    s16 x;
    s16 y;
} MenuSlotCoord;

typedef union MagicSlotBits {
    u32 raw;
    struct {
        u32 bit0    : 1;
        u32 bit1    : 1;
        u32 unk_02  : 5;
        u32 element : 3;
        u32 rest    : 22;
    } bits;
} MagicSlotBits;

typedef union MenuPlanetItemRef {
    u16 raw;
    struct {
        u16 slot    : 4;
        u16 entryId : 8;
        u16 rest    : 4;
    } bits;
} MenuPlanetItemRef;

typedef struct MenuPlanetNoteEntry {
    u16 type;           /* +0x00 */
    u16 unk_02;         /* +0x02 */
    u16 unk_04;         /* +0x04 */
    u16 unk_06;         /* +0x06 */
    u8 unk_08[0x0A];
} MenuPlanetNoteEntry;

typedef struct MenuTouchNavState {
    u8 unk_00[0xC8];
    u16 state;          /* +0xC8 */
    u16 subState;       /* +0xCA */
    u16 unk_CC;         /* +0xCC */
    s16 unk_CE;         /* +0xCE */
    u8 unk_D0[4];
    s16 unk_D4;         /* +0xD4 */
    s16 unk_D6;         /* +0xD6 */
    u8 unk_D8[0x16];
    u16 unk_EE;         /* +0xEE */
    u16 unk_F0;         /* +0xF0 */
    u8 unk_F2[4];
    u16 unk_F6;         /* +0xF6 */
    u16 unk_F8;         /* +0xF8 */
    u16 unk_FA;         /* +0xFA */
    u16 unk_FC;         /* +0xFC */
    u16 unk_FE;         /* +0xFE */
} MenuTouchNavState;

typedef struct MenuTouchUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00 : 6;
        u32 bit6   : 1;
        u32 bit7   : 1;
        u32 bit8   : 1;
        u32 unk_09 : 6;
        u32 bit15  : 1;
        u32 rest   : 16;
    } flagsA24;         /* +0xA24 */
} MenuTouchUiFlags;

typedef struct MenuTouchSelectedState {
    u8 unk_00[0x8E];
    u16 itemId;         /* +0x8E */
    u8 unk_90[0x0E];
    u16 unk_9E;         /* +0x9E */
    u16 unk_A0;         /* +0xA0 */
} MenuTouchSelectedState;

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
    s16 unk_E6;         /* +0xE6 */
    u16 unk_E8;         /* +0xE8 */
    u16 unk_EA;         /* +0xEA */
    u16 unk_EC;         /* +0xEC */
    u8 unk_EE[0x3A];
    struct {
        u32 bit0   : 1;
        u32 bit1   : 1;
        u32 unk_02 : 5;
        u32 bit7   : 1;
        u32 bit8   : 1;
        u32 bit9   : 1;
        u32 bit10  : 1;
        u32 unk_0B : 4;
        u32 bit15  : 1;
        u32 bit16  : 1;
        u32 unk_11 : 3;
        u32 bit20  : 1;
        u32 unk_15 : 5;
        u32 bit26  : 1;
        u32 rest   : 5;
    } flags_128;        /* +0x128 */
    u8 unk_12C[0x10];
    struct {
        u32 bit0   : 1;
        u32 bit1   : 1;
        u32 bit2   : 1;
        u32 unk_03 : 2;
        u32 bit5   : 1;
        u32 bit6   : 1;
        u32 bit7   : 1;
        u32 bit8   : 1;
        u32 rest   : 23;
    } flags_13C;        /* +0x13C */
} MenuTouchDirtyFlags;

typedef struct MenuTouchLayoutState {
    u8 unk_00[0x32];
    u16 unk_32;         /* +0x32 */
    u8 unk_34[4];
    s16 unk_38;         /* +0x38 */
} MenuTouchLayoutState;

typedef struct MenuTouchPartyCounter {
    u8 unk_00[0xA2];
    u16 count;          /* +0xA2 */
    u8 unk_A4[0x34];
    s16 unk_D8;         /* +0xD8 */
} MenuTouchPartyCounter;

typedef struct MenuTouchStateAux {
    u8 unk_00[0x48];
    s16 unk_48;         /* +0x48 */
    u8 unk_4A[0x0E];
    s16 unk_58;         /* +0x58 */
    u8 unk_5A[0x1E];
    s16 unk_78;         /* +0x78 */
    u8 unk_7A[0x3C];
    u16 unk_B6;         /* +0xB6 */
    u8 unk_B8[4];
    u16 unk_BC;         /* +0xBC */
    u8 unk_BE[8];
    u16 unk_C6;         /* +0xC6 */
    u8 unk_C8[4];
    u16 unk_CC;         /* +0xCC */
    u8 unk_CE[8];
    u16 unk_D6;         /* +0xD6 */
    u8 unk_D8[4];
    u16 unk_DC;         /* +0xDC */
    u8 unk_DE[8];
    u16 unk_E6;         /* +0xE6 */
    u8 unk_E8[4];
    u16 unk_EC;         /* +0xEC */
} MenuTouchStateAux;

typedef struct MenuTouchAuxSortState {
    u8 unk_00[0x20];
    u16 sortType;       /* +0x20 */
} MenuTouchAuxSortState;

typedef struct MenuTouchScrollPos {
    u8 unk_00[0xFC];
    s16 x;              /* +0xFC */
    s16 y;              /* +0xFE */
} MenuTouchScrollPos;

typedef struct MenuTouchScrollState {
    u8 unk_00[0x0C];
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags;            /* +0x0C */
} MenuTouchScrollState;

extern ItemFieldStride data_0204a304[];
extern const u8 data_ov001_021c54ac[];
extern const MenuSlotCoord data_ov001_021c564c[];
extern const MenuPlanetNoteEntry data_ov001_021c6bd0[];
extern u8 data_ov001_021dc158[];
extern ScreenBuf data_ov001_021dc220;
extern ScreenBuf data_ov001_021e0d3c;
extern MenuTouchPartyCounter data_ov001_021e5958;
extern MenuTouchStateAux data_ov001_021e5a58;
extern MenuItemListEntry data_ov001_021e5c6c[][0x200];
extern MenuItemListEntry data_ov001_021e8c6c[];
extern MenuTouchScrollPos data_ov001_021e9b58;
extern MenuTouchScrollState data_ov001_021e9c58;
extern MenuPlanetItemRef data_ov001_021e9c66[];
extern MenuTouchUiFlags data_ov001_021ed158;
extern MenuTouchSelectedState data_ov001_021ed358;
extern MenuTouchNavState data_ov001_021eda58;
extern MenuTouchAuxSortState data_ov001_021edb58;
extern u8 data_ov001_021edb98[];
extern u8 data_ov001_02209804[];
extern MenuTouchDirtyFlags data_ov001_02233158;
extern MenuTouchLayoutState data_ov001_02233258;

extern void func_02002f34(ScreenBuf *scr, const void *src, u32 palIdx, u32 size);
extern void Gx2d_ClearBgRect(ScreenBuf *screen, const void *rect, s32 bg, s32 markDirty);
extern void func_020060fc(s32 ch, s16 seId);
extern void Menu_FadeTransitionToState(s32 a, s32 b);
extern void Menu_SlideOutState(s32 a);
extern void Menu_SlideInState(s32 a);
extern void Menu_ApplyMainBgCntPreset(void *gx, s32 preset);
extern void Menu_UpdateMainAltText(void);
extern void Menu_UpdateMainBg1AltText(void);
extern void MenuText_ResetSlots(void *engine);
extern void Menu_OpenSubWindow(MenuStateDesc *param, s32 mode);
extern void Menu_EnterState14(void);
extern void Menu_EnterState13(void);
extern void Menu_EnterState12(void);
extern void Menu_EnterState11_Bestiary(void);
extern void Menu_EnterState0E(void);
extern void Menu_EnterState0D(void);
extern void Menu_EnterState0B(void);
extern void Menu_EnterState0A(void);
extern void Menu_EnterState_InvTab(u16 state);
extern void Menu_EnterRootState(void);
extern u16 PlanetMap_ResolveEntryMapId(s32 entryId);
extern void Menu_BuildOwnedMagicList(void);
extern void Menu_BuildUnlockedPlanetsList(void);
extern void Menu_BuildPlanetNotesList(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_HandleInvTabSwitch(MenuStateDesc *param) {
    s32 tab = param->unk_04;
    u16 targetState;

    switch (tab) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    default:
        return;
    }

    targetState = (u16)(tab + 4);
    if (data_ov001_021eda58.state != targetState) {
        func_020060fc(4, 0x65);
        Menu_EnterState_InvTab(targetState);
        Menu_UpdateMainAltText();
        MenuText_ResetSlots(data_ov001_021edb98);
    }
}

void Menu_HandleInvItemSelect(MenuStateDesc *param, s32 confirm) {
    u16 slot = (u16)(param->unk_04 - 3);

    if (confirm != 0 && data_ov001_021ed158.flagsA24.bit7 != 0 &&
        slot == data_ov001_021eda58.unk_D6 && slot == data_ov001_021eda58.unk_D4) {
        u16 state = data_ov001_021eda58.state;
        u16 itemId = (u16)data_ov001_021e5c6c[state - 4][param->unk_08 + slot].itemId;

        if (state == 7) {
            return;
        }
        if (state == 8) {
            return;
        }
        if (state == 9) {
            switch (itemId) {
            case 0x32:
            case 0x33:
            case 0x34:
            case 0x35:
            case 0x36:
                break;
            default:
                return;
            }
        }

        func_020060fc(4, 0x65);
        data_ov001_02233158.flagsDE.bit0 = 1;
        data_ov001_02233158.unk_D8 = 0;
        data_ov001_02233158.unk_DC = 0;
        data_ov001_02233158.unk_DA = itemId;
        data_ov001_02233158.flagsDE.equipSlot = (u16)(data_0204a304[itemId].val - 6);
        data_ov001_02233158.unk_E4 = -1;
        data_ov001_02233158.unk_E6 = data_ov001_021eda58.unk_D4;
        data_ov001_021edb58.sortType = 6;
        data_ov001_02233158.unk_EA = param->unk_0A;
        data_ov001_02233158.unk_EC = param->scrollOffset;
        data_ov001_02233158.unk_E2 = data_ov001_021e5958.count;
        data_ov001_02233158.unk_E8 = 0;
        data_ov001_02233158.flags_128.bit26 = 1;
        Menu_SlideInState(data_ov001_021eda58.state);
        data_ov001_021ed158.flagsA24.bit6 = 0;
        data_ov001_021ed158.flagsA24.bit7 = 0;
        data_ov001_021ed158.flagsA24.bit8 = 0;
        data_ov001_021eda58.unk_D4 = -1;
        data_ov001_021eda58.unk_D6 = -1;
        data_ov001_021eda58.subState = 0x15;
        data_ov001_021eda58.unk_CC = 0x13;
        Menu_UpdateMainAltText();
        Menu_UpdateMainBg1AltText();
        MenuText_ResetSlots(data_ov001_02209804);
        return;
    }

    if (confirm != 0 && data_ov001_021ed158.flagsA24.bit6 != 0 &&
        slot == data_ov001_021eda58.unk_D4) {
        data_ov001_021ed158.flagsA24.bit7 = 1;
        data_ov001_021eda58.unk_D6 = data_ov001_021eda58.unk_D4;
        data_ov001_021ed358.itemId =
            (u16)data_ov001_021e5c6c[data_ov001_021eda58.state - 4][param->unk_08 + slot].itemId;
        return;
    }

    if (data_ov001_021ed158.flagsA24.bit6 != 0) {
        if (data_ov001_021eda58.unk_D4 != slot) {
            func_020060fc(4, 0x65);
            data_ov001_021eda58.unk_D4 = slot;
            data_ov001_021ed358.itemId =
                (u16)data_ov001_021e8c6c[param->unk_08 + slot].itemId;
        }
    } else {
        func_020060fc(4, 0x65);
        data_ov001_021ed158.flagsA24.bit6 = 1;
        data_ov001_021ed158.flagsA24.bit7 = 0;
        data_ov001_021ed158.flagsA24.bit8 = 0;
        data_ov001_021eda58.unk_D4 = slot;
        data_ov001_021eda58.unk_D6 = -1;
        data_ov001_021ed358.itemId =
            (u16)data_ov001_021e5c6c[data_ov001_021eda58.state - 4][param->unk_08 + slot].itemId;
    }
}

void Menu_HandleInvListAction(MenuStateDesc *param) {
    switch (param->unk_04) {
    case 0:
        func_020060fc(4, 0x66);
        data_ov001_021e5958.unk_D8 = -1;
        data_ov001_021eda58.unk_D4 = -1;
        Menu_SlideOutState(0);
        Menu_EnterRootState();
        Menu_UpdateMainAltText();
        data_ov001_02233158.flags_128.bit26 = 1;
        break;
    case 1:
        func_020060fc(4, 0x65);
        param->unk_08 -= 6;
        data_ov001_021ed158.flagsA24.bit6 = 0;
        data_ov001_021ed158.flagsA24.bit7 = 0;
        data_ov001_021eda58.subState = 0x15;
        data_ov001_021ed158.flagsA24.bit8 = 0;
        data_ov001_021eda58.unk_D4 = -1;
        data_ov001_021eda58.unk_D6 = -1;
        Menu_UpdateMainAltText();
        break;
    case 2:
        func_020060fc(4, 0x65);
        param->unk_08 += 6;
        data_ov001_021ed158.flagsA24.bit6 = 0;
        data_ov001_021ed158.flagsA24.bit7 = 0;
        data_ov001_021eda58.subState = 0x15;
        data_ov001_021ed158.flagsA24.bit8 = 0;
        data_ov001_021eda58.unk_D4 = -1;
        data_ov001_021eda58.unk_D6 = -1;
        Menu_UpdateMainAltText();
        break;
    }
}

void Menu_HandlePlanetSelect(MenuStateDesc *param) {
    switch (param->unk_04) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        func_020060fc(4, 0x65);
        data_ov001_02233158.flags_128.bit7 = 1;
        data_ov001_021eda58.unk_EE = param->unk_04;
        data_ov001_02233258.unk_32 = data_ov001_021eda58.unk_EE;
        if (data_ov001_02233258.unk_32 == 1 && StoryFlag_Get(0x44A) != 0) {
            data_ov001_02233258.unk_32 = 7;
        }
        Menu_BuildPlanetNotesList();
        Menu_SlideInState(0xB);
        Menu_EnterState0B();
        Menu_UpdateMainAltText();
        break;
    case 7:
        func_020060fc(4, 0x66);
        Menu_SlideOutState(0);
        Menu_EnterRootState();
        Menu_UpdateMainAltText();
        break;
    }
}

void Menu_HandlePlanetEntrySelect(MenuStateDesc *param) {
    s32 idx;
    MenuPlanetItemRef *slotRef;
    const MenuPlanetNoteEntry *entry;

    if (param->unk_04 == 0) {
        func_020060fc(4, 0x66);
        data_ov001_021e5a58.unk_48 = -1;
        Menu_SlideOutState(0xA);
        Menu_EnterState0A();
        Menu_UpdateMainAltText();
        return;
    }

    idx = param->unk_04 - 1;
    slotRef = &data_ov001_021e9c66[idx];
    entry = &data_ov001_021c6bd0[slotRef->bits.entryId];

    if (entry->type == 0) {
        u16 mapId = PlanetMap_ResolveEntryMapId(slotRef->bits.entryId);

        if (mapId == g_GameState.currentMapId) {
            param->unk_04 = -1;
            return;
        }

        if (g_MapInfoTable[mapId].planetId != Map_GetCurrentPlanetId()) {
            func_020060fc(4, 0x67);
            data_ov001_021ed358.unk_9E = 0x1A;
            Menu_OpenSubWindow(param, 6);
        } else if (StoryFlag_Get(0x461) == 0) {
            func_020060fc(4, 0x67);
            data_ov001_021ed358.unk_9E = 0x1B;
            Menu_OpenSubWindow(param, 6);
        } else {
            func_020060fc(4, 0x65);
            Menu_OpenSubWindow(param, 4);
            data_ov001_021ed358.unk_A0 = slotRef->bits.entryId;
        }

        data_ov001_021eda58.unk_CE = -1;
        data_ov001_021eda58.subState = 0x15;
        Menu_ApplyMainBgCntPreset(data_ov001_021dc158, 1);
        return;
    }

    if (entry->type == 1) {
        func_020060fc(4, 0x65);
        data_ov001_021eda58.unk_F0 = entry->unk_06;
        Menu_FadeTransitionToState(0xC, 1);
    }
}

void Menu_HandlePlanetNoteBack(MenuStateDesc *param) {
    if (param->unk_04 == 0) {
        func_020060fc(4, 0x66);
        data_ov001_021e5a58.unk_58 = -1;
        Menu_FadeTransitionToState(0xB, 1);
    }
}

void Menu_HandleMagicTabOrSlot(MenuStateDesc *param) {
    MagicSlotBits *magic;

    switch (param->unk_04) {
    case 0:
        func_020060fc(4, 0x65);
        data_ov001_021ed158.flagsA24.bit15 = 0;
        Menu_BuildUnlockedPlanetsList();
        data_ov001_021eda58.subState = 0x15;
        data_ov001_02233158.flags_128.bit9 = 1;
        Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 1, 1);
        MenuText_ResetSlots(data_ov001_021edb98);
        return;
    case 1:
        func_020060fc(4, 0x65);
        data_ov001_021ed158.flagsA24.bit15 = 1;
        Menu_BuildOwnedMagicList();
        data_ov001_021eda58.subState = 0x15;
        data_ov001_02233158.flags_128.bit10 = 1;
        data_ov001_02233158.flags_128.bit15 = 1;
        Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 1, 1);
        MenuText_ResetSlots(data_ov001_021edb98);
        return;
    case 2:
        func_020060fc(4, 0x66);
        Menu_SlideOutState(0);
        Menu_EnterRootState();
        Menu_UpdateMainAltText();
        func_02002f34(&data_ov001_021dc220, data_ov001_021c54ac, 0xF, 0x20);
        data_ov001_02233158.flags_128.bit16 = 1;
        return;
    default:
        func_020060fc(4, 0x65);
        if (data_ov001_021ed158.flagsA24.bit15 != 0) {
            magic = (MagicSlotBits *)g_MagicSlots;
            if (!magic[data_ov001_021c564c[param->unk_04 - 3].unk_06].bits.bit1) {
                data_ov001_02233258.unk_38 =
                    (s16)(magic[data_ov001_021c564c[param->unk_04 - 3].unk_06].bits.element - 1);
                Menu_FadeTransitionToState(0xF, 0);
                return;
            }
            data_ov001_02233158.flags_13C.bit6 = 1;
            data_ov001_02233158.flags_13C.bit7 = 1;
        } else {
            data_ov001_02233158.flags_13C.bit5 = 1;
        }
        data_ov001_021ed358.itemId = (u16)(param->unk_04 - 3);
        Menu_SlideInState(0xE);
        Menu_EnterState0E();
        Menu_UpdateMainAltText();
        func_02002f34(&data_ov001_021dc220, data_ov001_021c54ac, 0xF, 0x20);
        break;
    }
}

void Menu_HandleMagicDetailBack(MenuStateDesc *param) {
    if (param->unk_04 != 0) {
        return;
    }
    func_020060fc(4, 0x66);
    data_ov001_021e5a58.unk_78 = -1;
    if (data_ov001_021ed158.flagsA24.bit15 != 0) {
        data_ov001_02233158.flags_128.bit10 = 1;
    } else {
        data_ov001_02233158.flags_128.bit9 = 1;
    }
    Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 1, 1);
    Menu_SlideOutState(0xD);
    Menu_EnterState0D();
    Menu_UpdateMainAltText();
    Gx2d_ClearBgRect(&data_ov001_021e0d3c, NULL, 1, 1);
    data_ov001_02233158.flags_13C.bit8 = 1;
}

void Menu_HandleMagicSlotUnlockBack(MenuStateDesc *param) {
    if (param->unk_04 == 0) {
        func_020060fc(4, 0x66);
        Menu_FadeTransitionToState(0xD, 0);
    }
}

void Menu_HandleEncyclopediaCategory(MenuStateDesc *param) {
    data_ov001_021e9b58.x = 0xE8;
    data_ov001_021e9b58.y = 0x38;

    switch (param->unk_04) {
    case 0:
        if (data_ov001_021eda58.unk_F6 == 0) {
            func_020060fc(4, 0x67);
            return;
        }
        func_020060fc(4, 0x65);
        data_ov001_021e5a58.unk_B6 = data_ov001_021eda58.unk_F6;
        data_ov001_021e5a58.unk_BC = data_ov001_021eda58.unk_FE;
        if (data_ov001_021eda58.unk_F6 < 9) {
            data_ov001_021e9c58.flags.bit0 = 0;
        } else {
            data_ov001_021e9c58.flags.bit0 = 1;
            data_ov001_021e9b58.x = 0xE8;
            data_ov001_021e9b58.y = 0x38;
        }
        data_ov001_02233158.flags_128.bit1 = 1;
        data_ov001_02233158.flags_13C.bit2 = 1;
        Menu_SlideInState(0x11);
        Menu_EnterState11_Bestiary();
        Menu_UpdateMainAltText();
        break;
    case 1:
        if (data_ov001_021eda58.unk_F8 == 0) {
            func_020060fc(4, 0x67);
            return;
        }
        func_020060fc(4, 0x65);
        data_ov001_021e5a58.unk_C6 = data_ov001_021eda58.unk_F8;
        data_ov001_021e5a58.unk_CC = data_ov001_021eda58.unk_FE;
        if (data_ov001_021eda58.unk_F8 < 9) {
            data_ov001_021e9c58.flags.bit0 = 0;
        } else {
            data_ov001_021e9c58.flags.bit0 = 1;
            data_ov001_021e9b58.x = 0xE8;
            data_ov001_021e9b58.y = 0x38;
        }
        data_ov001_02233158.flags_128.bit1 = 1;
        data_ov001_02233158.flags_13C.bit2 = 1;
        Menu_SlideInState(0x12);
        Menu_EnterState12();
        Menu_UpdateMainAltText();
        break;
    case 2:
        if (data_ov001_021eda58.unk_FA == 0) {
            func_020060fc(4, 0x67);
            return;
        }
        func_020060fc(4, 0x65);
        data_ov001_021e5a58.unk_D6 = data_ov001_021eda58.unk_FA;
        data_ov001_021e5a58.unk_DC = data_ov001_021eda58.unk_FE;
        if (data_ov001_021eda58.unk_FA < 9) {
            data_ov001_021e9c58.flags.bit0 = 0;
        } else {
            data_ov001_021e9c58.flags.bit0 = 1;
            data_ov001_021e9b58.x = 0xE8;
            data_ov001_021e9b58.y = 0x38;
        }
        data_ov001_02233158.flags_128.bit1 = 1;
        data_ov001_02233158.flags_13C.bit2 = 1;
        Menu_SlideInState(0x13);
        Menu_EnterState13();
        Menu_UpdateMainAltText();
        break;
    case 3:
        if (data_ov001_021eda58.unk_FC == 0) {
            func_020060fc(4, 0x67);
            return;
        }
        func_020060fc(4, 0x65);
        data_ov001_021e5a58.unk_E6 = data_ov001_021eda58.unk_FC;
        data_ov001_021e5a58.unk_EC = data_ov001_021eda58.unk_FE;
        if (data_ov001_021eda58.unk_FC < 9) {
            data_ov001_021e9c58.flags.bit0 = 0;
        } else {
            data_ov001_021e9c58.flags.bit0 = 1;
            data_ov001_021e9b58.x = 0xE8;
            data_ov001_021e9b58.y = 0x38;
        }
        data_ov001_02233158.flags_128.bit1 = 1;
        data_ov001_02233158.flags_13C.bit2 = 1;
        Menu_SlideInState(0x14);
        Menu_EnterState14();
        Menu_UpdateMainAltText();
        break;
    case 4:
        func_020060fc(4, 0x66);
        data_ov001_02233158.flags_128.bit20 = 1;
        Menu_SlideOutState(0);
        Menu_EnterRootState();
        Menu_UpdateMainAltText();
        data_ov001_02233158.flags_128.bit1 = 1;
        data_ov001_02233158.flags_13C.bit1 = 1;
        break;
    }
}

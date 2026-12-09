#include "enemy.h"
#include "menu.h"
#include "save.h"

typedef struct MenuListState {
    u8 unk_00[0xCA];
    u16 subState;       /* +0xCA */
    u8 unk_CC[2];
    s16 unk_CE;         /* +0xCE */
    u8 unk_D0[8];
    s16 unk_D8;         /* +0xD8 */
    u8 unk_DA[4];
    u16 unk_DE;         /* +0xDE */
    u8 unk_E0[0x1E];
    u16 unk_FE;         /* +0xFE */
} MenuListState;

typedef struct MenuListUiFlags {
    u8 unk_00[0xA24];
    union {
        u32 raw;
        struct {
            u32 unk_00     : 16;
            u32 detailOpen : 1;
            u32 unk_11     : 15;
        } bits;
    } flags_A24;        /* +0xA24 */
} MenuListUiFlags;

typedef struct MenuListSelectedState {
    u8 unk_00[0x9E];
    s16 unk_9E;         /* +0x9E */
    u16 unk_A0;         /* +0xA0 */
} MenuListSelectedState;

typedef struct MenuListFlags {
    u8 unk_00[0x128];
    u32 flags_128;      /* +0x128 */
    u8 unk_12C[0x10];
    u32 flags_13C;      /* +0x13C */
} MenuListFlags;

typedef struct MenuListLayoutState {
    u8 unk_00[0x36];
    s16 unk_36;         /* +0x36 */
    u8 unk_38[2];
    u16 unk_3A;         /* +0x3A */
    u8 unk_3C[6];
    u16 unk_42;         /* +0x42 */
} MenuListLayoutState;

typedef struct EncyclopediaCharEntry {
    u32 raw;
    u8 unk_04[0x70];
} EncyclopediaCharEntry;

typedef struct AmigoBadgeFlags {
    u32 unk_00 : 21;
    u32 badge  : 4;
    u32 unk_19 : 7;
} AmigoBadgeFlags;

typedef struct MenuAmigoRecordMirror {
    u8 unk_00[0x4C8];
    AmigoBadgeFlags unk_4C8; /* +0x4C8 */
} MenuAmigoRecordMirror;

typedef struct MenuNameInputCtx {
    u8 unk_00[0x3A];
    s16 unk_3A;         /* +0x3A */
    struct {
        u16 unk_00 : 6;
        u16 unk_06 : 4;
        u16 unk_0A : 6;
    } flags3C;          /* +0x3C */
} MenuNameInputCtx;

typedef struct MenuNameCursorFlags {
    u16 len    : 6;
    u16 unk_06 : 4;
    u16 unk_0A : 6;
} MenuNameCursorFlags;

typedef struct MenuDragInput {
    u8 unk_00[8];
    s16 x;              /* +0x08 */
    s16 y;              /* +0x0A */
} MenuDragInput;

typedef struct MenuPartySprite {
    s16 unk_00;         /* +0x00 */
    s16 unk_02;         /* +0x02 */
    s16 unk_04;         /* +0x04 */
    s16 unk_06;         /* +0x06 */
    s16 unk_08;         /* +0x08 */
    s16 unk_0A;         /* +0x0A */
    u8 unk_0C[0x14];
    u16 unk_20;         /* +0x20 */
} MenuPartySprite;

typedef void (*EncyclopediaLoadFn)(u16 id, u16 page);

extern u8 data_ov001_021dc158[];
extern u8 data_ov001_021dc220[];
extern u16 data_ov001_021e59e0[];
extern BestiaryEntry data_ov001_021e9ac0[];
extern u8 data_ov001_021e9c54[];
extern u16 data_ov001_021e9c8c[];
extern u16 data_ov001_021e9cde[];
extern MenuNameInputCtx data_ov001_021e9d58;
extern MenuNameCursorFlags data_ov001_021e9d94;
extern MenuAmigoRecordMirror data_ov001_021ea158;
extern EncyclopediaCharEntry data_ov001_021ea620[];
extern u16 data_ov001_021ea63c[];
extern MenuListUiFlags data_ov001_021ed158;
extern MenuListSelectedState data_ov001_021ed358;
extern MenuListState data_ov001_021eda58;
extern u16 data_ov001_021edb58;
extern s16 data_ov001_021edb5c[];
extern u8 data_ov001_021edb98[];
extern MenuListFlags data_ov001_02233158;
extern MenuListLayoutState data_ov001_02233258;
extern u16 data_02075904[];

extern void func_02002a1c(void);
extern void Gx2d_ClearBgRect(void *screen, const void *rect, s32 bg, s32 markDirty);
extern void GlyphStr_CopyRange(u16 *dst, const u16 *start, const u16 *end);
extern void func_020060fc(s32 ch, s32 seId);
extern void Menu_FadeTransitionToState(s32 state, s32 b);
extern void Menu_WaitFramesOrTouch(s32 frames);
extern void Menu_SlideOutState(s32 a);
extern void Menu_ApplyMainBgCntPreset(void *gx, s32 preset);
extern void Menu_UpdateMainAltText(void);
extern s16 GlyphStr_FindNewlineIndex(const u16 *start, const u16 *end);
extern void Encyclopedia_LoadCharProfileDesc(u16 id, u16 page);
extern void MenuText_ResetSlots(void *ctx);
extern void Menu_OpenSubWindow(MenuStateDesc *param, s32 mode);
extern void Menu_EnterRootState(void);
extern void Menu_RequestExit(s32 exitCode);
extern void Menu_Scrollbar_UpdateThumbPos(MenuStateDesc *param, void *p);
extern MenuPartySprite *MenuPartySprite_GetPtr(s32 idx);
extern void MenuSprite_SetAnimSeq(MenuPartySprite *sprite, u32 a);
extern s32 Save_BackupSharedBlock(void);
extern void AmigoMsg_BackspaceChar(void);
extern s32 AmigoMsg_InsertNewline(void);
extern void AmigoMsg_LoadKeyboardPage(void);
extern void PartyOrder_SyncSpriteSlots(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void AmigoMsgInput_HandleAction(MenuStateDesc *param) {
    s32 val;
    u16 badge;

    switch (param->unk_04) {
    case 0:
    case 1:
    case 2:
        func_020060fc(4, 0x65);
        data_ov001_021e9d58.flags3C.unk_06 = (u16)param->unk_04;
        data_ov001_021e9d58.unk_3A = -1;
        AmigoMsg_LoadKeyboardPage();
        data_ov001_021eda58.subState = 0x15;
        return;
    case 3:
        if (data_ov001_021e9d58.flags3C.unk_00 == 0) {
            return;
        }
        func_020060fc(4, 0x66);
        data_ov001_021e9d94.len--;
        if (data_ov001_021e9c8c[data_ov001_021e9d58.flags3C.unk_00] == 0xFF01) {
            AmigoMsg_BackspaceChar();
        } else {
            data_ov001_021e9c8c[data_ov001_021e9d58.flags3C.unk_00] = 0xFFFF;
        }
        data_ov001_021e9d58.unk_3A = -1;
        data_0207326c.flags.bits.needsSharedFlush = 1;
        return;
    case 4:
        func_020060fc(4, 0x65);
        data_ov001_021e9d58.unk_3A = -1;
        GlyphStr_CopyRange(data_ov001_021ea63c, data_ov001_021e9c8c, data_ov001_021e9c8c + 0x29);
        GlyphStr_CopyRange(data_02075904, data_ov001_021e9c8c, data_ov001_021e9c8c + 0x29);
        Menu_FadeTransitionToState(0x14, 1);
        return;
    case 5:
        func_020060fc(4, 0x66);
        data_ov001_021e9d58.unk_3A = -1;
        Menu_FadeTransitionToState(0x14, 1);
        return;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    default:
        return;
    }

    val = data_ov001_021edb5c[param->unk_04 - 6];
    if (val == -1) {
        param->unk_04 = -1;
        return;
    }
    func_020060fc(4, 0x65);
    data_ov001_021ea158.unk_4C8.badge = (u32)val;
    badge = (u16)data_ov001_021ea158.unk_4C8.badge;
    ((AmigoBadgeFlags *)&g_AmigoRecords[0].flags)->badge = badge;
    data_ov001_02233158.flags_13C |= 0x200;
    data_ov001_02233258.unk_42 = badge;
    data_0207326c.flags.bits.needsSharedFlush = 1;
}

void AmigoMsgInput_HandleKeyPress(MenuStateDesc *param) {
    s32 keyIdx;
    u16 glyph;

    data_ov001_021e9d58.unk_3A = (s16)(param->unk_04 - 0xE);
    keyIdx = data_ov001_021e9d58.unk_3A;
    if (keyIdx < 0 || keyIdx > 0x59) {
        param->unk_04 = -1;
        data_ov001_021e9d58.unk_3A = -1;
        return;
    }
    if (keyIdx == 0x59) {
        if (AmigoMsg_InsertNewline() == 0) {
            param->unk_04 = -1;
        }
        data_ov001_021e9d58.unk_3A = -1;
        return;
    }
    glyph = data_ov001_021e9cde[keyIdx];
    if (data_ov001_021e9d58.flags3C.unk_00 >= 0x29) {
        func_020060fc(4, 0x67);
        return;
    }
    func_020060fc(4, 0x65);
    data_ov001_021e9c8c[data_ov001_021e9d58.flags3C.unk_00] = glyph;
    data_ov001_021e9d94.len++;
    if (GlyphStr_FindNewlineIndex(data_ov001_021e9c8c, data_ov001_021e9cde) == -1 &&
        data_ov001_021e9d58.flags3C.unk_00 == 0x14) {
        data_ov001_021e9c8c[data_ov001_021e9d58.flags3C.unk_00] = 0xFF01;
        data_ov001_021e9d94.len++;
    }
    data_0207326c.flags.bits.needsSharedFlush = 1;
}

void PartyOrder_HandleAction(MenuStateDesc *param) {
    if (param->unk_04 == 0) {
        return;
    }
    if (param->unk_04 != 1) {
        return;
    }
    func_020060fc(4, 0x66);
    Menu_SlideOutState(0);
    Menu_EnterRootState();
    Menu_UpdateMainAltText();
    data_ov001_02233158.flags_128 |= 0x4000;
    data_ov001_021ed158.flags_A24.raw &= ~0x200;
    data_ov001_021eda58.unk_D8 = -1;
}

void PartyOrder_BeginDragSlot(MenuDragInput *drag, MenuStateDesc *param) {
    u16 slot = (u16)(param->unk_04 - 2);
    u16 spriteIdx = data_ov001_021e59e0[slot];
    MenuPartySprite *sprite;

    if (spriteIdx == 0xFF) {
        return;
    }
    func_020060fc(4, 0x65);
    sprite = MenuPartySprite_GetPtr(spriteIdx);
    sprite->unk_00 = sprite->unk_04;
    sprite->unk_02 = sprite->unk_06;
    data_ov001_021eda58.unk_D8 = (s16)slot;
    data_ov001_021ed158.flags_A24.raw |= 0x200;
    data_ov001_021eda58.unk_DE = 0;
    MenuSprite_SetAnimSeq(sprite, 1);
    sprite->unk_08 = (s16)((sprite->unk_00 >> 4) - drag->x);
    sprite->unk_0A = (s16)((sprite->unk_02 >> 4) - drag->y);
    PartyOrder_SyncSpriteSlots();
    data_ov001_02233158.flags_128 |= 0x2000;
    data_ov001_02233258.unk_36 = (s16)(sprite->unk_20 - 0x11E);
}

void AmigoList_HandleAction(MenuStateDesc *param) {
    BestiaryEntry *table = data_ov001_021e9ac0;
    EncyclopediaLoadFn loadFn = Encyclopedia_LoadCharProfileDesc;

    switch (param->unk_04) {
    case 0:
        func_020060fc(4, 0x65);
        data_ov001_021ed158.flags_A24.raw &= ~0x10000;
        if (param->unk_02 < 8) {
            param->unk_08 = 0;
        } else {
            s32 idx = data_ov001_021eda58.unk_FE;

            if (idx < param->unk_08 || idx >= param->unk_08 + 8) {
                param->unk_08 = (u16)idx;
                if (param->unk_02 - param->unk_08 < 8) {
                    param->unk_08 = (u16)(param->unk_02 - 8);
                }
            }
        }
        data_ov001_021eda58.subState = 0x15;
        Menu_UpdateMainAltText();
        break;
    case 1:
        func_020060fc(4, 0x65);
        {
            u16 idx = data_ov001_021eda58.unk_FE;

            data_ov001_021ed158.flags_A24.raw |= 0x10000;
            loadFn((u16)table[idx].enemyId, data_ov001_021edb58);
            data_ov001_021eda58.subState = 0x15;
            Menu_UpdateMainAltText();
            data_ov001_02233158.flags_128 |= 0x200000;
            data_ov001_02233258.unk_3A =
                (u16)((data_ov001_021ea620[table[idx].enemyId].raw << 7) >> 0x1C);
        }
        break;
    case 2:
        if (data_ov001_021eda58.unk_FE == 0) {
            param->unk_04 = -1;
            return;
        }
        func_020060fc(4, 0x65);
        data_ov001_021eda58.unk_FE--;
        {
            u16 idx = data_ov001_021eda58.unk_FE;

            loadFn((u16)table[idx].enemyId, data_ov001_021edb58);
            data_ov001_021eda58.subState = 0x15;
            data_ov001_021eda58.unk_CE = -1;
            Menu_UpdateMainAltText();
            data_ov001_02233158.flags_128 |= 0x200000;
            data_ov001_02233258.unk_3A =
                (u16)((data_ov001_021ea620[table[idx].enemyId].raw << 7) >> 0x1C);
            MenuText_ResetSlots(data_ov001_021edb98);
        }
        break;
    case 3:
        if (data_ov001_021eda58.unk_FE + 1 >= param->unk_02) {
            param->unk_04 = -1;
            return;
        }
        func_020060fc(4, 0x65);
        data_ov001_021eda58.unk_FE++;
        {
            u16 idx = data_ov001_021eda58.unk_FE;

            loadFn((u16)table[idx].enemyId, data_ov001_021edb58);
            data_ov001_021eda58.subState = 0x15;
            data_ov001_021eda58.unk_CE = -1;
            Menu_UpdateMainAltText();
            data_ov001_02233158.flags_128 |= 0x200000;
            data_ov001_02233258.unk_3A =
                (u16)((data_ov001_021ea620[table[idx].enemyId].raw << 7) >> 0x1C);
            MenuText_ResetSlots(data_ov001_021edb98);
        }
        break;
    case 4:
        if (param->unk_02 < 8) {
            param->unk_04 = -1;
            return;
        }
        if (data_ov001_021eda58.unk_FE == 0) {
            func_020060fc(4, 0x67);
            return;
        }
        if (data_ov001_021eda58.unk_FE == param->unk_08) {
            func_020060fc(4, 0x65);
            data_ov001_021eda58.unk_FE--;
            if (param->unk_02 - data_ov001_021eda58.unk_FE > 8) {
                param->unk_08 = data_ov001_021eda58.unk_FE;
            }
        } else {
            func_020060fc(4, 0x65);
            data_ov001_021eda58.unk_FE--;
        }
        Menu_UpdateMainAltText();
        break;
    case 5:
        if (param->unk_02 < 8) {
            param->unk_04 = -1;
            return;
        }
        if (data_ov001_021eda58.unk_FE == param->unk_08) {
            s32 maxTop = param->unk_02 - 8;

            if (data_ov001_021eda58.unk_FE == maxTop) {
                func_020060fc(4, 0x65);
                data_ov001_021eda58.unk_FE++;
                return;
            }
            if (data_ov001_021eda58.unk_FE + 1 > maxTop) {
                func_020060fc(4, 0x67);
                return;
            }
            if (param->unk_08 > maxTop) {
                func_020060fc(4, 0x67);
                return;
            }
            func_020060fc(4, 0x65);
            data_ov001_021eda58.unk_FE++;
            param->unk_08 = data_ov001_021eda58.unk_FE;
        } else {
            if (data_ov001_021eda58.unk_FE + 1 >= param->unk_02) {
                func_020060fc(4, 0x67);
                return;
            }
            func_020060fc(4, 0x65);
            data_ov001_021eda58.unk_FE++;
            if (param->unk_08 < param->unk_02 - 8) {
                param->unk_08++;
            }
        }
        Menu_UpdateMainAltText();
        break;
    case 6:
        break;
    case 7:
        func_020060fc(4, 0x65);
        if (data_ov001_021eda58.unk_FE == 0) {
            Menu_FadeTransitionToState(0x18, 1);
        } else {
            Menu_OpenSubWindow(param, 5);
            data_ov001_021eda58.subState = 0x15;
            data_ov001_021ed358.unk_A0 = data_ov001_021eda58.unk_FE;
            Menu_UpdateMainAltText();
            Menu_ApplyMainBgCntPreset(data_ov001_021dc158, 1);
        }
        break;
    case 8:
        func_020060fc(4, 0x66);
        if (data_0207326c.flags.bits.needsSharedFlush == 0) {
            Menu_RequestExit(5);
            return;
        }
        data_0207326c.flags.bits.needsSharedFlush = 0;
        data_ov001_021ed358.unk_9E = 0x30;
        Menu_OpenSubWindow(param, 6);
        data_ov001_021eda58.subState = 0x15;
        Menu_ApplyMainBgCntPreset(data_ov001_021dc158, 1);
        Menu_WaitFramesOrTouch(1);
        if (Save_BackupSharedBlock() != 0) {
            func_020060fc(4, 0xB7);
            Menu_RequestExit(5);
            if (data_ov001_021ed158.flags_A24.bits.detailOpen == 0) {
                Gx2d_ClearBgRect(data_ov001_021dc220, NULL, 1, 1);
            }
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

    if (param->unk_04 == 0 || param->unk_04 == 4 || param->unk_04 == 5) {
        Menu_Scrollbar_UpdateThumbPos(param, data_ov001_021e9c54);
    }
}

void AmigoList_HandleSelect(MenuStateDesc *param) {
    u16 idx;

    func_020060fc(4, 0x65);
    data_ov001_021ed158.flags_A24.raw |= 0x10000;
    data_ov001_021eda58.unk_FE = (u16)(param->unk_08 + (param->unk_04 - 9));
    idx = data_ov001_021eda58.unk_FE;
    Encyclopedia_LoadCharProfileDesc((u16)data_ov001_021e9ac0[idx].enemyId, data_ov001_021edb58);
    data_ov001_021eda58.subState = 0x15;
    Menu_UpdateMainAltText();
    data_ov001_02233158.flags_128 |= 0x200000;
    data_ov001_02233258.unk_3A =
        (u16)((data_ov001_021ea620[data_ov001_021e9ac0[idx].enemyId].raw << 7) >> 0x1C);
}

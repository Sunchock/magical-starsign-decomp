#include "gfx.h"
#include "menu.h"

typedef struct Rect16 {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
} Rect16;

typedef struct Point16 {
    s16 x;
    s16 y;
} Point16;

typedef struct MenuTouchState {
    u16 rawX;           /* +0x00 */
    u16 rawY;           /* +0x02 */
    u16 touch;          /* +0x04 */
    u16 validity;       /* +0x06 */
    Point16 pos;        /* +0x08 */
    u8 unk_0C[0x0A];
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 rest : 13;
    } flags;            /* +0x16 */
} MenuTouchState;

typedef struct MenuTouchNavState {
    u8 unk_00[0xC8];
    u16 state;          /* +0xC8 */
    u16 subState;       /* +0xCA */
    u8 unk_CC[8];
    s16 unk_D4;         /* +0xD4 */
    u8 unk_D6[2];
    s16 unk_D8;         /* +0xD8 */
    u16 unk_DA;         /* +0xDA */
    u16 unk_DC;         /* +0xDC */
    u16 unk_DE;         /* +0xDE */
    u8 unk_E0[0x1E];
    u16 unk_FE;         /* +0xFE */
} MenuTouchNavState;

typedef struct MenuTouchUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00     : 6;
        u32 bit6       : 1;
        u32 unk_07     : 2;
        u32 bit9       : 1;
        u32 bit10      : 1;
        u32 bit11      : 1;
        u32 bit12      : 1;
        u32 bit13      : 1;
        u32 unk_0E     : 2;
        u32 detailOpen : 1;
        u32 unk_11     : 15;
    } flags_A24;        /* +0xA24 */
} MenuTouchUiFlags;

typedef struct MenuTouchAuxState {
    u8 unk_00[0x14];
    u16 unk_14;         /* +0x14 */
    u8 unk_16[6];
    u16 unk_1C;         /* +0x1C */
} MenuTouchAuxState;

typedef struct MenuTouchScrollFlag {
    u8 unk_00[0x0C];
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags;            /* +0x0C */
} MenuTouchScrollFlag;

typedef struct MenuTouchScrollPos {
    u8 unk_00[0xFC];
    s16 x;              /* +0xFC */
    s16 y;              /* +0xFE */
} MenuTouchScrollPos;

typedef struct MenuTouchLayoutState {
    u8 unk_00[0x9A];
    u16 lineHeight;     /* +0x9A */
} MenuTouchLayoutState;

typedef struct MenuPartySprite {
    s16 unk_00;         /* +0x00 */
    s16 unk_02;         /* +0x02 */
    s16 unk_04;         /* +0x04 */
    s16 unk_06;         /* +0x06 */
    s16 unk_08;         /* +0x08 */
    s16 unk_0A;         /* +0x0A */
    u8 unk_0C[0x24];
    u16 unk_30;         /* +0x30 */
} MenuPartySprite;

extern Point16 data_ov001_021c52f8[];
extern Point16 data_ov001_021c530c[];
extern Point16 data_ov001_021c5398[];
extern Point16 data_ov001_021c53b0[];
extern Point16 data_ov001_021c544c[];
extern Point16 data_ov001_021c546c[];
extern Point16 data_ov001_021c548c[];
extern Point16 data_ov001_021c550c[];
extern Point16 data_ov001_021c554c[];
extern Point16 data_ov001_021c55cc[];

extern u16 data_ov001_021e59e0[];
extern MenuTouchScrollPos data_ov001_021e9b58;
extern u8 data_ov001_021e9c54[];
extern MenuTouchScrollFlag data_ov001_021e9c58;
extern MenuTouchUiFlags data_ov001_021ed158;
extern MenuTouchNavState data_ov001_021eda58;
extern MenuTouchAuxState data_ov001_021edb58;
extern MenuTouchLayoutState data_ov001_02209758;

extern BOOL Rect16_ContainsPoint(const Rect16 *r, const Point16 *pt);
extern s32 HW_DivMod(s32 numer, s32 denom);
extern s32 HW_Div(s32 numer, s32 denom);
extern void func_020060fc(s32 ch, s16 seId);
extern s32 func_02024b2c(s32 x);

extern void PartyOrder_GetSlotScreenPos(u16 slot, Point16 *outPos);
extern void PartyOrder_MoveAndSyncSprites(u16 arg0, u16 arg1, s16 arg2);
extern void Menu_Scrollbar_PageStep(MenuTouchState *touch, MenuStateDesc *desc, void *scrollbar);
extern void Menu_Scrollbar_UpdateDragState(MenuTouchState *touch, void *scrollbar);
extern void Menu_Scrollbar_HandleDrag(MenuTouchState *touch, MenuStateDesc *desc, void *scrollbar);
extern void Menu_HandleShopSellCatAction(MenuStateDesc *desc);
extern void Menu_HandleShopBuyRowSelect(MenuStateDesc *desc);
extern void Menu_HandleShopBuyAction(MenuStateDesc *desc);
extern void Menu_HandleShopMainAction(MenuStateDesc *desc);
extern void Menu_HandleAmigoCommentKeyInput(MenuStateDesc *desc);
extern void Menu_HandleAmigoCommentAction(MenuStateDesc *desc);
extern void AmigoList_HandleSelect(MenuStateDesc *desc);
extern void AmigoList_HandleAction(MenuStateDesc *desc);
extern void PartyOrder_BeginDragSlot(MenuTouchState *touch, MenuStateDesc *desc);
extern void PartyOrder_HandleAction(MenuStateDesc *desc);
extern void AmigoMsgInput_HandleKeyPress(MenuStateDesc *desc);
extern void AmigoMsgInput_HandleAction(MenuStateDesc *desc);
extern void Encyclopedia_HandleSelect(MenuStateDesc *desc);
extern void Encyclopedia_HandleAction(MenuStateDesc *desc);
extern MenuPartySprite *MenuPartySprite_GetPtr(u16 idx);
extern void MenuPartySprites_SetAnimSeqAll(u32 arg);
extern void PartyOrder_UpdateDragPreview(MenuPartySprite *sprite);
extern s32 ShopCart_GetTotalQty(void);
extern u16 Menu_ClampAddU16(u16 cur, u16 max, u16 delta);

void PartyOrder_UpdateDragTouch(PadState *pad, MenuTouchState *touch);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Encyclopedia_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    u16 i;
    Point16 *pos;
    u32 allowHold;
    u16 visCount;
    u16 row;

    desc->unk_04 = -1;
    pos = data_ov001_021c554c;
    i = 0;
    do {
        allowHold = 0;
        switch (i) {
        case 0:
            if (!data_ov001_021ed158.flags_A24.detailOpen) {
                goto next;
            }
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x50;
            rect.h = 0x10;
            break;
        case 1:
            if (data_ov001_021ed158.flags_A24.detailOpen == 1) {
                goto next;
            }
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x50;
            rect.h = 0x10;
            break;
        case 2:
        case 3:
            if (data_ov001_021ed158.flags_A24.detailOpen != 1) {
                goto next;
            }
            if (i == 2) {
                if (data_ov001_021eda58.unk_FE == 0) {
                    goto next;
                }
            } else {
                if ((s32)(data_ov001_021eda58.unk_FE + 1) >= (s32)desc->unk_02) {
                    goto next;
                }
            }
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x18;
            rect.h = 0x10;
            allowHold = touch->flags.bit0;
            break;
        case 4:
        case 5:
            if (data_ov001_021ed158.flags_A24.detailOpen) {
                goto next;
            }
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x10;
            rect.h = 0x18;
            allowHold = touch->flags.bit0;
            break;
        case 6:
            if (!data_ov001_021e9c58.flags.bit0 || data_ov001_021ed158.flags_A24.detailOpen) {
                goto next;
            }
            rect.x = data_ov001_021e9b58.x;
            rect.y = data_ov001_021e9b58.y;
            rect.w = 0x10;
            rect.h = 0x10;
            if (Rect16_ContainsPoint(&rect, &touch->pos)) {
                if (touch->touch == 0) {
                    return;
                }
                desc->unk_04 = i;
                Menu_Scrollbar_HandleDrag(touch, desc, data_ov001_021e9c54);
                return;
            }
            rect.x = 0xE8;
            rect.y = 0x38;
            rect.w = 0x10;
            rect.h = 0x58;
            if (Rect16_ContainsPoint(&rect, &touch->pos)) {
                if (!touch->flags.bit2) {
                    return;
                }
                Menu_Scrollbar_PageStep(touch, desc, data_ov001_021e9c54);
                return;
            }
            goto next;
        case 7:
            if (data_ov001_021eda58.state != 0x14 ||
                data_ov001_021ed158.flags_A24.detailOpen != 1) {
                goto next;
            }
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x50;
            rect.h = 0x10;
            break;
        case 8:
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x18;
            rect.h = 0x18;
            break;
        }
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2 || allowHold != 0) {
                desc->unk_04 = i;
                Encyclopedia_HandleAction(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = i;
            }
            return;
        }
    next:
        i++;
        pos++;
    } while (i < 9);

    if (!data_ov001_021ed158.flags_A24.detailOpen) {
        visCount = Menu_ClampAddU16(desc->unk_08, desc->unk_02, 8);
        for (row = 0; row < visCount; row++) {
            rect.x = 8;
            rect.y = (s16)(row * data_ov001_02209758.lineHeight + 0x28);
            rect.w = 0xD0;
            rect.h = 0x10;
            if (Rect16_ContainsPoint(&rect, &touch->pos)) {
                if (touch->flags.bit2) {
                    desc->unk_04 = (s16)(row + 9);
                    Encyclopedia_HandleSelect(desc);
                    return;
                }
                if (touch->touch != 0) {
                    desc->unk_04 = (s16)(row + 9);
                }
                return;
            }
        }
    }
    Menu_Scrollbar_UpdateDragState(touch, data_ov001_021e9c54);
}

void AmigoMsgInput_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    u16 i;
    Point16 *pos;
    u16 keyIdx;

    desc->unk_04 = -1;
    pos = data_ov001_021c55cc;
    i = 0;
    do {
        rect.x = pos->x;
        rect.y = pos->y;
        rect.w = 0x24;
        rect.h = 0x20;
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = i;
                AmigoMsgInput_HandleAction(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = i;
            }
            return;
        }
        i++;
        pos++;
    } while (i <= 5);

    switch (data_ov001_021edb58.unk_14) {
    case 6:
        pos = data_ov001_021c544c;
        break;
    case 7:
        pos = data_ov001_021c546c;
        break;
    case 8:
        pos = data_ov001_021c548c;
        break;
    default:
        pos = data_ov001_021c550c;
        break;
    }

    i = 6;
    do {
        rect.x = pos->x;
        rect.y = pos->y;
        rect.w = 0x20;
        rect.h = 0x18;
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = i;
                AmigoMsgInput_HandleAction(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = i;
            }
            return;
        }
        i++;
        pos++;
    } while (i < 0xE);

    rect.x = 0x0B;
    rect.y = 0x2B;
    rect.w = 0xEF;
    rect.h = 0x5F;
    if (!Rect16_ContainsPoint(&rect, &touch->pos)) {
        return;
    }

    keyIdx = (u16)((((touch->pos.y - 0x2B) >> 4) & 0xFFFF) * 0xF +
                   (((touch->pos.x - 0x0B) >> 4) & 0xFFFF));
    if (touch->flags.bit2) {
        desc->unk_04 = (s16)(keyIdx + 0xE);
        AmigoMsgInput_HandleKeyPress(desc);
        return;
    }
    if (touch->touch != 0) {
        desc->unk_04 = (s16)(keyIdx + 0xE);
    }
}

void PartyOrder_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Point16 slotPos;
    Rect16 rect;
    u16 i;
    Point16 *pos;

    desc->unk_04 = -1;
    if (data_ov001_021ed158.flags_A24.bit9) {
        PartyOrder_UpdateDragTouch(pad, touch);
        return;
    }

    pos = data_ov001_021c52f8;
    i = 0;
    do {
        switch (i) {
        case 0:
            break;
        case 1:
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x18;
            rect.h = 0x18;
            break;
        }
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = i;
                PartyOrder_HandleAction(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = i;
            }
            return;
        }
        i++;
        pos++;
    } while (i < 2);

    i = 0;
    do {
        PartyOrder_GetSlotScreenPos(i, &slotPos);
        rect.x = (s16)(slotPos.x - 0x10);
        rect.y = (s16)(slotPos.y - 0x20);
        rect.w = 0x20;
        rect.h = 0x20;
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = (s16)(i + 2);
                PartyOrder_BeginDragSlot(touch, desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = (s16)(i + 2);
            }
            return;
        }
        i++;
    } while (i < 8);
}

void PartyOrder_UpdateDragTouch(PadState *pad, MenuTouchState *touch) {
    u16 spriteIdx;
    MenuPartySprite *sprite;
    s16 dx;
    s16 dy;
    s16 diffX;
    s16 diffY;

    spriteIdx = data_ov001_021e59e0[data_ov001_021eda58.unk_D8];
    sprite = MenuPartySprite_GetPtr(spriteIdx);
    data_ov001_021eda58.unk_DA = spriteIdx;

    if (touch->touch != 0) {
        dx = (s16)((sprite->unk_00 >> 4) - touch->pos.x);
        dy = (s16)((sprite->unk_02 >> 4) - touch->pos.y);
        diffX = (s16)func_02024b2c(sprite->unk_08 - dx);
        diffY = (s16)func_02024b2c(sprite->unk_0A - dy);
        if (diffX > 2 || diffY > 2) {
            sprite->unk_00 += (sprite->unk_08 - dx) << 4;
            sprite->unk_02 += (sprite->unk_0A - dy) << 4;
            sprite->unk_04 = sprite->unk_00;
            sprite->unk_06 = sprite->unk_02;
        }

        PartyOrder_UpdateDragPreview(sprite);
        sprite->unk_30 = 0;
        data_ov001_021eda58.unk_DE++;
        if (data_ov001_021eda58.unk_DE == 8) {
            if (data_ov001_021ed158.flags_A24.bit10) {
                data_ov001_021ed158.flags_A24.bit10 = 0;
                data_ov001_021eda58.subState = 0x15;
            }
        }
    } else {
        MenuPartySprites_SetAnimSeqAll(0);
        if (data_ov001_021ed158.flags_A24.bit11) {
            func_020060fc(4, 0x67);
        }
        if (data_ov001_021eda58.unk_DE != 0) {
            PartyOrder_MoveAndSyncSprites(data_ov001_021eda58.unk_DA,
                                data_ov001_021eda58.unk_DC,
                                data_ov001_021eda58.unk_D8);
        }
        data_ov001_021ed158.flags_A24.bit9 = 0;
        data_ov001_021ed158.flags_A24.bit11 = 0;
        data_ov001_021ed158.flags_A24.bit12 = 0;
        data_ov001_021ed158.flags_A24.bit13 = 0;
        data_ov001_021eda58.unk_D8 = -1;
        data_ov001_021ed158.flags_A24.bit10 = 1;
        data_ov001_021eda58.subState = 0x15;
    }
}

void AmigoList_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    u16 i;
    Point16 *pos;
    u32 allowHold;
    u16 visCount;
    u16 row;

    desc->unk_04 = -1;
    pos = data_ov001_021c554c;
    i = 0;
    do {
        allowHold = 0;
        switch (i) {
        case 0:
            if (!data_ov001_021ed158.flags_A24.detailOpen) {
                goto next;
            }
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x50;
            rect.h = 0x10;
            break;
        case 1:
            if (data_ov001_021ed158.flags_A24.detailOpen == 1) {
                goto next;
            }
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x50;
            rect.h = 0x10;
            break;
        case 2:
        case 3:
            if (data_ov001_021ed158.flags_A24.detailOpen != 1) {
                goto next;
            }
            if (i == 2) {
                if (data_ov001_021eda58.unk_FE == 0) {
                    goto next;
                }
            } else {
                if ((s32)(data_ov001_021eda58.unk_FE + 1) >= (s32)desc->unk_02) {
                    goto next;
                }
            }
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x18;
            rect.h = 0x10;
            allowHold = touch->flags.bit0;
            break;
        case 4:
        case 5:
            if (data_ov001_021ed158.flags_A24.detailOpen) {
                goto next;
            }
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x10;
            rect.h = 0x18;
            allowHold = touch->flags.bit0;
            break;
        case 6:
            if (!data_ov001_021e9c58.flags.bit0 || data_ov001_021ed158.flags_A24.detailOpen) {
                goto next;
            }
            rect.x = data_ov001_021e9b58.x;
            rect.y = data_ov001_021e9b58.y;
            rect.w = 0x10;
            rect.h = 0x10;
            if (Rect16_ContainsPoint(&rect, &touch->pos)) {
                if (touch->touch == 0) {
                    return;
                }
                desc->unk_04 = i;
                Menu_Scrollbar_HandleDrag(touch, desc, data_ov001_021e9c54);
                return;
            }
            rect.x = 0xE8;
            rect.y = 0x38;
            rect.w = 0x10;
            rect.h = 0x58;
            if (Rect16_ContainsPoint(&rect, &touch->pos)) {
                if (!touch->flags.bit2) {
                    return;
                }
                Menu_Scrollbar_PageStep(touch, desc, data_ov001_021e9c54);
                return;
            }
            goto next;
        case 7:
            if (data_ov001_021ed158.flags_A24.detailOpen != 1) {
                goto next;
            }
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x50;
            rect.h = 0x10;
            break;
        case 8:
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x18;
            rect.h = 0x18;
            break;
        }
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2 || allowHold != 0) {
                desc->unk_04 = i;
                AmigoList_HandleAction(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = i;
            }
            return;
        }
    next:
        i++;
        pos++;
    } while (i < 9);

    if (!data_ov001_021ed158.flags_A24.detailOpen) {
        visCount = Menu_ClampAddU16(desc->unk_08, desc->unk_02, 8);
        for (row = 0; row < visCount; row++) {
            rect.x = 8;
            rect.y = (s16)(row * data_ov001_02209758.lineHeight + 0x28);
            rect.w = 0xD0;
            rect.h = 0x10;
            if (Rect16_ContainsPoint(&rect, &touch->pos)) {
                if (touch->flags.bit2) {
                    desc->unk_04 = (s16)(row + 9);
                    AmigoList_HandleSelect(desc);
                    return;
                }
                if (touch->touch != 0) {
                    desc->unk_04 = (s16)(row + 9);
                }
                return;
            }
        }
    }
    Menu_Scrollbar_UpdateDragState(touch, data_ov001_021e9c54);
}

void AmigoComment_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    u16 i;
    Point16 *pos;
    u16 keyIdx;

    desc->unk_04 = -1;
    pos = data_ov001_021c55cc;
    i = 0;
    do {
        rect.x = pos->x;
        rect.y = pos->y;
        rect.w = 0x24;
        rect.h = 0x20;
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = i;
                Menu_HandleAmigoCommentAction(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = i;
            }
            return;
        }
        i++;
        pos++;
    } while (i <= 5);

    switch (data_ov001_021edb58.unk_14) {
    case 6:
        pos = data_ov001_021c544c;
        break;
    case 7:
        pos = data_ov001_021c546c;
        break;
    case 8:
        pos = data_ov001_021c548c;
        break;
    default:
        pos = data_ov001_021c550c;
        break;
    }

    i = 6;
    do {
        rect.x = pos->x;
        rect.y = pos->y;
        rect.w = 0x20;
        rect.h = 0x18;
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = i;
                Menu_HandleAmigoCommentAction(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = i;
            }
            return;
        }
        i++;
        pos++;
    } while (i < 0xE);

    rect.x = 0x0B;
    rect.y = 0x2B;
    rect.w = 0xEF;
    rect.h = 0x5F;
    if (!Rect16_ContainsPoint(&rect, &touch->pos)) {
        return;
    }

    keyIdx = (u16)((((touch->pos.y - 0x2B) >> 4) & 0xFFFF) * 0xF +
                   (((touch->pos.x - 0x0B) >> 4) & 0xFFFF));
    if (touch->flags.bit2) {
        desc->unk_04 = (s16)(keyIdx + 0xE);
        Menu_HandleAmigoCommentKeyInput(desc);
        return;
    }
    if (touch->touch != 0) {
        desc->unk_04 = (s16)(keyIdx + 0xE);
    }
}

void ShopMain_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    u16 i;
    Point16 *pos;

    desc->unk_04 = -1;
    pos = data_ov001_021c530c;
    i = 0;
    do {
        if (i == 2) {
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x88;
        } else {
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x40;
        }
        rect.h = 0x10;
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = i;
                Menu_HandleShopMainAction(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = i;
            }
            return;
        }
        i++;
        pos++;
    } while (i < 3);
}

void ShopBuy_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    u16 curPage;
    u16 totalPages;
    u16 i;
    Point16 *pos;
    u32 allowHold;
    u16 visCount;
    u16 row;

    desc->unk_04 = -1;
    curPage = (u16)(HW_Div(desc->unk_08, 5) + 1);
    totalPages = (u16)HW_Div(data_ov001_021edb58.unk_1C, 5);
    if (HW_DivMod(data_ov001_021edb58.unk_1C, 5) > 0) {
        totalPages++;
    }

    pos = data_ov001_021c5398;
    i = 0;
    allowHold = 0;
    do {
        switch (i) {
        case 0:
            if (ShopCart_GetTotalQty() == 0) {
                goto next;
            }
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x40;
            rect.h = 0x10;
            break;
        case 1:
            if (data_ov001_021eda58.unk_D4 == -1 && ShopCart_GetTotalQty() == 0) {
                rect.x = 8;
                rect.y = pos->y;
                rect.w = 0x88;
                rect.h = 0x10;
            } else {
                rect.x = pos->x;
                rect.y = pos->y;
                rect.w = 0x40;
                rect.h = 0x10;
            }
            break;
        case 2:
            if (totalPages == 1 || curPage < 2) {
                goto next;
            }
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x10;
            rect.h = 0x18;
            allowHold = touch->flags.bit0;
            break;
        case 3:
            if (totalPages == 1 || curPage >= totalPages) {
                goto next;
            }
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x10;
            rect.h = 0x18;
            allowHold = touch->flags.bit0;
            break;
        case 4:
        case 5:
            if (!data_ov001_021ed158.flags_A24.bit6) {
                goto next;
            }
            rect.x = pos->x;
            rect.y = (s16)(data_ov001_021eda58.unk_D4 * data_ov001_02209758.lineHeight + pos->y);
            rect.w = 0x10;
            rect.h = 0x10;
            allowHold = touch->flags.bit0;
            break;
        }
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2 || allowHold != 0) {
                desc->unk_04 = i;
                Menu_HandleShopBuyAction(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = i;
            }
            return;
        }
    next:
        i++;
        pos++;
    } while (i < 6);

    visCount = Menu_ClampAddU16(desc->unk_08, desc->unk_02, 5);
    for (row = 0; row < visCount; row++) {
        rect.x = 0x10;
        rect.y = (s16)(row * data_ov001_02209758.lineHeight + 0x34);
        rect.w = 0x70;
        rect.h = 0x10;
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = (s16)(row + 6);
                Menu_HandleShopBuyRowSelect(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = (s16)(row + 6);
            }
            return;
        }
    }
}

void ShopSellCat_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    u16 i;
    Point16 *pos;

    desc->unk_04 = -1;
    pos = data_ov001_021c53b0;
    i = 0;
    do {
        if (i == 5) {
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x88;
        } else {
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x50;
        }
        rect.h = 0x10;
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = i;
                Menu_HandleShopSellCatAction(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = i;
            }
            return;
        }
        i++;
        pos++;
    } while (i < 6);
}

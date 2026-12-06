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

typedef struct MenuTouchNavState {
    u8 unk_00[0xC8];
    u16 state;          /* +0xC8 */
    u8 unk_CA[0x0A];
    s16 unk_D4;         /* +0xD4 */
    u8 unk_D6[0x16];
    u16 shopItemCount;  /* +0xEC */
} MenuTouchNavState;

typedef struct MenuTouchUiFlags {
    u8 unk_00[0x294];
    const Vec2s *unk_294; /* +0x294 */
    u8 unk_298[0x78C];
    struct {
        u32 unk_00 : 6;
        u32 bit6   : 1;
        u32 bit7   : 1;
        u32 bit8   : 1;
        u32 rest   : 23;
    } flagsA24;         /* +0xA24 */
} MenuTouchUiFlags;

typedef struct MenuTouchSelectedState {
    u8 unk_00[0x98];
    u16 unk_98;         /* +0x98 */
    s16 unk_9A;         /* +0x9A */
} MenuTouchSelectedState;

typedef struct MenuTouchPartyState {
    u8 unk_00[0xA2];
    u16 count;          /* +0xA2 */
} MenuTouchPartyState;

typedef struct MenuTouchGlyphState {
    u8 unk_00[0x9A];
    u16 lineHeight;     /* +0x9A */
} MenuTouchGlyphState;

extern u16 data_02072f00[];

extern const Vec2s data_ov001_021c52f0[];
extern const Vec2s data_ov001_021c53b0[];
extern const Vec2s data_ov001_021c53c8[];
extern const Vec2s data_ov001_021c53e0[];
extern const Vec2s data_ov001_021c53ec[];
extern const Vec2s data_ov001_021c5430[];
extern const Vec2s data_ov001_021c5570[];
extern MenuStateFunc data_ov001_021c7b18[];
extern MenuTouchPartyState data_ov001_021e5958;
extern MenuStateDesc data_ov001_021e5bac;
extern MenuTouchUiFlags data_ov001_021ed158;
extern MenuTouchSelectedState data_ov001_021ed358;
extern MenuTouchNavState data_ov001_021eda58;
extern u16 data_ov001_021edb38[];
extern MenuTouchGlyphState data_ov001_02209758;

extern BOOL Rect16_ContainsPoint(const Rect16 *r, const Point16 *pt);
extern u16 Menu_ClampAddU16(s32 cur, s32 max, u16 delta);
extern u16 ShopCart_GetTotalQty(void);
extern void Menu_Popup_SaveSlotAction(void);
extern void Menu_HandleEquipListAction(MenuStateDesc *param);
extern void Menu_HandleEquipListSelect(MenuStateDesc *param, s32 confirm);
extern void Menu_HandlePartyTargetSelect(MenuStateDesc *param, s32 confirm);
extern void Menu_HandleSharedSaveConfirm(MenuStateDesc *param);
extern void Menu_HandleSaveEraseConfirm(MenuStateDesc *param);
extern void Menu_HandleSaveSlotNavExit(MenuStateDesc *param);
extern void Menu_HandleSaveSlotOpenConfirm(MenuStateDesc *param);
extern void Menu_HandleSaveSlotNavRoot(MenuStateDesc *param);
extern void Menu_HandleSaveSlotSelect(MenuStateDesc *desc);
extern void Menu_HandleShopSellAction(MenuStateDesc *desc);
extern void Menu_HandleShopSellRowSelect(MenuStateDesc *desc);
extern void Menu_HandleShopSellTabSwitch(MenuStateDesc *desc);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_Touch_ShopSell(void *unused, TouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    const Vec2s *pt;
    u16 i;
    u16 tabIdx;
    u16 curPage;
    u16 totalPages;
    u16 btn;
    u16 rowCount;
    u16 row;

    (void)unused;
    desc->unk_04 = -1;

    pt = data_ov001_021c53b0;
    i = 0;
    do {
        rect.x = pt->x;
        rect.y = pt->y;
        rect.w = 0x50;
        rect.h = 0x10;
        if (Rect16_ContainsPoint(&rect, (const Point16 *)&touch->unk_08) != 0) {
            if (touch->flags.bits.bit2) {
                data_ov001_021e5bac.unk_04 = i;
                Menu_HandleShopSellTabSwitch(&data_ov001_021e5bac);
                return;
            }
            if (touch->unk_04 == 0) {
                return;
            }
            data_ov001_021e5bac.unk_04 = i;
            Menu_HandleShopSellTabSwitch(&data_ov001_021e5bac);
            return;
        }
        i++;
        pt++;
    } while (i < 5);

    if (data_ov001_021eda58.state == 0x20) {
        tabIdx = 5;
    } else {
        tabIdx = (u16)(data_ov001_021eda58.state - 0x1C);
    }

    curPage = (u16)(HW_Div(desc->unk_08, 4) + 1);
    totalPages = (u16)HW_Div(data_ov001_021edb38[tabIdx], 4);
    if (HW_DivMod(data_ov001_021edb38[tabIdx], 4) > 0) {
        totalPages++;
    }

    pt = data_ov001_021c53c8;
    for (btn = 0; btn < 6; btn++, pt++) {
        u16 allowHold = 0;

        switch (btn) {
        case 0:
            if (ShopCart_GetTotalQty() == 0) {
                continue;
            }
            rect.x = pt->x;
            rect.y = pt->y;
            rect.w = 0x40;
            rect.h = 0x10;
            break;
        case 1:
            if (data_ov001_021eda58.unk_D4 == -1 && ShopCart_GetTotalQty() == 0) {
                rect.x = 8;
                rect.y = pt->y;
                rect.w = 0x88;
                rect.h = 0x10;
            } else {
                rect.x = pt->x;
                rect.y = pt->y;
                rect.w = 0x40;
                rect.h = 0x10;
            }
            break;
        case 2:
            if (totalPages == 1 || curPage <= 1) {
                continue;
            }
            rect.x = pt->x;
            rect.y = pt->y;
            rect.w = 0x10;
            rect.h = 0x18;
            allowHold = touch->flags.bits.bit0;
            break;
        case 3:
            if (totalPages == 1 || curPage >= totalPages) {
                continue;
            }
            rect.x = pt->x;
            rect.y = pt->y;
            rect.w = 0x10;
            rect.h = 0x18;
            allowHold = touch->flags.bits.bit0;
            break;
        case 4:
        case 5:
            if (!data_ov001_021ed158.flagsA24.bit6) {
                continue;
            }
            rect.x = pt->x;
            rect.y = (s16)(data_ov001_021eda58.unk_D4 * data_ov001_02209758.lineHeight + pt->y);
            rect.w = 0x10;
            rect.h = 0x10;
            allowHold = touch->flags.bits.bit0;
            break;
        }

        if (Rect16_ContainsPoint(&rect, (const Point16 *)&touch->unk_08) != 0) {
            if (touch->flags.bits.bit2 || allowHold != 0) {
                desc->unk_04 = btn;
                Menu_HandleShopSellAction(desc);
                return;
            }
            if (touch->unk_04 != 0) {
                desc->unk_04 = btn;
            }
            return;
        }
    }

    rowCount = Menu_ClampAddU16(desc->unk_08, desc->unk_02, 4);
    if (rowCount == 0) {
        return;
    }

    row = 0;
    do {
        rect.x = 0x10;
        rect.y = (s16)(row * data_ov001_02209758.lineHeight + 0x66);
        rect.w = 0x70;
        rect.h = 0x10;
        if (Rect16_ContainsPoint(&rect, (const Point16 *)&touch->unk_08) != 0) {
            if (touch->flags.bits.bit2) {
                desc->unk_04 = (s16)(row + 6);
                Menu_HandleShopSellRowSelect(desc);
                return;
            }
            if (touch->unk_04 != 0) {
                desc->unk_04 = (s16)(row + 6);
            }
            return;
        }
        row++;
    } while (row < rowCount);
}

void Menu_Touch_SaveSlotSelect(void *unused, TouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    const Vec2s *pt;
    u16 i;

    (void)unused;
    desc->unk_04 = -1;

    if (desc->unk_08 == 0) {
        rect.x = data_ov001_021c53ec[0].x;
        rect.y = data_ov001_021c53ec[0].y;
        rect.w = 0x18;
        rect.h = 0x18;
        if (Rect16_ContainsPoint(&rect, (const Point16 *)&touch->unk_08) != 0) {
            if (touch->flags.bits.bit2) {
                desc->unk_04 = 3;
                Menu_HandleSaveSlotNavRoot(desc);
                return;
            }
            if (touch->unk_04 != 0) {
                desc->unk_04 = 3;
            }
            return;
        }
    }

    pt = data_ov001_021c53e0;
    i = 0;
    do {
        rect.x = pt->x;
        rect.y = pt->y;
        rect.w = 0x40;
        rect.h = 0x68;
        if (Rect16_ContainsPoint(&rect, (const Point16 *)&touch->unk_08) != 0) {
            if (touch->flags.bits.bit2) {
                desc->unk_04 = (s16)(desc->unk_08 + i);
                Menu_HandleSaveSlotSelect(desc);
                return;
            }
            if (touch->unk_04 != 0) {
                desc->unk_04 = (s16)(desc->unk_08 + i);
            }
            return;
        }
        i++;
        pt++;
    } while (i <= 2);
}

void Menu_Touch_NoOpSaveSlot(void) {
}

void Menu_Touch_SaveSlotOpenConfirm(void *unused, TouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    const Vec2s *pt;
    u16 i;

    (void)unused;
    desc->unk_04 = -1;

    if (desc->unk_08 == 0) {
        rect.x = data_ov001_021c53ec[0].x;
        rect.y = data_ov001_021c53ec[0].y;
        rect.w = 0x18;
        rect.h = 0x18;
        if (Rect16_ContainsPoint(&rect, (const Point16 *)&touch->unk_08) != 0) {
            if (touch->flags.bits.bit2) {
                desc->unk_04 = 3;
                Menu_HandleSaveSlotNavExit(desc);
                return;
            }
            if (touch->unk_04 != 0) {
                desc->unk_04 = 3;
            }
            return;
        }
    }

    pt = data_ov001_021c53e0;
    i = 0;
    do {
        rect.x = pt->x;
        rect.y = pt->y;
        rect.w = 0x40;
        rect.h = 0x68;
        if (Rect16_ContainsPoint(&rect, (const Point16 *)&touch->unk_08) != 0) {
            if (touch->flags.bits.bit2) {
                desc->unk_04 = (s16)(desc->unk_08 + i);
                Menu_HandleSaveSlotOpenConfirm(desc);
                return;
            }
            if (touch->unk_04 != 0) {
                desc->unk_04 = (s16)(desc->unk_08 + i);
            }
            return;
        }
        i++;
        pt++;
    } while (i <= 2);
}

void Menu_Touch_SaveEraseConfirm(void *unused, TouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    const Vec2s *pt;
    u16 i;

    (void)unused;
    pt = data_ov001_021c52f0;
    desc->unk_04 = -1;
    i = 0;
    do {
        rect.x = pt->x;
        rect.y = pt->y;
        rect.w = 0x28;
        rect.h = 0x10;
        if (Rect16_ContainsPoint(&rect, (const Point16 *)&touch->unk_08) != 0) {
            if (touch->flags.bits.bit2) {
                desc->unk_04 = i;
                Menu_HandleSaveEraseConfirm(desc);
                return;
            }
            if (touch->unk_04 != 0) {
                desc->unk_04 = i;
            }
            return;
        }
        i++;
        pt++;
    } while (i < 2);
}

void Menu_Touch_SharedSaveConfirm(void *unused, TouchState *touch, MenuStateDesc *desc) {
    (void)unused;
    desc->unk_04 = -1;
    if (data_02072f00[0] == 0xB) {
        return;
    }
    if (touch->flags.bits.bit2) {
        desc->unk_04 = 0;
        Menu_HandleSharedSaveConfirm(desc);
    }
}

void Menu_Touch_PartyTargetSelect(void *unused, TouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    const Vec2s *pt;
    u16 i;

    (void)unused;
    desc->unk_04 = -1;
    pt = data_ov001_021c5430;
    rect.x = pt->x;
    rect.y = pt->y;
    rect.w = 0x18;
    rect.h = 0x18;
    if (Rect16_ContainsPoint(&rect, (const Point16 *)&touch->unk_08) != 0) {
        if (touch->flags.bits.bit2) {
            desc->unk_04 = 0;
            Menu_HandlePartyTargetSelect(desc, 1);
            return;
        }
        if (touch->unk_04 != 0) {
            desc->unk_04 = 0;
        }
        return;
    }

    pt++;
    i = 0;
    if (data_ov001_021e5958.count > 0) {
        do {
            rect.x = (s16)(pt->x + 4);
            rect.y = (s16)(pt->y + 4);
            rect.w = 0x4E;
            rect.h = 0x54;
            if (Rect16_ContainsPoint(&rect, (const Point16 *)&touch->unk_08) != 0) {
                if (touch->flags.bits.bit2) {
                    desc->unk_04 = (s16)(i + 1);
                    Menu_HandlePartyTargetSelect(desc, 1);
                    return;
                }
                if (touch->unk_04 == 0) {
                    return;
                }
                desc->unk_04 = (s16)(i + 1);
                Menu_HandlePartyTargetSelect(desc, 0);
                return;
            }
            i++;
            pt++;
        } while (i < data_ov001_021e5958.count);
    }

    if (touch->unk_04 != 0) {
        data_ov001_021ed158.flagsA24.bit8 = 0;
    }
}

void Menu_Touch_EquipList(void *unused, TouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    const Vec2s *pt;
    u16 rowCount;
    u16 i;
    u16 curPage;
    u16 totalPages;
    u16 btn;

    (void)unused;
    desc->unk_04 = -1;

    rowCount = Menu_ClampAddU16(desc->unk_08, desc->unk_02, 6);
    i = 0;
    if (rowCount != 0) {
        do {
            rect.x = 0x70;
            rect.y = (s16)(i * data_ov001_02209758.lineHeight + 8);
            rect.w = 0x70;
            rect.h = 0x10;
            if (Rect16_ContainsPoint(&rect, (const Point16 *)&touch->unk_08) != 0) {
                if (touch->flags.bits.bit2) {
                    desc->unk_04 = (s16)(i + 10);
                    Menu_HandleEquipListSelect(desc, 1);
                    return;
                }
                if (touch->unk_04 == 0) {
                    return;
                }
                desc->unk_04 = (s16)(i + 10);
                Menu_HandleEquipListSelect(desc, 0);
                return;
            }
            i++;
        } while (i < rowCount);
    }

    curPage = (u16)(HW_Div(desc->unk_08, 6) + 1);
    totalPages = (u16)HW_Div(data_ov001_021eda58.shopItemCount, 6);
    if (HW_DivMod(data_ov001_021eda58.shopItemCount, 6) > 0) {
        totalPages++;
    }

    pt = data_ov001_021c5570;
    for (btn = 0; btn < 10; btn++, pt++) {
        switch (btn) {
        case 0:
            rect.x = pt->x;
            rect.y = pt->y;
            rect.w = 0x18;
            rect.h = 0x18;
            break;
        case 1:
            if (totalPages == 1 || curPage <= 1) {
                continue;
            }
            rect.x = pt->x;
            rect.y = pt->y;
            rect.w = 0x10;
            rect.h = 0x18;
            break;
        case 2:
            if (totalPages == 1 || curPage >= totalPages) {
                continue;
            }
            rect.x = pt->x;
            rect.y = pt->y;
            rect.w = 0x10;
            rect.h = 0x18;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            if (data_ov001_021eda58.shopItemCount == 0) {
                continue;
            }
            rect.x = pt->x;
            rect.y = pt->y;
            rect.w = 0x50;
            rect.h = 0x10;
            break;
        }

        if (Rect16_ContainsPoint(&rect, (const Point16 *)&touch->unk_08) != 0) {
            switch (btn) {
            case 0:
                if (touch->flags.bits.bit2) {
                    desc->unk_04 = btn;
                    Menu_HandleEquipListAction(desc);
                    return;
                }
                if (touch->unk_04 != 0) {
                    desc->unk_04 = btn;
                }
                return;
            case 1:
            case 2:
            default:
                if (touch->flags.bits.bit2 || touch->flags.bits.bit0) {
                    desc->unk_04 = btn;
                    Menu_HandleEquipListAction(desc);
                    return;
                }
                if (touch->unk_04 != 0) {
                    desc->unk_04 = btn;
                }
                return;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                if (touch->flags.bits.bit2) {
                    desc->unk_04 = btn;
                    Menu_HandleEquipListAction(desc);
                    return;
                }
                if (touch->unk_04 == 0) {
                    return;
                }
                desc->unk_04 = btn;
                Menu_HandleEquipListAction(desc);
                return;
            }
        }
    }

    if (touch->unk_04 != 0) {
        data_ov001_021ed158.flagsA24.bit8 = 0;
    }
}

void Menu_Touch_NoOpPopup(void) {
}

void Menu_DispatchPopupTouch(void) {
    if (data_ov001_021ed358.unk_98 < 7) {
        data_ov001_021c7b18[data_ov001_021ed358.unk_98]();
    }
}

void Menu_Touch_PopupSaveSlotAction(void *unused, TouchState *touch) {
    Rect16 rect;
    const Vec2s *pt;
    u16 i;

    (void)unused;
    pt = data_ov001_021ed158.unk_294 + 2;
    data_ov001_021ed358.unk_9A = -1;

    i = 0;
    do {
        rect.x = pt->x;
        rect.y = pt->y;
        rect.w = 0x68;
        rect.h = 0x10;
        if (Rect16_ContainsPoint(&rect, (const Point16 *)&touch->unk_08) != 0) {
            if (touch->flags.bits.bit2) {
                data_ov001_021ed358.unk_9A = i;
                Menu_Popup_SaveSlotAction();
                return;
            }
            if (touch->unk_04 != 0) {
                data_ov001_021ed358.unk_9A = i;
            }
            return;
        }
        i++;
        pt++;
    } while (i < 2);

    rect.x = 0xE8;
    rect.y = 0xA8;
    rect.w = 0x18;
    rect.h = 0x18;
    if (Rect16_ContainsPoint(&rect, (const Point16 *)&touch->unk_08) != 0) {
        if (touch->flags.bits.bit2) {
            data_ov001_021ed358.unk_9A = 2;
            Menu_Popup_SaveSlotAction();
            return;
        }
        if (touch->unk_04 != 0) {
            data_ov001_021ed358.unk_9A = 2;
        }
    }
}

#include "game_state.h"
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
    u8 unk_CA[0x28];
    u16 unk_F2;         /* +0xF2 */
    u16 unk_F4;         /* +0xF4 */
} MenuTouchNavState;

typedef struct MenuTouchUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00 : 15;
        u32 bit15  : 1;
        u32 rest   : 16;
    } flags_A24;        /* +0xA24 */
} MenuTouchUiFlags;

typedef struct MenuTouchLayoutState {
    u8 unk_00[0x9A];
    u16 lineHeight;     /* +0x9A */
} MenuTouchLayoutState;

typedef struct MenuSlotCoord {
    u16 unk_00;         /* +0x00 */
    u16 unk_02;         /* +0x02 */
    u16 unk_04;         /* +0x04 */
    u16 unk_06;         /* +0x06 */
    s16 x;              /* +0x08 */
    s16 y;              /* +0x0A */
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

typedef union MenuGfxBgSlotEntry {
    u16 raw;
    struct {
        u16 palOffset : 4;
        u16 slotIdx   : 4;
        u16 rest      : 8;
    } bits;
} MenuGfxBgSlotEntry;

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

typedef struct MenuGfxSprite {
    s16 unk_00;         /* +0x00 */
    s16 unk_02;         /* +0x02 */
    u8 unk_04[0x20];
    u16 unk_24;         /* +0x24 */
    u8 unk_26[6];
    u16 unk_2C;         /* +0x2C */
} MenuGfxSprite;

extern Point16 data_ov001_021c52e0[];
extern Point16 data_ov001_021c52e4[];
extern Point16 data_ov001_021c52e8[];
extern Point16 data_ov001_021c52ec[];
extern Point16 data_ov001_021c5300[];
extern Point16 data_ov001_021c5318[];
extern Point16 data_ov001_021c5384[];
extern Point16 data_ov001_021c5414[];
extern Point16 data_ov001_021c54cc[];
extern Point16 data_ov001_021c54ec[];
extern const MenuSlotCoord data_ov001_021c5604[];
extern const MenuSlotCoord data_ov001_021c564c[];
extern const MenuPlanetNoteEntry data_ov001_021c6bd0[];

extern MenuStateDesc data_ov001_021e5a2c;
extern MenuPlanetItemRef data_ov001_021e9c66[];
extern MenuGfxBgSlotEntry data_ov001_021e9d98[];
extern MenuTouchUiFlags data_ov001_021ed158;
extern MenuTouchNavState data_ov001_021eda58;
extern u16 data_ov001_021edb38[];
extern MenuTouchLayoutState data_ov001_02209758;
extern MenuGfxSprite data_ov001_02225748;

extern BOOL Rect16_ContainsPoint(const Rect16 *r, const Point16 *pt);
extern void func_020060fc(s32 ch, s16 seId);
extern u16 Menu_ClampAddU16(u16 cur, u16 max, u16 delta);

extern void Menu_HandleEncyclopediaCategory(MenuStateDesc *desc);
extern void Menu_HandleMagicSlotUnlockBack(MenuStateDesc *desc);
extern void Menu_HandleMagicDetailBack(MenuStateDesc *desc);
extern void Menu_HandleMagicTabOrSlot(MenuStateDesc *desc);
extern void Menu_HandlePlanetNoteBack(MenuStateDesc *desc);
extern void Menu_HandlePlanetEntrySelect(MenuStateDesc *desc);
extern void Menu_HandlePlanetSelect(MenuStateDesc *desc);
extern void Menu_HandleInvListAction(MenuStateDesc *desc);
extern void Menu_HandleInvItemSelect(MenuStateDesc *desc, s32 confirm);
extern void Menu_HandleInvTabSwitch(MenuStateDesc *desc);

/* Reverse emission order for mwccarm 1.2/sp4 */

void InvList_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    Point16 *pos;
    u16 i;
    u16 visCount;
    u16 row;
    u16 tabIdx;
    u16 curPage;
    u16 totalPages;
    u16 btn;

    desc->unk_04 = -1;
    pos = data_ov001_021c5414;
    i = 0;
    do {
        rect.x = pos->x;
        rect.y = pos->y;
        rect.w = 0x50;
        rect.h = 0x10;
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                data_ov001_021e5a2c.unk_04 = i;
                Menu_HandleInvTabSwitch(&data_ov001_021e5a2c);
                return;
            }
            if (touch->touch == 0) {
                return;
            }
            data_ov001_021e5a2c.unk_04 = i;
            Menu_HandleInvTabSwitch(&data_ov001_021e5a2c);
            return;
        }
        i++;
        pos++;
    } while (i < 6);

    visCount = Menu_ClampAddU16(desc->unk_08, desc->unk_02, 6);
    row = 0;
    if (visCount != 0) {
        do {
            rect.x = 0x78;
            rect.y = (s16)(row * data_ov001_02209758.lineHeight + 8);
            rect.w = 0x64;
            rect.h = 0x10;
            if (Rect16_ContainsPoint(&rect, &touch->pos)) {
                if (touch->flags.bit2) {
                    desc->unk_04 = (s16)(row + 3);
                    Menu_HandleInvItemSelect(desc, 1);
                    return;
                }
                if (touch->touch == 0) {
                    return;
                }
                desc->unk_04 = (s16)(row + 3);
                Menu_HandleInvItemSelect(desc, 0);
                return;
            }
            row++;
        } while (row < visCount);
    }

    tabIdx = (u16)(data_ov001_021eda58.state - 4);
    curPage = (u16)(HW_Div(desc->unk_08, 6) + 1);
    totalPages = (u16)HW_Div(data_ov001_021edb38[tabIdx], 6);
    if (HW_DivMod(data_ov001_021edb38[tabIdx], 6) > 0) {
        totalPages++;
    }

    pos = data_ov001_021c5318;
    btn = 0;
    do {
        switch (btn) {
        case 0:
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x18;
            rect.h = 0x18;
            break;
        case 1:
            if (totalPages == 1 || curPage <= 1) {
                goto next;
            }
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x10;
            rect.h = 0x18;
            break;
        case 2:
            if (totalPages == 1 || curPage >= totalPages) {
                goto next;
            }
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x10;
            rect.h = 0x18;
            break;
        }
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (btn == 0) {
                if (touch->flags.bit2) {
                    desc->unk_04 = btn;
                    Menu_HandleInvListAction(desc);
                    return;
                }
                if (touch->touch != 0) {
                    desc->unk_04 = btn;
                }
                return;
            }
            if (touch->flags.bit2 || touch->flags.bit0) {
                desc->unk_04 = btn;
                Menu_HandleInvListAction(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = btn;
            }
            return;
        }
    next:
        btn++;
        pos++;
    } while (btn < 3);
}

void PlanetSelect_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    Point16 *pos;
    u16 i;

    desc->unk_04 = -1;
    if (StoryFlag_Get(0x452) != 0) {
        pos = data_ov001_021c54ec;
    } else {
        pos = data_ov001_021c54cc;
    }

    i = 0;
    do {
        if (i == 7) {
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x18;
            rect.h = 0x18;
        } else {
            if (StoryFlag_Get((u16)(i + 0x44D)) == 0) {
                goto next;
            }
            rect.x = (s16)(pos->x + 8);
            rect.y = pos->y;
            rect.w = 0x48;
            rect.h = 0x40;
        }
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = i;
                Menu_HandlePlanetSelect(desc);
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
    } while (i < 8);
}

void PlanetEntryList_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    u16 i;
    MenuPlanetItemRef *slotRef;

    desc->unk_04 = -1;
    rect.x = data_ov001_021c52e0[0].x;
    rect.y = data_ov001_021c52e0[0].y;
    rect.w = 0x18;
    rect.h = 0x18;
    if (Rect16_ContainsPoint(&rect, &touch->pos)) {
        if (touch->flags.bit2) {
            desc->unk_04 = 0;
            Menu_HandlePlanetEntrySelect(desc);
            return;
        }
        if (touch->touch != 0) {
            desc->unk_04 = 0;
        }
        return;
    }

    i = 0;
    if (data_ov001_021eda58.unk_F2 != 0) {
        slotRef = data_ov001_021e9c66;
        do {
            const MenuPlanetNoteEntry *entry = &data_ov001_021c6bd0[slotRef->bits.entryId];

            rect.x = entry->unk_02;
            rect.y = entry->unk_04;
            rect.w = 0x10;
            rect.h = 0x10;
            if (Rect16_ContainsPoint(&rect, &touch->pos)) {
                if (touch->flags.bit2) {
                    desc->unk_04 = (s16)(i + 1);
                    Menu_HandlePlanetEntrySelect(desc);
                    return;
                }
                if (touch->touch != 0) {
                    desc->unk_04 = (s16)(i + 1);
                }
                return;
            }
            i++;
            slotRef++;
        } while (i < data_ov001_021eda58.unk_F2);
    }
}

void PlanetNote_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;

    desc->unk_04 = -1;
    rect.x = data_ov001_021c52e4[0].x;
    rect.y = data_ov001_021c52e4[0].y;
    rect.w = 0x18;
    rect.h = 0x18;
    if (!Rect16_ContainsPoint(&rect, &touch->pos)) {
        return;
    }
    if (touch->flags.bit2) {
        desc->unk_04 = 0;
        Menu_HandlePlanetNoteBack(desc);
        return;
    }
    if (touch->touch != 0) {
        desc->unk_04 = 0;
    }
}

void MagicMenu_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    Point16 *pos;
    u16 i;
    MenuGfxBgSlotEntry *entry;
    const MenuSlotCoord *slot;
    MagicSlotBits *magic;

    desc->unk_04 = -1;
    pos = data_ov001_021c5300;
    i = 0;
    do {
        switch (i) {
        case 0:
            if (!data_ov001_021ed158.flags_A24.bit15) {
                goto next;
            }
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x68;
            rect.h = 0x10;
            break;
        case 1:
            if (data_ov001_021ed158.flags_A24.bit15 == 1) {
                goto next;
            }
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x68;
            rect.h = 0x10;
            break;
        case 2:
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x18;
            rect.h = 0x18;
            break;
        }
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = i;
                Menu_HandleMagicTabOrSlot(desc);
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
    } while (i < 3);

    i = 0;
    if (data_ov001_021eda58.unk_F4 != 0) {
        entry = data_ov001_021e9d98;
        do {
            if (data_ov001_021ed158.flags_A24.bit15 != 0) {
                slot = &data_ov001_021c564c[entry->bits.slotIdx];
                magic = (MagicSlotBits *)g_MagicSlots;
                if (!magic[slot->unk_06].bits.bit0) {
                    goto nextSlot;
                }
            } else {
                slot = &data_ov001_021c5604[entry->bits.slotIdx];
            }
            rect.x = slot->x;
            rect.y = slot->y;
            rect.w = 0x46;
            rect.h = 0x2A;
            if (Rect16_ContainsPoint(&rect, &touch->pos)) {
                if (touch->flags.bit2) {
                    desc->unk_04 = (s16)(entry->bits.slotIdx + 3);
                    Menu_HandleMagicTabOrSlot(desc);
                    return;
                }
                if (touch->touch != 0) {
                    desc->unk_04 = (s16)(entry->bits.slotIdx + 3);
                }
                return;
            }
        nextSlot:
            i++;
            entry++;
        } while (i < data_ov001_021eda58.unk_F4);
    }
}

void MagicDetail_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;

    desc->unk_04 = -1;
    rect.x = data_ov001_021c52e8[0].x;
    rect.y = data_ov001_021c52e8[0].y;
    rect.w = 0x18;
    rect.h = 0x18;
    if (!Rect16_ContainsPoint(&rect, &touch->pos)) {
        return;
    }
    if (touch->flags.bit2) {
        desc->unk_04 = 0;
        Menu_HandleMagicDetailBack(desc);
        return;
    }
    if (touch->touch != 0) {
        desc->unk_04 = 0;
    }
}

void MagicSlotUnlock_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;

    desc->unk_04 = -1;
    rect.x = (s16)(data_ov001_02225748.unk_00 - 0x20);
    rect.y = (s16)(data_ov001_02225748.unk_02 - 0x40);
    rect.w = 0x40;
    rect.h = 0x40;
    if (Rect16_ContainsPoint(&rect, &touch->pos)) {
        if (touch->touch != 0 && data_ov001_02225748.unk_24 == 0) {
            func_020060fc(4, 0x104);
            data_ov001_02225748.unk_24 = 2;
            data_ov001_02225748.unk_2C = 0;
        }
        return;
    }

    rect.x = data_ov001_021c52ec[0].x;
    rect.y = data_ov001_021c52ec[0].y;
    rect.w = 0x18;
    rect.h = 0x18;
    if (!Rect16_ContainsPoint(&rect, &touch->pos)) {
        return;
    }
    if (touch->flags.bit2) {
        desc->unk_04 = 0;
        Menu_HandleMagicSlotUnlockBack(desc);
        return;
    }
    if (touch->touch != 0) {
        desc->unk_04 = 0;
    }
}

void EncyclopediaCategory_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    Point16 *pos;
    u16 i;

    desc->unk_04 = -1;
    pos = data_ov001_021c5384;
    i = 0;
    do {
        if (i == 4) {
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x18;
            rect.h = 0x18;
        } else {
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x70;
            rect.h = 0x40;
        }
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = i;
                Menu_HandleEncyclopediaCategory(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = i;
            }
            return;
        }
        i++;
        pos++;
    } while (i < 5);
}

#include "gfx.h"
#include "menu.h"
#include "menu_item_collect.h"

typedef struct MenuWidgetSelectedState {
    u8 unk_00[0x8C];
    u16 unk_8C;         /* +0x8C */
    u8 unk_8E[0x04];
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags92;          /* +0x92 */
} MenuWidgetSelectedState;

typedef struct MenuMainBgDirtyState {
    u8 unk_00[0x6E4];
    u32 bg0Dirty;       /* +0x6E4 */
    u32 bg1Dirty;       /* +0x6E8 */
    u32 bg2Dirty;       /* +0x6EC */
    u32 bg3Dirty;       /* +0x6F0 */
} MenuMainBgDirtyState;

typedef struct MenuSubBgDirtyState {
    u8 unk_00[0xBCC];
    u32 bg1Dirty;       /* +0xBCC */
    u32 bg2Dirty;       /* +0xBD0 */
    u32 bg3Dirty;       /* +0xBD4 */
} MenuSubBgDirtyState;

typedef void (*MenuWidgetDescFunc)(MenuStateDesc *desc);

extern Gx2dState data_ov001_021dc158[2];
extern ScreenBuf data_ov001_021dc220;
extern ScreenBuf data_ov001_021e0d3c;
extern MenuSubBgDirtyState data_ov001_021e0158;
extern MenuMainBgDirtyState data_ov001_021e5158;
extern MenuStateDesc data_ov001_021e59fc[];
extern MenuStateDesc data_ov001_021e5c5c;
extern MenuItemListEntry data_ov001_021e5c6c[][0x200];
extern MenuItemListEntry data_ov001_021e8c6c[];
extern MenuWidgetSelectedState data_ov001_021ed358;
extern MenuState data_ov001_021eda58;
extern u16 data_ov001_021edb38[];
extern MenuLayoutState data_ov001_02233258;
extern MenuLaunchCtx data_0218e0c8;
extern MenuWidgetDescFunc data_ov001_021c7658[];
extern MenuWidgetDescFunc data_ov001_021c7674[];

extern void Gx2d_ClearBgRect(ScreenBuf *screen, const void *rect, s32 bg, s32 markDirty);
extern const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);
extern const u16 *MenuMsg_GetStringPtr(s32 index);
extern u16 Menu_ClampAddU16(u16 cur, u16 max, u16 delta);
extern void Menu_DrawSubAmigoBadge(void);
extern void MenuText_SetLastOamEntryFlagsSub(s32 a, s32 b);
extern void MenuText_QueueRangeAltSub(const u16 *start, const u16 *end, u16 x, u16 y, u16 color);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_QueueItemTabListNames(MenuStateDesc *desc) {
    u16 tabIdx;
    u16 visCount;
    u16 i;
    MenuItemListEntry *entry;

    if (data_ov001_021eda58.state == 0x20) {
        tabIdx = 5;
    } else {
        tabIdx = (u16)(data_ov001_021eda58.state - 0x1C);
    }

    if (data_ov001_021edb38[tabIdx] == 0) {
        Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 1, 1);
        return;
    }

    visCount = Menu_ClampAddU16(desc->unk_08, desc->unk_02, 4);
    i = 0;
    entry = &data_ov001_021e5c6c[tabIdx][desc->unk_08];
    if (visCount == 0) {
        return;
    }

    do {
        const u16 *s0 = NameTable_GetStringPtr(8, (u16)entry->itemId);
        const u16 *s1 = NameTable_GetStringPtr(8, (u16)(entry->itemId + 1));

        MenuText_QueueRangeAltSub(s0, s1, 2, (u16)(i + 6), 0xD);
        i++;
        entry++;
    } while (i < visCount);
}

void Menu_SubBg1State_Noop21(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_SubBg1State_Noop22(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_SubBg1State_Noop23(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_MarkSubBg1DirtyState24(MenuStateDesc *desc) {
    (void)desc;
    data_ov001_021e0158.bg1Dirty = 1;
}

void Menu_MarkSubBg1DirtyState25(MenuStateDesc *desc) {
    (void)desc;
    data_ov001_021e0158.bg1Dirty = 1;
}

void Menu_MarkSubBg1DirtyIfMainActive(MenuStateDesc *desc) {
    (void)desc;
    if (data_ov001_02233258.flags24.bit0 == 0) {
        data_ov001_021e0158.bg1Dirty = 1;
    }
}

void Menu_QueueEquipPopupItemNames(MenuStateDesc *desc) {
    u16 visCount = Menu_ClampAddU16(desc->unk_08, desc->unk_02, 6);
    u16 i = 0;
    MenuItemListEntry *entry = &data_ov001_021e8c6c[desc->unk_08];

    if (visCount == 0) {
        return;
    }

    do {
        const u16 *s0;
        const u16 *s1;

        if (entry->itemId == 0) {
            s0 = MenuMsg_GetStringPtr(4);
            s1 = MenuMsg_GetStringPtr(5);
        } else {
            s0 = NameTable_GetStringPtr(8, (u16)entry->itemId);
            s1 = NameTable_GetStringPtr(8, (u16)(entry->itemId + 1));
        }
        MenuText_QueueRangeAltSub(s0, s1, 0xB, i, 0xD);
        MenuText_SetLastOamEntryFlagsSub(1, 0);
        i++;
        entry++;
    } while (i < visCount);
}

void Menu_SubBg1Popup_Noop6(MenuStateDesc *desc) {
    (void)desc;
}

void Menu_UpdateMainBg0Text(void) {
    data_ov001_021dc158[1].dispCnt |= 0x1F00;
    data_ov001_021dc158[1].dispCnt |= 0x100;
    data_ov001_021e5158.bg0Dirty = 1;
    Gx2d_ClearBgRect(&data_ov001_021e0d3c, NULL, 0, 0);

    if (data_ov001_021ed358.flags92.bit0 != 0) {
        if (data_ov001_021ed358.unk_8C < 7) {
            data_ov001_021c7658[data_ov001_021ed358.unk_8C](&data_ov001_021e5c5c);
        }
    } else {
        if (data_ov001_021eda58.state < 0x26) {
            data_ov001_021c7674[data_ov001_021eda58.state](
                &data_ov001_021e59fc[data_ov001_021eda58.state]);
        }
    }

    if (data_0218e0c8.flags4.bit0 != 0) {
        Menu_DrawSubAmigoBadge();
    }
}

void Menu_DispatchMainBg0PreviewState(u32 state) {
    data_ov001_021e5158.bg0Dirty = 1;

    if (data_ov001_021ed358.flags92.bit0 != 0) {
        if (data_ov001_021ed358.unk_8C < 7) {
            data_ov001_021c7658[data_ov001_021ed358.unk_8C](&data_ov001_021e5c5c);
        }
    } else {
        if (state < 0x26) {
            data_ov001_021c7674[state](&data_ov001_021e59fc[state]);
        }
    }
}

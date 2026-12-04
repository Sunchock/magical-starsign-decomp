#include "types.h"

typedef struct MenuTabCursor {
    u16 unk_00;
    u16 itemCount;
    u16 unk_04[2];
    u16 scrollOffset;
    u16 unk_0A[3];
} MenuTabCursor;

typedef struct MenuTabState {
    u8 unk_00[0xC8];
    u16 activeTab;
    u8 unk_CA[0x20];
    u16 shopItemCount;
} MenuTabState;

extern s32 HW_Div(s32 numer, s32 denom);
extern void Menu_RebuildItemCategories(void);

extern MenuTabCursor data_ov001_021e59fc[];
extern MenuTabState data_ov001_021eda58;
extern u16 data_ov001_021edb38[];

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_RefreshInvTabCursor(void) {
    MenuTabCursor *tab;
    u16 count;

    Menu_RebuildItemCategories();
    tab = &data_ov001_021e59fc[data_ov001_021eda58.activeTab];
    count = data_ov001_021edb38[data_ov001_021eda58.activeTab - 4];
    tab->itemCount = count;
    if (count == 0) {
        tab->scrollOffset = 0;
        return;
    }
    {
        u16 maxScroll = (u16)(HW_Div((u16)(count - 1), 6) * 6);
        if (tab->scrollOffset > maxScroll) {
            tab->scrollOffset = maxScroll;
        }
    }
}

void Menu_RefreshShopTabCursor(void) {
    MenuTabCursor *tab;
    u16 count;

    Menu_RebuildItemCategories();
    tab = &data_ov001_021e59fc[data_ov001_021eda58.activeTab];
    if (data_ov001_021eda58.activeTab == 0x20) {
        count = data_ov001_021eda58.shopItemCount;
    } else {
        count = data_ov001_021edb38[data_ov001_021eda58.activeTab - 0x1C];
    }
    tab->itemCount = count;
    if (count == 0) {
        tab->scrollOffset = 0;
        return;
    }
    {
        u16 maxScroll = (u16)(HW_Div((u16)(count - 1), 4) * 4);
        if (tab->scrollOffset > maxScroll) {
            tab->scrollOffset = maxScroll;
        }
    }
}

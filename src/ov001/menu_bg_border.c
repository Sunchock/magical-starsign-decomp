#include "gfx.h"
#include "menu.h"

typedef struct Rect16 {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
} Rect16;

typedef struct BgTileEntry {
    u16 tile : 10;
    u16 hflip : 1;
    u16 vflip : 1;
    u16 pal : 4;
} BgTileEntry;

typedef struct MenuPartyCounter {
    u8 unk_00[0xA2];
    u16 count;
} MenuPartyCounter;

extern MenuPartyCounter data_ov001_021e5958;
extern MenuLayoutState data_ov001_02233258;
extern ScreenBuf data_ov001_021e0d3c;
extern ScreenBuf data_ov001_021dc220;

extern void Gx2d_ClearBgRect(ScreenBuf *screen, const Rect16 *rect, s32 bg, s32 markDirty);
extern BgTileEntry *Menu_GetSubBg2TilePtr(u16 tx, u16 ty);
extern BgTileEntry *Menu_GetMainBg2TilePtr(u16 tx, u16 ty);

void Menu_ClearSubBg2UnusedPartySlots(s32 mode);
void Menu_ClearSubBg2PartySlotInner(u32 slot);
void Menu_ClearSubBg2PartySlot(u32 slot);
void Menu_DrawSubBg2PartyBorder(u32 partyCount);
void Menu_ClearMainBg2UnusedPartySlots(s32 mode);
void Menu_ClearMainBg2PartySlotInner(u32 slot);
void Menu_ClearMainBg2PartySlot(u32 slot);
void Menu_DrawMainBg2PartyBorder(u32 partyCount);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_ClearSubBg2UnusedPartySlots(s32 mode) {
    u16 i;

    i = 5;
    do {
        if (data_ov001_021e5958.count <= i) {
            if (mode == 4) {
                Menu_ClearSubBg2PartySlotInner(i);
            } else if (mode == 0xB) {
                Menu_ClearSubBg2PartySlot(i);
            }
        }
        i--;
    } while (i != 0);
    if (mode == 0xB) {
        Menu_DrawSubBg2PartyBorder(data_ov001_021e5958.count);
    }
}

void Menu_ClearSubBg2PartySlotInner(u32 slot) {
    Rect16 rect;
    s16 x;

    switch (slot) {
    case 0:
    case 3:
        x = 0;
        break;
    case 1:
    case 4:
        x = 0x58;
        break;
    case 2:
    case 5:
        x = 0xA8;
        break;
    }
    if (slot < 3) {
        rect.x = x;
        rect.y = 0x10;
        rect.w = 0x58;
        rect.h = 0x48;
    } else {
        rect.x = x;
        rect.y = 0x58;
        rect.w = 0x58;
        rect.h = 0x40;
    }
    if (data_ov001_02233258.flags24.bit0 != 0) {
        rect.y += 0xC0;
    } else if (data_ov001_02233258.flags24.bit1 != 0) {
        rect.y += 0x140;
    }
    Gx2d_ClearBgRect(&data_ov001_021dc220, &rect, 2, 0);
}

void Menu_ClearSubBg2PartySlot(u32 slot) {
    Rect16 rect;

    rect.x = (s16)(HW_DivMod((s32)slot, 3) * 0x50);
    rect.y = (slot < 3) ? 0 : 0x58;
    rect.w = 0x58;
    rect.h = 0x60;
    if (data_ov001_02233258.flags24.bit0 != 0) {
        rect.y += 0xC0;
    } else if (data_ov001_02233258.flags24.bit1 != 0) {
        rect.y += 0x140;
    }
    Gx2d_ClearBgRect(&data_ov001_021dc220, &rect, 2, 0);
}

void Menu_DrawSubBg2PartyBorder(u32 partyCount) {
    BgTileEntry *row;
    u16 i;

    switch (partyCount) {
    case 0:
        break;
    case 1:
        Menu_GetMainBg2TilePtr(0, 0xB)->tile = 7;
        row = Menu_GetMainBg2TilePtr(1, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetMainBg2TilePtr(0xA, 0)->tile = 4;
        i = 0;
        do {
            Menu_GetMainBg2TilePtr(0xA, (u16)(i + 1))->tile = 6;
            i++;
        } while (i < 0xA);
        Menu_GetMainBg2TilePtr(0xA, 0xB)->tile = 9;
        break;
    case 2:
        Menu_GetMainBg2TilePtr(0, 0xB)->tile = 7;
        row = Menu_GetMainBg2TilePtr(1, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetMainBg2TilePtr(0xA, 0xB)->tile = 0xF;
        row = Menu_GetMainBg2TilePtr(0xB, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetMainBg2TilePtr(0x14, 0)->tile = 4;
        i = 0;
        do {
            Menu_GetMainBg2TilePtr(0x14, (u16)(i + 1))->tile = 6;
            i++;
        } while (i < 0xA);
        Menu_GetMainBg2TilePtr(0x14, 0xB)->tile = 9;
        break;
    case 3:
        Menu_GetMainBg2TilePtr(0, 0xB)->tile = 7;
        row = Menu_GetMainBg2TilePtr(1, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetMainBg2TilePtr(0xA, 0xB)->tile = 0xF;
        row = Menu_GetMainBg2TilePtr(0xB, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetMainBg2TilePtr(0x14, 0xB)->tile = 0xF;
        row = Menu_GetMainBg2TilePtr(0x15, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetMainBg2TilePtr(0x1E, 0xB)->tile = 9;
        break;
    case 4:
        Menu_GetMainBg2TilePtr(0xA, 0xB)->tile = 0x43;
        row = Menu_GetMainBg2TilePtr(0xB, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetMainBg2TilePtr(0x14, 0xB)->tile = 0xF;
        row = Menu_GetMainBg2TilePtr(0x15, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetMainBg2TilePtr(0x1E, 0xB)->tile = 9;
        i = 0;
        do {
            Menu_GetMainBg2TilePtr(0xA, (u16)(i + 0xC))->tile = 6;
            i++;
        } while (i < 0xA);
        Menu_GetMainBg2TilePtr(0xA, 0x16)->tile = 9;
        break;
    case 5:
        Menu_GetMainBg2TilePtr(0x14, 0xB)->tile = 0x43;
        row = Menu_GetMainBg2TilePtr(0x15, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetMainBg2TilePtr(0x1E, 0xB)->tile = 9;
        i = 0;
        do {
            Menu_GetMainBg2TilePtr(0x14, (u16)(i + 0xC))->tile = 6;
            i++;
        } while (i < 0xA);
        Menu_GetMainBg2TilePtr(0x14, 0x16)->tile = 9;
        break;
    }
}

void Menu_ClearMainBg2UnusedPartySlots(s32 mode) {
    u16 i;

    i = 5;
    do {
        if (data_ov001_021e5958.count <= i) {
            if (mode == 4) {
                Menu_ClearMainBg2PartySlotInner(i);
            } else if (mode == 0xB) {
                Menu_ClearMainBg2PartySlot(i);
            }
        }
        i--;
    } while (i != 0);
    if (mode == 0xB) {
        Menu_DrawMainBg2PartyBorder(data_ov001_021e5958.count);
    }
}

void Menu_ClearMainBg2PartySlotInner(u32 slot) {
    Rect16 rect;
    s16 x;

    switch (slot) {
    case 0:
    case 3:
        x = 0;
        break;
    case 1:
    case 4:
        x = 0x58;
        break;
    case 2:
    case 5:
        x = 0xA8;
        break;
    }
    if (slot < 3) {
        rect.x = x;
        rect.y = 0x10;
        rect.w = 0x58;
        rect.h = 0x48;
    } else {
        rect.x = x;
        rect.y = 0x58;
        rect.w = 0x58;
        rect.h = 0x40;
    }
    if (data_ov001_02233258.flags24.bit0 != 0) {
        rect.y += 0xC0;
    } else if (data_ov001_02233258.flags24.bit1 != 0) {
        rect.y += 0x140;
    }
    Gx2d_ClearBgRect(&data_ov001_021e0d3c, &rect, 2, 0);
}

void Menu_ClearMainBg2PartySlot(u32 slot) {
    Rect16 rect;

    rect.x = (s16)(HW_DivMod((s32)slot, 3) * 0x50);
    rect.y = (slot < 3) ? 0 : 0x58;
    rect.w = 0x58;
    rect.h = 0x60;
    if (data_ov001_02233258.flags24.bit0 != 0) {
        rect.y += 0xC0;
    } else if (data_ov001_02233258.flags24.bit1 != 0) {
        rect.y += 0x140;
    }
    Gx2d_ClearBgRect(&data_ov001_021e0d3c, &rect, 2, 0);
}

void Menu_DrawMainBg2PartyBorder(u32 partyCount) {
    BgTileEntry *row;
    u16 i;

    switch (partyCount) {
    case 0:
        break;
    case 1:
        Menu_GetSubBg2TilePtr(0, 0xB)->tile = 7;
        row = Menu_GetSubBg2TilePtr(1, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetSubBg2TilePtr(0xA, 0)->tile = 4;
        i = 0;
        do {
            Menu_GetSubBg2TilePtr(0xA, (u16)(i + 1))->tile = 6;
            i++;
        } while (i < 0xA);
        Menu_GetSubBg2TilePtr(0xA, 0xB)->tile = 9;
        break;
    case 2:
        Menu_GetSubBg2TilePtr(0, 0xB)->tile = 7;
        row = Menu_GetSubBg2TilePtr(1, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetSubBg2TilePtr(0xA, 0xB)->tile = 0xF;
        row = Menu_GetSubBg2TilePtr(0xB, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetSubBg2TilePtr(0x14, 0)->tile = 4;
        i = 0;
        do {
            Menu_GetSubBg2TilePtr(0x14, (u16)(i + 1))->tile = 6;
            i++;
        } while (i < 0xA);
        Menu_GetSubBg2TilePtr(0x14, 0xB)->tile = 9;
        break;
    case 3:
        Menu_GetSubBg2TilePtr(0, 0xB)->tile = 7;
        row = Menu_GetSubBg2TilePtr(1, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetSubBg2TilePtr(0xA, 0xB)->tile = 0xF;
        row = Menu_GetSubBg2TilePtr(0xB, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetSubBg2TilePtr(0x14, 0xB)->tile = 0xF;
        row = Menu_GetSubBg2TilePtr(0x15, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetSubBg2TilePtr(0x1E, 0xB)->tile = 9;
        break;
    case 4:
        Menu_GetSubBg2TilePtr(0xA, 0xB)->tile = 0x43;
        row = Menu_GetSubBg2TilePtr(0xB, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetSubBg2TilePtr(0x14, 0xB)->tile = 0xF;
        row = Menu_GetSubBg2TilePtr(0x15, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetSubBg2TilePtr(0x1E, 0xB)->tile = 9;
        i = 0;
        do {
            Menu_GetSubBg2TilePtr(0xA, (u16)(i + 0xC))->tile = 6;
            i++;
        } while (i < 0xA);
        Menu_GetSubBg2TilePtr(0xA, 0x16)->tile = 9;
        break;
    case 5:
        Menu_GetSubBg2TilePtr(0x14, 0xB)->tile = 0x43;
        row = Menu_GetSubBg2TilePtr(0x15, 0xB);
        i = 0;
        do {
            row[i].tile = 8;
            i++;
        } while (i < 9);
        Menu_GetSubBg2TilePtr(0x1E, 0xB)->tile = 9;
        i = 0;
        do {
            Menu_GetSubBg2TilePtr(0x14, (u16)(i + 0xC))->tile = 6;
            i++;
        } while (i < 0xA);
        Menu_GetSubBg2TilePtr(0x14, 0x16)->tile = 9;
        break;
    }
}

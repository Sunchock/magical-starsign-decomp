#include "game_state.h"
#include "map_info.h"
#include "menu.h"

typedef struct MenuPoint16 {
    s16 x;
    s16 y;
} MenuPoint16;

typedef struct MenuSlotCoord {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
    s16 x;
    s16 y;
} MenuSlotCoord;

typedef struct MenuWidgetBUiFlags {
    u8 unk_00[0x2A4];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags2A4;         /* +0x2A4 */
    u8 unk_2A8[0x77C];
    struct {
        u32 unk_00 : 15;
        u32 bit15  : 1;
        u32 rest   : 16;
    } flagsA24;         /* +0xA24 */
} MenuWidgetBUiFlags;

typedef struct MenuWidgetBWorkspace {
    u8 unk_00[0xA4];
    MenuStateDesc stateDescs[0x26]; /* +0xA4 (0x021e59fc) */
} MenuWidgetBWorkspace;

extern MenuLaunchCtx data_0218e0c8;
extern MenuWidgetBWorkspace data_ov001_021e5958;
extern MenuStateDesc data_ov001_021e5a9c;
extern MenuStateDesc data_ov001_021e5aac;
extern MenuStateDesc data_ov001_021e5acc;
extern MenuWidgetBUiFlags data_ov001_021ed158;
extern MenuLayoutState data_ov001_02233258;

extern const MenuPoint16 data_ov001_021c52e0[];
extern const MenuPoint16 data_ov001_021c5300[];
extern const MenuPoint16 data_ov001_021c5374[];
extern const MenuPoint16 data_ov001_021c54cc[];
extern const MenuPoint16 data_ov001_021c54ec[];
extern const MenuPoint16 data_ov001_021c5598[];
extern const MenuSlotCoord data_ov001_021c5604[];
extern const MenuSlotCoord data_ov001_021c564c[];

extern void Menu_DrawSubPackSprite62C(u16 spriteId, u16 frame, s16 x, s16 y, u16 flags);
extern void Menu_DrawSubSprite(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags);
extern void Menu_DrawSubMoneyAndPlayTime(void);
extern void Menu_DrawPlanetOrMagicSubList(void);
extern void Menu_DrawPlanetNotesMarkers(s32 selectedIdx);
extern void Menu_DrawSubPromptAndHeader(s32 arg0, s32 arg1);
extern void Menu_DrawPartySummarySubCards(void);
extern u16 GlyphStr_CountChars(const u16 *start, const u16 *end);
extern void MenuText_QueueRangeMain(const u16 *start, const u16 *end, u16 x, u16 y, u16 color, u16 align);
extern void MenuAnim_UpdateSubGfxSprites(void);
extern const u16 *MenuMsg_GetStringPtr(s32 index);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_DrawWidgetsNop0(void) {
}

void Menu_DrawWidgetsNop1(void) {
}

void Menu_DrawRootPartyWidgets(void) {
    if (data_0218e0c8.flags4.bit0 != 0) {
        s32 idx = data_ov001_021e5958.stateDescs[1].unk_04;
        if (idx != -1) {
            Menu_DrawSubSprite(0x47, 0, (s16)(data_ov001_021c5374[idx].x - 8),
                               (s16)(data_ov001_021c5374[idx].y - 8), 0);
        }
    } else {
        s32 idx = data_ov001_021e5958.stateDescs[0].unk_04;
        if (idx != -1) {
            Menu_DrawSubSprite(0x47, 0, (s16)(data_ov001_021c5598[idx].x - 8),
                               (s16)(data_ov001_021c5598[idx].y - 8), 0);
        }
    }
    Menu_DrawSubMoneyAndPlayTime();
    Menu_DrawPartySummarySubCards();
}

void Menu_DrawSubPrompt0(void) {
    Menu_DrawSubPromptAndHeader(0, 0x2E);
}

void Menu_DrawSubPrompt1(void) {
    Menu_DrawSubPromptAndHeader(1, 0x2F);
}

void Menu_DrawPlanetMapWidgets(void) {
    const MenuPoint16 *pt;
    u16 currentPlanet;
    u16 i;

    if (data_ov001_021e5a9c.unk_04 != -1) {
        const MenuPoint16 *hoverPt;
        if (StoryFlag_Get(0x452) != 0) {
            hoverPt = &data_ov001_021c54ec[data_ov001_021e5a9c.unk_04];
        } else {
            hoverPt = &data_ov001_021c54cc[data_ov001_021e5a9c.unk_04];
        }
        if (data_ov001_021e5a9c.unk_04 == 7) {
            Menu_DrawSubSprite(1, 0, hoverPt->x, hoverPt->y, 0);
        }
    }

    if (StoryFlag_Get(0x452) != 0) {
        pt = data_ov001_021c54ec;
    } else {
        pt = data_ov001_021c54cc;
    }
    currentPlanet = Map_GetCurrentPlanetId();

    i = 0;
    do {
        if (StoryFlag_Get((u16)(i + 0x44D)) != 0) {
            if (currentPlanet == i) {
                Menu_DrawSubPackSprite62C(0x1A, 0, (s16)(pt->x + 10), (s16)(pt->y + 0x26), 1);
            }
            if (data_ov001_02233258.flags24.bit0 == 0 && data_ov001_02233258.flags24.bit1 == 0) {
                const u16 *strStart = MenuMsg_GetStringPtr((u16)(i + 0x10));
                const u16 *strEnd = MenuMsg_GetStringPtr((u16)(i + 0x11));
                u16 len = GlyphStr_CountChars(strStart, strEnd);

                if (len >= 6) {
                    MenuText_QueueRangeMain(strStart, strEnd, pt->x + 0x10, pt->y + 0x32, 0xD, 0);
                } else {
                    MenuText_QueueRangeMain(strStart, strEnd, (pt->x + 0x2C) - len * 5, pt->y + 0x32, 0xD, 0);
                }
            }
            if (i == 1) {
                if (data_ov001_021e5a9c.unk_04 == 1) {
                    if (StoryFlag_Get(0x44A) != 0) {
                        Menu_DrawSubPackSprite62C(0x13, 0, pt->x, pt->y, 1);
                    } else {
                        Menu_DrawSubPackSprite62C(0x0D, 0, pt->x, pt->y, 1);
                    }
                } else {
                    if (StoryFlag_Get(0x44A) != 0) {
                        Menu_DrawSubPackSprite62C(7, 0, pt->x, pt->y, 1);
                    } else {
                        Menu_DrawSubPackSprite62C(1, 0, pt->x, pt->y, 1);
                    }
                }
            } else if (data_ov001_021e5a9c.unk_04 == i) {
                Menu_DrawSubPackSprite62C((u16)(i + 0xC), 0, pt->x, pt->y, 1);
            } else {
                Menu_DrawSubPackSprite62C(i, 0, pt->x, pt->y, 1);
            }
        }
        i++;
        pt++;
    } while (i < 7);

    Menu_DrawSubSprite(0, 0, 0xE8, 0xA8, 0);
}

void Menu_DrawItemScreenWidgets(void) {
    if (data_ov001_021ed158.flags2A4.bit0 == 0) {
        s32 idx = data_ov001_021e5aac.unk_04;
        if (idx != -1) {
            const MenuPoint16 *pt = &data_ov001_021c52e0[idx];
            if (idx == 0) {
                Menu_DrawSubSprite(1, 0, pt->x, pt->y, 0);
            }
        }
        Menu_DrawSubSprite(0, 0, 0xE8, 0xA8, 0);
    }
    Menu_DrawPlanetNotesMarkers(data_ov001_021e5aac.unk_04);
}

void Menu_DrawSubPrompt2(void) {
    Menu_DrawSubPromptAndHeader(2, 0x30);
}

void Menu_DrawFormationWidgets(void) {
    s32 idx = data_ov001_021e5acc.unk_04;

    if (idx != -1) {
        if (idx < 3) {
            const MenuPoint16 *pt = &data_ov001_021c5300[idx];
            switch (idx) {
            case 0:
                Menu_DrawSubPackSprite62C(0x18, 0, pt->x, pt->y, 0);
                break;
            case 1:
                Menu_DrawSubPackSprite62C(0x19, 0, pt->x, pt->y, 0);
                break;
            case 2:
                Menu_DrawSubSprite(1, 0, pt->x, pt->y, 0);
                break;
            }
        } else {
            const MenuSlotCoord *entry;
            if (data_ov001_021ed158.flagsA24.bit15 != 0) {
                entry = &data_ov001_021c564c[idx - 3];
            } else {
                entry = &data_ov001_021c5604[idx - 3];
            }
            Menu_DrawSubPackSprite62C(0x1B, 0, (s16)(entry->x - 4), (s16)(entry->y - 6), 2);
        }
    }

    Menu_DrawPlanetOrMagicSubList();

    if (data_ov001_021ed158.flagsA24.bit15 != 0) {
        Menu_DrawSubPackSprite62C(0x19, 0, data_ov001_021c5300[1].x, data_ov001_021c5300[1].y, 0);
        MenuAnim_UpdateSubGfxSprites();
    } else {
        Menu_DrawSubPackSprite62C(0x18, 0, data_ov001_021c5300[0].x, data_ov001_021c5300[0].y, 0);
    }

    Menu_DrawSubSprite(0, 0, 0xE8, 0xA8, 0);
}

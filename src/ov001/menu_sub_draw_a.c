#include "character.h"
#include "equip_stats.h"
#include "game_state.h"
#include "gfx.h"
#include "map_info.h"
#include "menu.h"
#include "menu_item_collect.h"

typedef struct MenuPoint16 {
    s16 x;
    s16 y;
} MenuPoint16;

typedef struct MenuSlotCoord {
    u16 unk_00;         /* +0x00 */
    u16 unk_02;         /* +0x02 */
    u16 unk_04;         /* +0x04 */
    u16 unk_06;         /* +0x06 */
    s16 x;              /* +0x08 */
    s16 y;              /* +0x0A */
} MenuSlotCoord;

typedef struct MenuSubDrawState {
    u8 unk_00[0xC8];
    u16 state;          /* +0xC8 */
    u8 unk_CA[0x0A];
    s16 unk_D4;         /* +0xD4 */
} MenuSubDrawState;

typedef struct MenuSubDrawUiFlags {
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
} MenuSubDrawUiFlags;

typedef struct MenuSubDrawSelectedState {
    u8 unk_00[0x8C];
    u16 unk_8C;         /* +0x8C */
    u8 unk_8E[0x04];
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags92;          /* +0x92 */
    u8 unk_94[0x04];
    u16 unk_98;         /* +0x98 */
} MenuSubDrawSelectedState;

typedef struct MenuSubDrawLayoutState {
    u8 unk_00[0x24];
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 rest : 13;
    } flags24;          /* +0x24 */
    u8 unk_26[0x74];
    u16 lineHeight;     /* +0x9A */
} MenuSubDrawLayoutState;

typedef struct MenuSubDrawBgDirtyState {
    u8 unk_00[0xBC8];
    u32 bg0Dirty;       /* +0xBC8 */
} MenuSubDrawBgDirtyState;

typedef struct MenuSubDrawTextFlags {
    u8 unk_00[0x9A];
    u16 lineHeight;     /* +0x9A */
    u8 unk_9C[0x0C];
    u16 flags;          /* +0xA8 */
} MenuSubDrawTextFlags;

typedef struct MenuSubDrawGx2d {
    u8 unk_00[0x08];
    volatile u32 dispCnt; /* +0x08 */
    u8 unk_0C[0x10];
    u16 bgHofs[4];      /* +0x1C */
    u16 bgVofs[4];      /* +0x24 */
} MenuSubDrawGx2d;

typedef struct MenuSubDrawGfxSprite {
    s16 unk_00;         /* +0x00 */
    s16 unk_02;         /* +0x02 */
    u8 unk_04[0x20];
    u16 unk_24;         /* +0x24 */
    u8 unk_26[0x06];
    u16 unk_2C;         /* +0x2C */
} MenuSubDrawGfxSprite;

typedef void (*MenuSubDrawDescFunc)(MenuStateDesc *desc);

extern MenuSubDrawGx2d data_ov001_021dc158;
extern ScreenBuf data_ov001_021dc220;
extern MenuSubDrawBgDirtyState data_ov001_021e0158;
extern ScreenBuf data_ov001_021e0d3c;
extern MenuStateDesc data_ov001_021e59fc[];
extern MenuStateDesc data_ov001_021e5a2c;
extern MenuStateDesc data_ov001_021e5c5c;
extern MenuItemListEntry data_ov001_021e5c6c[][0x200];
extern MenuSubDrawUiFlags data_ov001_021ed158;
extern MenuSubDrawSelectedState data_ov001_021ed358;
extern MenuSubDrawState data_ov001_021eda58;
extern u16 data_ov001_021edb38[];
extern MenuSubDrawTextFlags data_ov001_02209758;
extern MenuSubDrawGfxSprite data_ov001_02225748;
extern MenuSubDrawLayoutState data_ov001_02233258;

extern const MenuPoint16 data_ov001_021c52e0[];
extern const MenuPoint16 data_ov001_021c52e4[];
extern const MenuPoint16 data_ov001_021c52e8[];
extern const MenuPoint16 data_ov001_021c52ec[];
extern const MenuPoint16 data_ov001_021c5300[];
extern const MenuPoint16 data_ov001_021c5304[];
extern const MenuPoint16 data_ov001_021c5318[];
extern const MenuPoint16 data_ov001_021c5374[];
extern const MenuPoint16 data_ov001_021c5384[];
extern const MenuPoint16 data_ov001_021c53f8[];
extern const MenuPoint16 data_ov001_021c5414[];
extern const MenuPoint16 data_ov001_021c54cc[];
extern const MenuPoint16 data_ov001_021c54ec[];
extern const MenuPoint16 data_ov001_021c5598[];
extern const MenuSlotCoord data_ov001_021c5604[];
extern const MenuSlotCoord data_ov001_021c564c[];
extern MenuStateFunc data_ov001_021c7578[];
extern MenuSubDrawDescFunc data_ov001_021c7594[];
extern MenuSubDrawDescFunc data_ov001_021c75b0[];

extern void *Gx2d_GetBgTilePtr(void *gx, s32 bg, u32 tx, u32 ty);
extern void Gx2d_ClearBgRect(ScreenBuf *screen, const void *rect, s32 bg, s32 markDirty);
extern const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);
extern const u16 *MenuMsg_GetStringPtr(s32 index);
extern s16 GlyphStr_MeasureLineWidth(const u16 *start, const u16 *end);
extern u16 Menu_ClampAddU16(u16 cur, u16 max, u16 delta);
extern Character *Party_GetCharacter(s32 index);
extern void *Item_GetDataPtr(s32 partySlot);
extern void Item_DrawTypeIcon(s32 itemId, s32 x, s16 y, s32 isSelected);
extern void Menu_ComputeEquipStats(const Character *ch, EquipTargetStats *stats, s32 previewItemId,
                                   s32 slotIdx, s32 mode);
extern void Menu_DrawIconSprite(u16 spriteId, u16 frame, s16 x, s16 y, u16 flags);
extern void Menu_DrawNumber(s32 val, u16 x, u32 y, u32 digits, u16 zeroPad, u16 zeroChar, u16 pal);
extern void Menu_DrawSubBg2RowSlots(u32 x, u32 y, u32 cols, u32 rows, u32 visRows);
extern void MenuText_QueueRangeSub(const u16 *start, const u16 *end, u16 x, u16 y, u16 color,
                                   u16 align);
extern void MenuText_QueueFormattedSub(const u16 *str, const u16 *unused, s16 x, s16 y, u16 color,
                                       u16 align);
extern void MenuAnim_UpdateMainGfxSprites(void);
extern void Menu_DrawPageIndicator(u16 count, u16 scrollOffset, s32 x, s32 y);
extern void Menu_DrawPackSprite63CPalE(u16 a, u16 b, s16 x, s16 y, u16 flags);
extern void Menu_DrawIconSpritePrio2(s32 spriteId, s32 x, s16 y);
extern void Menu_DrawPackSprite638(u16 idx, u16 frame, s16 x, s16 y, u16 flags);
extern void Menu_DrawPackSprite62C(u16 spriteId, u16 frame, s16 x, s16 y, u16 flags);
extern void Menu_DrawMainMoneyAndPlayTime(void);
extern void Menu_DrawPlanetOrMagicMainList(void);
extern void Menu_DrawMainPlanetNotesMarkers(s16 idx);
extern void Menu_DrawMainEquipStatComparison(const Character *ch, const EquipTargetStats *a,
                                const EquipTargetStats *b);
extern void Menu_DrawPartySummaryMainCards(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

u16 *Menu_GetSubBg1TilePtrWithSlide(u16 tileX, u16 tileY) {
    if (data_ov001_02233258.flags24.bit0) {
        tileY += 0x18;
    } else if (data_ov001_02233258.flags24.bit1) {
        tileY += 0x28;
    }
    return (u16 *)Gx2d_GetBgTilePtr(&data_ov001_021e0d3c, 1, tileX, tileY);
}

void Menu_UpdateSubBg0Text(void) {
    data_ov001_021dc158.dispCnt |= 0x1F00;
    data_ov001_021dc158.dispCnt |= 0x100;
    data_ov001_021e0158.bg0Dirty = 1;
    Gx2d_ClearBgRect(&data_ov001_021dc220, NULL, 0, 0);

    if (data_ov001_021ed358.flags92.bit0 != 0) {
        if (data_ov001_021ed358.unk_8C < 7) {
            data_ov001_021c7594[data_ov001_021ed358.unk_8C](&data_ov001_021e5c5c);
        }
    } else {
        if (data_ov001_021eda58.state < 0x26) {
            data_ov001_021c75b0[data_ov001_021eda58.state](
                &data_ov001_021e59fc[data_ov001_021eda58.state]);
        }
    }

    if (data_ov001_021ed158.flags2A4.bit0 != 0) {
        data_ov001_021c7578[data_ov001_021ed358.unk_98]();
    }
}

void Menu_DispatchSubBg0PreviewState(u32 state) {
    data_ov001_021e0158.bg0Dirty = 1;

    if (data_ov001_021ed358.flags92.bit0 != 0) {
        if (data_ov001_021ed358.unk_8C < 7) {
            data_ov001_021c7594[data_ov001_021ed358.unk_8C](&data_ov001_021e5c5c);
        }
    } else {
        if (state < 0x26) {
            data_ov001_021c75b0[state](&data_ov001_021e59fc[state]);
        }
    }
}

void Menu_DrawRootPartyIcons(MenuStateDesc *desc) {
    s32 sel = desc->unk_04;

    if (sel != -1) {
        const MenuPoint16 *pos = &data_ov001_021c5598[sel];

        if (sel >= 7) {
            Menu_DrawIconSprite(0x47, 0, (s16)(pos->x - 8), (s16)(pos->y - 8), 0);
        } else {
            Menu_DrawIconSprite((u16)(sel + 0x2E), 0, pos->x, pos->y, 0);
        }
    }
    Menu_DrawMainMoneyAndPlayTime();
    Menu_DrawPartySummaryMainCards();
}

void Menu_DrawAmigoRootIcons(MenuStateDesc *desc) {
    s32 sel = desc->unk_04;

    if (sel != -1) {
        const MenuPoint16 *pos = &data_ov001_021c5374[sel];

        if (sel >= 3) {
            Menu_DrawIconSprite(0x47, 0, (s16)(pos->x - 8), (s16)(pos->y - 8), 0);
        } else {
            switch (sel) {
            case 0:
                Menu_DrawIconSprite(0x2E, 0, pos->x, pos->y, 0);
                break;
            case 1:
                Menu_DrawIconSprite(0x31, 0, pos->x, pos->y, 0);
                break;
            case 2:
                Menu_DrawIconSprite(0x34, 0, pos->x, pos->y, 0);
                break;
            }
        }
    }
    Menu_DrawMainMoneyAndPlayTime();
    Menu_DrawPartySummaryMainCards();
}

void Menu_DrawCharEquipDetail(MenuStateDesc *desc) {
    s32 sel = desc->unk_04;
    Character *ch;

    if (sel != -1) {
        const MenuPoint16 *pos = &data_ov001_021c53f8[sel];

        if (sel == 0) {
            Menu_DrawIconSprite(1, 0, pos->x, pos->y, 0);
        } else if (sel >= 1 && sel <= 6) {
            Menu_DrawIconSpritePrio2(0x2C, 0x90, (s16)((sel - 1) * data_ov001_02209758.lineHeight + 8));
        }
    }

    ch = Party_GetCharacter(desc->unk_0A);
    {
        const EquipTargetStats *stats = (const EquipTargetStats *)Item_GetDataPtr(desc->unk_0A);

        Menu_DrawMainEquipStatComparison(ch, stats, stats);
    }

    if (ch->unk_34 != 0) {
        const u16 *s0 = NameTable_GetStringPtr(5, ch->unk_34);
        const u16 *s1 = NameTable_GetStringPtr(5, (u16)(ch->unk_34 + 1));

        MenuText_QueueRangeSub(s0, s1, 0x18, 0xA2, 0xD, 1);
    }

    Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
    data_ov001_021dc158.bgHofs[1] = 0xFFFE;
    data_ov001_021dc158.bgVofs[1] = 0xFFF6;
}

void Menu_DrawEquipSlotTabs(MenuStateDesc *desc) {
    s32 sel = desc->unk_04;

    if (sel != -1) {
        const MenuPoint16 *pos = &data_ov001_021c5414[sel];

        if (sel == 6) {
            Menu_DrawIconSprite(1, 0, pos->x, pos->y, 0);
        } else {
            Menu_DrawIconSprite((u16)(sel + 0x3C), 0, pos->x, pos->y, 0);
        }
    }
    Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
}

void Menu_DrawEquipItemList(MenuStateDesc *desc) {
    u16 tabIdx;
    u16 visCount;
    u16 i;
    MenuItemListEntry *entry;
    s32 slotIdx;
    s32 sel;

    data_ov001_02209758.flags |= 0x40;

    slotIdx = data_ov001_021e5a2c.unk_04;
    if (slotIdx != -1) {
        Menu_DrawIconSprite((u16)(slotIdx + 0x3C), 0, data_ov001_021c5414[slotIdx].x,
                            data_ov001_021c5414[slotIdx].y, 0);
    }

    sel = desc->unk_04;
    if (sel != -1) {
        const MenuPoint16 *pos = &data_ov001_021c5318[sel];

        if (sel == 0) {
            Menu_DrawIconSprite(1, 0, pos->x, pos->y, 0);
        } else if (sel == 1) {
            Menu_DrawIconSprite(5, 0, pos->x, pos->y, 0);
        } else if (sel == 2) {
            Menu_DrawIconSprite(7, 0, pos->x, pos->y, 0);
        }
    }

    tabIdx = (u16)(data_ov001_021eda58.state - 4);
    if (data_ov001_021eda58.unk_D4 != -1) {
        Menu_DrawIconSpritePrio2(
            0x2C, 0x78, (s16)(data_ov001_021eda58.unk_D4 * data_ov001_02209758.lineHeight + 8));

        if (!data_ov001_02233258.flags24.bit2 && !data_ov001_021ed158.flags2A4.bit0) {
            u16 itemId =
                (u16)data_ov001_021e5c6c[tabIdx][desc->scrollOffset + data_ov001_021eda58.unk_D4]
                    .itemId;
            const u16 *s0 = NameTable_GetStringPtr(0xE, itemId);
            const u16 *s1 = NameTable_GetStringPtr(0xE, (u16)(itemId + 1));

            MenuText_QueueFormattedSub(s0, s1, 0xA, 0x88, 0xD, 1);
        }
    }

    visCount = Menu_ClampAddU16(desc->scrollOffset, desc->unk_02, 6);
    entry = &data_ov001_021e5c6c[tabIdx][desc->scrollOffset];
    Menu_DrawSubBg2RowSlots(0x78, 8, 0xC, 6, visCount);

    i = 0;
    if (visCount != 0) {
        do {
            Item_DrawTypeIcon(entry->itemId, 0x68,
                              (s16)(i * data_ov001_02209758.lineHeight + 8),
                              i == data_ov001_021eda58.unk_D4 ? 1 : 0);
            Menu_DrawNumber(entry->qty, 0xE0, (u16)(i * data_ov001_02209758.lineHeight + 8), 2,
                            1, 0xC0, 0);

            if (data_ov001_02233258.flags24.bit1) {
                const u16 *s0 = NameTable_GetStringPtr(8, (u16)entry->itemId);
                const u16 *s1 = NameTable_GetStringPtr(8, (u16)(entry->itemId + 1));

                MenuText_QueueRangeSub(s0, s1, 0x7A,
                                       (u16)(i * data_ov001_02209758.lineHeight + 0xA), 0xD, 1);
            }
            i++;
            entry++;
        } while (i < visCount);
    }

    if (desc->unk_02 == 0) {
        const u16 *s0 = MenuMsg_GetStringPtr(6);
        const u16 *s1 = MenuMsg_GetStringPtr(7);
        s16 w = GlyphStr_MeasureLineWidth(s0, s1);

        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x94, 0xD, 1);
    } else {
        Menu_DrawPageIndicator(data_ov001_021edb38[tabIdx], desc->scrollOffset, 0, 0);
    }

    Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
    data_ov001_021dc158.bgHofs[0] = 0;
    data_ov001_021dc158.bgVofs[0] = 0xFFFE;
    data_ov001_021dc158.bgHofs[1] = 0xFFFE;
    data_ov001_021dc158.bgVofs[1] = 0xFFFE;
}

void Menu_DrawPlanetMapSelect(MenuStateDesc *desc) {
    u16 curPlanet;
    const MenuPoint16 *pos;
    u16 i;

    if (desc->unk_04 != -1) {
        const MenuPoint16 *selPos = StoryFlag_Get(0x452) != 0
                                        ? &data_ov001_021c54ec[desc->unk_04]
                                        : &data_ov001_021c54cc[desc->unk_04];

        if (desc->unk_04 == 7) {
            Menu_DrawIconSprite(1, 0, selPos->x, selPos->y, 0);
        }
    }

    pos = StoryFlag_Get(0x452) != 0 ? data_ov001_021c54ec : data_ov001_021c54cc;
    curPlanet = Map_GetCurrentPlanetId();
    i = 0;

    do {
        if (StoryFlag_Get((u16)(i + 0x44D)) != 0) {
            if (curPlanet == i) {
                Menu_DrawPackSprite62C(0x1A, 0, (s16)(pos->x + 0xA), (s16)(pos->y + 0x26), 1);
            }

            if (!data_ov001_02233258.flags24.bit0 && !data_ov001_02233258.flags24.bit1) {
                const u16 *s0 = MenuMsg_GetStringPtr((u16)(i + 0x10));
                const u16 *s1 = MenuMsg_GetStringPtr((u16)(i + 0x11));
                s16 w = GlyphStr_MeasureLineWidth(s0, s1);

                MenuText_QueueRangeSub(s0, s1, (u16)((pos->x + 0x2C) - (w >> 1)),
                                       (u16)(pos->y + 0x32), 0xD, 0);
            }

            if (i == 1) {
                if (desc->unk_04 == 1) {
                    if (StoryFlag_Get(0x44A) != 0) {
                        Menu_DrawPackSprite62C(0x13, 0, pos->x, pos->y, 1);
                    } else {
                        Menu_DrawPackSprite62C(0xD, 0, pos->x, pos->y, 1);
                    }
                } else {
                    if (StoryFlag_Get(0x44A) != 0) {
                        Menu_DrawPackSprite62C(7, 0, pos->x, pos->y, 1);
                    } else {
                        Menu_DrawPackSprite62C(1, 0, pos->x, pos->y, 1);
                    }
                }
            } else {
                if (desc->unk_04 == i) {
                    Menu_DrawPackSprite62C((u16)(i + 0xC), 0, pos->x, pos->y, 1);
                } else {
                    Menu_DrawPackSprite62C(i, 0, pos->x, pos->y, 1);
                }
            }
        }
        i++;
        pos++;
    } while (i < 7);

    Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
}

void Menu_DrawMagicScreenWidgets(MenuStateDesc *desc) {
    if (!data_ov001_021ed158.flags2A4.bit0) {
        s32 sel = desc->unk_04;

        if (sel != -1) {
            const MenuPoint16 *pos = &data_ov001_021c52e0[sel];

            if (sel == 0) {
                Menu_DrawIconSprite(1, 0, pos->x, pos->y, 0);
            }
        }
        Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
    }
    Menu_DrawMainPlanetNotesMarkers(desc->unk_04);
}

void Menu_DrawBackPromptOnly(MenuStateDesc *desc) {
    s32 sel = desc->unk_04;

    if (sel != -1) {
        const MenuPoint16 *pos = &data_ov001_021c52e4[sel];

        if (sel == 0) {
            Menu_DrawIconSprite(1, 0, pos->x, pos->y, 0);
        }
    }
    Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
}

void Menu_DrawFormationPartySelect(MenuStateDesc *desc) {
    s32 sel = desc->unk_04;

    if (sel != -1) {
        if (sel < 3) {
            const MenuPoint16 *pos = &data_ov001_021c5300[sel];

            switch (sel) {
            case 0:
                Menu_DrawPackSprite62C(0x18, 0, pos->x, pos->y, 0);
                break;
            case 1:
                Menu_DrawPackSprite62C(0x19, 0, pos->x, pos->y, 0);
                break;
            case 2:
                Menu_DrawIconSprite(1, 0, pos->x, pos->y, 0);
                break;
            }
        } else {
            const MenuSlotCoord *slot = !data_ov001_021ed158.flagsA24.bit15
                                            ? &data_ov001_021c5604[sel - 3]
                                            : &data_ov001_021c564c[sel - 3];

            Menu_DrawPackSprite62C(0x1B, 0, (s16)(slot->x - 4), (s16)(slot->y - 6), 2);
        }
    }

    Menu_DrawPlanetOrMagicMainList();

    if (!data_ov001_021ed158.flagsA24.bit15) {
        Menu_DrawPackSprite62C(0x18, 0, data_ov001_021c5300[0].x, data_ov001_021c5300[0].y, 0);
    } else {
        Menu_DrawPackSprite62C(0x19, 0, data_ov001_021c5304[0].x, data_ov001_021c5304[0].y, 0);
        MenuAnim_UpdateMainGfxSprites();
    }

    Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
}

void Menu_DrawCharStatusSummary(MenuStateDesc *desc) {
    s32 sel = desc->unk_04;
    const MenuSlotCoord *slot;
    u16 charIdx;
    Character *ch;
    PartyEquipStats stats;

    if (sel != -1) {
        const MenuPoint16 *pos = &data_ov001_021c52e8[sel];

        if (sel == 0) {
            Menu_DrawIconSprite(1, 0, pos->x, pos->y, 0);
        }
    }

    slot = !data_ov001_021ed158.flagsA24.bit15 ? &data_ov001_021c5604[desc->unk_0A]
                                             : &data_ov001_021c564c[desc->unk_0A];
    charIdx = slot->unk_00;
    if (charIdx != 0) {
        ch = &g_Characters[charIdx];
    } else {
        ch = &g_Characters[g_GameState.flags.bits.heroGender + 1];
    }

    Menu_ComputeEquipStats(ch, &stats.base, 0, 0, 0);
    Menu_DrawMainEquipStatComparison(ch, &stats.base, &stats.base);

    if (ch->unk_34 != 0) {
        const u16 *s0 = NameTable_GetStringPtr(5, ch->unk_34);
        const u16 *s1 = NameTable_GetStringPtr(5, (u16)(ch->unk_34 + 1));

        MenuText_QueueRangeSub(s0, s1, 0x18, 0xA2, 0xD, 1);
    }

    Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);

    if (!data_ov001_02233258.flags24.bit1) {
        data_ov001_021dc158.bgHofs[1] = 0xFFFE;
        data_ov001_021dc158.bgVofs[1] = 0xFFF6;
    }
}

void Menu_DrawGfxSpriteAnim(MenuStateDesc *desc) {
    s32 sel = desc->unk_04;
    MenuSubDrawGfxSprite *spr;

    if (sel != -1) {
        const MenuPoint16 *pos = &data_ov001_021c52ec[sel];

        if (sel == 0) {
            Menu_DrawIconSprite(1, 0, pos->x, pos->y, 0);
        }
    }

    spr = &data_ov001_02225748;
    Menu_DrawPackSprite63CPalE(spr->unk_24, spr->unk_2C, spr->unk_00, spr->unk_02, 0);
    spr->unk_2C++;
    if (spr->unk_24 == 2) {
        if (spr->unk_2C >= 0x26) {
            spr->unk_24 = 0;
            spr->unk_2C = 0;
        }
    }

    Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
}

void Menu_DrawSaveLoadSlotSelect(MenuStateDesc *desc) {
    s32 sel = desc->unk_04;

    if (sel != -1) {
        const MenuPoint16 *pos = &data_ov001_021c5384[sel];

        if (sel == 4) {
            Menu_DrawIconSprite(1, 0, pos->x, pos->y, 0);
        } else {
            Menu_DrawIconSprite(0x49, 0, (s16)(pos->x - 8), (s16)(pos->y - 8), 0);
        }
    }

    if (data_ov001_02233258.flags24.bit2) {
        u16 i = 0;
        const MenuPoint16 *pos = data_ov001_021c5384;

        do {
            Menu_DrawIconSprite((u16)(i + 0x4A), 0, pos->x, pos->y, 0);
            i++;
            pos++;
        } while (i < 4);
    } else {
        const MenuPoint16 *pos = data_ov001_021c5384;
        u16 i = 0;

        do {
            Menu_DrawPackSprite638((u16)(i + 0), 0, pos->x, pos->y, 0);
            i++;
            pos++;
        } while (i < 4);
    }

    Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
}

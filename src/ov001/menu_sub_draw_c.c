#include "character.h"
#include "equip_stats.h"
#include "game_state.h"
#include "gfx.h"
#include "menu.h"

typedef struct MenuSubDrawLaunchCtx {
    u8 unk_00[4];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags4;           /* +0x04 */
    u8 unk_08[0x0C];
    u32 unk_14;         /* +0x14 */
} MenuSubDrawLaunchCtx;

typedef struct MenuSubDrawDirtyState {
    u8 unk_00[0x6E8];
    u32 unk_6E8;        /* +0x6E8 */
    u8 unk_6EC[0x1B0];
    u32 money;          /* +0x89C */
} MenuSubDrawDirtyState;

typedef struct MenuSubDrawPartyCounter {
    u8 unk_00[0xA2];
    u16 count;          /* +0xA2 */
} MenuSubDrawPartyCounter;

typedef struct MenuSubDrawState {
    u8 unk_00[0xF2];
    u16 unk_F2;         /* +0xF2 */
    u16 unk_F4;         /* +0xF4 */
} MenuSubDrawState;

typedef struct MenuSubDrawUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00 : 15;
        u32 bit15  : 1;
        u32 rest   : 16;
    } flagsA24;         /* +0xA24 */
} MenuSubDrawUiFlags;

typedef struct MenuSubDrawGx2dPair {
    u8 unk_00[0x6C];
    u32 subDispCnt;     /* +0x6C */
} MenuSubDrawGx2dPair;

typedef struct MenuSubDrawLayoutState {
    u8 unk_00[0x24];
    struct {
        u16 unk_00 : 3;
        u16 bit3   : 1;
        u16 rest   : 12;
    } flags24;          /* +0x24 */
} MenuSubDrawLayoutState;

typedef struct MenuSlotCoord {
    u16 unk_00;         /* +0x00 */
    u16 unk_02;         /* +0x02 */
    u16 unk_04;         /* +0x04 */
    u16 unk_06;         /* +0x06 */
    s16 x;              /* +0x08 */
    s16 y;              /* +0x0A */
} MenuSlotCoord;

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
    s16 unk_02;         /* +0x02 */
    s16 unk_04;         /* +0x04 */
    u8 unk_06[0x0C];
} MenuPlanetNoteEntry;

typedef struct MenuPoint16 {
    s16 x;
    s16 y;
} MenuPoint16;

typedef union MagicSlotBits {
    u32 raw;
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 rest : 30;
    } bits;
} MagicSlotBits;

typedef struct MenuLabel16 {
    u8 data[0x10];
} MenuLabel16;

extern MenuSubDrawLaunchCtx data_0218e0c8;

extern const MenuPoint16 data_ov001_021c5374[];
extern const MenuPoint16 data_ov001_021c5384[];
extern const MenuPoint16 data_ov001_021c5598[];
extern const MenuSlotCoord data_ov001_021c5604[];
extern const MenuSlotCoord data_ov001_021c5610[];
extern const MenuSlotCoord data_ov001_021c564c[];
extern const MenuLabel16 data_ov001_021c5960[];
extern const MenuLabel16 data_ov001_021c5970;
extern const MenuLabel16 data_ov001_021c5980;
extern const MenuLabel16 data_ov001_021c5990;
extern const MenuLabel16 data_ov001_021c59a0;
extern const MenuLabel16 data_ov001_021c5a20;
extern const MenuLabel16 data_ov001_021c5ab0;
extern const MenuLabel16 data_ov001_021c5ac0;
extern const MenuLabel16 data_ov001_021c5ad0;
extern const MenuLabel16 data_ov001_021c5ae0;
extern const MenuPlanetNoteEntry data_ov001_021c6bd0[];
extern const u16 data_ov001_021c7648[];
extern MenuSubDrawGx2dPair data_ov001_021dc158;
extern ScreenBuf data_ov001_021e0d3c;
extern MenuSubDrawDirtyState data_ov001_021e5158;
extern MenuSubDrawPartyCounter data_ov001_021e5958;
extern MenuStateDesc data_ov001_021e5afc;
extern MenuPlanetItemRef data_ov001_021e9c66[];
extern MenuGfxBgSlotEntry data_ov001_021e9d98[];
extern MenuSubDrawUiFlags data_ov001_021ed158;
extern MenuSubDrawState data_ov001_021eda58;
extern MenuSubDrawLayoutState data_ov001_02233258;

extern void Gx2d_ClearBgRect(ScreenBuf *screen, const void *rect, s32 bg, s32 markDirty);
extern const u16 *NameTable_GetPartyOrNpcName(s32 id);
extern Character *Party_GetCharacter(s32 index);
extern void *Item_GetDataPtr(s32 itemId);
extern s32 Party_FindMemberSlot(u32 charId);
extern const u16 *MenuMsg_GetStringPtr(s32 index);
extern s32 GlyphStr_MeasureLineWidth(const u16 *start, const u16 *end);
extern void MenuText_QueueRangeMain(const u16 *start, const u16 *end, u16 x, u16 y, u16 color, u16 align);
extern void Menu_DrawSubSprite(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags);
extern void Menu_DrawSubNumber(s32 val, u16 x, u16 y, u32 digits, u16 zeroPad, u16 zeroChar, u16 pal);
extern void Menu_DrawSubOamTile(s16 x, s16 y, u32 a, u32 b, u32 c, u32 d, u32 e);
extern void Menu_DrawSubOamNumber(s32 val, s16 x, s16 y, u32 digits, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
extern void Menu_DrawSubLabel16(const void *src, u16 x, u16 y);
extern void Menu_DrawSubBg1TileBlock4x4(s16 x, s16 y, u32 palOffset);
extern void Menu_DrawSubPortraitOam(s16 x, s16 y, s32 slot, u32 arg3);
extern void Menu_DrawSubPackSprite638(s32 slot, u16 frame, s16 x, s16 y, u16 flags);
extern void Menu_DrawSubPackSprite62C(u16 spriteId, u16 frame, s16 x, s16 y, u16 flags);
extern void Menu_DrawPartySummarySubCards(void);

void Menu_DrawPartyStatusGrid(void);
void Menu_DrawEquipStatComparison(const Character *ch, const EquipTargetStats *curStats, const EquipTargetStats *newStats);
void Menu_DrawSubPromptAndHeader(s32 slot, s32 spriteId);
void Menu_DrawPlanetNotesMarkers(s32 selectedIdx);
void Menu_DrawPlanetOrMagicSubList(void);
void Menu_DrawLockedPlanetSlots(void);
void Menu_DrawLockedMagicSlots(void);
void Menu_DrawSubCategoryIcons(void);
void Menu_DrawSubMoneyAndPlayTime(void);
void Menu_DrawSubPlayTime(s32 frames, s16 x, s16 y, s32 showColon);
void Menu_DrawExpGauge(s32 exp);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_DrawPartyStatusGrid(void) {
    s16 x = 0;
    s16 y = 0;
    u16 i = 0;

    if (data_ov001_021e5958.count == 0) {
        return;
    }

    do {
        Character *ch = Party_GetCharacter(i);
        const u16 *name;

        Item_GetDataPtr(i);
        name = NameTable_GetPartyOrNpcName(ch->charId);
        MenuText_QueueRangeMain(name, name + 8, (u16)(x + 0xA), (u16)(y + 0x2A), 0xD, 1);
        Menu_DrawSubPortraitOam((s16)(x + 8), (s16)(y + 8), i, 0);
        Menu_DrawSubNumber(ch->level, (u16)(x + 0x40), (u16)(y + 8), 2, 0, 0xC0, 0);
        Menu_DrawSubLabel16(&data_ov001_021c5960[data_ov001_021c7648[ch->flags.bits.element]],
                            (u16)(x + 0x30), (u16)(y + 0x18));

        if (i == 2) {
            y += 0x58;
            x = 0;
        } else {
            x += 0x50;
        }
        i++;
    } while (i < data_ov001_021e5958.count);
}

void Menu_DrawEquipStatComparison(const Character *ch, const EquipTargetStats *curStats, const EquipTargetStats *newStats) {
    const u16 *name = NameTable_GetPartyOrNpcName(ch->charId);

    MenuText_QueueRangeMain(name, name + 8, 0xC, 0xA, 0xD, 1);
    Menu_DrawSubLabel16(&data_ov001_021c5a20, 0x50, 8);
    Menu_DrawSubNumber(ch->level, 0x60, 8, 2, 0, 0xC0, 0);

    Menu_DrawSubNumber(ch->hpQ4 >> 4, 0x20, 0x18, 4, 1, 0xC0, 0);
    Menu_DrawSubLabel16(&data_ov001_021c5970, 0x46, 0x18);
    Menu_DrawSubNumber(curStats->hp, 0x4E, 0x18, 4, 0, 0xC0, 0);

    Menu_DrawSubNumber(ch->mpQ4 >> 4, 0x28, 0x28, 3, 1, 0xC0, 0);
    Menu_DrawSubLabel16(&data_ov001_021c5970, 0x46, 0x28);
    Menu_DrawSubNumber(curStats->mp, 0x4E, 0x28, 3, 0, 0xC0, 0);

    Menu_DrawSubNumber(curStats->crit, 0x30, 0x38, 3, 1, 0xC0, 0);
    Menu_DrawSubLabel16(&data_ov001_021c5980, 0x48, 0x38);
    if (curStats->crit != newStats->crit) {
        if (curStats->crit < newStats->crit) {
            Menu_DrawSubSprite(3, 0, 0x4C, 0x38, 0);
        } else if (curStats->crit > newStats->crit) {
            Menu_DrawSubSprite(0x5C, 0, 0x4C, 0x38, 0);
        }
        Menu_DrawSubNumber(newStats->crit, 0x58, 0x38, 3, 1, 0xC0, 0);
        Menu_DrawSubLabel16(&data_ov001_021c5980, 0x70, 0x38);
    }

    Menu_DrawSubNumber(curStats->power, 0x30, 0x48, 3, 1, 0xC0, 0);
    if (curStats->power != newStats->power) {
        if (curStats->power < newStats->power) {
            Menu_DrawSubSprite(3, 0, 0x48, 0x48, 0);
        } else if (curStats->power > newStats->power) {
            Menu_DrawSubSprite(0x5C, 0, 0x48, 0x48, 0);
        }
        Menu_DrawSubNumber(newStats->power, 0x58, 0x48, 3, 1, 0xC0, 0);
    }

    Menu_DrawSubNumber(curStats->spirit, 0x30, 0x58, 3, 1, 0xC0, 0);
    if (curStats->spirit != newStats->spirit) {
        if (curStats->spirit < newStats->spirit) {
            Menu_DrawSubSprite(3, 0, 0x48, 0x58, 0);
        } else if (curStats->spirit > newStats->spirit) {
            Menu_DrawSubSprite(0x5C, 0, 0x48, 0x58, 0);
        }
        Menu_DrawSubNumber(newStats->spirit, 0x58, 0x58, 3, 1, 0xC0, 0);
    }

    Menu_DrawSubNumber(curStats->defense, 0x30, 0x68, 3, 1, 0xC0, 0);
    if (curStats->defense != newStats->defense) {
        if (curStats->defense < newStats->defense) {
            Menu_DrawSubSprite(3, 0, 0x48, 0x68, 0);
        } else if (curStats->defense > newStats->defense) {
            Menu_DrawSubSprite(0x5C, 0, 0x48, 0x68, 0);
        }
        Menu_DrawSubNumber(newStats->defense, 0x58, 0x68, 3, 1, 0xC0, 0);
    }

    Menu_DrawSubNumber(curStats->magicDef, 0x30, 0x78, 3, 1, 0xC0, 0);
    if (curStats->magicDef != newStats->magicDef) {
        if (curStats->magicDef < newStats->magicDef) {
            Menu_DrawSubSprite(3, 0, 0x48, 0x78, 0);
        } else if (curStats->magicDef > newStats->magicDef) {
            Menu_DrawSubSprite(0x5C, 0, 0x48, 0x78, 0);
        }
        Menu_DrawSubNumber(newStats->magicDef, 0x58, 0x78, 3, 1, 0xC0, 0);
    }

    Menu_DrawSubNumber(curStats->agility, 0x30, 0x88, 3, 1, 0xC0, 0);
    if (curStats->agility != newStats->agility) {
        if (curStats->agility < newStats->agility) {
            Menu_DrawSubSprite(3, 0, 0x48, 0x88, 0);
        } else if (curStats->agility > newStats->agility) {
            Menu_DrawSubSprite(0x5C, 0, 0x48, 0x88, 0);
        }
        Menu_DrawSubNumber(newStats->agility, 0x58, 0x88, 3, 1, 0xC0, 0);
    }

    Menu_DrawExpGauge(ch->exp);
    Menu_DrawSubSprite(0x28, 0, 8, 0xA0, 0);
}

void Menu_DrawSubPromptAndHeader(s32 slot, s32 spriteId) {
    if (!data_ov001_02233258.flags24.bit3) {
        const MenuPoint16 *pos;

        if (data_0218e0c8.flags4.bit0) {
            switch (slot) {
            case 0:
                slot = 0;
                break;
            case 3:
                slot = 1;
                break;
            }
            pos = &data_ov001_021c5374[slot];
        } else {
            pos = &data_ov001_021c5598[slot];
        }
        Menu_DrawSubSprite(spriteId, 0, pos->x, pos->y, 0);
    }
    Menu_DrawSubMoneyAndPlayTime();
    Menu_DrawPartySummarySubCards();
}

void Menu_DrawPlanetNotesMarkers(s32 selectedIdx) {
    MenuPlanetItemRef *ref = data_ov001_021e9c66;
    u16 i = 0;

    if (data_ov001_021eda58.unk_F2 == 0) {
        return;
    }

    do {
        const MenuPlanetNoteEntry *entry = &data_ov001_021c6bd0[ref->bits.entryId];
        u16 spriteId = (entry->type == 0) ? 0xA : 8;

        if (selectedIdx != -1 && (s32)(i + 1) == selectedIdx) {
            spriteId++;
        }
        Menu_DrawSubPackSprite62C(spriteId, (u16)data_0218e0c8.unk_14, entry->unk_02, entry->unk_04, 0);
        i++;
        ref++;
    } while (i < data_ov001_021eda58.unk_F2);
}

void Menu_DrawPlanetOrMagicSubList(void) {
    u16 i;
    MenuGfxBgSlotEntry *entry;

    if (data_ov001_021eda58.unk_F4 != 0) {
        data_ov001_021dc158.subDispCnt |= 0x200;
        data_ov001_021e5158.unk_6E8 = 1;
        Gx2d_ClearBgRect(&data_ov001_021e0d3c, NULL, 1, 0);
    }

    for (i = 0, entry = data_ov001_021e9d98; i < data_ov001_021eda58.unk_F4; i++, entry++) {
        const MenuSlotCoord *slot;
        s32 charId;
        const u16 *name;
        s32 width;

        if (!data_ov001_021ed158.flagsA24.bit15) {
            slot = &data_ov001_021c5604[entry->bits.slotIdx];
        } else {
            slot = &data_ov001_021c564c[entry->bits.slotIdx];
        }

        if (!data_ov001_021ed158.flagsA24.bit15) {
            if (i == 0) {
                charId = (g_GameState.flags.bits.heroGender == 0) ? 1 : 2;
            } else {
                charId = slot->unk_00;
            }
        } else {
            if (!((MagicSlotBits *)g_MagicSlots)[slot->unk_06].bits.bit1) {
                const u16 *s0 = MenuMsg_GetStringPtr(0x18);
                const u16 *s1 = MenuMsg_GetStringPtr(0x19);
                s32 w = GlyphStr_MeasureLineWidth(s0, s1);

                MenuText_QueueRangeMain(s0, s1, (u16)((slot->x + 0x24) - (w >> 1)),
                                        (u16)(slot->y + 0x25), 0xD, 1);
                continue;
            }
            charId = slot->unk_00;
        }

        Menu_DrawSubBg1TileBlock4x4((s16)(slot->x + 8), (s16)(slot->y + 8), entry->bits.palOffset);
        name = NameTable_GetPartyOrNpcName(charId);
        width = GlyphStr_MeasureLineWidth(name, name + 8);
        MenuText_QueueRangeMain(name, name + 8, (u16)((slot->x + 0x24) - (width >> 1)),
                                (u16)(slot->y + 0x25), 0xD, 1);
        Menu_DrawSubOamNumber(g_Characters[charId].level, (s16)(slot->x + 0x36), (s16)(slot->y + 0x18),
                            2, 0, 0x2E0, 2, 0, 0, 0);

        if (slot->unk_00 == 0) {
            Menu_DrawSubPackSprite62C(0x1A, 0, slot->x, slot->y, 0);
        } else if (Party_FindMemberSlot(slot->unk_00) != -1) {
            Menu_DrawSubPackSprite62C(0x1A, 0, slot->x, slot->y, 0);
        }
    }

    if (!data_ov001_021ed158.flagsA24.bit15) {
        Menu_DrawLockedPlanetSlots();
    } else {
        Menu_DrawLockedMagicSlots();
    }
}

void Menu_DrawLockedPlanetSlots(void) {
    u16 i = 1;
    const MenuSlotCoord *slot = data_ov001_021c5610;

    do {
        if (StoryFlag_Get(slot->unk_04) == 0) {
            const u16 *s0 = MenuMsg_GetStringPtr(0x17);
            const u16 *s1 = MenuMsg_GetStringPtr(0x18);
            s32 width = GlyphStr_MeasureLineWidth(s0, s1);

            MenuText_QueueRangeMain(s0, s1, (u16)((slot->x + 0x24) - (width >> 1)),
                                    (u16)(slot->y + 0x25), 0xD, 1);
            Menu_DrawSubOamTile((s16)(slot->x + 0x35), (s16)(slot->y + 0x18), 0x2EB, 2, 0, 0, 0);
            Menu_DrawSubOamTile((s16)(slot->x + 0x3B), (s16)(slot->y + 0x18), 0x2EB, 2, 0, 0, 0);
        }
        i++;
        slot++;
    } while (i < 6);
}

void Menu_DrawLockedMagicSlots(void) {
    u16 i = 0;
    const MenuSlotCoord *slot = data_ov001_021c564c;

    do {
        if (!((MagicSlotBits *)g_MagicSlots)[slot->unk_06].bits.bit0) {
            const u16 *s0 = MenuMsg_GetStringPtr(0x17);
            const u16 *s1 = MenuMsg_GetStringPtr(0x18);
            s32 width = GlyphStr_MeasureLineWidth(s0, s1);

            MenuText_QueueRangeMain(s0, s1, (u16)((slot->x + 0x24) - (width >> 1)),
                                    (u16)(slot->y + 0x25), 0xD, 1);
            Menu_DrawSubOamTile((s16)(slot->x + 0x35), (s16)(slot->y + 0x18), 0x2EB, 2, 0, 0, 0);
            Menu_DrawSubOamTile((s16)(slot->x + 0x3B), (s16)(slot->y + 0x18), 0x2EB, 2, 0, 0, 0);
        }
        i++;
        slot++;
    } while (i < 7);
}

void Menu_DrawSubCategoryIcons(void) {
    const MenuPoint16 *pos;
    u16 i;

    if (data_ov001_021e5afc.unk_04 != -1) {
        pos = &data_ov001_021c5384[data_ov001_021e5afc.unk_04];
        if (data_ov001_021e5afc.unk_04 == 4) {
            Menu_DrawSubSprite(1, 0, pos->x, pos->y, 0);
        } else {
            Menu_DrawSubSprite(0x49, 0, (s16)(pos->x - 8), (s16)(pos->y - 8), 0);
        }
    }

    pos = data_ov001_021c5384;
    i = 0;
    do {
        Menu_DrawSubPackSprite638((u16)i, 0, pos->x, pos->y, 0);
        i++;
        pos++;
    } while (i < 4);

    Menu_DrawSubSprite(0, 0, 0xE8, 0xA8, 0);
}

void Menu_DrawSubMoneyAndPlayTime(void) {
    s32 x;
    s32 showColon;

    Menu_DrawSubSprite(0x48, (u16)data_0218e0c8.unk_14, 8, 2, 0);
    Menu_DrawSubNumber(data_ov001_021e5158.money, 0x18, 0, 6, 1, 0xC0, 0);
    Menu_DrawSubLabel16(&data_ov001_021c5960[0], 0x48, 0);

    x = data_0218e0c8.flags4.bit0 ? 0xC0 : 0xD0;
    showColon = (((data_0218e0c8.unk_14 / 30) & 1) == 0) ? 1 : 0;
    Menu_DrawSubPlayTime(g_GameState.playTimeFrames, x, 0, showColon);
}

void Menu_DrawSubPlayTime(s32 frames, s16 x, s16 y, s32 showColon) {
    s32 hours = HW_Div(frames, 0x34BC0);
    s32 rem = HW_DivMod(frames, 0x34BC0);
    s32 mins;

    if (g_GameState.flags.bits.language == 3) {
        Menu_DrawSubLabel16(&data_ov001_021c5990, (u16)(x - 0x20), y);
    } else {
        Menu_DrawSubLabel16(&data_ov001_021c5990, (u16)(x - 0x18), y);
    }
    Menu_DrawSubNumber(hours, x, y, 2, 2, 0xC0, 0);

    if (showColon != 0) {
        Menu_DrawSubLabel16(&data_ov001_021c59a0, (u16)(x + 0x10), y);
    }

    mins = HW_Div(rem, 0xE10);
    HW_DivMod(rem, 0xE10);
    Menu_DrawSubNumber(mins, (u16)(x + 0x18), y, 2, 2, 0xC0, 0);
}

void Menu_DrawExpGauge(s32 exp) {
    u16 rem = (u16)HW_DivMod(exp, 100);
    u16 tens = (u16)HW_Div(rem, 10);
    u16 ones = (u16)HW_DivMod(rem, 10);
    u16 i = 0;

    if (tens > 0) {
        do {
            Menu_DrawSubLabel16(&data_ov001_021c5ae0, (u16)(i * 8 + 0x20), 0x98);
            i++;
        } while (i < tens);
    }

    if (ones >= 8) {
        Menu_DrawSubLabel16(&data_ov001_021c5ad0, (u16)(tens * 8 + 0x20), 0x98);
    } else if (ones >= 5) {
        Menu_DrawSubLabel16(&data_ov001_021c5ac0, (u16)(tens * 8 + 0x20), 0x98);
    } else if (ones >= 2) {
        Menu_DrawSubLabel16(&data_ov001_021c5ab0, (u16)(tens * 8 + 0x20), 0x98);
    }
}

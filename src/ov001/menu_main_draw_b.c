#include "character.h"
#include "equip_stats.h"
#include "game_state.h"
#include "gfx.h"
#include "menu.h"
#include "save.h"

typedef struct MenuMainPopupDesc {
    s16 unk_00;
    s16 unk_02;
    u16 unk_04;
    u16 unk_06;
    Vec2s unk_08;
    Vec2s unk_0C;
} MenuMainPopupDesc;

typedef struct MenuMainUiFlags {
    u8 unk_00[0x294];
    const MenuMainPopupDesc *unk_294; /* +0x294 */
} MenuMainUiFlags;

typedef struct MenuMainSelectedState {
    u8 unk_00[0x9A];
    s16 unk_9A;         /* +0x9A */
    u16 unk_9C;         /* +0x9C */
    u16 unk_9E;         /* +0x9E */
    u16 unk_A0;         /* +0xA0 */
} MenuMainSelectedState;

typedef struct MenuMainPartyCounter {
    u8 unk_00[0xA2];
    u16 count;          /* +0xA2 */
} MenuMainPartyCounter;

typedef struct MenuMainTextFlags {
    u8 unk_00[0xA8];
    u16 flags;          /* +0xA8 */
} MenuMainTextFlags;

typedef struct MenuMainLaunchCtx {
    u8 unk_00[0x18];
    s32 unk_18;         /* +0x18 */
} MenuMainLaunchCtx;

typedef struct MenuMainLayoutState {
    u8 unk_00[0x22];
    u16 unk_22;         /* +0x22 */
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 rest : 13;
    } flags24;          /* +0x24 */
} MenuMainLayoutState;

extern u16 data_02072f00;
extern const SaveSlotSummary data_02073078[];
extern ItemFieldStride data_0204a304[];
extern MenuMainLaunchCtx data_0218e0c8;

extern const u8 data_ov001_021c5790[];
extern const u8 data_ov001_021c57a0[];
extern const u8 data_ov001_021c5860[];
extern const u8 data_ov001_021c5870[];
extern const u16 data_ov001_021c7558[];
extern const u16 data_ov001_021c7568[];
extern MenuMainPartyCounter data_ov001_021e5958;
extern MenuMainUiFlags data_ov001_021ed158;
extern MenuMainSelectedState data_ov001_021ed358;
extern MenuState data_ov001_021eda58;
extern MenuMainTextFlags data_ov001_02209758;
extern MenuMainLayoutState data_ov001_02233258;

extern const u16 *MenuMsg_GetStringPtr(s32 index);
extern const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);
extern const u16 *NameTable_GetPartyOrNpcName(u8 charId);
extern s32 GlyphStr_MeasureLineWidth(const u16 *start, const u16 *end);
extern void MenuText_QueueRangeSub(const u16 *start, const u16 *end, u16 x, u16 y, u16 color, u16 align);
extern void Menu_DrawIconSprite(u16 spriteId, u16 frame, s16 x, s16 y, u16 flags);
extern void Menu_DrawLabel16(const void *src, u16 x, u16 y);
extern void Menu_DrawNumber(s32 val, u16 x, u16 y, u32 digits, u16 zeroPad, u16 zeroChar, u16 pal);
extern Character *Party_GetCharacter(s32 index);
extern PartyEquipStats *Item_GetDataPtr(s32 partySlot);
extern void Item_GetTopTwoStatBonuses(s32 itemId, u16 *outStat1, u16 *outVal1, u16 *outStat2, u16 *outVal2);
extern s32 Char_GetCoreStat(const PartyEquipStats *stats, s32 statIdx);
extern u16 SaveSummary_GetPlanetId(const SaveSlotSummary *summary);
extern u16 PlanetMap_ResolveEntryMapId(s32 entryId);
extern void Menu_DrawOamNumber(s32 val, s16 x, s16 y, u32 digits, u16 zeroPad, u16 zeroChar, u16 pal,
                                s32 a7, s32 a8, s32 a9);
extern void Menu_DrawPortraitOam(s16 x, s16 y, s32 partySlot, s32 a3);
extern void Menu_DrawPackSprite634(u16 spriteId, u16 frame, s16 x, s16 y, u16 flags);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_DrawMainNop(void) {
}

void Menu_DrawSaveSlotLoadConfirmFooter(void) {
    s32 sel = data_ov001_021ed358.unk_9A;
    const SaveSlotSummary *summary;
    s32 planetId;

    if (sel != -1) {
        const Vec2s *pt = &(&data_ov001_021ed158.unk_294->unk_08)[sel];

        switch (sel) {
        case 0:
            Menu_DrawPackSprite634(5, 0, pt->x, pt->y, 0);
            break;
        case 1:
            Menu_DrawPackSprite634(7, 0, pt->x, pt->y, 0);
            break;
        case 2:
            Menu_DrawIconSprite(1, 0, 0xE8, 0xA8, 0);
            break;
        }
    }

    summary = &data_02073078[data_ov001_021ed358.unk_A0];
    planetId = SaveSummary_GetPlanetId(summary);
    if (planetId != 0x63) {
        const u16 *s0;
        const u16 *s1;

        Menu_DrawLabel16(&data_ov001_021c5790[data_ov001_021c7568[planetId] * 0x10], 0x10, 0x80);
        s0 = MenuMsg_GetStringPtr((u16)(planetId + 0x10));
        s1 = MenuMsg_GetStringPtr((u16)(planetId + 0x11));
        MenuText_QueueRangeSub(s0, s1, 0x24, 0x82, 0xD, 1);

        s0 = NameTable_GetStringPtr(0, summary->mapId);
        s1 = NameTable_GetStringPtr(0, (u16)(summary->mapId + 1));
        MenuText_QueueRangeSub(s0, s1, 0x64, 0x82, 0xD, 1);
    } else {
        const u16 *s0 = NameTable_GetStringPtr(0, summary->mapId);
        const u16 *s1 = NameTable_GetStringPtr(0, (u16)(summary->mapId + 1));
        MenuText_QueueRangeSub(s0, s1, 0x10, 0x82, 0xD, 1);
    }

    Menu_DrawPackSprite634(4, 0, data_ov001_021ed158.unk_294->unk_08.x,
                        data_ov001_021ed158.unk_294->unk_08.y, 0);
    Menu_DrawPackSprite634(6, 0, data_ov001_021ed158.unk_294->unk_0C.x,
                        data_ov001_021ed158.unk_294->unk_0C.y, 0);
    Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
}

void Menu_DrawSaveSlotActionFooter(void) {
    const SaveSlotSummary *summary;
    s32 planetId;
    const u16 *s0;
    const u16 *s1;
    s32 sel;

    summary = &data_02073078[data_ov001_021ed358.unk_A0];
    data_ov001_02209758.flags |= 0x20;
    planetId = SaveSummary_GetPlanetId(summary);
    if (planetId != 0x63) {
        Menu_DrawLabel16(&data_ov001_021c5790[data_ov001_021c7568[planetId] * 0x10], 0x10, 0x80);
        s0 = MenuMsg_GetStringPtr((u16)(planetId + 0x10));
        s1 = MenuMsg_GetStringPtr((u16)(planetId + 0x11));
        MenuText_QueueRangeSub(s0, s1, 0x24, 0x82, 0xD, 1);

        s0 = NameTable_GetStringPtr(0, summary->mapId);
        s1 = NameTable_GetStringPtr(0, (u16)(summary->mapId + 1));
        MenuText_QueueRangeSub(s0, s1, 0x64, 0x82, 0xD, 1);
    } else {
        s0 = NameTable_GetStringPtr(0, summary->mapId);
        s1 = NameTable_GetStringPtr(0, (u16)(summary->mapId + 1));
        MenuText_QueueRangeSub(s0, s1, 0x10, 0x82, 0xD, 1);
    }

    switch (data_02072f00) {
    case 4:
        Menu_DrawPackSprite634(8, 0, 0x6C, 0xA8, 0);
        s0 = MenuMsg_GetStringPtr(0x44);
        s1 = MenuMsg_GetStringPtr(0x45);
        break;
    case 5:
        Menu_DrawPackSprite634(8, 0, 0x6C, 0xA8, 0);
        s0 = MenuMsg_GetStringPtr(0x45);
        s1 = MenuMsg_GetStringPtr(0x46);
        break;
    default:
        s0 = MenuMsg_GetStringPtr(0x3F);
        s1 = MenuMsg_GetStringPtr(0x40);
        break;
    }
    MenuText_QueueRangeSub(s0, s1, 0x10, 0x94, 0xD, 1);

    sel = data_ov001_021ed358.unk_9A;
    if (sel != -1) {
        const Vec2s *pt = &(&data_ov001_021ed158.unk_294->unk_08)[sel];
        Menu_DrawIconSprite((u16)(sel + 0x56), 0, pt->x, pt->y, 0);
    }
}

void Menu_DrawSaveSlotMessageFooter(void) {
    const SaveSlotSummary *summary;
    s32 planetId;
    const u16 *s0;
    const u16 *s1;
    s32 w;
    s32 sel;

    summary = &data_02073078[data_ov001_021ed358.unk_A0];
    planetId = SaveSummary_GetPlanetId(summary);
    if (planetId != 0x63) {
        Menu_DrawLabel16(&data_ov001_021c5790[data_ov001_021c7568[planetId] * 0x10], 0x10, 0x80);
        s0 = MenuMsg_GetStringPtr((u16)(planetId + 0x10));
        s1 = MenuMsg_GetStringPtr((u16)(planetId + 0x11));
        MenuText_QueueRangeSub(s0, s1, 0x24, 0x82, 0xD, 1);

        s0 = NameTable_GetStringPtr(0, summary->mapId);
        s1 = NameTable_GetStringPtr(0, (u16)(summary->mapId + 1));
        MenuText_QueueRangeSub(s0, s1, 0x64, 0x82, 0xD, 1);
    } else {
        s0 = NameTable_GetStringPtr(0, summary->mapId);
        s1 = NameTable_GetStringPtr(0, (u16)(summary->mapId + 1));
        MenuText_QueueRangeSub(s0, s1, 0x10, 0x82, 0xD, 1);
    }

    s0 = MenuMsg_GetStringPtr(data_ov001_021ed358.unk_9E);
    s1 = MenuMsg_GetStringPtr((u16)(data_ov001_021ed358.unk_9E + 1));
    w = GlyphStr_MeasureLineWidth(s0, s1);
    if (data_ov001_021ed358.unk_9E == 0x41) {
        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x94, 0xA, 1);
    } else {
        MenuText_QueueRangeSub(s0, s1, 0x10, 0x94, 0xD, 1);
    }

    sel = data_ov001_021ed358.unk_9A;
    if (sel != -1) {
        const Vec2s *pt = &(&data_ov001_021ed158.unk_294->unk_08)[sel];
        Menu_DrawIconSprite((u16)(sel + 0x56), 0, pt->x, pt->y, 0);
    }
}

void Menu_DrawSaveSlotOverwriteFooter(void) {
    const SaveSlotSummary *summary;
    s32 planetId;
    const u16 *s0;
    const u16 *s1;
    s32 sel;

    summary = &data_02073078[data_ov001_021ed358.unk_A0];
    data_ov001_02209758.flags |= 0x20;
    planetId = SaveSummary_GetPlanetId(summary);
    if (planetId != 0x63) {
        Menu_DrawLabel16(&data_ov001_021c5790[data_ov001_021c7568[planetId] * 0x10], 0x10, 0x80);
        s0 = MenuMsg_GetStringPtr((u16)(planetId + 0x10));
        s1 = MenuMsg_GetStringPtr((u16)(planetId + 0x11));
        MenuText_QueueRangeSub(s0, s1, 0x24, 0x82, 0xD, 1);

        s0 = NameTable_GetStringPtr(0, summary->mapId);
        s1 = NameTable_GetStringPtr(0, (u16)(summary->mapId + 1));
        MenuText_QueueRangeSub(s0, s1, 0x64, 0x82, 0xD, 1);
    } else {
        s0 = NameTable_GetStringPtr(0, summary->mapId);
        s1 = NameTable_GetStringPtr(0, (u16)(summary->mapId + 1));
        MenuText_QueueRangeSub(s0, s1, 0x10, 0x82, 0xD, 1);
    }

    s0 = MenuMsg_GetStringPtr(0x46);
    s1 = MenuMsg_GetStringPtr(0x47);
    MenuText_QueueRangeSub(s0, s1, 0x10, 0x94, 0xD, 1);

    sel = data_ov001_021ed358.unk_9A;
    if (sel != -1) {
        const Vec2s *pt = &(&data_ov001_021ed158.unk_294->unk_08)[sel];
        Menu_DrawIconSprite((u16)(sel + 0x56), 0, pt->x, pt->y, 0);
    }
}

void Menu_DrawPlanetTravelConfirmFooter(void) {
    const u16 *s0;
    const u16 *s1;
    u16 mapId;
    s32 sel;

    Menu_DrawLabel16(&data_ov001_021c5790[data_ov001_021c7568[data_ov001_021eda58.unk_EE] * 0x10],
                     0x10, 0x80);
    s0 = MenuMsg_GetStringPtr((u16)(data_ov001_021eda58.unk_EE + 0x10));
    s1 = MenuMsg_GetStringPtr((u16)(data_ov001_021eda58.unk_EE + 0x11));
    MenuText_QueueRangeSub(s0, s1, 0x24, 0x82, 0xD, 1);

    mapId = PlanetMap_ResolveEntryMapId(data_ov001_021ed358.unk_A0);
    s0 = NameTable_GetStringPtr(0, mapId);
    s1 = NameTable_GetStringPtr(0, (u16)(mapId + 1));
    MenuText_QueueRangeSub(s0, s1, 0x64, 0x82, 0xD, 1);

    s0 = MenuMsg_GetStringPtr(0x19);
    s1 = MenuMsg_GetStringPtr(0x1A);
    MenuText_QueueRangeSub(s0, s1, 0x10, 0x94, 0xD, 1);

    sel = data_ov001_021ed358.unk_9A;
    if (sel != -1) {
        const Vec2s *pt = &(&data_ov001_021ed158.unk_294->unk_08)[sel];
        Menu_DrawIconSprite((u16)(sel + 0x56), 0, pt->x, pt->y, 0);
    }
}

void Menu_DrawSaveEraseConfirmFooter(void) {
    const u16 *s0 = MenuMsg_GetStringPtr(0x1C);
    const u16 *s1 = MenuMsg_GetStringPtr(0x1D);
    s32 w = GlyphStr_MeasureLineWidth(s0, s1);
    s32 sel;

    MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x8C, 0xD, 1);

    sel = data_ov001_021ed358.unk_9A;
    if (sel != -1) {
        const Vec2s *pt = &(&data_ov001_021ed158.unk_294->unk_08)[sel];
        Menu_DrawIconSprite((u16)(sel + 0x56), 0, pt->x, pt->y, 0);
    }
}

void Menu_DrawMainPopupPrompt(void) {
    const u16 *s0;
    const u16 *s1;
    s32 w;

    switch (data_ov001_021ed358.unk_9E) {
    case 0x1A:
        s0 = MenuMsg_GetStringPtr(data_ov001_021ed358.unk_9E);
        s1 = MenuMsg_GetStringPtr((u16)(data_ov001_021ed358.unk_9E + 1));
        w = GlyphStr_MeasureLineWidth(s0, s1);
        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x94, 0xD, 1);
        break;
    case 0x1B:
        s0 = MenuMsg_GetStringPtr(data_ov001_021ed358.unk_9E);
        s1 = MenuMsg_GetStringPtr((u16)(data_ov001_021ed358.unk_9E + 1));
        w = GlyphStr_MeasureLineWidth(s0, s1);
        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x94, 0xD, 1);
        break;
    case 0x30: {
        u16 msg = (u16)(data_ov001_021ed358.unk_9E + 3);
        u16 animIdx;

        s0 = MenuMsg_GetStringPtr(msg);
        w = GlyphStr_MeasureLineWidth(s0, MenuMsg_GetStringPtr((u16)(msg + 1)));
        animIdx = (u16)(data_ov001_021ed358.unk_9E + (HW_Div(data_0218e0c8.unk_18, 0x1E) & 3));
        s0 = MenuMsg_GetStringPtr(animIdx);
        MenuText_QueueRangeSub(s0, MenuMsg_GetStringPtr((u16)(animIdx + 1)),
                               (u16)(0x80 - (w >> 1)), 0x8C, 0xD, 1);
        s0 = MenuMsg_GetStringPtr(0x3D);
        s1 = MenuMsg_GetStringPtr(0x3E);
        w = GlyphStr_MeasureLineWidth(s0, s1);
        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x9C, 0xD, 1);
        break;
    }
    case 0x34:
        s0 = MenuMsg_GetStringPtr(data_ov001_021ed358.unk_9E);
        s1 = MenuMsg_GetStringPtr((u16)(data_ov001_021ed358.unk_9E + 1));
        w = GlyphStr_MeasureLineWidth(s0, s1);
        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x8C, 0xD, 1);
        s0 = MenuMsg_GetStringPtr(0x3D);
        s1 = MenuMsg_GetStringPtr(0x3E);
        w = GlyphStr_MeasureLineWidth(s0, s1);
        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x9C, 0xD, 1);
        break;
    case 0x38: {
        u16 msg = (u16)(data_ov001_021ed358.unk_9E + 3);
        u16 animIdx;

        s0 = MenuMsg_GetStringPtr(msg);
        w = GlyphStr_MeasureLineWidth(s0, MenuMsg_GetStringPtr((u16)(msg + 1)));
        animIdx = (u16)(data_ov001_021ed358.unk_9E + (HW_Div(data_0218e0c8.unk_18, 0x1E) & 3));
        s0 = MenuMsg_GetStringPtr(animIdx);
        MenuText_QueueRangeSub(s0, MenuMsg_GetStringPtr((u16)(animIdx + 1)),
                               (u16)(0x80 - (w >> 1)), 0x8C, 0xD, 1);
        s0 = MenuMsg_GetStringPtr(0x3D);
        s1 = MenuMsg_GetStringPtr(0x3E);
        w = GlyphStr_MeasureLineWidth(s0, s1);
        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x9C, 0xD, 1);
        break;
    }
    case 0x47:
    case 0x48:
        s0 = MenuMsg_GetStringPtr(data_ov001_021ed358.unk_9E);
        s1 = MenuMsg_GetStringPtr((u16)(data_ov001_021ed358.unk_9E + 1));
        w = GlyphStr_MeasureLineWidth(s0, s1);
        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x94, 0xD, 1);
        break;
    case 0x49:
    case 0x4A:
    case 0x4B:
        data_ov001_02209758.flags |= 0x20;
        s0 = MenuMsg_GetStringPtr(data_ov001_021ed358.unk_9E);
        s1 = MenuMsg_GetStringPtr((u16)(data_ov001_021ed358.unk_9E + 1));
        w = GlyphStr_MeasureLineWidth(s0, s1);
        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x8C, 0xD, 1);
        break;
    case 0x4F:
        data_ov001_02209758.flags |= 0x20;
        s0 = MenuMsg_GetStringPtr(0x4F);
        s1 = MenuMsg_GetStringPtr(0x50);
        w = GlyphStr_MeasureLineWidth(s0, s1);
        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x8C, 0xD, 1);
        break;
    case 0x3C:
        s0 = MenuMsg_GetStringPtr(data_ov001_021ed358.unk_9E);
        s1 = MenuMsg_GetStringPtr((u16)(data_ov001_021ed358.unk_9E + 1));
        w = GlyphStr_MeasureLineWidth(s0, s1);
        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x8C, 0xD, 1);
        s0 = MenuMsg_GetStringPtr(0x3D);
        s1 = MenuMsg_GetStringPtr(0x3E);
        w = GlyphStr_MeasureLineWidth(s0, s1);
        MenuText_QueueRangeSub(s0, s1, (u16)(0x80 - (w >> 1)), 0x9C, 0xD, 1);
        break;
    }
}

void Menu_DrawPartySummaryMainCards(void) {
    u32 hide;
    s16 x;
    s16 y;
    u16 i;

    hide = 0;
    if (data_ov001_02233258.flags24.bit1 != 0) {
        hide = 1;
    }
    if (data_ov001_02233258.flags24.bit2 != 0) {
        switch (data_ov001_02233258.unk_22) {
        case 0xA:
        case 0xD:
        case 0x10:
        case 0x21:
            hide = 1;
            break;
        }
    }

    x = 0;
    y = 0;
    for (i = 0; i < data_ov001_021e5958.count; i++) {
        Character *ch = Party_GetCharacter(i);
        Item_GetDataPtr(i);

        if (hide == 0) {
            const u16 *name = NameTable_GetPartyOrNpcName(ch->charId);
            MenuText_QueueRangeSub(name, name + 8, (u16)(x + 8), (u16)(y + 0x44), 0xD, 1);
        }
        if (hide == 0) {
            Menu_DrawPortraitOam((s16)(x + 8), (s16)(y + 0x18), i, 0);
        }
        Menu_DrawOamNumber(ch->hpQ4 >> 4, (s16)(x + 0x30), (s16)(y + 0x20), 4, 1, 0x2E0, 2,
                            0, 0, 0);
        Menu_DrawOamNumber(ch->mpQ4 >> 4, (s16)(x + 0x38), (s16)(y + 0x30), 3, 1, 0x2E0, 2,
                            0, 0, 0);
        Menu_DrawOamNumber(ch->level, (s16)(x + 0x18), (s16)(y + 0x3A), 2, 0, 0x2E0, 2, 0, 0,
                            0);
        Menu_DrawOamNumber((u16)HW_DivMod(ch->exp, 100), (s16)(x + 0x3E), (s16)(y + 0x3A), 2,
                            1, 0x2E0, 2, 0, 0, 0);

        if (i == 2) {
            x = 0;
            y += 0x44;
        } else {
            x += 0x54;
        }
    }
}

void Menu_DrawPartyHpMpMainCards(s32 itemId) {
    u32 isHpItem;
    s16 x;
    s16 y;
    u16 i;

    x = 0;
    y = 0;
    isHpItem = (data_0204a304[itemId].val == 1) ? 1 : 0;
    for (i = 0; i < data_ov001_021e5958.count; i++) {
        Character *ch = Party_GetCharacter(i);
        PartyEquipStats *stats = Item_GetDataPtr(i);
        const u16 *name = NameTable_GetPartyOrNpcName(ch->charId);

        MenuText_QueueRangeSub(name, name + 8, (u16)(x + 0xA), (u16)(y + 0x2A), 0xD, 1);
        Menu_DrawPortraitOam((s16)(x + 8), (s16)(y + 8), i, 0);
        Menu_DrawNumber(ch->level, (u16)(x + 0x40), (u16)(y + 8), 2, 0, 0xC0, 0);
        Menu_DrawLabel16(&data_ov001_021c5790[data_ov001_021c7558[ch->flags.bits.element] * 0x10],
                         (u16)(x + 0x30), (u16)(y + 0x18));

        if (isHpItem != 0) {
            Menu_DrawLabel16(data_ov001_021c5860, (u16)(x + 0x20), (u16)(y + 0x38));
            Menu_DrawNumber(ch->hpQ4 >> 4, (u16)(x + 8), (u16)(y + 0x48), 4, 1, 0xC0, 0);
            Menu_DrawLabel16(data_ov001_021c57a0, (u16)(x + 0x28), (u16)(y + 0x48));
            Menu_DrawNumber(stats->base.hp, (u16)(x + 0x30), (u16)(y + 0x48), 4, 0, 0xC0, 0);
        } else {
            Menu_DrawLabel16(data_ov001_021c5870, (u16)(x + 0x20), (u16)(y + 0x38));
            Menu_DrawNumber(ch->mpQ4 >> 4, (u16)(x + 0x10), (u16)(y + 0x48), 3, 1, 0xC0, 0);
            Menu_DrawLabel16(data_ov001_021c57a0, (u16)(x + 0x28), (u16)(y + 0x48));
            Menu_DrawNumber(stats->base.mp, (u16)(x + 0x30), (u16)(y + 0x48), 3, 0, 0xC0, 0);
        }

        if (i == 2) {
            x = 0;
            y += 0x58;
        } else {
            x += 0x50;
        }
    }
}

void Menu_DrawPartyStatBoostMainCards(s32 itemId) {
    u16 stat1;
    u16 val1;
    u16 stat2;
    u16 val2;
    s16 x;
    s16 y;
    u16 i;

    Item_GetTopTwoStatBonuses(itemId, &stat1, &val1, &stat2, &val2);
    x = 0;
    y = 0;
    for (i = 0; i < data_ov001_021e5958.count; i++) {
        Character *ch = Party_GetCharacter(i);
        PartyEquipStats *stats = Item_GetDataPtr(i);
        const u16 *name = NameTable_GetPartyOrNpcName(ch->charId);

        MenuText_QueueRangeSub(name, name + 8, (u16)(x + 0xA), (u16)(y + 0x2A), 0xD, 1);
        Menu_DrawPortraitOam((s16)(x + 8), (s16)(y + 8), i, 0);
        Menu_DrawNumber(ch->level, (u16)(x + 0x40), (u16)(y + 8), 2, 0, 0xC0, 0);
        Menu_DrawLabel16(&data_ov001_021c5790[data_ov001_021c7558[ch->flags.bits.element] * 0x10],
                         (u16)(x + 0x30), (u16)(y + 0x18));

        if (stat1 != 7) {
            u16 base1 = (u16)Char_GetCoreStat(stats, stat1);
            Menu_DrawLabel16(&data_ov001_021c5790[(stat1 + 0xF) * 0x10], (u16)(x + 8),
                             (u16)(y + 0x38));
            Menu_DrawNumber(base1, (u16)(x + 0x18), (u16)(y + 0x38), 3, 1, 0xC0, 0);
            Menu_DrawIconSprite(3, 0, (s16)(x + 0x2C), (s16)(y + 0x38), 0);
            Menu_DrawNumber(base1 + val1, (u16)(x + 0x38), (u16)(y + 0x38), 3, 1, 0xC0, 0);
        }

        if (stat2 != 7) {
            u16 base2 = (u16)Char_GetCoreStat(stats, stat2);
            Menu_DrawLabel16(&data_ov001_021c5790[(stat2 + 0xF) * 0x10], (u16)(x + 8),
                             (u16)(y + 0x48));
            Menu_DrawNumber(base2, (u16)(x + 0x18), (u16)(y + 0x48), 3, 1, 0xC0, 0);
            Menu_DrawIconSprite(3, 0, (s16)(x + 0x2C), (s16)(y + 0x48), 0);
            Menu_DrawNumber(base2 + val2, (u16)(x + 0x38), (u16)(y + 0x48), 3, 1, 0xC0, 0);
        }

        if (i == 2) {
            x = 0;
            y += 0x58;
        } else {
            x += 0x50;
        }
    }
}

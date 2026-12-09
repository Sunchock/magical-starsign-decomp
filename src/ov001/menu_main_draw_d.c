#include "enemy.h"
#include "game_state.h"
#include "gfx.h"
#include "item.h"
#include "menu.h"

typedef struct MenuPoint16 {
    s16 x;
    s16 y;
} MenuPoint16;

typedef struct MenuMainDrawState {
    u8 unk_00[0xD4];
    s16 unk_D4;         /* +0xD4 */
    u8 unk_D6[0x02];
    s16 unk_D8;         /* +0xD8 */
    u8 unk_DA[0x24];
    u16 index;          /* +0xFE */
} MenuMainDrawState;

typedef struct MenuMainDrawUiFlags {
    u8 unk_00[0x2A4];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags2A4;         /* +0x2A4 */
    u8 unk_2A8[0x77C];
    struct {
        u32 unk_00     : 10;
        u32 bit10      : 1;
        u32 unk_0B     : 1;
        u32 bit12      : 1;
        u32 bit13      : 1;
        u32 unk_0E     : 2;
        u32 detailOpen : 1;
        u32 unk_11     : 15;
    } flagsA24;         /* +0xA24 */
} MenuMainDrawUiFlags;

typedef struct MenuMainDrawSelectedState {
    u8 unk_00[0x98];
    u16 unk_98;         /* +0x98 */
} MenuMainDrawSelectedState;

typedef struct MenuMainDrawLayoutState {
    u8 unk_00[0x24];
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 rest : 12;
    } flags24;          /* +0x24 */
} MenuMainDrawLayoutState;

typedef struct MenuMainDrawTextState {
    u8 unk_00[0x9A];
    u16 lineHeight;     /* +0x9A */
    u8 unk_9C[0x0C];
    u16 flags;          /* +0xA8 */
} MenuMainDrawTextState;

typedef struct MenuMainDrawLaunchCtx {
    u16 unk_00;         /* +0x00 */
    u8 unk_02[0x12];
    u32 unk_14;         /* +0x14 */
} MenuMainDrawLaunchCtx;

typedef struct MenuBestiaryExtraIconPos {
    u8 unk_00[0xFC];
    s16 x;              /* +0xFC */
    s16 y;              /* +0xFE */
} MenuBestiaryExtraIconPos;

typedef struct MenuBestiaryScrollFlag {
    u8 unk_00[0x0C];
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags;            /* +0x0C */
} MenuBestiaryScrollFlag;

typedef struct MenuMainDrawDescView {
    u8 unk_00[0x88];
    u16 endMarker;      /* +0x88 */
} MenuMainDrawDescView;

typedef struct MenuMainDrawAuxState {
    u8 unk_00[0x14];
    u16 unk_14;         /* +0x14 */
    u8 unk_16[0x06];
    u16 shopCount;      /* +0x1C */
    u8 unk_1E[0x0A];
    u16 unk_28;         /* +0x28 */
} MenuMainDrawAuxState;

typedef struct EncyclopediaCharEntry {
    struct {
        u32 unk_00 : 3;
        u32 bit3   : 1;
        u32 unk_04 : 10;
        u32 unk_0E : 7;
        u32 unk_15 : 11;
    } bits;             /* +0x00 */
    struct {
        u32 year   : 7;
        u32 month  : 4;
        u32 day    : 5;
        u32 hour   : 5;
        u32 minute : 6;
        u32 rest   : 5;
    } date;             /* +0x04 */
    u16 unk_08;         /* +0x08 */
    u16 unk_0A;         /* +0x0A */
    u16 name[8];        /* +0x0C */
    u8 unk_1C[0x58];
} EncyclopediaCharEntry;

typedef struct MenuAmigoEditorState {
    u8 unk_00[0x3A];
    s16 unk_3A;         /* +0x3A */
    struct {
        u16 unk_00 : 6;
        u16 unk_06 : 4;
        u16 unk_0A : 6;
    } flags3C;          /* +0x3C */
} MenuAmigoEditorState;

typedef struct MenuAmigoIconInfo {
    u8 unk_00[0x4C8];
    struct {
        u32 unk_00 : 21;
        u32 icon   : 4;
        u32 unk_15 : 7;
    } bits4C8;          /* +0x4C8 */
} MenuAmigoIconInfo;

typedef struct MenuMainDrawBssBlock {
    u8 unk_00[0x1AA04];
    s16 unk_1AA04[8];
} MenuMainDrawBssBlock;

typedef struct ShopBuyListEntry {
    u32 itemId : 10;
    u32 qty    : 10;
    u32 rest   : 12;
} ShopBuyListEntry;

extern MenuMainDrawLaunchCtx data_0218e0c8;
extern const MenuPoint16 data_ov001_021c52f8[];
extern const MenuPoint16 data_ov001_021c530c[];
extern const MenuPoint16 data_ov001_021c5398[];
extern const MenuPoint16 data_ov001_021c544c[];
extern const MenuPoint16 data_ov001_021c546c[];
extern const MenuPoint16 data_ov001_021c548c[];
extern const MenuPoint16 data_ov001_021c550c[];
extern const MenuPoint16 data_ov001_021c554c[];
extern const MenuPoint16 data_ov001_021c5550[];
extern const MenuPoint16 data_ov001_021c55cc[];
extern const u8 data_ov001_021c5790[];
extern const u8 data_ov001_021c57a0[];
extern const u8 data_ov001_021c57d0[];
extern const u8 data_ov001_021c5830[];
extern const u8 data_ov001_021c5840[];
extern const u8 data_ov001_021c5920[];
extern const u8 data_ov001_021c5930[];

extern MenuMainDrawBssBlock data_ov001_021d3158;
extern Gx2dState data_ov001_021dc158;
extern u16 data_ov001_021e59e0[];
extern BestiaryEntry data_ov001_021e9930[];
extern BestiaryEntry data_ov001_021e99f8[];
extern BestiaryEntry data_ov001_021e9ac0[];
extern MenuBestiaryExtraIconPos data_ov001_021e9b58;
extern MenuBestiaryScrollFlag data_ov001_021e9c58;
extern MenuAmigoEditorState data_ov001_021e9d58;
extern ShopBuyListEntry data_ov001_021e9da8[];
extern MenuAmigoIconInfo data_ov001_021ea158;
extern EncyclopediaCharEntry data_ov001_021ea620[];
extern MenuMainDrawUiFlags data_ov001_021ed158;
extern MenuMainDrawSelectedState data_ov001_021ed358;
extern MenuMainDrawDescView data_ov001_021ed458;
extern u16 data_ov001_021ed4e0[];
extern MenuMainDrawState data_ov001_021eda58;
extern u16 data_ov001_021edb20[];
extern MenuMainDrawAuxState data_ov001_021edb58;
extern MenuMainDrawTextState data_ov001_02209758;
extern MenuMainDrawLayoutState data_ov001_02233258;

extern const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);
extern const u16 *MenuMsg_GetStringPtr(s32 index);
extern s16 GlyphStr_MeasureLineWidth(const u16 *start, const u16 *end);
extern u16 Menu_ClampAddU16(u16 cur, u16 max, u16 delta);
extern void Item_DrawIcon(s32 itemId, s32 x, s32 y);
extern void Menu_DrawIconSprite(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags);
extern void Menu_DrawNumber(s32 val, u16 x, u32 y, u32 digits, u16 zeroPad, u16 zeroChar, u16 pal);
extern void Menu_DrawLabel16(const void *src, u16 x, u16 y);
extern void Menu_DrawSubBg2WindowGrid(u32 x, u32 y, u32 cols, u32 rows, u32 visRows, s32 topStyle);
extern void MenuText_QueueRangeSub(const u16 *start, const u16 *end, u16 x, u16 y, u16 color, u16 align);
extern void MenuText_QueueFormattedSub(const u16 *str, const u16 *end, s16 x, s16 y, u16 color, u16 align);
extern void MenuAnim_UpdatePartySprites(void);
extern Vec2s *MenuPartySprite_GetPtr(s32 idx);
extern void Vec2s_FixedToScreen(const Vec2s *src, Vec2s *dst);
extern s32 ShopCart_GetItemQty(u32 itemId);
extern u16 ShopCart_GetTotalQty(void);
extern s32 ShopCart_CanAddToCart(s32 itemId, s32 qty, s32 isBuy);
extern BOOL AmigoMsg_CanInsertNewline(void);
extern void PartyOrder_GetSlotScreenPos(u16 slot, Vec2s *outPos);
extern void Menu_DrawListPageIndicator(u16 count, u16 scrollOffset, s32 x, s32 y, s32 mode);
extern void Menu_DrawIconSpritePrio2(s32 spriteId, s32 x, s32 y);
extern void Menu_DrawPackSprite630(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags);
extern void Menu_DrawPackSprite62C(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags);
extern void Menu_DrawShopMoneyAndCartTotal(void);
extern void Menu_DrawMainCharStatsHeader(u16 slot);
extern void MenuText_SetLastBgEntryFlagsSub(s32 a0, s32 a1);

void Menu_DrawAmigoCommentEditor(MenuStateDesc *desc);
void Encyclopedia_DrawCharsScreen(MenuStateDesc *desc);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Encyclopedia_DrawOrbsOrItemsScreen(MenuStateDesc *desc) {
    s32 sel = desc->unk_04;

    if (sel != -1) {
        const MenuPoint16 *pos = &data_ov001_021c554c[sel];

        switch (sel) {
        case 0:
            Menu_DrawPackSprite62C(0x14, 0, pos->x, pos->y, 0);
            break;
        case 1:
            Menu_DrawPackSprite62C(0x15, 0, pos->x, pos->y, 0);
            break;
        case 4:
            Menu_DrawIconSprite(0x50, 0, pos->x, pos->y, 0);
            break;
        case 2:
            Menu_DrawIconSprite(0x4E, 0, pos->x, pos->y, 0);
            break;
        case 3:
            Menu_DrawIconSprite(0x4F, 0, pos->x, pos->y, 0);
            break;
        case 5:
            Menu_DrawIconSprite(0x51, 0, pos->x, pos->y, 0);
            break;
        case 6:
            Menu_DrawIconSprite(0x53, 0, data_ov001_021e9b58.x, data_ov001_021e9b58.y, 0);
            break;
        case 7:
            break;
        case 8:
            Menu_DrawIconSprite(1, 0, pos->x, pos->y, 0);
            break;
        }
    }

    if (data_ov001_021ed158.flagsA24.detailOpen == 0) {
        u16 visCount;
        BestiaryEntry *entry;
        u16 i;

        if (data_ov001_02233258.flags24.bit3 == 0) {
            Menu_DrawPackSprite62C(0x14, 0, data_ov001_021c554c[0].x, data_ov001_021c554c[0].y, 0);
            if (desc->unk_04 >= 9) {
                Menu_DrawIconSpritePrio2(
                    0x2D, 8, (s16)((desc->unk_04 - 9) * data_ov001_02209758.lineHeight + 0x28));
            } else {
                u16 top = desc->scrollOffset;
                u16 idx = data_ov001_021eda58.index;

                if (idx >= top && (s32)idx < (s32)(top + 8)) {
                    Menu_DrawIconSpritePrio2(
                        0x2D, 8, (s16)((idx - top) * data_ov001_02209758.lineHeight + 0x28));
                }
            }
        }

        visCount = Menu_ClampAddU16(desc->scrollOffset, desc->unk_02, 8);
        entry = &data_ov001_021e9930[desc->scrollOffset];
        for (i = 0; i < visCount; i++, entry++) {
            Menu_DrawNumber(entry->displayNum, 0x10,
                            (u16)(i * data_ov001_02209758.lineHeight + 0x28), 3, 2, 0xC0, 0);
        }

        if (data_ov001_021e9c58.flags.bit0 != 0) {
            Menu_DrawIconSprite(0x52, 0, data_ov001_021e9b58.x, data_ov001_021e9b58.y, 0);
        }
    } else {
        if (data_ov001_02233258.flags24.bit3 == 0) {
            Menu_DrawPackSprite62C(0x15, 0, data_ov001_021c5550[0].x, data_ov001_021c5550[0].y, 0);
        }
    }

    Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
    data_ov001_021dc158.bgHofs[1] = 0;
    data_ov001_021dc158.bgVofs[1] = 0xFFFE;
}

void Encyclopedia_DrawSpellsOrSkillsScreen(MenuStateDesc *desc) {
    s32 sel = desc->unk_04;

    if (sel != -1) {
        const MenuPoint16 *pos = &data_ov001_021c554c[sel];

        switch (sel) {
        case 0:
            Menu_DrawPackSprite62C(0x14, 0, pos->x, pos->y, 0);
            break;
        case 1:
            Menu_DrawPackSprite62C(0x15, 0, pos->x, pos->y, 0);
            break;
        case 4:
            Menu_DrawIconSprite(0x50, 0, pos->x, pos->y, 0);
            break;
        case 2:
            Menu_DrawIconSprite(0x4E, 0, pos->x, pos->y, 0);
            break;
        case 3:
            Menu_DrawIconSprite(0x4F, 0, pos->x, pos->y, 0);
            break;
        case 5:
            Menu_DrawIconSprite(0x51, 0, pos->x, pos->y, 0);
            break;
        case 6:
            Menu_DrawIconSprite(0x53, 0, data_ov001_021e9b58.x, data_ov001_021e9b58.y, 0);
            break;
        case 7:
            break;
        case 8:
            Menu_DrawIconSprite(1, 0, pos->x, pos->y, 0);
            break;
        }
    }

    if (data_ov001_021ed158.flagsA24.detailOpen == 0) {
        u16 visCount;
        BestiaryEntry *entry;
        u16 i;

        if (data_ov001_02233258.flags24.bit3 == 0) {
            Menu_DrawPackSprite62C(0x14, 0, data_ov001_021c554c[0].x, data_ov001_021c554c[0].y, 0);
            if (desc->unk_04 >= 9) {
                Menu_DrawIconSpritePrio2(
                    0x2D, 8, (s16)((desc->unk_04 - 9) * data_ov001_02209758.lineHeight + 0x28));
            } else {
                u16 top = desc->scrollOffset;
                u16 idx = data_ov001_021eda58.index;

                if (idx >= top && (s32)idx < (s32)(top + 8)) {
                    Menu_DrawIconSpritePrio2(
                        0x2D, 8, (s16)((idx - top) * data_ov001_02209758.lineHeight + 0x28));
                }
            }
        }

        visCount = Menu_ClampAddU16(desc->scrollOffset, desc->unk_02, 8);
        entry = &data_ov001_021e99f8[desc->scrollOffset];
        for (i = 0; i < visCount; i++, entry++) {
            Menu_DrawNumber(entry->displayNum, 0x10,
                            (u16)(i * data_ov001_02209758.lineHeight + 0x28), 3, 2, 0xC0, 0);
        }

        if (data_ov001_021e9c58.flags.bit0 != 0) {
            Menu_DrawIconSprite(0x52, 0, data_ov001_021e9b58.x, data_ov001_021e9b58.y, 0);
        }
    } else {
        if (data_ov001_02233258.flags24.bit3 == 0) {
            Menu_DrawPackSprite62C(0x15, 0, data_ov001_021c5550[0].x, data_ov001_021c5550[0].y, 0);
        }
    }

    Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
    data_ov001_021dc158.bgHofs[1] = 0;
    data_ov001_021dc158.bgVofs[1] = 0xFFFE;
}

void Encyclopedia_DrawCharsScreen(MenuStateDesc *desc) {
    if (data_ov001_021ed158.flags2A4.bit0 != 0 &&
        data_ov001_021ed158.flagsA24.detailOpen == 0 &&
        data_ov001_021ed358.unk_98 == 6) {
        data_ov001_021dc158.dispCnt &= ~0x200;
        return;
    }

    if (data_ov001_021ed158.flags2A4.bit0 == 0) {
        s32 sel = desc->unk_04;

        if (sel != -1) {
            const MenuPoint16 *pos = &data_ov001_021c554c[sel];

            switch (sel) {
            case 0:
                Menu_DrawPackSprite62C(0x14, 0, pos->x, pos->y, 0);
                break;
            case 1:
                Menu_DrawPackSprite62C(0x15, 0, pos->x, pos->y, 0);
                break;
            case 4:
                Menu_DrawIconSprite(0x50, 0, pos->x, pos->y, 0);
                break;
            case 2:
                Menu_DrawIconSprite(0x4E, 0, pos->x, pos->y, 0);
                break;
            case 3:
                Menu_DrawIconSprite(0x4F, 0, pos->x, pos->y, 0);
                break;
            case 5:
                Menu_DrawIconSprite(0x51, 0, pos->x, pos->y, 0);
                break;
            case 6:
                Menu_DrawIconSprite(0x53, 0, data_ov001_021e9b58.x, data_ov001_021e9b58.y, 0);
                break;
            case 7:
                if (data_ov001_021eda58.index == 0) {
                    Menu_DrawPackSprite62C(0x17, 0, pos->x, pos->y, 0);
                } else {
                    Menu_DrawPackSprite62C(0x16, 0, pos->x, pos->y, 0);
                }
                break;
            case 8:
                Menu_DrawIconSprite(1, 0, pos->x, pos->y, 0);
                break;
            }
        }
    }

    if (data_ov001_021ed158.flagsA24.detailOpen == 0) {
        u16 visCount;
        BestiaryEntry *entry;
        u16 i;

        if (data_ov001_02233258.flags24.bit3 == 0) {
            Menu_DrawPackSprite62C(0x14, 0, data_ov001_021c554c[0].x, data_ov001_021c554c[0].y, 0);
            if (desc->unk_04 >= 9) {
                Menu_DrawIconSpritePrio2(
                    0x2D, 8, (s16)((desc->unk_04 - 9) * data_ov001_02209758.lineHeight + 0x28));
            } else {
                u16 top = desc->scrollOffset;
                u16 idx = data_ov001_021eda58.index;

                if (idx >= top && (s32)idx < (s32)(top + 8)) {
                    Menu_DrawIconSpritePrio2(
                        0x2D, 8, (s16)((idx - top) * data_ov001_02209758.lineHeight + 0x28));
                }
            }
        }

        visCount = Menu_ClampAddU16(desc->scrollOffset, desc->unk_02, 8);
        entry = &data_ov001_021e9ac0[desc->scrollOffset];
        for (i = 0; i < visCount; i++, entry++) {
            Menu_DrawNumber(entry->displayNum, 0x10,
                            (u16)(i * data_ov001_02209758.lineHeight + 0x28), 3, 2, 0xC0, 0);
            if (data_ov001_021ea620[entry->enemyId].bits.bit3 == 0) {
                Menu_DrawLabel16(data_ov001_021c5830, 0xA4,
                                 (u16)(i * data_ov001_02209758.lineHeight + 0x28));
            } else {
                Menu_DrawLabel16(data_ov001_021c5840, 0xA4,
                                 (u16)(i * data_ov001_02209758.lineHeight + 0x28));
            }
        }

        if (data_ov001_021e9c58.flags.bit0 != 0) {
            Menu_DrawIconSprite(0x52, 0, data_ov001_021e9b58.x, data_ov001_021e9b58.y, 0);
        }
    } else {
        BestiaryEntry *listEntry;
        EncyclopediaCharEntry *charInfo;

        if (data_ov001_02233258.flags24.bit3 == 0) {
            Menu_DrawPackSprite62C(0x15, 0, data_ov001_021c5550[0].x, data_ov001_021c5550[0].y, 0);
        }

        data_ov001_02209758.flags |= 0x20;
        listEntry = &data_ov001_021e9ac0[data_ov001_021eda58.index];
        charInfo = &data_ov001_021ea620[listEntry->enemyId];

        if (listEntry->enemyId == 0) {
            switch (g_GameState.flags.bits.language) {
            case 2:
            case 3: {
                const u16 *s0 = MenuMsg_GetStringPtr(0x24);
                const u16 *s1 = MenuMsg_GetStringPtr(0x25);
                s16 w;

                MenuText_QueueRangeSub(s0, s1, 0x10, 0x24, 0xD, 1);
                w = GlyphStr_MeasureLineWidth(s0, s1);
                MenuText_QueueRangeSub(charInfo->name, charInfo->name + 8, (u16)(w + 0x10), 0x24,
                                       0xD, 1);
                break;
            }
            case 1:
            case 4: {
                s16 w;
                const u16 *s0;
                const u16 *s1;

                MenuText_QueueRangeSub(charInfo->name, charInfo->name + 8, 0x10, 0x24, 0xD, 1);
                GlyphStr_MeasureLineWidth(charInfo->name, charInfo->name + 8);
                w = GlyphStr_MeasureLineWidth(charInfo->name, charInfo->name + 8);
                s0 = MenuMsg_GetStringPtr(0x24);
                s1 = MenuMsg_GetStringPtr(0x25);
                MenuText_QueueRangeSub(s0, s1, (u16)(w + 0x14), 0x24, 0xD, 1);
                break;
            }
            default: {
                s16 w;
                const u16 *s0;
                const u16 *s1;

                MenuText_QueueRangeSub(charInfo->name, charInfo->name + 8, 0x10, 0x24, 0xD, 1);
                w = GlyphStr_MeasureLineWidth(charInfo->name, charInfo->name + 8);
                s0 = MenuMsg_GetStringPtr(0x24);
                s1 = MenuMsg_GetStringPtr(0x25);
                MenuText_QueueRangeSub(s0, s1, (u16)(w + 0x10), 0x24, 0xD, 1);
                break;
            }
            }
        } else {
            const u16 *s0 = MenuMsg_GetStringPtr(0x25);
            const u16 *s1 = MenuMsg_GetStringPtr(0x26);
            s16 w;

            MenuText_QueueRangeSub(s0, s1, 0x10, 0x24, 0xD, 1);
            w = GlyphStr_MeasureLineWidth(s0, s1);
            MenuText_QueueRangeSub(charInfo->name, charInfo->name + 8, (u16)(w + 0x10), 0x24, 0xD,
                                   1);
        }

        if (data_0218e0c8.unk_00 != 0 || data_ov001_02233258.flags24.bit3 == 0) {
            if (data_ov001_021ed458.endMarker != 0xFFFF) {
                MenuText_QueueRangeSub(data_ov001_021ed4e0, data_ov001_021edb20, 0x38, 0x54, 0xD,
                                       1);
                MenuText_SetLastBgEntryFlagsSub(0, 1);
            }
        }

        if (data_ov001_021ed158.flags2A4.bit0 == 0 && listEntry->enemyId != 0) {
            const u16 *s0 = MenuMsg_GetStringPtr(0x26);
            const u16 *s1 = MenuMsg_GetStringPtr(0x27);
            s16 w = GlyphStr_MeasureLineWidth(s0, s1);
            const u16 *p0;
            const u16 *p1;

            MenuText_QueueRangeSub(s0, s1, 0x20, 0x44, 0xD, 1);
            MenuText_SetLastBgEntryFlagsSub(0, 1);

            p0 = NameTable_GetStringPtr(0, (u16)charInfo->bits.unk_04);
            p1 = NameTable_GetStringPtr(0, (u16)(charInfo->bits.unk_04 + 1));
            MenuText_QueueRangeSub(p0, p1, (u16)(w + 0x24), 0x44, 0xD, 1);
            MenuText_SetLastBgEntryFlagsSub(0, 1);

            data_ov001_021edb58.unk_28 = (u16)charInfo->bits.unk_0E;
            s0 = MenuMsg_GetStringPtr(0x28);
            s1 = MenuMsg_GetStringPtr(0x29);
            MenuText_QueueFormattedSub(s0, s1, 0x18, 0x84, 0xD, 1);
            MenuText_SetLastBgEntryFlagsSub(0, 1);
            data_ov001_021edb58.unk_28 = 0;

            switch (g_GameState.flags.bits.language) {
            case 1:
            case 2:
            case 3:
            case 4: {
                u16 hour = (u16)charInfo->date.hour;

                if (hour < 10) {
                    Menu_DrawNumber(hour, 0x68, 0x80, 1, 2, 0xC0, 0);
                } else {
                    Menu_DrawNumber(hour, 0x60, 0x80, 2, 2, 0xC0, 0);
                }
                Menu_DrawLabel16(data_ov001_021c57d0, 0x70, 0x80);
                Menu_DrawNumber(charInfo->date.minute, 0x78, 0x80, 2, 2, 0xC0, 0);
                Menu_DrawNumber(charInfo->date.day, 0x98, 0x80, 2, 2, 0xC0, 0);
                Menu_DrawLabel16(data_ov001_021c57a0, 0xA8, 0x80);
                Menu_DrawNumber(charInfo->date.month, 0xB0, 0x80, 2, 2, 0xC0, 0);
                Menu_DrawLabel16(data_ov001_021c57a0, 0xC0, 0x80);
                Menu_DrawNumber(0x14, 0xC8, 0x80, 2, 2, 0xC0, 0);
                Menu_DrawNumber(charInfo->date.year, 0xD8, 0x80, 2, 2, 0xC0, 0);
                break;
            }
            default: {
                u16 hour = (u16)charInfo->date.hour;

                if (hour >= 12) {
                    hour -= 12;
                }
                if (hour < 10) {
                    Menu_DrawNumber(hour, 0x60, 0x80, 1, 2, 0xC0, 0);
                } else {
                    Menu_DrawNumber(hour, 0x58, 0x80, 2, 2, 0xC0, 0);
                }
                Menu_DrawLabel16(data_ov001_021c57d0, 0x68, 0x80);
                Menu_DrawNumber(charInfo->date.minute, 0x70, 0x80, 2, 2, 0xC0, 0);
                if (charInfo->date.hour >= 12) {
                    Menu_DrawLabel16(data_ov001_021c5930, 0x80, 0x80);
                } else {
                    Menu_DrawLabel16(data_ov001_021c5920, 0x80, 0x80);
                }
                Menu_DrawNumber(charInfo->date.month, 0x98, 0x80, 2, 2, 0xC0, 0);
                Menu_DrawLabel16(data_ov001_021c57a0, 0xA8, 0x80);
                Menu_DrawNumber(charInfo->date.day, 0xB0, 0x80, 2, 2, 0xC0, 0);
                Menu_DrawLabel16(data_ov001_021c57a0, 0xC0, 0x80);
                Menu_DrawNumber(0x14, 0xC8, 0x80, 2, 2, 0xC0, 0);
                Menu_DrawNumber(charInfo->date.year, 0xD8, 0x80, 2, 2, 0xC0, 0);
                break;
            }
            }
        }

        if (charInfo->unk_0A != 0) {
            const u16 *s0 = NameTable_GetStringPtr(8, charInfo->unk_0A);
            const u16 *s1 = NameTable_GetStringPtr(8, (u16)(charInfo->unk_0A + 1));

            MenuText_QueueRangeSub(s0, s1, 0x1A, 0xAA, 0xD, 1);
        }
    }

    if (data_ov001_02233258.flags24.bit2 == 0 && data_ov001_021ed158.flags2A4.bit0 == 0) {
        Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
    }
    data_ov001_021dc158.bgHofs[1] = 0;
    data_ov001_021dc158.bgVofs[1] = 0xFFFE;
}

void Menu_DrawAmigoCommentEditor(MenuStateDesc *desc) {
    s32 sel = desc->unk_04;
    const MenuPoint16 *pos;
    u16 i;

    if (sel != -1 && sel < 0xE) {
        const MenuPoint16 *btn = &data_ov001_021c55cc[sel];

        switch (sel) {
        case 0:
        case 1:
        case 2:
            Menu_DrawPackSprite630((u16)(sel + 0xC), 0, (s16)(btn->x - 4), btn->y, 0);
            break;
        case 3:
        case 4:
        case 5:
            Menu_DrawPackSprite630((u16)(sel + 0xC), 0, btn->x, btn->y, 0);
            break;
        }
    }

    if (desc->unk_04 == -1 || desc->unk_04 > 2) {
        u16 page = data_ov001_021e9d58.flags3C.unk_06;
        const MenuPoint16 *tab = &data_ov001_021c55cc[page];

        Menu_DrawPackSprite630((u16)(page + 0xC), 0, (s16)(tab->x - 4), tab->y, 0);
    }

    if (data_ov001_021e9d58.unk_3A >= 0 && data_ov001_021e9d58.unk_3A <= 0x59) {
        s16 x = (s16)(HW_DivMod(data_ov001_021e9d58.unk_3A, 0xF) * 0x10 + 0xB);
        s16 y = (s16)(HW_Div(data_ov001_021e9d58.unk_3A, 0xF) * 0x10 + 0x2A);

        Menu_DrawPackSprite630(0xB, 0, (s16)(x - 1), y, 0);
    }

    if (AmigoMsg_CanInsertNewline() == 0) {
        Menu_DrawPackSprite630(0x13, 0, 0xE8, 0x80, 0);
    }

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

    i = 0;
    do {
        if (data_ov001_021d3158.unk_1AA04[i] == -1) {
            return;
        }
        if ((s32)data_ov001_021ea158.bits4C8.icon == data_ov001_021d3158.unk_1AA04[i]) {
            Menu_DrawPackSprite630(0xA, 0, (s16)(pos->x - 8), (s16)(pos->y - 8), 0);
        }
        Menu_DrawPackSprite630((u16)(data_ov001_021d3158.unk_1AA04[i] + 2), 0, pos->x, pos->y, 1);
        i++;
        pos++;
    } while (i < 8);
}

void Menu_DrawFormationPartyScreen(MenuStateDesc *desc) {
    s32 sel = desc->unk_04;

    if (sel != -1 && sel == 1) {
        const MenuPoint16 *pos = &data_ov001_021c52f8[sel];

        Menu_DrawIconSprite(1, 0, pos->x, pos->y, 0);
    }

    MenuAnim_UpdatePartySprites();

    if (data_ov001_021eda58.unk_D8 != -1) {
        Vec2s pt;
        u16 spriteIdx;

        PartyOrder_GetSlotScreenPos((u16)data_ov001_021eda58.unk_D8, &pt);
        spriteIdx = data_ov001_021e59e0[data_ov001_021eda58.unk_D8];
        if (spriteIdx != 0xFF) {
            Vec2s *spr = MenuPartySprite_GetPtr(spriteIdx);

            Vec2s_FixedToScreen(spr, &pt);
            if (data_ov001_021ed158.flagsA24.bit12 != 0) {
                Menu_DrawIconSprite(0x5A, (u16)data_0218e0c8.unk_14, (s16)(pt.x - 0x10),
                                    (s16)(pt.y - 0x1C), 0);
            }
            if (data_ov001_021ed158.flagsA24.bit13 != 0) {
                Menu_DrawIconSprite(0x5B, (u16)data_0218e0c8.unk_14, pt.x, pt.y, 0);
            }
        }
        if (data_ov001_021ed158.flagsA24.bit10 == 0) {
            Menu_DrawMainCharStatsHeader((u16)data_ov001_021eda58.unk_D8);
        }
    }

    if (data_ov001_02233258.flags24.bit0 == 0 && data_ov001_02233258.flags24.bit1 == 0 &&
        data_ov001_021ed158.flagsA24.bit10 != 0) {
        const u16 *s0 = MenuMsg_GetStringPtr(0x2B);
        const u16 *s1 = MenuMsg_GetStringPtr(0x2C);

        MenuText_QueueRangeSub(s0, s1, 0x16, 0x10, 0xD, 1);
    }

    Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
}

void Encyclopedia_DrawCharsScreenThunk(MenuStateDesc *desc) {
    Encyclopedia_DrawCharsScreen(desc);
}

void Menu_DrawAmigoCommentEditorThunk(MenuStateDesc *desc) {
    Menu_DrawAmigoCommentEditor(desc);
}

void Menu_DrawShopRootScreen(MenuStateDesc *desc) {
    s32 sel = desc->unk_04;

    if (sel != -1) {
        const MenuPoint16 *pos = &data_ov001_021c530c[sel];

        if (sel < 3) {
            Menu_DrawIconSprite((u16)(sel + 0x29), 0, pos->x, pos->y, 0);
        }
    }
    Menu_DrawShopMoneyAndCartTotal();
}

void Menu_DrawShopBuyListScreen(MenuStateDesc *desc) {
    s32 sel;
    u16 visCount;
    ShopBuyListEntry *entry;
    u16 i;

    data_ov001_02209758.flags |= 0x20;
    if (data_ov001_021eda58.unk_D4 != -1 && ShopCart_GetTotalQty() != 0) {
        const u16 *s0 = MenuMsg_GetStringPtr(0x2E);
        const u16 *s1 = MenuMsg_GetStringPtr(0x2F);

        MenuText_QueueRangeSub(s0, s1, 0x10, 0xA, 0xD, 1);
    } else {
        Menu_DrawIconSprite(0x3F, 0, 0x10, 8, 0);
    }

    sel = desc->unk_04;
    if (sel != -1) {
        const MenuPoint16 *pos = &data_ov001_021c5398[sel];

        switch (sel) {
        case 0:
            Menu_DrawIconSprite(0x2C, 0, pos->x, pos->y, 0);
            /* fall through */
        case 1:
            if (data_ov001_021eda58.unk_D4 == -1 && ShopCart_GetTotalQty() == 0) {
                Menu_DrawIconSprite(0x34, 0, 8, pos->y, 0);
            } else {
                Menu_DrawIconSprite(0x2D, 0, pos->x, pos->y, 0);
            }
            break;
        case 2:
            Menu_DrawIconSprite(0x26, 0, pos->x, pos->y, 0);
            break;
        case 3:
            Menu_DrawIconSprite(0x28, 0, pos->x, pos->y, 0);
            break;
        }
    }

    if (data_ov001_021eda58.unk_D4 != -1) {
        u16 itemId;
        s32 cartQty;
        const u16 *s0;
        const u16 *s1;

        Menu_DrawIconSpritePrio2(
            0x23, 0x18, (s16)(data_ov001_021eda58.unk_D4 * data_ov001_02209758.lineHeight + 0x32));
        itemId = (u16)data_ov001_021e9da8[desc->scrollOffset + data_ov001_021eda58.unk_D4].itemId;
        cartQty = ShopCart_GetItemQty(itemId);
        if (ShopCart_CanAddToCart(itemId, 1, 1) != 0) {
            u16 spriteId = (u16)(desc->unk_04 == 4 ? 0x36 : 0x35);

            Menu_DrawIconSprite(
                spriteId, (u16)data_0218e0c8.unk_14, 0xE0,
                (s16)(data_ov001_021eda58.unk_D4 * data_ov001_02209758.lineHeight + 0x22), 0);
        }
        if (cartQty != 0) {
            u16 spriteId = (u16)(desc->unk_04 == 5 ? 0x38 : 0x37);

            Menu_DrawIconSprite(
                spriteId, (u16)data_0218e0c8.unk_14, 0xE0,
                (s16)(data_ov001_021eda58.unk_D4 * data_ov001_02209758.lineHeight + 0x42), 0);
        }
        if (ShopCart_GetTotalQty() != 0) {
            Menu_DrawIconSprite(0x3A, 0, 8, 0x18, 0);
        }
        Menu_DrawIconSprite(0x3B, 0, 0x50, 0x18, 0);

        s0 = NameTable_GetStringPtr(0xE, itemId);
        s1 = NameTable_GetStringPtr(0xE, (u16)(itemId + 1));
        MenuText_QueueFormattedSub(s0, s1, 0xC, 0x9C, 0xD, 1);
    } else if (desc->unk_04 >= 6) {
        u16 itemId;
        const u16 *s0;
        const u16 *s1;

        Menu_DrawIconSpritePrio2(
            0x23, 0x18, (s16)((desc->unk_04 - 6) * data_ov001_02209758.lineHeight + 0x32));
        itemId = (u16)data_ov001_021e9da8[desc->scrollOffset + (desc->unk_04 - 6)].itemId;
        if (ShopCart_CanAddToCart(itemId, 1, 1) != 0) {
            if (ShopCart_GetTotalQty() != 0) {
                Menu_DrawIconSprite(0x3A, 0, 8, 0x18, 0);
            }
            Menu_DrawIconSprite(0x3B, 0, 0x50, 0x18, 0);
        } else {
            Menu_DrawIconSprite(0x33, 0, 8, 0x18, 0);
        }

        s0 = NameTable_GetStringPtr(0xE, itemId);
        s1 = NameTable_GetStringPtr(0xE, (u16)(itemId + 1));
        MenuText_QueueFormattedSub(s0, s1, 0xC, 0x9C, 0xD, 1);
    } else {
        if (ShopCart_GetTotalQty() == 0) {
            Menu_DrawIconSprite(0x33, 0, 8, 0x18, 0);
        } else {
            Menu_DrawIconSprite(0x3A, 0, 8, 0x18, 0);
            Menu_DrawIconSprite(0x3B, 0, 0x50, 0x18, 0);
        }
    }

    visCount = Menu_ClampAddU16(desc->scrollOffset, desc->unk_02, 5);
    entry = &data_ov001_021e9da8[desc->scrollOffset];
    Menu_DrawSubBg2WindowGrid(8, 0x30, 0xE, 5, visCount, 1);

    for (i = 0; i < visCount; i++, entry++) {
        s32 cartQty;

        Item_DrawIcon(entry->itemId, 8, (s16)(i * data_ov001_02209758.lineHeight + 0x32));
        Menu_DrawNumber(data_0204a300[entry->itemId].buyPrice, 0x88,
                        (u16)(i * data_ov001_02209758.lineHeight + 0x30), 6, 1, 0xC0, 0);
        Menu_DrawLabel16(data_ov001_021c5790, 0xB8,
                         (u16)(i * data_ov001_02209758.lineHeight + 0x30));
        Menu_DrawNumber(entry->qty, 0xC8, (u16)(i * data_ov001_02209758.lineHeight + 0x30), 2, 1,
                        0xC0, 0);
        cartQty = ShopCart_GetItemQty(entry->itemId);
        if (cartQty != 0) {
            Menu_DrawNumber(cartQty, 0xE0, (u16)(i * data_ov001_02209758.lineHeight + 0x30), 2, 1,
                            0xC0, 0);
        } else if (data_ov001_021eda58.unk_D4 == i) {
            Menu_DrawNumber(0, 0xE0, (u16)(i * data_ov001_02209758.lineHeight + 0x30), 2, 1, 0xC0,
                            0);
        }
    }

    Menu_DrawShopMoneyAndCartTotal();
    Menu_DrawListPageIndicator(data_ov001_021edb58.shopCount, desc->scrollOffset, 0, 0, 1);
    data_ov001_021dc158.bgHofs[0] = 0;
    data_ov001_021dc158.bgVofs[0] = 0;
    data_ov001_021dc158.bgHofs[1] = 0;
    data_ov001_021dc158.bgVofs[1] = 0xFFFC;
}

#include "enemy.h"
#include "game_state.h"
#include "menu.h"

typedef struct MenuWidgetLaunchCtx {
    u8 unk_00[0x14];
    u32 unk_14; /* +0x14 */
} MenuWidgetLaunchCtx;

typedef struct MenuWidgetCtrlFlags {
    u8 unk_00[0x14];
    u16 unk_14; /* +0x14 */
} MenuWidgetCtrlFlags;

typedef struct EncyclopediaCharEntry {
    u32 raw;
    u8 unk_04[0x08];
    u16 unk_0C[8]; /* +0x0C..+0x1C */
    u8 unk_1C[0x58];
} EncyclopediaCharEntry;

typedef struct MenuNameInputState {
    u8 unk_00[0x34];
    u16 unk_34[0x29]; /* +0x34 */
} MenuNameInputState;

typedef struct MenuNameFmtArgs {
    u8 unk_00[0x28];
    u16 unk_28; /* +0x28 */
} MenuNameFmtArgs;

typedef struct MenuTextPos {
    s16 x;
    s16 y;
} MenuTextPos;

extern MenuWidgetLaunchCtx data_0218e0c8;
extern MenuState data_ov001_021eda58;
extern MenuWidgetCtrlFlags data_ov001_02225458;
extern BestiaryEntry data_ov001_021e9ac0[];
extern EncyclopediaCharEntry data_ov001_021ea620[];
extern MenuNameInputState data_ov001_021e9c58;
extern MenuSubBgField3C data_ov001_021e9d58;
extern MenuNameFmtArgs data_ov001_021edb58;

extern void Menu_DrawSubPackSprite630(s32 spriteId, u16 frame, s16 x, s16 y, u16 prio);
extern void Menu_DrawSubCategoryIcons(void);
extern void Menu_DrawSubPromptAndHeader(s32 slot, s32 spriteId);
extern void GlyphStr_MeasureEndPos(const u16 *start, const u16 *end, const MenuTextPos *startPos,
                                MenuTextPos *endPos);
extern s16 GlyphStr_MeasureLineWidth(const u16 *start, const u16 *end);
extern u16 GlyphStr_CountChars(const u16 *start, const u16 *end);
extern void MenuText_SetLastBgEntryFlagsMain(u16 a, u32 b);
extern void MenuText_QueueFormattedMain(const u16 *start, const u16 *end, u16 x, u16 y, u16 color, u16 align);
extern void MenuText_QueueRangeMain(const u16 *start, const u16 *end, u16 x, u16 y, u16 color,
                                    u16 align);
extern BOOL AmigoMsg_CanInsertNewline(void);
extern const u16 *MenuMsg_GetStringPtr(s32 index);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_DrawState0F_Prompt(void) {
    Menu_DrawSubPromptAndHeader(2, 0x30);
}

void Menu_DrawState10_Prompt(void) {
    Menu_DrawSubPromptAndHeader(3, 0x31);
}

void Menu_DrawState11_SubSprites(void) {
    Menu_DrawSubCategoryIcons();
}

void Menu_DrawState12_SubSprites(void) {
    Menu_DrawSubCategoryIcons();
}

void Menu_DrawState13_SubSprites(void) {
    Menu_DrawSubCategoryIcons();
}

void Menu_DrawState14_SubSprites(void) {
    Menu_DrawSubCategoryIcons();
}

void Menu_DrawNameInput(void) {
    MenuTextPos startPos;
    MenuTextPos endPos;
    EncyclopediaCharEntry *entry;
    const u16 *s0;
    const u16 *s1;
    s16 width;
    u16 rem;

    entry = &data_ov001_021ea620[data_ov001_021e9ac0[data_ov001_021eda58.unk_FE].enemyId];
    data_ov001_02225458.unk_14 |= 0x20;

    switch (g_GameState.flags.bits.language) {
    case 2:
    case 3:
        s0 = MenuMsg_GetStringPtr(0x24);
        s1 = MenuMsg_GetStringPtr(0x25);
        MenuText_QueueRangeMain(s0, s1, 0x10, 0x24, 0xD, 1);
        width = GlyphStr_MeasureLineWidth(s0, s1);
        MenuText_QueueRangeMain(entry->unk_0C, entry->unk_0C + 8, (u16)(width + 0x10), 0x24, 0xD, 1);
        break;
    case 1:
    case 4:
        s0 = entry->unk_0C;
        s1 = entry->unk_0C + 8;
        MenuText_QueueRangeMain(s0, s1, 0x10, 0x24, 0xD, 1);
        width = GlyphStr_MeasureLineWidth(s0, s1);
        s0 = MenuMsg_GetStringPtr(0x24);
        s1 = MenuMsg_GetStringPtr(0x25);
        MenuText_QueueRangeMain(s0, s1, (u16)(width + 0x14), 0x24, 0xD, 1);
        break;
    case 0:
    default:
        s0 = entry->unk_0C;
        s1 = entry->unk_0C + 8;
        MenuText_QueueRangeMain(s0, s1, 0x10, 0x24, 0xD, 1);
        width = GlyphStr_MeasureLineWidth(s0, s1);
        s0 = MenuMsg_GetStringPtr(0x24);
        s1 = MenuMsg_GetStringPtr(0x25);
        MenuText_QueueRangeMain(s0, s1, (u16)(width + 0x10), 0x24, 0xD, 1);
        break;
    }

    startPos.x = 0x38;
    startPos.y = 0x52;
    if (data_ov001_021e9c58.unk_34[0] == 0xFFFF) {
        Menu_DrawSubPackSprite630(0x12, (u16)data_0218e0c8.unk_14, (s16)(startPos.x + 2),
                            (s16)(startPos.y + 2), 1);
    } else {
        const u16 *buf = data_ov001_021e9c58.unk_34;
        const u16 *bufEnd = buf + 0x29;

        MenuText_QueueRangeMain(buf, bufEnd, startPos.x, startPos.y, 0xD, 1);
        MenuText_SetLastBgEntryFlagsMain(0, 1);
        GlyphStr_MeasureEndPos(buf, bufEnd, &startPos, &endPos);
        Menu_DrawSubPackSprite630(0x12, (u16)data_0218e0c8.unk_14, (s16)(endPos.x + 2),
                            (s16)(endPos.y + 2), 1);
    }

    if (data_ov001_021eda58.state != 0x15 && data_ov001_021eda58.state != 0x18) {
        return;
    }

    if (data_ov001_021e9d58.flags3C.unk_00 == 0) {
        rem = 0x28;
    } else {
        u16 len = GlyphStr_CountChars(data_ov001_021e9c58.unk_34, data_ov001_021e9c58.unk_34 + 0x29);

        if (AmigoMsg_CanInsertNewline() != 0) {
            rem = (u16)(0x28 - len);
        } else if (len < 0x29) {
            rem = (u16)(0x28 - len);
            if (data_ov001_021e9c58.unk_34[data_ov001_021e9d58.flags3C.unk_00 - 1] == 0xFF01) {
                rem++;
            }
        } else {
            rem = 0;
        }
    }

    data_ov001_021edb58.unk_28 = rem;
    if (data_ov001_021edb58.unk_28 != 0) {
        s0 = MenuMsg_GetStringPtr(0x29);
        s1 = MenuMsg_GetStringPtr(0x2A);
        MenuText_QueueFormattedMain(s0, s1, 0x7E, 0x82, 0xD, 1);
    } else {
        s0 = MenuMsg_GetStringPtr(0x2A);
        s1 = MenuMsg_GetStringPtr(0x2B);
        if (g_GameState.flags.bits.language == 2) {
            MenuText_QueueRangeMain(s0, s1, 0x52, 0x82, 0xD, 1);
        } else {
            MenuText_QueueRangeMain(s0, s1, 0x62, 0x82, 0xD, 1);
        }
    }

    MenuText_SetLastBgEntryFlagsMain(0, 1);
    data_ov001_021edb58.unk_28 = 0;
}

void Menu_DrawState16_Prompt(void) {
    Menu_DrawSubPromptAndHeader(4, 0x32);
}

void Menu_DrawState17_Noop(void) {
}

void Menu_DrawState18_NameInput(void) {
    Menu_DrawNameInput();
}

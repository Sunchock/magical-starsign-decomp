#include "enemy.h"
#include "types.h"

typedef struct BestiaryCursorState {
    u8 unk_00[0xFE];
    u16 index;
} BestiaryCursorState;

typedef struct BestiaryUiFlags {
    u8 unk_00[0x24];
    struct {
        u16 unk_00 : 3;
        u16 bit3   : 1;
        u16 unk_04 : 12;
    } flags24;
    u8 unk_26[0x9FE];
    struct {
        u32 unk_00     : 16;
        u32 detailOpen : 1;
        u32 unk_11     : 15;
    } bits;
} BestiaryUiFlags;

typedef struct BestiaryLayoutState {
    u8 unk_00[0x9A];
    u16 rowHeight;
} BestiaryLayoutState;

typedef struct BestiaryDrawParam {
    u16 unk_00;
    u16 count;
    s16 selectedSlot;
    u16 unk_06;
    u16 scrollOffset;
} BestiaryDrawParam;

typedef struct BestiaryExtraIconPos {
    u8 unk_00[0xFC];
    s16 x;
    s16 y;
} BestiaryExtraIconPos;

typedef struct BestiaryScrollFlag {
    u8 unk_00[0x0C];
    struct {
        u16 bit0   : 1;
        u16 unk_01 : 15;
    } flags;
} BestiaryScrollFlag;

typedef struct BestiaryFooterState {
    u8 unk_00[0x1E];
    u16 unk_1E;
    u8 unk_20[6];
    u16 unk_26;
} BestiaryFooterState;

extern s16 data_ov001_021c554c[];
extern s16 data_ov001_021c5570[];
extern BestiaryExtraIconPos data_ov001_021e9b58;
extern BestiaryUiFlags data_ov001_021ed158;
extern BestiaryLayoutState data_ov001_02233258;
extern BestiaryCursorState data_ov001_021eda58;
extern BestiaryEntry data_ov001_021e946c[];
extern u16 data_ov001_021c7558[];
extern u8 data_ov001_021c5790[];
extern u8 data_ov001_021c5850[];
extern BestiaryScrollFlag data_ov001_021e9c58;
extern BestiaryFooterState data_ov001_021dc158;

extern void Menu_DrawPackSprite62C(s32 spriteId, s32 frame, s32 x, s32 y, s32 flags);
extern void Menu_DrawIconSprite(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags);
extern void Menu_DrawIconSpritePrio2(s32 spriteId, s32 x, s32 y);
extern u16 Menu_ClampAddU16(u16 a, u16 b, u16 limit);
extern void Menu_DrawNumber(s32 val, u16 x, u32 y, u32 digits, u16 zeroPad, u16 zeroChar, u16 pal);
extern void Menu_DrawLabel16(const void *src, s16 x, u16 y);
extern u8 func_0200dcb0(u16 id);
extern const u16 *MenuMsg_GetStringPtr(s32 index);
extern void MenuText_QueueRangeSub(const u16 *start, const u16 *end, s16 x, u16 y, u16 color, u16 align);
extern void Bestiary_FlushEnemyOam(void);
extern const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);

void Bestiary_DrawScreen(BestiaryDrawParam *param) {
    s16 slot = param->selectedSlot;

    if (slot != -1) {
        s16 *pos = &data_ov001_021c554c[slot * 2];

        switch (slot) {
        case 0:
            Menu_DrawPackSprite62C(0x14, 0, pos[0], pos[1], 0);
            break;
        case 1:
            Menu_DrawPackSprite62C(0x15, 0, pos[0], pos[1], 0);
            break;
        case 4:
            Menu_DrawIconSprite(0x50, 0, pos[0], pos[1], 0);
            break;
        case 2:
            Menu_DrawIconSprite(0x4E, 0, pos[0], pos[1], 0);
            break;
        case 3:
            Menu_DrawIconSprite(0x4F, 0, pos[0], pos[1], 0);
            break;
        case 5:
            Menu_DrawIconSprite(0x51, 0, pos[0], pos[1], 0);
            break;
        case 6:
            Menu_DrawIconSprite(0x53, 0, data_ov001_021e9b58.x, data_ov001_021e9b58.y, 0);
            break;
        case 7:
            break;
        case 8:
            Menu_DrawIconSprite(1, 0, pos[0], pos[1], 0);
            break;
        }
    }

    if (data_ov001_021ed158.bits.detailOpen == 0) {
        u16 visCount;
        u16 i;
        BestiaryEntry *entry;

        if (data_ov001_021ed158.flags24.bit3 == 0) {
            Menu_DrawPackSprite62C(0x14, 0, data_ov001_021c554c[0], data_ov001_021c554c[1], 0);
            if (param->selectedSlot >= 9) {
                Menu_DrawIconSpritePrio2(0x2D, 8, (s16)((param->selectedSlot - 9) * data_ov001_02233258.rowHeight + 0x28));
                Menu_DrawIconSprite(0x5D, 0, 8, (s16)((param->selectedSlot - 9) * data_ov001_02233258.rowHeight + 0x28), 0);
            } else {
                u16 top = param->scrollOffset;
                u16 sel = data_ov001_021eda58.index;

                if (sel >= top && sel < top + 8) {
                    Menu_DrawIconSpritePrio2(0x2D, 8, (s16)((sel - top) * data_ov001_02233258.rowHeight + 0x28));
                    Menu_DrawIconSprite(0x5D, 0, 8, (s16)((data_ov001_021eda58.index - param->scrollOffset) * data_ov001_02233258.rowHeight + 0x28), 0);
                }
            }
        }

        visCount = Menu_ClampAddU16(param->scrollOffset, param->count, 8);
        entry = &data_ov001_021e946c[param->scrollOffset];
        for (i = 0; i < visCount; i++) {
            EnemyDataEntry *enemy = &g_EnemyDataTable[entry->enemyId];

            Menu_DrawNumber(entry->displayNum, 0x10, (u16)(i * data_ov001_02233258.rowHeight + 0x28), 3, 2, 0xC0, 0);
            if (entry->state == 3) {
                Menu_DrawPackSprite62C(0x1A, 0, 0x28, (s16)(i * data_ov001_02233258.rowHeight + 0x2C), 0);
            }
            if (entry->state >= 1) {
                u16 elem = (u16)enemy->element;

                if (elem < 7) {
                    Menu_DrawLabel16(&data_ov001_021c5790[data_ov001_021c7558[elem] * 0x10], 0xA4, (u16)(i * data_ov001_02233258.rowHeight + 0x28));
                }
            }
            Menu_DrawLabel16(data_ov001_021c5850, 0xBC, (u16)(i * data_ov001_02233258.rowHeight + 0x28));
            if (func_0200dcb0((u16)entry->enemyId) != 0) {
                Menu_DrawNumber(enemy->level, 0xCC, (u16)(i * data_ov001_02233258.rowHeight + 0x28), 3, 1, 0xC0, 0);
            } else {
                const u16 *s0 = MenuMsg_GetStringPtr(0x22);
                const u16 *s1 = MenuMsg_GetStringPtr(0x23);
                MenuText_QueueRangeSub(s0, s1, 0xCF, (u16)(i * data_ov001_02233258.rowHeight + 0x2A), 0xD, 1);
            }
            entry++;
        }

        if (data_ov001_021e9c58.flags.bit0 != 0) {
            Menu_DrawIconSprite(0x52, 0, data_ov001_021e9b58.x, data_ov001_021e9b58.y, 0);
        }
    } else {
        BestiaryEntry *entry;
        EnemyDataEntry *enemy;
        const u16 *s0;
        const u16 *s1;

        if (data_ov001_021ed158.flags24.bit3 == 0) {
            Menu_DrawPackSprite62C(0x15, 0, data_ov001_021c5570[0], data_ov001_021c5570[1], 0);
        }
        entry = &data_ov001_021e946c[data_ov001_021eda58.index];
        enemy = &g_EnemyDataTable[entry->enemyId];
        if (entry->state >= 1) {
            Bestiary_FlushEnemyOam();
        }
        if (entry->state >= 1) {
            s0 = NameTable_GetStringPtr(3, entry->enemyId);
            s1 = NameTable_GetStringPtr(3, (u16)(entry->enemyId + 1));
        } else {
            s0 = MenuMsg_GetStringPtr(0x21);
            s1 = MenuMsg_GetStringPtr(0x22);
        }
        MenuText_QueueRangeSub(s0, s1, 0x90, 0x2A, 0xD, 1);

        if (entry->state >= 1) {
            u16 elem = (u16)enemy->element;

            if (elem < 7) {
                Menu_DrawLabel16(&data_ov001_021c5790[data_ov001_021c7558[elem] * 0x10], 0x90, 0x38);
            }
        }
        Menu_DrawLabel16(data_ov001_021c5850, 0x60, 0x38);

        if (func_0200dcb0((u16)entry->enemyId) != 0) {
            Menu_DrawNumber(enemy->level, 0x70, 0x38, 3, 1, 0xC0, 0);
        } else {
            s0 = MenuMsg_GetStringPtr(0x22);
            s1 = MenuMsg_GetStringPtr(0x23);
            MenuText_QueueRangeSub(s0, s1, 0x72, 0x38, 0xD, 1);
        }

        if (entry->state >= 1) {
            s0 = NameTable_GetStringPtr(0xC, enemy->habitatId);
            s1 = NameTable_GetStringPtr(0xC, (u16)(enemy->habitatId + 1));
        } else {
            s0 = MenuMsg_GetStringPtr(0x21);
            s1 = MenuMsg_GetStringPtr(0x22);
        }
        MenuText_QueueRangeSub(s0, s1, 0x90, 0x4A, 0xD, 1);

        if (entry->state >= 3) {
            u16 dropId = g_EnemyDataTable[entry->enemyId].dropItemId;

            if (dropId != 0) {
                s0 = NameTable_GetStringPtr(8, dropId);
                s1 = NameTable_GetStringPtr(8, (u16)(dropId + 1));
            } else {
                s0 = MenuMsg_GetStringPtr(0x23);
                s1 = MenuMsg_GetStringPtr(0x24);
            }
        } else {
            s0 = MenuMsg_GetStringPtr(0x21);
            s1 = MenuMsg_GetStringPtr(0x22);
        }
        MenuText_QueueRangeSub(s0, s1, 0x90, 0x5A, 0xD, 1);

        if (func_0200dcb0((u16)entry->enemyId) == 0) {
            s0 = MenuMsg_GetStringPtr(0x20);
            s1 = MenuMsg_GetStringPtr(0x21);
            MenuText_QueueRangeSub(s0, s1, 0x66, 0x88, 0xD, 1);
        }
    }

    Menu_DrawIconSprite(0, 0, 0xE8, 0xA8, 0);
    data_ov001_021dc158.unk_1E = 0;
    data_ov001_021dc158.unk_26 = 0xFFFE;
}

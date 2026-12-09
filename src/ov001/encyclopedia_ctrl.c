#include "enemy.h"
#include "types.h"

typedef struct EncyclopediaNavState {
    u8 unk_00[0xC8];
    u16 mode;
    u16 subMode;
    u8 unk_CC[2];
    s16 unk_CE;
    u8 unk_D0[0x2E];
    u16 index;
} EncyclopediaNavState;

typedef struct EncyclopediaUiFlags {
    u8 unk_00[0xA24];
    union {
        u32 raw;
        struct {
            u32 unk_00     : 16;
            u32 detailOpen : 1;
            u32 unk_11     : 15;
        } bits;
    } flags;
} EncyclopediaUiFlags;

typedef struct EncyclopediaMenuFlags {
    u8 unk_00[0x128];
    u32 flags;
} EncyclopediaMenuFlags;

typedef struct EncyclopediaCharEntry {
    u32 raw;
    u8 unk_04[0x70];
} EncyclopediaCharEntry;

typedef struct EncyclopediaView3A {
    u8 unk_00[0x3A];
    u16 unk_3A;
} EncyclopediaView3A;

typedef struct EncyclopediaFlagA8 {
    u8 unk_00[0xA8];
    u16 flags;
} EncyclopediaFlagA8;

typedef struct EncyclopediaFlagS16A8 {
    u8 unk_00[0xA8];
    s16 flags;
} EncyclopediaFlagS16A8;

typedef struct EncyclopediaCursorA0 {
    u8 unk_00[0xA0];
    u16 index;
} EncyclopediaCursorA0;

typedef struct EncyclopediaActionParam {
    u16 unk_00;
    u16 count;
    s16 action;
    u16 unk_06;
    u16 scrollOffset;
} EncyclopediaActionParam;

typedef void (*EncyclopediaLoadFn)(u16 id, u16 page);

extern EncyclopediaNavState data_ov001_021eda58;
extern BestiaryEntry data_ov001_021e946c[];
extern BestiaryEntry data_ov001_021e9930[];
extern BestiaryEntry data_ov001_021e99f8[];
extern BestiaryEntry data_ov001_021e9ac0[];
extern EncyclopediaUiFlags data_ov001_021ed158;
extern u16 data_ov001_021edb58;
extern EncyclopediaMenuFlags data_ov001_02233158;
extern EncyclopediaCharEntry data_ov001_021ea620[];
extern EncyclopediaView3A data_ov001_02233258;
extern u8 data_ov001_021edb98[];
extern EncyclopediaCursorA0 data_ov001_021ed358;
extern EncyclopediaFlagA8 data_ov001_021dc158;
extern EncyclopediaFlagA8 data_ov001_02209758;
extern EncyclopediaFlagS16A8 data_ov001_021e5a58;
extern u8 data_ov001_021e9c54[];

extern void Bestiary_LoadEnemyDesc(u16 id, u16 page);
extern void Encyclopedia_LoadOrbItemDesc(u16 id, u16 page);
extern void Encyclopedia_LoadSpellSkillDesc(u16 id, u16 page);
extern void Encyclopedia_LoadCharProfileDesc(u16 id, u16 page);
extern void func_020060fc(s32 a, s32 b);
extern void Menu_UpdateMainAltText(void);
extern void Bestiary_SetEnemySprite(u16 id);
extern s32 Menu_SelectPrevOwnedOrbOrSkill(void);
extern s32 Menu_SelectNextOwnedOrbOrSkill(void);
extern void MenuText_ResetSlots(void *p);
extern void Menu_FadeTransitionToState(s32 a, s32 b);
extern void Menu_OpenSubWindow(EncyclopediaActionParam *param, s32 b);
extern void Menu_ApplyMainBgCntPreset(void *p, s32 b);
extern void Menu_SlideOutState(s32 a);
extern void Menu_EnterState10_Encyclopedia(void);
extern void Menu_Scrollbar_UpdateThumbPos(EncyclopediaActionParam *param, void *p);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Encyclopedia_HandleAction(EncyclopediaActionParam *param) {
    BestiaryEntry *table;
    EncyclopediaLoadFn loadFn;
    u16 mode = data_ov001_021eda58.mode;

    switch (mode) {
    case 0x11:
        table = data_ov001_021e946c;
        loadFn = Bestiary_LoadEnemyDesc;
        break;
    case 0x12:
        table = data_ov001_021e9930;
        loadFn = Encyclopedia_LoadOrbItemDesc;
        break;
    case 0x13:
        table = data_ov001_021e99f8;
        loadFn = Encyclopedia_LoadSpellSkillDesc;
        break;
    case 0x14:
        table = data_ov001_021e9ac0;
        loadFn = Encyclopedia_LoadCharProfileDesc;
        break;
    }

    switch (param->action) {
    case 0:
        func_020060fc(4, 0x65);
        data_ov001_021ed158.flags.raw &= ~0x10000;
        if (param->count < 8) {
            param->scrollOffset = 0;
        } else {
            s32 idx = data_ov001_021eda58.index;

            if (idx < param->scrollOffset || idx >= param->scrollOffset + 8) {
                param->scrollOffset = idx;
                if (param->count - param->scrollOffset < 8) {
                    param->scrollOffset = param->count - 8;
                }
            }
        }
        data_ov001_021eda58.subMode = 0x15;
        Menu_UpdateMainAltText();
        break;
    case 1:
        if (mode == 0x11 && table[data_ov001_021eda58.index].state == 0) {
            func_020060fc(4, 0x67);
            return;
        }
        func_020060fc(4, 0x65);
        {
            u16 idx = data_ov001_021eda58.index;
            BestiaryEntry *entry;

            data_ov001_021ed158.flags.raw |= 0x10000;
            entry = &table[idx];
            loadFn((u16)entry->enemyId, data_ov001_021edb58);
            data_ov001_021eda58.subMode = 0x15;
            Menu_UpdateMainAltText();
            switch (data_ov001_021eda58.mode) {
            case 0x11:
                Bestiary_SetEnemySprite((u16)entry->enemyId);
                break;
            case 0x14:
                data_ov001_02233158.flags |= 0x200000;
                data_ov001_02233258.unk_3A = (u16)((data_ov001_021ea620[entry->enemyId].raw << 7) >> 0x1C);
                break;
            }
        }
        break;
    case 2:
        if (data_ov001_021eda58.index == 0) {
            param->action = -1;
            return;
        }
        if (mode == 0x11) {
            if (Menu_SelectPrevOwnedOrbOrSkill() == 0) {
                param->action = -1;
                return;
            }
            func_020060fc(4, 0x65);
        } else {
            func_020060fc(4, 0x65);
            data_ov001_021eda58.index--;
        }
        {
            BestiaryEntry *entry = &table[data_ov001_021eda58.index];

            loadFn((u16)entry->enemyId, data_ov001_021edb58);
            data_ov001_021eda58.subMode = 0x15;
            data_ov001_021eda58.unk_CE = -1;
            Menu_UpdateMainAltText();
            switch (data_ov001_021eda58.mode) {
            case 0x11:
                Bestiary_SetEnemySprite((u16)entry->enemyId);
                break;
            case 0x14:
                data_ov001_021eda58.subMode = 0x15;
                if (data_ov001_021ed158.flags.bits.detailOpen == 1) {
                    data_ov001_02233158.flags |= 0x200000;
                    data_ov001_02233258.unk_3A = (u16)((data_ov001_021ea620[entry->enemyId].raw << 7) >> 0x1C);
                    MenuText_ResetSlots(data_ov001_021edb98);
                }
                break;
            }
        }
        break;
    case 3:
        if (data_ov001_021eda58.index + 1 >= param->count) {
            param->action = -1;
            return;
        }
        if (mode == 0x11) {
            if (Menu_SelectNextOwnedOrbOrSkill() == 0) {
                param->action = -1;
                return;
            }
            func_020060fc(4, 0x65);
        } else {
            func_020060fc(4, 0x65);
            data_ov001_021eda58.index++;
        }
        {
            BestiaryEntry *entry = &table[data_ov001_021eda58.index];

            loadFn((u16)entry->enemyId, data_ov001_021edb58);
            data_ov001_021eda58.subMode = 0x15;
            data_ov001_021eda58.unk_CE = -1;
            Menu_UpdateMainAltText();
            switch (data_ov001_021eda58.mode) {
            case 0x11:
                Bestiary_SetEnemySprite((u16)entry->enemyId);
                break;
            case 0x14:
                data_ov001_021eda58.subMode = 0x15;
                if (data_ov001_021ed158.flags.bits.detailOpen == 1) {
                    data_ov001_02233158.flags |= 0x200000;
                    data_ov001_02233258.unk_3A = (u16)((data_ov001_021ea620[entry->enemyId].raw << 7) >> 0x1C);
                    MenuText_ResetSlots(data_ov001_021edb98);
                }
                break;
            }
        }
        break;
    case 4:
        if (param->count < 8) {
            param->action = -1;
            return;
        }
        if (data_ov001_021eda58.index == 0) {
            func_020060fc(4, 0x67);
            return;
        }
        if (data_ov001_021eda58.index == param->scrollOffset) {
            func_020060fc(4, 0x65);
            data_ov001_021eda58.index--;
            if (param->count - data_ov001_021eda58.index > 8) {
                param->scrollOffset = data_ov001_021eda58.index;
            }
        } else {
            func_020060fc(4, 0x65);
            data_ov001_021eda58.index--;
        }
        Menu_UpdateMainAltText();
        break;
    case 5:
        if (param->count < 8) {
            param->action = -1;
            return;
        }
        if (data_ov001_021eda58.index == param->scrollOffset) {
            s32 maxTop = param->count - 8;

            if (data_ov001_021eda58.index == maxTop) {
                func_020060fc(4, 0x65);
                data_ov001_021eda58.index++;
                return;
            }
            if (data_ov001_021eda58.index + 1 > maxTop) {
                func_020060fc(4, 0x67);
                return;
            }
            if (param->scrollOffset + 1 > maxTop) {
                func_020060fc(4, 0x67);
                return;
            }
            func_020060fc(4, 0x65);
            data_ov001_021eda58.index++;
            param->scrollOffset = data_ov001_021eda58.index;
        } else {
            if (data_ov001_021eda58.index + 1 >= param->count) {
                func_020060fc(4, 0x67);
                return;
            }
            func_020060fc(4, 0x65);
            data_ov001_021eda58.index++;
            if (param->scrollOffset < param->count - 8) {
                param->scrollOffset++;
            }
        }
        Menu_UpdateMainAltText();
        break;
    case 6:
        break;
    case 7:
        func_020060fc(4, 0x65);
        if (data_ov001_021eda58.index == 0) {
            Menu_FadeTransitionToState(0x15, 1);
        } else {
            Menu_OpenSubWindow(param, 5);
        {
            u16 idx = data_ov001_021eda58.index;
            data_ov001_021eda58.subMode = 0x15;
            data_ov001_021ed358.index = idx;
            Menu_UpdateMainAltText();
            Menu_ApplyMainBgCntPreset(data_ov001_021dc158.unk_00, 1);
        }
        }
        break;
    case 8:
        func_020060fc(4, 0x66);
        data_ov001_021e5a58.flags = -1;
        data_ov001_02233158.flags |= 8;
        if (data_ov001_021eda58.mode == 0x14) {
            data_ov001_02233158.flags |= 0x2000000;
        }
        Menu_SlideOutState(0x10);
        Menu_EnterState10_Encyclopedia();
        Menu_UpdateMainAltText();
        break;
    }

    if (param->action == 4 || param->action == 0 || param->action == 5) {
        Menu_Scrollbar_UpdateThumbPos(param, data_ov001_021e9c54);
    }
}

void Encyclopedia_HandleSelect(EncyclopediaActionParam *param) {
    switch (data_ov001_021eda58.mode) {
    case 0x11:
        {
            u16 sel = (u16)(param->scrollOffset + (param->action - 9));
            BestiaryEntry *entry = &data_ov001_021e946c[sel];

            if (entry->state == 0) {
                data_ov001_021eda58.index = sel;
                return;
            }
            func_020060fc(4, 0x65);
            data_ov001_021ed158.flags.raw |= 0x10000;
            data_ov001_021eda58.index = sel;
            Bestiary_LoadEnemyDesc((u16)entry->enemyId, data_ov001_021edb58);
            data_ov001_021eda58.subMode = 0x15;
            Menu_UpdateMainAltText();
            Bestiary_SetEnemySprite((u16)entry->enemyId);
        }
        break;
    case 0x12:
        func_020060fc(4, 0x65);
        data_ov001_021ed158.flags.raw |= 0x10000;
        data_ov001_021eda58.index = param->scrollOffset + (param->action - 9);
        Encyclopedia_LoadOrbItemDesc((u16)data_ov001_021e9930[data_ov001_021eda58.index].enemyId, data_ov001_021edb58);
        data_ov001_021eda58.subMode = 0x15;
        Menu_UpdateMainAltText();
        break;
    case 0x13:
        func_020060fc(4, 0x65);
        data_ov001_021ed158.flags.raw |= 0x10000;
        data_ov001_021eda58.index = param->scrollOffset + (param->action - 9);
        Encyclopedia_LoadSpellSkillDesc((u16)data_ov001_021e99f8[data_ov001_021eda58.index].enemyId, data_ov001_021edb58);
        data_ov001_021eda58.subMode = 0x15;
        Menu_UpdateMainAltText();
        break;
    case 0x14:
        func_020060fc(4, 0x65);
        data_ov001_021ed158.flags.raw |= 0x10000;
        data_ov001_021eda58.index = param->scrollOffset + (param->action - 9);
        {
            u16 sel = data_ov001_021eda58.index;
            BestiaryEntry *table = data_ov001_021e9ac0;

            Encyclopedia_LoadCharProfileDesc((u16)table[sel].enemyId, data_ov001_021edb58);
            data_ov001_021eda58.subMode = 0x15;
            Menu_UpdateMainAltText();
            data_ov001_02233158.flags |= 0x200000;
            data_ov001_02233258.unk_3A = (u16)((data_ov001_021ea620[table[sel].enemyId].raw << 7) >> 0x1C);
            data_ov001_02209758.flags |= 0x80;
        }
        break;
    }
}

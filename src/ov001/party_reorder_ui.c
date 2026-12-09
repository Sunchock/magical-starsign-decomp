#include "game_state.h"
#include "gfx.h"
#include "menu.h"

typedef struct MenuPartySprite {
    s16 unk_00;         /* +0x00 */
    s16 unk_02;         /* +0x02 */
    s16 unk_04;         /* +0x04 */
    s16 unk_06;         /* +0x06 */
    s16 unk_08;         /* +0x08 */
    s16 unk_0A;         /* +0x0A */
    u8 unk_0C[0x24];
    u16 unk_30;         /* +0x30 */
    u16 unk_32;         /* +0x32 */
} MenuPartySprite;

typedef struct MenuFormationSrc {
    u8 unk_00[0x12888];
    u16 formation[BATTLE_FORMATION_SLOTS]; /* +0x12888 */
} MenuFormationSrc;

typedef struct MenuPartyCounter {
    u8 unk_00[0x98];
    u16 unk_98;         /* +0x98 */
    u16 unk_9A;         /* +0x9A */
    u8 unk_9C[6];
    u16 count;          /* +0xA2 */
} MenuPartyCounter;

typedef struct MenuReorderNavState {
    u8 unk_00[0xD8];
    s16 unk_D8;         /* +0xD8 */
    u16 unk_DA;         /* +0xDA */
    u16 unk_DC;         /* +0xDC */
} MenuReorderNavState;

typedef struct MenuReorderUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00 : 11;
        u32 bit11  : 1;
        u32 bit12  : 1;
        u32 bit13  : 1;
        u32 rest   : 18;
    } flags_A24;        /* +0xA24 */
} MenuReorderUiFlags;

typedef struct MenuPlanetNoteEntry {
    u16 type;           /* +0x00 */
    u16 unk_02;         /* +0x02 */
    u16 unk_04;         /* +0x04 */
    u16 mapId;          /* +0x06 */
    u16 altMapId;       /* +0x08 */
    u16 storyFlag;      /* +0x0A */
    u16 posX;           /* +0x0C */
    u16 posY;           /* +0x0E */
    u16 dir;            /* +0x10 */
} MenuPlanetNoteEntry;

extern const MenuPlanetNoteEntry data_ov001_021c6bd0[];
extern MenuFormationSrc data_ov001_021d3158;
extern MenuPartyCounter data_ov001_021e5958;
extern MenuReorderUiFlags data_ov001_021ed158;
extern MenuReorderNavState data_ov001_021eda58;
extern const u32 data_ov001_02242410[];

extern void func_020060fc(s32 ch, s16 seId);
extern void *Pack_GetEntryPtr(const u32 *pack, s32 index);
extern MenuPartySprite *MenuPartySprite_GetPtr(u16 idx);
extern void MenuSprite_SetAnimSeq(MenuPartySprite *sprite, u32 animSeq);
extern s32 PartyOrder_IsPointInFormationArea(const Vec2s *pos);
extern s32 PartyOrder_IsPointInFrontRow(const Vec2s *pos);
extern void PartyOrder_SnapRowSprites(u16 row);
extern void PartyOrder_MoveSlotSprite(u16 slot, u16 targetSlot);

void PartyOrder_PreviewBackRowReorder(const Vec2s *pos);
void PartyOrder_PreviewFrontRowReorder(const Vec2s *pos);
u16 PlanetMap_ResolveEntryMapId(s32 entryId);

/* Reverse emission order for mwccarm 1.2/sp4 */

const u16 *EncyclopediaMsg_GetOrbItemDescPtr(u16 index) {
    const u32 *pack;
    const u16 *offsets;
    const u8 *base;

    pack = data_ov001_02242410;
    offsets = (const u16 *)Pack_GetEntryPtr(pack, 4);
    if (offsets == NULL) {
        return NULL;
    }
    base = (const u8 *)Pack_GetEntryPtr(pack, 5);
    return (const u16 *)(base + offsets[index]);
}

const u16 *EncyclopediaMsg_GetSpellSkillDescPtr(u16 index) {
    const u32 *pack;
    const u16 *offsets;
    const u8 *base;

    pack = data_ov001_02242410;
    offsets = (const u16 *)Pack_GetEntryPtr(pack, 6);
    if (offsets == NULL) {
        return NULL;
    }
    base = (const u8 *)Pack_GetEntryPtr(pack, 7);
    return (const u16 *)(base + offsets[index]);
}

void Menu_PlayConsumableUseSe(s32 itemId) {
    switch (itemId) {
    case 0x44:
    case 0x47:
    case 0x49:
    case 0x7B:
    case 0x7C:
    case 0x7D:
    case 0x7E:
    case 0x7F:
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87:
    case 0x88:
    case 0x89:
    case 0x8A:
    case 0x8B:
    case 0x8C:
    case 0x8D:
    case 0x8E:
    case 0x8F:
    case 0x90:
    case 0x91:
    case 0x92:
    case 0x93:
    case 0x94:
    case 0x95:
    case 0x96:
    case 0x97:
    case 0x98:
        func_020060fc(4, 0xF0);
        break;
    case 0x45:
    case 0x48:
        func_020060fc(4, 0xF1);
        break;
    case 0x46:
        func_020060fc(4, 0xF2);
        break;
    case 0x4C:
        func_020060fc(4, 0xF3);
        break;
    case 0x4A:
    case 0x4D:
        func_020060fc(4, 0xF4);
        break;
    case 0x4B:
        func_020060fc(4, 0xF5);
        break;
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
        func_020060fc(4, 0xFF);
        break;
    default:
        func_020060fc(4, 0x65);
        break;
    }
}

void PlanetMap_ApplyWarpDestination(s32 entryId) {
    const MenuPlanetNoteEntry *entry = &data_ov001_021c6bd0[entryId];
    u16 i;

    g_GameState.currentMapId = PlanetMap_ResolveEntryMapId(entryId);
    for (i = 0; i < data_ov001_021e5958.count; i++) {
        g_GameState.partyPosX[i] = (u16)((entry->posX << 4) + 8);
        g_GameState.partyPosY[i] = (u16)(entry->posY << 4);
        g_GameState.partyDir[i] = entry->dir;
    }
}

u16 PlanetMap_ResolveEntryMapId(s32 entryId) {
    const MenuPlanetNoteEntry *entry = &data_ov001_021c6bd0[entryId];

    if (entry->storyFlag == 0) {
        return entry->mapId;
    }
    if (StoryFlag_Get(entry->storyFlag) != 0) {
        return entry->altMapId;
    }
    return entry->mapId;
}

void PartyOrder_SyncSpriteSlots(void) {
    u16 i;

    i = 0;
    do {
        u16 spriteIdx = data_ov001_021d3158.formation[i];
        if (spriteIdx != 0xFF) {
            MenuPartySprite_GetPtr(spriteIdx)->unk_32 = i;
        }
        i++;
    } while (i < BATTLE_FORMATION_SLOTS);
}

void PartyOrder_UpdateDragPreview(MenuPartySprite *sprite) {
    Vec2s pos;
    u16 side;

    pos.x = (s16)(sprite->unk_00 >> 4);
    pos.y = (s16)(sprite->unk_02 >> 4);
    side = (u16)PartyOrder_IsPointInFrontRow(&pos);
    data_ov001_021ed158.flags_A24.bit11 = 0;
    data_ov001_021ed158.flags_A24.bit12 = 1;
    data_ov001_021ed158.flags_A24.bit13 = 1;
    if (PartyOrder_IsPointInFormationArea(&pos) == 0) {
        data_ov001_021ed158.flags_A24.bit11 = 1;
        data_ov001_021ed158.flags_A24.bit12 = 0;
        data_ov001_021ed158.flags_A24.bit13 = 0;
        PartyOrder_SnapRowSprites(0);
        PartyOrder_SnapRowSprites(1);
        MenuSprite_SetAnimSeq(sprite, 0);
        return;
    }

    MenuSprite_SetAnimSeq(sprite, 1);
    switch (side) {
    case 0:
        PartyOrder_PreviewFrontRowReorder(&pos);
        PartyOrder_SnapRowSprites(1);
        data_ov001_021ed158.flags_A24.bit12 = 0;
        if (data_ov001_021e5958.unk_9A >= 4) {
            data_ov001_021ed158.flags_A24.bit13 = 0;
        }
        break;
    case 1:
        PartyOrder_PreviewBackRowReorder(&pos);
        PartyOrder_SnapRowSprites(0);
        if (data_ov001_021e5958.unk_98 >= 4) {
            data_ov001_021ed158.flags_A24.bit12 = 0;
        }
        data_ov001_021ed158.flags_A24.bit13 = 0;
        break;
    }
}

void PartyOrder_PreviewFrontRowReorder(const Vec2s *pos) {
    s16 slot = data_ov001_021eda58.unk_D8;

    if (slot < 4) {
        switch (data_ov001_021e5958.unk_98) {
        case 2:
            if (pos->x < 0x88) {
                if (slot == 0) {
                    PartyOrder_MoveSlotSprite(0, 0);
                    PartyOrder_MoveSlotSprite(1, 1);
                    data_ov001_021eda58.unk_DC = 1;
                } else {
                    PartyOrder_MoveSlotSprite(0, 1);
                    PartyOrder_MoveSlotSprite(1, 0);
                    data_ov001_021eda58.unk_DC = 0;
                }
            } else {
                if (slot == 0) {
                    PartyOrder_MoveSlotSprite(0, 1);
                    PartyOrder_MoveSlotSprite(1, 0);
                    data_ov001_021eda58.unk_DC = 1;
                } else {
                    PartyOrder_MoveSlotSprite(0, 0);
                    PartyOrder_MoveSlotSprite(1, 1);
                    data_ov001_021eda58.unk_DC = 0;
                }
            }
            break;
        case 3:
            if (pos->x < 0x4F) {
                switch (slot) {
                case 0:
                    PartyOrder_MoveSlotSprite(0, 0);
                    PartyOrder_MoveSlotSprite(1, 1);
                    PartyOrder_MoveSlotSprite(2, 2);
                    break;
                case 1:
                    PartyOrder_MoveSlotSprite(0, 1);
                    PartyOrder_MoveSlotSprite(1, 0);
                    PartyOrder_MoveSlotSprite(2, 2);
                    break;
                case 2:
                    PartyOrder_MoveSlotSprite(0, 1);
                    PartyOrder_MoveSlotSprite(1, 2);
                    PartyOrder_MoveSlotSprite(2, 0);
                    break;
                }
                data_ov001_021eda58.unk_DC = 0;
            } else if (pos->x > 0x99) {
                switch (slot) {
                case 0:
                    PartyOrder_MoveSlotSprite(0, 2);
                    PartyOrder_MoveSlotSprite(1, 0);
                    PartyOrder_MoveSlotSprite(2, 1);
                    break;
                case 1:
                    PartyOrder_MoveSlotSprite(0, 0);
                    PartyOrder_MoveSlotSprite(1, 2);
                    PartyOrder_MoveSlotSprite(2, 1);
                    break;
                case 2:
                    PartyOrder_MoveSlotSprite(0, 0);
                    PartyOrder_MoveSlotSprite(1, 1);
                    PartyOrder_MoveSlotSprite(2, 2);
                    break;
                }
                data_ov001_021eda58.unk_DC = 2;
            } else {
                switch (slot) {
                case 0:
                    PartyOrder_MoveSlotSprite(0, 1);
                    PartyOrder_MoveSlotSprite(1, 0);
                    PartyOrder_MoveSlotSprite(2, 2);
                    break;
                case 1:
                    PartyOrder_MoveSlotSprite(0, 0);
                    PartyOrder_MoveSlotSprite(1, 1);
                    PartyOrder_MoveSlotSprite(2, 2);
                    break;
                case 2:
                    PartyOrder_MoveSlotSprite(0, 0);
                    PartyOrder_MoveSlotSprite(1, 2);
                    PartyOrder_MoveSlotSprite(2, 1);
                    break;
                }
                data_ov001_021eda58.unk_DC = 1;
            }
            break;
        case 4:
            if (pos->x < 0x40) {
                switch (slot) {
                case 0:
                    PartyOrder_MoveSlotSprite(0, 0);
                    PartyOrder_MoveSlotSprite(1, 1);
                    PartyOrder_MoveSlotSprite(2, 2);
                    PartyOrder_MoveSlotSprite(3, 3);
                    break;
                case 1:
                    PartyOrder_MoveSlotSprite(0, 1);
                    PartyOrder_MoveSlotSprite(1, 0);
                    PartyOrder_MoveSlotSprite(2, 2);
                    PartyOrder_MoveSlotSprite(3, 3);
                    break;
                case 2:
                    PartyOrder_MoveSlotSprite(0, 1);
                    PartyOrder_MoveSlotSprite(1, 2);
                    PartyOrder_MoveSlotSprite(2, 0);
                    PartyOrder_MoveSlotSprite(3, 3);
                    break;
                case 3:
                    PartyOrder_MoveSlotSprite(0, 1);
                    PartyOrder_MoveSlotSprite(1, 2);
                    PartyOrder_MoveSlotSprite(2, 3);
                    PartyOrder_MoveSlotSprite(3, 0);
                    break;
                }
                data_ov001_021eda58.unk_DC = 0;
            } else if (pos->x > 0x58 && pos->x < 0x68) {
                switch (slot) {
                case 0:
                    PartyOrder_MoveSlotSprite(0, 1);
                    PartyOrder_MoveSlotSprite(1, 0);
                    PartyOrder_MoveSlotSprite(2, 2);
                    PartyOrder_MoveSlotSprite(3, 3);
                    break;
                case 1:
                    PartyOrder_MoveSlotSprite(0, 0);
                    PartyOrder_MoveSlotSprite(1, 1);
                    PartyOrder_MoveSlotSprite(2, 2);
                    PartyOrder_MoveSlotSprite(3, 3);
                    break;
                case 2:
                    PartyOrder_MoveSlotSprite(0, 0);
                    PartyOrder_MoveSlotSprite(1, 2);
                    PartyOrder_MoveSlotSprite(2, 1);
                    PartyOrder_MoveSlotSprite(3, 3);
                    break;
                case 3:
                    PartyOrder_MoveSlotSprite(0, 0);
                    PartyOrder_MoveSlotSprite(1, 2);
                    PartyOrder_MoveSlotSprite(2, 3);
                    PartyOrder_MoveSlotSprite(3, 1);
                    break;
                }
                data_ov001_021eda58.unk_DC = 1;
            } else if (pos->x > 0x80 && pos->x < 0x90) {
                switch (slot) {
                case 0:
                    PartyOrder_MoveSlotSprite(0, 2);
                    PartyOrder_MoveSlotSprite(1, 0);
                    PartyOrder_MoveSlotSprite(2, 1);
                    PartyOrder_MoveSlotSprite(3, 3);
                    break;
                case 1:
                    PartyOrder_MoveSlotSprite(0, 0);
                    PartyOrder_MoveSlotSprite(1, 2);
                    PartyOrder_MoveSlotSprite(2, 1);
                    PartyOrder_MoveSlotSprite(3, 3);
                    break;
                case 2:
                    PartyOrder_MoveSlotSprite(0, 0);
                    PartyOrder_MoveSlotSprite(1, 1);
                    PartyOrder_MoveSlotSprite(2, 2);
                    PartyOrder_MoveSlotSprite(3, 3);
                    break;
                case 3:
                    PartyOrder_MoveSlotSprite(0, 0);
                    PartyOrder_MoveSlotSprite(1, 1);
                    PartyOrder_MoveSlotSprite(2, 3);
                    PartyOrder_MoveSlotSprite(3, 2);
                    break;
                }
                data_ov001_021eda58.unk_DC = 2;
            } else if (pos->x > 0xA8) {
                switch (slot) {
                case 0:
                    PartyOrder_MoveSlotSprite(0, 3);
                    PartyOrder_MoveSlotSprite(1, 0);
                    PartyOrder_MoveSlotSprite(2, 1);
                    PartyOrder_MoveSlotSprite(3, 2);
                    break;
                case 1:
                    PartyOrder_MoveSlotSprite(0, 0);
                    PartyOrder_MoveSlotSprite(1, 3);
                    PartyOrder_MoveSlotSprite(2, 1);
                    PartyOrder_MoveSlotSprite(3, 2);
                    break;
                case 2:
                    PartyOrder_MoveSlotSprite(0, 0);
                    PartyOrder_MoveSlotSprite(1, 1);
                    PartyOrder_MoveSlotSprite(2, 3);
                    PartyOrder_MoveSlotSprite(3, 2);
                    break;
                case 3:
                    PartyOrder_MoveSlotSprite(0, 0);
                    PartyOrder_MoveSlotSprite(1, 1);
                    PartyOrder_MoveSlotSprite(2, 2);
                    PartyOrder_MoveSlotSprite(3, 3);
                    break;
                }
                data_ov001_021eda58.unk_DC = 3;
            }
            break;
        }
    } else {
        switch (data_ov001_021e5958.unk_98) {
        case 0:
            PartyOrder_MoveSlotSprite(0, 0);
            data_ov001_021eda58.unk_DC = 0;
            break;
        case 1:
            if (pos->x < 0x70) {
                PartyOrder_MoveSlotSprite(0, 1);
                data_ov001_021eda58.unk_DC = 0;
            } else {
                PartyOrder_MoveSlotSprite(0, 0);
                data_ov001_021eda58.unk_DC = 1;
            }
            break;
        case 2:
            if (pos->x < 0x4F) {
                PartyOrder_MoveSlotSprite(0, 1);
                PartyOrder_MoveSlotSprite(1, 2);
                data_ov001_021eda58.unk_DC = 0;
            } else if (pos->x > 0x99) {
                PartyOrder_MoveSlotSprite(0, 0);
                PartyOrder_MoveSlotSprite(1, 1);
                data_ov001_021eda58.unk_DC = 2;
            } else {
                PartyOrder_MoveSlotSprite(0, 0);
                PartyOrder_MoveSlotSprite(1, 2);
                data_ov001_021eda58.unk_DC = 1;
            }
            break;
        case 3:
            if (pos->x < 0x40) {
                PartyOrder_MoveSlotSprite(0, 1);
                PartyOrder_MoveSlotSprite(1, 2);
                PartyOrder_MoveSlotSprite(2, 3);
                data_ov001_021eda58.unk_DC = 0;
            } else if (pos->x < 0x68) {
                PartyOrder_MoveSlotSprite(0, 0);
                PartyOrder_MoveSlotSprite(1, 2);
                PartyOrder_MoveSlotSprite(2, 3);
                data_ov001_021eda58.unk_DC = 1;
            } else if (pos->x > 0x99) {
                PartyOrder_MoveSlotSprite(0, 0);
                PartyOrder_MoveSlotSprite(1, 1);
                PartyOrder_MoveSlotSprite(2, 2);
                data_ov001_021eda58.unk_DC = 3;
            } else {
                PartyOrder_MoveSlotSprite(0, 0);
                PartyOrder_MoveSlotSprite(1, 1);
                PartyOrder_MoveSlotSprite(2, 3);
                data_ov001_021eda58.unk_DC = 2;
            }
            break;
        }
    }
}

void PartyOrder_PreviewBackRowReorder(const Vec2s *pos) {
    s16 slot = data_ov001_021eda58.unk_D8;

    if (slot >= 4) {
        switch (data_ov001_021e5958.unk_9A) {
        case 2:
            if (pos->x < 0x88) {
                if (slot == 4) {
                    PartyOrder_MoveSlotSprite(4, 4);
                    PartyOrder_MoveSlotSprite(5, 5);
                    data_ov001_021eda58.unk_DC = 5;
                } else {
                    PartyOrder_MoveSlotSprite(4, 5);
                    PartyOrder_MoveSlotSprite(5, 4);
                    data_ov001_021eda58.unk_DC = 4;
                }
            } else {
                if (slot == 4) {
                    PartyOrder_MoveSlotSprite(4, 5);
                    PartyOrder_MoveSlotSprite(5, 4);
                    data_ov001_021eda58.unk_DC = 5;
                } else {
                    PartyOrder_MoveSlotSprite(4, 4);
                    PartyOrder_MoveSlotSprite(5, 5);
                    data_ov001_021eda58.unk_DC = 4;
                }
            }
            break;
        case 3:
            if (pos->x < 0x67) {
                switch (slot - 4) {
                case 0:
                    PartyOrder_MoveSlotSprite(4, 4);
                    PartyOrder_MoveSlotSprite(5, 5);
                    PartyOrder_MoveSlotSprite(6, 6);
                    break;
                case 1:
                    PartyOrder_MoveSlotSprite(4, 5);
                    PartyOrder_MoveSlotSprite(5, 4);
                    PartyOrder_MoveSlotSprite(6, 6);
                    break;
                case 2:
                    PartyOrder_MoveSlotSprite(4, 5);
                    PartyOrder_MoveSlotSprite(5, 6);
                    PartyOrder_MoveSlotSprite(6, 4);
                    break;
                }
                data_ov001_021eda58.unk_DC = 4;
            } else if (pos->x > 0xB1) {
                switch (slot - 4) {
                case 0:
                    PartyOrder_MoveSlotSprite(4, 6);
                    PartyOrder_MoveSlotSprite(5, 4);
                    PartyOrder_MoveSlotSprite(6, 5);
                    break;
                case 1:
                    PartyOrder_MoveSlotSprite(4, 4);
                    PartyOrder_MoveSlotSprite(5, 6);
                    PartyOrder_MoveSlotSprite(6, 5);
                    break;
                case 2:
                    PartyOrder_MoveSlotSprite(4, 4);
                    PartyOrder_MoveSlotSprite(5, 5);
                    PartyOrder_MoveSlotSprite(6, 6);
                    break;
                }
                data_ov001_021eda58.unk_DC = 6;
            } else {
                switch (slot - 4) {
                case 0:
                    PartyOrder_MoveSlotSprite(4, 5);
                    PartyOrder_MoveSlotSprite(5, 4);
                    PartyOrder_MoveSlotSprite(6, 6);
                    break;
                case 1:
                    PartyOrder_MoveSlotSprite(4, 4);
                    PartyOrder_MoveSlotSprite(5, 5);
                    PartyOrder_MoveSlotSprite(6, 6);
                    break;
                case 2:
                    PartyOrder_MoveSlotSprite(4, 4);
                    PartyOrder_MoveSlotSprite(5, 6);
                    PartyOrder_MoveSlotSprite(6, 5);
                    break;
                }
                data_ov001_021eda58.unk_DC = 5;
            }
            break;
        case 4:
            if (pos->x < 0x58) {
                switch (slot - 4) {
                case 0:
                    PartyOrder_MoveSlotSprite(4, 4);
                    PartyOrder_MoveSlotSprite(5, 5);
                    PartyOrder_MoveSlotSprite(6, 6);
                    PartyOrder_MoveSlotSprite(7, 7);
                    break;
                case 1:
                    PartyOrder_MoveSlotSprite(4, 5);
                    PartyOrder_MoveSlotSprite(5, 4);
                    PartyOrder_MoveSlotSprite(6, 6);
                    PartyOrder_MoveSlotSprite(7, 7);
                    break;
                case 2:
                    PartyOrder_MoveSlotSprite(4, 5);
                    PartyOrder_MoveSlotSprite(5, 6);
                    PartyOrder_MoveSlotSprite(6, 4);
                    PartyOrder_MoveSlotSprite(7, 7);
                    break;
                case 3:
                    PartyOrder_MoveSlotSprite(4, 5);
                    PartyOrder_MoveSlotSprite(5, 6);
                    PartyOrder_MoveSlotSprite(6, 7);
                    PartyOrder_MoveSlotSprite(7, 4);
                    break;
                }
                data_ov001_021eda58.unk_DC = 4;
            } else if (pos->x > 0x70 && pos->x < 0x80) {
                switch (slot - 4) {
                case 0:
                    PartyOrder_MoveSlotSprite(4, 5);
                    PartyOrder_MoveSlotSprite(5, 4);
                    PartyOrder_MoveSlotSprite(6, 6);
                    PartyOrder_MoveSlotSprite(7, 7);
                    break;
                case 1:
                    PartyOrder_MoveSlotSprite(4, 4);
                    PartyOrder_MoveSlotSprite(5, 5);
                    PartyOrder_MoveSlotSprite(6, 6);
                    PartyOrder_MoveSlotSprite(7, 7);
                    break;
                case 2:
                    PartyOrder_MoveSlotSprite(4, 4);
                    PartyOrder_MoveSlotSprite(5, 6);
                    PartyOrder_MoveSlotSprite(6, 5);
                    PartyOrder_MoveSlotSprite(7, 7);
                    break;
                case 3:
                    PartyOrder_MoveSlotSprite(4, 4);
                    PartyOrder_MoveSlotSprite(5, 6);
                    PartyOrder_MoveSlotSprite(6, 7);
                    PartyOrder_MoveSlotSprite(7, 5);
                    break;
                }
                data_ov001_021eda58.unk_DC = 5;
            } else if (pos->x > 0x98 && pos->x < 0xA8) {
                switch (slot - 4) {
                case 0:
                    PartyOrder_MoveSlotSprite(4, 6);
                    PartyOrder_MoveSlotSprite(5, 4);
                    PartyOrder_MoveSlotSprite(6, 5);
                    PartyOrder_MoveSlotSprite(7, 7);
                    break;
                case 1:
                    PartyOrder_MoveSlotSprite(4, 4);
                    PartyOrder_MoveSlotSprite(5, 6);
                    PartyOrder_MoveSlotSprite(6, 5);
                    PartyOrder_MoveSlotSprite(7, 7);
                    break;
                case 2:
                    PartyOrder_MoveSlotSprite(4, 4);
                    PartyOrder_MoveSlotSprite(5, 5);
                    PartyOrder_MoveSlotSprite(6, 6);
                    PartyOrder_MoveSlotSprite(7, 7);
                    break;
                case 3:
                    PartyOrder_MoveSlotSprite(4, 4);
                    PartyOrder_MoveSlotSprite(5, 5);
                    PartyOrder_MoveSlotSprite(6, 7);
                    PartyOrder_MoveSlotSprite(7, 6);
                    break;
                }
                data_ov001_021eda58.unk_DC = 6;
            } else if (pos->x > 0xC0) {
                switch (slot - 4) {
                case 0:
                    PartyOrder_MoveSlotSprite(4, 7);
                    PartyOrder_MoveSlotSprite(5, 4);
                    PartyOrder_MoveSlotSprite(6, 5);
                    PartyOrder_MoveSlotSprite(7, 6);
                    break;
                case 1:
                    PartyOrder_MoveSlotSprite(4, 4);
                    PartyOrder_MoveSlotSprite(5, 7);
                    PartyOrder_MoveSlotSprite(6, 5);
                    PartyOrder_MoveSlotSprite(7, 6);
                    break;
                case 2:
                    PartyOrder_MoveSlotSprite(4, 4);
                    PartyOrder_MoveSlotSprite(5, 5);
                    PartyOrder_MoveSlotSprite(6, 7);
                    PartyOrder_MoveSlotSprite(7, 6);
                    break;
                case 3:
                    PartyOrder_MoveSlotSprite(4, 4);
                    PartyOrder_MoveSlotSprite(5, 5);
                    PartyOrder_MoveSlotSprite(6, 6);
                    PartyOrder_MoveSlotSprite(7, 7);
                    break;
                }
                data_ov001_021eda58.unk_DC = 7;
            }
            break;
        }
    } else {
        switch (data_ov001_021e5958.unk_9A) {
        case 0:
            PartyOrder_MoveSlotSprite(4, 4);
            data_ov001_021eda58.unk_DC = 4;
            break;
        case 1:
            if (pos->x < 0x88) {
                PartyOrder_MoveSlotSprite(4, 5);
                data_ov001_021eda58.unk_DC = 4;
            } else {
                PartyOrder_MoveSlotSprite(4, 4);
                data_ov001_021eda58.unk_DC = 5;
            }
            break;
        case 2:
            if (pos->x < 0x67) {
                PartyOrder_MoveSlotSprite(4, 5);
                PartyOrder_MoveSlotSprite(5, 6);
                data_ov001_021eda58.unk_DC = 4;
            } else if (pos->x > 0xB1) {
                PartyOrder_MoveSlotSprite(4, 4);
                PartyOrder_MoveSlotSprite(5, 5);
                data_ov001_021eda58.unk_DC = 6;
            } else {
                PartyOrder_MoveSlotSprite(4, 4);
                PartyOrder_MoveSlotSprite(5, 6);
                data_ov001_021eda58.unk_DC = 5;
            }
            break;
        case 3:
            if (pos->x < 0x58) {
                PartyOrder_MoveSlotSprite(4, 5);
                PartyOrder_MoveSlotSprite(5, 6);
                PartyOrder_MoveSlotSprite(6, 7);
                data_ov001_021eda58.unk_DC = 4;
            } else if (pos->x < 0x80) {
                PartyOrder_MoveSlotSprite(4, 4);
                PartyOrder_MoveSlotSprite(5, 6);
                PartyOrder_MoveSlotSprite(6, 7);
                data_ov001_021eda58.unk_DC = 5;
            } else if (pos->x > 0xB1) {
                PartyOrder_MoveSlotSprite(4, 4);
                PartyOrder_MoveSlotSprite(5, 5);
                PartyOrder_MoveSlotSprite(6, 6);
                data_ov001_021eda58.unk_DC = 7;
            } else {
                PartyOrder_MoveSlotSprite(4, 4);
                PartyOrder_MoveSlotSprite(5, 5);
                PartyOrder_MoveSlotSprite(6, 7);
                data_ov001_021eda58.unk_DC = 6;
            }
            break;
        }
    }
}

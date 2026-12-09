#include "character.h"
#include "game_state.h"
#include "gfx.h"
#include "menu.h"

typedef struct MenuPartySprite {
    s16 unk_00;             /* +0x00 */
    s16 unk_02;             /* +0x02 */
    s16 unk_04;             /* +0x04 */
    s16 unk_06;             /* +0x06 */
    u8 unk_08[4];           /* +0x08 */
    const void *cellData;   /* +0x0C */
    u8 unk_10[0x0A];        /* +0x10 */
    u16 unk_1A;             /* +0x1A */
    u16 unk_1C;             /* +0x1C */
    u16 unk_1E;             /* +0x1E */
    u16 animId;             /* +0x20 */
    u16 unk_22;             /* +0x22 */
    s16 animSeqIdx;         /* +0x24 */
    s16 prevFrame;          /* +0x26 */
    s16 animSpeed;          /* +0x28 */
    u16 unk_2A;             /* +0x2A */
    u16 animTimer;          /* +0x2C */
    u16 unk_2E;             /* +0x2E */
    u16 unk_30;             /* +0x30 */
    u16 unk_32;             /* +0x32 */
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bank : 2;
        u32 bit4 : 1;
        u32 rest : 27;
    } flags34;              /* +0x34 */
} MenuPartySprite;

typedef struct MenuFormationSrc {
    u8 unk_00[0x12888];
    u16 formation[BATTLE_FORMATION_SLOTS];
} MenuFormationSrc;

typedef struct MenuPartyCounts {
    u8 unk_00[0x98];
    u16 frontCount;         /* +0x98 */
    u16 backCount;          /* +0x9A */
    u8 unk_9C[6];
    u16 count;              /* +0xA2 */
} MenuPartyCounts;

typedef struct MenuPartyUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00 : 11;
        u32 bit11  : 1;
        u32 rest   : 20;
    } flags_A24;            /* +0xA24 */
} MenuPartyUiFlags;

extern const Vec2s data_ov001_021c5324[];
extern const Vec2s data_ov001_021c5334[];
extern const Vec2s data_ov001_021c5354[];
extern const Vec2s data_ov001_021c5364[];

extern MenuFormationSrc data_ov001_021d3158;
extern MenuPartyCounts data_ov001_021e5958;
extern u16 data_ov001_021e59e0[];
extern MenuPartyUiFlags data_ov001_021ed158;

extern MenuPartySprite *MenuPartySprite_GetPtr(s32 idx);

void PartyOrder_GetSlotScreenPos(u16 slot, Vec2s *outPos);
void PartyOrder_RebuildRowFromSprites(u16 row);
void PartyOrder_InsertSlotInRow(u16 val, u16 targetSlot, u16 row);
void PartyOrder_CompactRow(u16 row);
void PartyOrder_UpdateRowCounts(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void PartyOrder_InitFormationSprites(void) {
    Vec2s pt;
    u16 i;

    i = 0;
    do {
        data_ov001_021d3158.formation[i] = g_GameState.battleFormation[i];
        i++;
    } while (i < BATTLE_FORMATION_SLOTS);

    PartyOrder_UpdateRowCounts();

    i = 0;
    do {
        u16 slotIdx = data_ov001_021d3158.formation[i];
        if (slotIdx != 0xFF) {
            u8 partySlot = g_GameState.partyMemberIds[slotIdx];
            if (partySlot != 0) {
                u8 charId = g_Characters[partySlot].charId;
                if (charId != 0) {
                    MenuPartySprite *spr = MenuPartySprite_GetPtr(slotIdx);
                    spr->unk_1A = slotIdx;
                    spr->flags34.bit0 = 1;
                    spr->flags34.bit1 = 0;
                    spr->unk_1C = partySlot;
                    spr->animId = charId + 0x11D;
                    spr->animSeqIdx = 0;
                    spr->prevFrame = -1;
                    spr->cellData = NULL;
                    spr->animTimer = 0;
                    spr->animSpeed = 1;
                    spr->unk_30 = 1;
                    spr->flags34.bit4 = 0;
                    PartyOrder_GetSlotScreenPos(i, &pt);
                    spr->unk_00 = (s16)(pt.x << 4);
                    spr->unk_02 = (s16)(pt.y << 4);
                    spr->unk_04 = spr->unk_00;
                    spr->unk_06 = spr->unk_02;
                }
            }
        }
        i++;
    } while (i < BATTLE_FORMATION_SLOTS);

    for (i = data_ov001_021e5958.count; i < PARTY_MAX_MEMBERS; i++) {
        MenuPartySprite *spr = MenuPartySprite_GetPtr(i);
        spr->unk_1A = i;
        spr->flags34.bit0 = 0;
        spr->flags34.bit1 = 0;
    }
}

void PartyOrder_SnapActiveSprites(void) {
    Vec2s pt;
    u16 i;

    i = 0;
    do {
        u16 slotIdx = data_ov001_021d3158.formation[i];
        if (slotIdx != 0xFF) {
            MenuPartySprite *spr = MenuPartySprite_GetPtr(slotIdx);
            if (spr->flags34.bit0 != 0) {
                PartyOrder_GetSlotScreenPos(i, &pt);
                spr->unk_00 = (s16)(pt.x << 4);
                spr->unk_02 = (s16)(pt.y << 4);
                spr->unk_04 = spr->unk_00;
                spr->unk_06 = spr->unk_02;
            }
        }
        i++;
    } while (i < BATTLE_FORMATION_SLOTS);
}

void PartyOrder_MoveAndSyncSprites(u16 val, u16 srcSlot, u16 dstSlot) {
    Vec2s pt;
    u16 i;

    if (data_ov001_021ed158.flags_A24.bit11 == 0) {
        if (srcSlot < 4) {
            if (dstSlot >= 4) {
                if (data_ov001_021e5958.frontCount >= 4) {
                    MenuPartySprite *spr = MenuPartySprite_GetPtr(val);
                    PartyOrder_GetSlotScreenPos(dstSlot, &pt);
                    spr->unk_04 = (s16)(pt.x << 4);
                    spr->unk_06 = (s16)(pt.y << 4);
                    return;
                }
                PartyOrder_InsertSlotInRow(val, srcSlot, 0);
                data_ov001_021e59e0[dstSlot] = 0xFF;
                PartyOrder_CompactRow(1);
            } else if (data_ov001_021e5958.frontCount >= 2) {
                PartyOrder_RebuildRowFromSprites(0);
            }
        } else {
            if (dstSlot < 4) {
                if (data_ov001_021e5958.backCount >= 4) {
                    MenuPartySprite *spr = MenuPartySprite_GetPtr(val);
                    PartyOrder_GetSlotScreenPos(dstSlot, &pt);
                    spr->unk_04 = (s16)(pt.x << 4);
                    spr->unk_06 = (s16)(pt.y << 4);
                    return;
                }
                PartyOrder_InsertSlotInRow(val, srcSlot, 1);
                data_ov001_021e59e0[dstSlot] = 0xFF;
                PartyOrder_CompactRow(0);
            } else if (data_ov001_021e5958.backCount >= 2) {
                PartyOrder_RebuildRowFromSprites(1);
            }
        }
    }

    PartyOrder_UpdateRowCounts();

    i = 0;
    do {
        u16 slotIdx = data_ov001_021d3158.formation[i];
        if (slotIdx != 0xFF) {
            MenuPartySprite *spr = MenuPartySprite_GetPtr(slotIdx);
            PartyOrder_GetSlotScreenPos(i, &pt);
            spr->unk_04 = (s16)(pt.x << 4);
            spr->unk_06 = (s16)(pt.y << 4);
        }
        i++;
    } while (i < BATTLE_FORMATION_SLOTS);
}

void PartyOrder_UpdateRowCounts(void) {
    u16 i;

    data_ov001_021e5958.backCount = 0;
    data_ov001_021e5958.frontCount = data_ov001_021e5958.backCount;

    i = 0;
    do {
        if (data_ov001_021d3158.formation[i] != 0xFF) {
            data_ov001_021e5958.frontCount++;
        }
        i++;
    } while (i < 4);

    for (; i < BATTLE_FORMATION_SLOTS; i++) {
        if (data_ov001_021d3158.formation[i] != 0xFF) {
            data_ov001_021e5958.backCount++;
        }
    }
}

void PartyOrder_CompactRow(u16 row) {
    u16 tmp[4];
    u16 i;
    u16 dstIdx;
    s32 base;

    base = (row != 0) ? 4 : 0;

    i = 0;
    do {
        tmp[i] = 0xFF;
        i++;
    } while (i < 4);

    dstIdx = 0;
    i = 0;
    do {
        u16 val = data_ov001_021d3158.formation[i + base];
        if (val != 0xFF) {
            tmp[dstIdx] = val;
            dstIdx++;
        }
        i++;
    } while (i < 4);

    i = 0;
    do {
        data_ov001_021d3158.formation[i + base] = tmp[i];
        i++;
    } while (i < 4);
}

void PartyOrder_InsertSlotInRow(u16 val, u16 targetSlot, u16 row) {
    u16 tmp[4];
    s32 base;
    u16 i;
    u16 srcIdx;

    base = (row != 0) ? 4 : 0;

    i = 0;
    do {
        tmp[i] = 0xFF;
        i++;
    } while (i < 4);

    srcIdx = 0;
    i = 0;
    do {
        if (targetSlot == i + base) {
            tmp[i] = val;
        } else {
            tmp[i] = data_ov001_021d3158.formation[base + srcIdx];
            srcIdx++;
        }
        i++;
    } while (i < 4);

    i = 0;
    do {
        data_ov001_021d3158.formation[i + base] = tmp[i];
        i++;
    } while (i < 4);
}

void PartyOrder_RebuildRowFromSprites(u16 row) {
    u16 tmp[4];
    s32 base;
    u16 i;

    base = (row != 0) ? 4 : 0;

    i = 0;
    do {
        tmp[i] = 0xFF;
        i++;
    } while (i < 4);

    i = 0;
    do {
        u16 slotIdx = data_ov001_021d3158.formation[i + base];
        if (slotIdx != 0xFF) {
            MenuPartySprite *spr = MenuPartySprite_GetPtr(slotIdx);
            tmp[spr->unk_32 - base] = spr->unk_1A;
        }
        i++;
    } while (i < 4);

    i = 0;
    do {
        data_ov001_021d3158.formation[i + base] = tmp[i];
        i++;
    } while (i < 4);
}

void PartyOrder_GetSlotScreenPos(u16 slot, Vec2s *outPos) {
    u16 rowSlot;
    u16 rowCount;

    if (slot < 4) {
        rowSlot = slot;
        rowCount = data_ov001_021e5958.frontCount;
    } else {
        rowSlot = slot - 4;
        rowCount = data_ov001_021e5958.backCount;
    }

    switch (rowCount) {
    case 1:
        outPos->x = data_ov001_021c5354[rowSlot].x;
        outPos->y = data_ov001_021c5354[rowSlot].y;
        break;
    case 2:
        outPos->x = data_ov001_021c5364[rowSlot].x;
        outPos->y = data_ov001_021c5364[rowSlot].y;
        break;
    case 3:
        outPos->x = data_ov001_021c5324[rowSlot].x;
        outPos->y = data_ov001_021c5324[rowSlot].y;
        break;
    case 4:
        outPos->x = data_ov001_021c5334[rowSlot].x;
        outPos->y = data_ov001_021c5334[rowSlot].y;
        break;
    default:
        outPos->x = 0x100;
        outPos->y = 0xC0;
        break;
    }

    if (slot >= 4) {
        outPos->x += 0x18;
        outPos->y += 0x20;
    }
}

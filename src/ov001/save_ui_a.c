#include "gfx.h"
#include "game_state.h"
#include "map_info.h"
#include "menu.h"
#include "save.h"

#define HW_BUTTON_XY_BUF (*(vu16 *)0x027FFFA8)

typedef struct SavePartySprite {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    u8 unk_08[0x2A];
    u16 unk_32;
} SavePartySprite;

typedef struct SaveFormationCounts {
    u8 unk_00[0x98];
    u16 unk_98;
    u16 unk_9A;
} SaveFormationCounts;

typedef struct SaveNavState {
    u8 unk_00[0xD8];
    s16 unk_D8;
    u16 unk_DA;
} SaveNavState;

typedef struct SaveAsyncCtx {
    u8 unk_00[0x04];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags4;
    u8 unk_08[0x1C];
    u32 flags;
} SaveAsyncCtx;

typedef struct SaveKeyboardFlags {
    u16 unk_00 : 6;
    u16 unk_06 : 4;
    u16 unk_0A : 6;
} SaveKeyboardFlags;

typedef struct SaveSlotFlagsMirror {
    union {
        u16 raw;
        struct {
            u16 unk_0 : 1;
            u16 rest  : 15;
        } bits;
    } flags;
    u8 unk_02[0x4E];
} SaveSlotFlagsMirror;

extern SaveAsyncCtx data_0218e0c8;
extern SaveSlotFlagsMirror data_02073080[];
extern u8 data_021880d0[];
extern u8 data_02188c88[];
extern u8 data_021890c8[];
extern u8 data_0218a0c8[];
extern u8 data_0218b8c8[];

extern const u8 data_ov001_021c7e74[];
extern const u8 data_ov001_021ca154[];
extern const u8 data_ov001_021cc574[];
extern const u8 data_ov001_021ce940[];
extern const u8 data_ov001_021d0d0c[];

extern u8 data_ov001_021d3158[];
extern SaveFormationCounts data_ov001_021e5958;
extern u16 data_ov001_021e59e0[];
extern u16 data_ov001_021e9c8c[];
extern u16 data_ov001_021e9cde[];
extern MenuSubBgField3C data_ov001_021e9d58;
extern SaveKeyboardFlags data_ov001_021e9d94;
extern SaveNavState data_ov001_021eda58;

extern void func_02002ab4(void);
extern void Vec2s_Sub(const Vec2s *a, const Vec2s *b, Vec2s *out);
extern s32 Vec2s_Cross(const Vec2s *a, const Vec2s *b);
extern void func_020060fc(s32 ch, s16 seId);
extern void func_0200dd8c(s32 id, s32 flag);
extern void func_0200dda8(s32 id, s32 flag);
extern void func_0200ddc4(s32 id, s32 flag);
extern s32 func_0201ec44(void);
extern void func_0201ec60(s32 arg);

extern void PartyOrder_GetSlotScreenPos(u16 slot, Vec2s *outPos);
extern SavePartySprite *MenuPartySprite_GetPtr(s32 idx);
extern s16 GlyphStr_FindNewlineIndex(const u16 *start, const u16 *end);
extern const u16 *MenuMsg_GetStringPtr(s32 index);
extern u16 Save_GetHeaderSector(u32 arg0);
extern u16 Save_GetSharedSector(u16 copy);
extern u16 Save_GetSlotSector(s32 slot, s32 copy);
extern s32 SaveCard_CheckAndProbe(void);
extern s32 SaveCard_IdentifyFlash(void);
extern void SaveCard_EraseHeaderSectors(void);
extern s32 SaveHeader_LoadFromCard(u16 sector);
extern s32 Save_LoadSharedFromCard(u16 sector);
extern s32 Save_LoadSlotFromCard(u16 sector);
extern void SaveHeader_WriteBothSectors(u16 sector0, u16 sector1, s32 slot, u32 isValid,
                                        s32 copyLiveData);
extern void Save_DetectAgbCart(void);

void Save_InitBufferPtrs(void);
void Menu_UpdateLidSleepState(void);
BOOL AmigoMsg_CanInsertNewline(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

/* 0x021bff00 */
void PartyOrder_MoveSlotSprite(u16 slot, u16 targetSlot) {
    Vec2s pt;
    SavePartySprite *sprite;
    u16 spriteIdx;
    u16 saved98;
    u16 saved9A;

    spriteIdx = data_ov001_021e59e0[slot];
    saved98 = data_ov001_021e5958.unk_98;
    saved9A = data_ov001_021e5958.unk_9A;
    if (spriteIdx == 0xFF) {
        return;
    }

    sprite = MenuPartySprite_GetPtr(spriteIdx);
    sprite->unk_32 = targetSlot;
    if (spriteIdx == data_ov001_021eda58.unk_DA) {
        return;
    }

    if (targetSlot < 4) {
        if (data_ov001_021eda58.unk_D8 >= 4) {
            data_ov001_021e5958.unk_98++;
        }
    } else {
        if (data_ov001_021eda58.unk_D8 < 4) {
            data_ov001_021e5958.unk_9A++;
        }
    }

    PartyOrder_GetSlotScreenPos(targetSlot, &pt);
    sprite->unk_04 = (s16)(pt.x << 4);
    sprite->unk_06 = (s16)(pt.y << 4);
    data_ov001_021e5958.unk_98 = saved98;
    data_ov001_021e5958.unk_9A = saved9A;
}

/* 0x021bfe64 */
void PartyOrder_SnapRowSprites(u16 row) {
    Vec2s pt;
    s32 base;
    u16 i;

    base = (row != 0) ? 4 : 0;
    i = 0;
    do {
        s32 slot = i + base;
        u16 spriteIdx = *(u16 *)(data_ov001_021d3158 + slot * 2 + 0x12888);

        if (spriteIdx != 0xFF && spriteIdx != data_ov001_021eda58.unk_DA) {
            SavePartySprite *sprite = MenuPartySprite_GetPtr(spriteIdx);
            PartyOrder_GetSlotScreenPos((u16)slot, &pt);
            sprite->unk_04 = (s16)(pt.x << 4);
            sprite->unk_06 = (s16)(pt.y << 4);
        }
        i++;
    } while (i < 4);
}

/* 0x021bfdf0 */
s32 PartyOrder_IsPointInFrontRow(const Vec2s *pos) {
    Vec2s p0;
    Vec2s p1;
    Vec2s v0;
    Vec2s v1;

    p0.x = 0x30;
    p0.y = 0x98;
    p1.x = 0xD0;
    p1.y = 0x78;
    Vec2s_Sub(&p1, &p0, &v0);
    Vec2s_Sub(pos, &p0, &v1);
    return (s16)Vec2s_Cross(&v0, &v1) > 0;
}

/* 0x021bfc58 */
s32 PartyOrder_IsPointInFormationArea(const Vec2s *pos) {
    Vec2s tri[3];
    Vec2s diff[3];
    s32 hit1;
    s32 hit2;
    s16 c0;
    s16 c1;
    s16 c2;

    hit1 = 0;
    hit2 = 0;

    tri[0].x = 0x18;
    tri[0].y = 0x78;
    tri[1].x = 0xB8;
    tri[1].y = 0x58;
    tri[2].x = 0x48;
    tri[2].y = 0xB8;
    Vec2s_Sub(pos, &tri[0], &diff[0]);
    Vec2s_Sub(pos, &tri[1], &diff[1]);
    Vec2s_Sub(pos, &tri[2], &diff[2]);
    c0 = (s16)Vec2s_Cross(&diff[0], &diff[1]);
    c1 = (s16)Vec2s_Cross(&diff[1], &diff[2]);
    c2 = (s16)Vec2s_Cross(&diff[2], &diff[0]);
    if (c0 > 0 && c1 > 0 && c2 > 0) {
        hit1 = 1;
    }

    tri[0].x = 0x48;
    tri[0].y = 0xB8;
    tri[1].x = 0xB8;
    tri[1].y = 0x58;
    tri[2].x = 0xE8;
    tri[2].y = 0x98;
    Vec2s_Sub(pos, &tri[0], &diff[0]);
    Vec2s_Sub(pos, &tri[1], &diff[1]);
    Vec2s_Sub(pos, &tri[2], &diff[2]);
    c0 = (s16)Vec2s_Cross(&diff[0], &diff[1]);
    c1 = (s16)Vec2s_Cross(&diff[1], &diff[2]);
    c2 = (s16)Vec2s_Cross(&diff[2], &diff[0]);
    if (c0 > 0 && c1 > 0 && c2 > 0) {
        hit2 = 1;
    }

    if (hit1 != 0 || hit2 != 0) {
        return 1;
    }
    return 0;
}

/* 0x021bfb74 */
void AmigoMsg_LoadKeyboardPage(void) {
    u16 row;
    u16 msgId;
    u16 *dst;
    const u16 *src;
    u16 col;

    dst = data_ov001_021e9cde;
    Mem_Fill(dst, 0xB4, 0xFFFFFFFF);

    switch (data_ov001_021e9d58.flags3C.unk_06) {
    case 0:
        msgId = 0x51;
        break;
    case 1:
        msgId = 0x58;
        break;
    case 2:
        msgId = 0x5E;
        break;
    default:
        return;
    }

    row = 0;
    do {
        if (msgId == 0x52) {
            src = MenuMsg_GetStringPtr(0x57);
        } else {
            src = MenuMsg_GetStringPtr(msgId);
        }
        col = 0;
        do {
            u16 ch = *src;
            if (ch == 0xFF09) {
                *dst++ = 0x15;
                src++;
            } else {
                *dst++ = ch;
                src++;
            }
            col++;
        } while (col < 0xF);
        row++;
        msgId++;
    } while (row < 6);
}

/* 0x021bfa58 */
BOOL AmigoMsg_InsertNewline(void) {
    u16 i;

    if (AmigoMsg_CanInsertNewline() == 0) {
        return FALSE;
    }

    func_020060fc(4, 0x65);
    i = data_ov001_021e9d58.flags3C.unk_00;
    if (i < 0x14) {
        do {
            *(u16 *)(data_ov001_021d3158 + data_ov001_021e9d58.flags3C.unk_00 * 2 + 0x16B34) = 0xF0;
            i++;
            data_ov001_021e9d94.unk_00++;
        } while (i < 0x14);
    }

    data_ov001_021e9c8c[data_ov001_021e9d58.flags3C.unk_00] = 0xFF01;
    data_ov001_021e9d94.unk_00++;
    data_0207326c.flags.bits.needsSharedFlush = 1;
    return TRUE;
}

/* 0x021bfa04 */
BOOL AmigoMsg_CanInsertNewline(void) {
    if (data_ov001_021e9d58.flags3C.unk_00 == 0) {
        return FALSE;
    }
    return GlyphStr_FindNewlineIndex(data_ov001_021e9c8c, data_ov001_021e9cde) == -1;
}

/* 0x021bf914 */
void AmigoMsg_BackspaceChar(void) {
    u16 *buf = data_ov001_021e9c8c;

    buf[data_ov001_021e9d58.flags3C.unk_00] = 0xFFFF;
    if (data_ov001_021e9d58.flags3C.unk_00 == 0) {
        return;
    }

    data_ov001_021e9d58.flags3C.unk_00--;
    if (buf[data_ov001_021e9d58.flags3C.unk_00] == 0xF0) {
        do {
            *(u16 *)(data_ov001_021d3158 + data_ov001_021e9d58.flags3C.unk_00 * 2 + 0x16B34) = 0xFFFF;
            if (data_ov001_021e9d58.flags3C.unk_00 == 0) {
                break;
            }
            data_ov001_021e9d58.flags3C.unk_00--;
        } while (*(u16 *)(data_ov001_021d3158 + data_ov001_021e9d58.flags3C.unk_00 * 2 + 0x16B34) == 0xF0);
        data_ov001_021e9c8c[data_ov001_021e9d58.flags3C.unk_00] = 0xFFFF;
        return;
    }
    data_ov001_021e9c8c[data_ov001_021e9d58.flags3C.unk_00] = 0xFFFF;
}

/* 0x021bf8d0 */
u16 SaveSummary_GetPlanetId(const SaveSlotSummary *summary) {
    u16 mapId = summary->mapId;
    const MapInfo *info = &g_MapInfoTable[mapId];
    u16 planetId = info->planetId;

    if (mapId == 0x1C || mapId == 0x1F || mapId == 0x21) {
        planetId = summary->flags.bits.planetId;
    }
    return planetId;
}

/* 0x021bf898 */
void Menu_HandleLidSleep(void) {
    if (data_0218e0c8.flags4.bit0 != 0) {
        Menu_UpdateLidSleepState();
    } else {
        func_02002ab4();
    }
}

/* 0x021bf814 */
void Menu_UpdateLidSleepState(void) {
    if (((s32)(HW_BUTTON_XY_BUF & 0x8000) >> 15) != 0) {
        data_0218e0c8.flags |= 4;
        if (func_0201ec44() == 1) {
            func_0201ec60(0);
        }
    } else {
        data_0218e0c8.flags &= ~4;
        if (func_0201ec44() == 0) {
            func_0201ec60(1);
        }
    }
}

/* 0x021bf78c */
const void *Menu_GetLanguagePackPtr(void) {
    switch (g_GameState.flags.bits.language) {
    case 0:
        return data_ov001_021c7e74;
    case 1:
        return data_ov001_021ca154;
    case 2:
        return data_ov001_021cc574;
    case 3:
        return data_ov001_021d0d0c;
    case 4:
        return data_ov001_021ce940;
    default:
        g_GameState.flags.bits.language = 0;
        return data_ov001_021c7e74;
    }
}

/* 0x021bf690 */
s32 Save_ProbeAndInitCard(s32 doProbe) {
    data_0207326c.lastError = 0;
    data_0207326c.flags.bits.headerCorrupt = 0;
    data_0207326c.flags.raw &= ~4;
    data_0207326c.flags.bits.sharedDirty = 0;
    data_0207326c.flags.bits.needsSharedFlush = 0;

    if (doProbe != 0) {
        Save_InitBufferPtrs();
        data_0207326c.flags.bits.cardDetected = (u16)SaveCard_IdentifyFlash();
        if (!data_0207326c.flags.bits.cardDetected) {
            data_0207326c.lastError = 4;
            return 0;
        }
        Save_DetectAgbCart();
    }

    if (SaveHeader_LoadFromCard(Save_GetHeaderSector(0)) == 0 &&
        SaveHeader_LoadFromCard(Save_GetHeaderSector(1)) == 0 &&
        data_0207326c.lastError == 0 &&
        !data_0207326c.flags.bits.headerCorrupt) {
        data_0207326c.flags.raw |= 4;
        SaveCard_EraseHeaderSectors();
    }
    return 1;
}

/* 0x021bf63c */
void Save_InitBufferPtrs(void) {
    ((u32 *)&g_SaveSlotHeaders)[0x1F0 / 4] = (u32)data_021880d0;
    ((u32 *)&g_SaveSlotHeaders)[0x1F8 / 4] = (u32)data_02188c88;
    ((u32 *)&g_SaveSlotHeaders)[0x1F4 / 4] = (u32)data_021890c8;
    ((u32 *)&g_SaveSlotHeaders)[0x1FC / 4] = (u32)data_0218a0c8;
    ((u32 *)&g_SaveSlotHeaders)[0x200 / 4] = (u32)data_0218b8c8;
    ((u32 *)&g_SaveSlotHeaders)[0x204 / 4] = ((u32 *)&g_SaveSlotHeaders)[0x200 / 4] + 0x400;
}

/* 0x021bf3c8 */
s32 Save_LoadFullSlot(s32 slot) {
    u16 i;
    u16 s0;
    u16 s1;

    data_0207326c.flags.bits.sharedDirty = 0;
    if (SaveCard_CheckAndProbe() == 0) {
        return 0;
    }

    if (SaveHeader_LoadFromCard(Save_GetHeaderSector(0)) == 0 &&
        SaveHeader_LoadFromCard(Save_GetHeaderSector(1)) == 0) {
        return 0;
    }

    if (Save_LoadSharedFromCard(Save_GetSharedSector(0)) == 0 &&
        Save_LoadSharedFromCard(Save_GetSharedSector(1)) == 0) {
        Mem_Zero(g_AmigoRecords, 0x2C30);
        i = 0;
        do {
            Mem_Fill(g_AmigoRecords[i].name, 0x10, 0xFFFFFFFF);
            Mem_Fill(g_AmigoRecords[i].unk_1C, 0x52, 0xFFFFFFFF);
            i++;
        } while (i < 0x65);

        data_0207326c.flags.bits.sharedDirty = 1;
        g_AmigoRecords[0].flags.bits.isValid = 1;
        data_0207326c.flags.bits.needsSharedFlush = 1;
    }

    if (Save_LoadSlotFromCard(Save_GetSlotSector(slot, 0)) == 0 &&
        Save_LoadSlotFromCard(Save_GetSlotSector(slot, 1)) == 0) {
        return 0;
    }

    g_GameState.flags.bits.unk_7 = data_02073080[slot].flags.bits.unk_0;
    if (g_GameState.flags.bits.unk_7 != 0) {
        func_0200ddc4(0x109, 1);
        func_0200dda8(0x109, 1);
        func_0200dd8c(0x109, 1);
        func_0200ddc4(0x106, 1);
        func_0200dda8(0x106, 1);
        func_0200dd8c(0x106, 1);
        func_0200ddc4(0x108, 1);
        func_0200dda8(0x108, 1);
        func_0200dd8c(0x108, 1);
        func_0200ddc4(0x107, 1);
        func_0200dda8(0x107, 1);
        func_0200dd8c(0x107, 1);
    }

    s0 = Save_GetHeaderSector(0);
    s1 = Save_GetHeaderSector(1);
    SaveHeader_WriteBothSectors(s0, s1, slot, 1, 0);
    return 1;
}

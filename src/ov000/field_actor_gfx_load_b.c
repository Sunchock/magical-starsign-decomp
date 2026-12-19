/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "field_actor.h"
#include "field_map.h"

typedef struct Ov000ActorInfo {
    /* 0x00 */ u32 bits0_13 : 14;
    /* 0x00 */ u32 tileCount : 10;
    /* 0x00 */ u32 rest : 8;
    /* 0x04 */ u32 unk_04;
} Ov000ActorInfo;

typedef struct FieldPortraitSlot {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ void *unk_40;
    /* 0x44 */ u8 unk_44[0x04];
    /* 0x48 */ u32 unk_48;
    /* 0x4C */ u16 unk_4C;
    /* 0x4E */ u16 unk_4E;
    /* 0x50 */ u16 unk_50;
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ u16 unk_54;
    /* 0x56 */ u16 unk_56;
    /* 0x58 */ u16 unk_58;
    /* 0x5A */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_5A;
} FieldPortraitSlot;

STATIC_ASSERT(sizeof(FieldPortraitSlot) == 0x5C, FieldPortraitSlot_size);

extern u8 g_FieldHdmaWork[];
extern u8 g_GameFrameState[];
extern u8 data_02185460[];
extern FieldPortraitSlot g_FieldActorMainGfxSlots[];

extern u32 data_ov000_021f9188[];
extern u32 data_ov000_02200310;
extern u32 data_ov000_0220031c;
extern u32 data_ov000_02200320;
extern u8 data_ov000_022305e0[];
extern u8 g_FieldMainActorPalBuf[];
extern u32 data_ov000_0227b7e8[];
extern u32 data_ov000_0227b7f0[];
extern u8 data_ov000_0227bb98[];
extern u8 data_ov000_0227cb98[];
extern u8 data_ov000_0227db98[];
extern u8 data_ov000_0227eb98[];
extern u8 data_ov000_0227fb98[];
extern u8 data_ov000_02280b98[];
extern u8 data_ov000_02281b98[];
extern u16 data_ov000_02282bba[];
extern u8 data_ov000_02283210[];
extern u32 data_ov000_022ce418[];
extern u32 data_ov000_022ce420[];
extern u16 data_ov000_022d57ea[];

void func_02002868(const void *src, void *dst, u32 size);
void FieldActorGfx_CollectMainCharIds(s16 *outIds);
BOOL FieldActorGfx_FindMainPaletteSlot(FieldPortraitSlot *slot, u32 charId);
void FieldActorGfx_AllocMainPaletteSlot(FieldPortraitSlot *slot);
void *FieldSubEffect_SampleAnim(u16 charId, u16 frame);
Ov000ActorInfo *func_ov000_021e797c(u16 index);
u32 func_ov000_021e799c(u16 charId, s32 type);
void func_ov000_021e7aa4(u16 charId, s32 type, u32 dst);
void func_ov000_021e7b44(u16 charId, s32 type, void *dst);
void func_ov000_021e7be4(u16 charId, u16 param1, void *dst);
void func_ov000_021e7d0c(u16 charId, s32 type, u32 dst);

BOOL FieldActor_FindFreePalSlot(FieldActor *actor) {
    u16 i = 0;

    do {
        u16 val = *(u16 *)(g_FieldHdmaWork + i * 2 + 0xD5468) & ~0x8000;

        switch (val) {
        case 0xF0:
        case 0xFD:
        case 0xFE:
        case 0xFF:
        case 0x100:
            *(u16 *)((u8 *)actor + 0x68) = i;
            actor->unk_70 = i;
            return TRUE;
        }
    } while (++i < 0x11);

    return FALSE;
}

void FieldActor_LoadMainOamGfx(FieldActor *actor) {
    u8 *work = g_FieldMainOamWork;

    if (*(u16 *)(work + 0x66) < 2) {
        *(u16 *)((u8 *)actor + 0x6A) = *(u16 *)(work + 0x66);
        data_ov000_0227b7e8[*(u16 *)(work + 0x66)] = data_ov000_02200320;
        data_ov000_0227b7f0[*(u16 *)(work + 0x66)] = data_ov000_02200310;
        func_ov000_021e7aa4(actor->unk_6E, 0, data_ov000_02200320);
        func_ov000_021e7aa4(actor->unk_6E, 1, data_ov000_02200310);
        data_ov000_02200320 += func_ov000_021e799c(actor->unk_6E, 0);
        data_ov000_02200310 += func_ov000_021e799c(actor->unk_6E, 1);
        *(u16 *)(g_FieldMainOamWork + 0x66) = *(u16 *)(g_FieldMainOamWork + 0x66) + 1;
    }
}

void FieldActor_LoadSubOamGfx(FieldActor *actor) {
    u8 *work = g_FieldSubOamWork;

    if (*(u16 *)(work + 0x96) < 2) {
        *(u16 *)((u8 *)actor + 0x6A) = *(u16 *)(work + 0x96);
        data_ov000_022ce418[*(u16 *)(work + 0x96)] = data_ov000_02200320;
        data_ov000_022ce420[*(u16 *)(work + 0x96)] = data_ov000_02200310;
        func_ov000_021e7aa4(actor->unk_6E, 0, data_ov000_02200320);
        func_ov000_021e7aa4(actor->unk_6E, 1, data_ov000_02200310);
        data_ov000_02200320 += func_ov000_021e799c(actor->unk_6E, 0);
        data_ov000_02200310 += func_ov000_021e799c(actor->unk_6E, 1);
        *(u16 *)(g_FieldSubOamWork + 0x96) = *(u16 *)(g_FieldSubOamWork + 0x96) + 1;
    }
}

void FieldActor_LoadMainSpriteSheet(FieldActor *actor) {
    u16 i = 0;

    do {
        u16 val = *(u16 *)(g_FieldHdmaWork + i * 2 + 0x8285A);

        if (actor->unk_6E == val) {
            *(void **)((u8 *)actor + 0x58) = data_ov000_022305e0 + i * 0x8000;
            return;
        }
        if (val == 0) {
            data_ov000_02282bba[i] = actor->unk_6E;
            func_ov000_021e7d0c(actor->unk_6E, 0, data_ov000_0220031c);
            *(u32 *)((u8 *)actor + 0x58) = data_ov000_0220031c;
            data_ov000_0220031c += 0x8000;
            if (actor->unk_6E == 0xBC) {
                func_02002868(*(void **)((u8 *)actor + 0x58), *(void **)((u8 *)actor + 0x2C), 0x800);
                *(u8 **)((u8 *)actor + 0x2C) += 0x800;
                *(u16 *)((u8 *)actor + 0x7E) += 0x20;
            }
            return;
        }
    } while (++i < 5);

    *(void **)((u8 *)actor + 0x58) = NULL;
}

void FieldActor_LoadSubSpriteSheet(FieldActor *actor) {
    u16 i = 0;

    do {
        u16 val = *(u16 *)(g_FieldHdmaWork + i * 2 + 0xD548A);

        if (actor->unk_6E == val) {
            *(void **)((u8 *)actor + 0x58) = data_ov000_02283210 + i * 0x8000;
            return;
        }
        if (val == 0) {
            data_ov000_022d57ea[i] = actor->unk_6E;
            func_ov000_021e7d0c(actor->unk_6E, 0, data_ov000_0220031c);
            *(u32 *)((u8 *)actor + 0x58) = data_ov000_0220031c;
            data_ov000_0220031c += 0x8000;
            return;
        }
    } while (++i < 5);

    *(void **)((u8 *)actor + 0x58) = NULL;
}

void FieldActor_ApplyMapGfxFlags(FieldActor *actor, s32 isSub) {
    u16 mapId;

    if (isSub != 0) {
        mapId = g_FieldMapState.subMapId;
    } else {
        mapId = g_FieldMapState.mapId;
    }

    if (mapId == 0x14C && actor->unk_6E == 0x94) {
        actor->flags_B4.bit22 = 1;
    }
}

void FieldPartyPortrait_LoadGfx(void) {
    BOOL hasHeroPal;
    u16 oamIdx;
    FieldPortraitSlot *slot;
    u32 vramOff;
    s16 rawId;
    u16 j;
    u16 charId;
    BOOL loaded37;
    BOOL loaded2D;
    BOOL loaded55;
    BOOL loaded38;
    BOOL loaded36;
    u16 i;
    s16 ids[6];

    if (*(u16 *)((u8 *)&g_FieldMapState + 0x12) == 0) {
        return;
    }

    FieldActorGfx_CollectMainCharIds(ids);
    loaded37 = FALSE;
    oamIdx = *(u16 *)(data_02185460 + 0xF4);
    vramOff = *(u32 *)(g_GameFrameState + 0xEEC);
    loaded2D = FALSE;
    loaded55 = FALSE;
    loaded38 = FALSE;
    loaded36 = FALSE;
    hasHeroPal = FALSE;
    i = 0;
    slot = g_FieldActorMainGfxSlots;

    do {
        rawId = ids[i];
        j = 0;

        do {
            if (rawId == -1) {
                slot->unk_54 = 0;
            } else {
                Ov000ActorInfo *info;
                u32 tiles;

                charId = (u16)rawId;
                info = func_ov000_021e797c(charId);

                slot->flags_5A.bit0 = 1;
                slot->unk_4C = charId;
                slot->unk_58 = oamIdx;
                slot->unk_50 = (u16)data_ov000_021f9188[j];
                slot->unk_52 = -1;
                slot->unk_56 = 0;
                slot->unk_54 = 0;
                slot->unk_48 = vramOff;

                switch (rawId) {
                case 0x2D:
                    if (!FieldActorGfx_FindMainPaletteSlot(slot, 0x38) &&
                        !FieldActorGfx_FindMainPaletteSlot(slot, 0x3C) &&
                        !FieldActorGfx_FindMainPaletteSlot(slot, 0x3E)) {
                        FieldActorGfx_AllocMainPaletteSlot(slot);
                    }
                    if (!loaded2D) {
                        func_ov000_021e7b44(charId, 0, data_ov000_02280b98);
                    }
                    loaded2D = TRUE;
                    break;
                case 0x36:
                    if (!FieldActorGfx_FindMainPaletteSlot(slot, 0x39) &&
                        !FieldActorGfx_FindMainPaletteSlot(slot, 0x108)) {
                        FieldActorGfx_AllocMainPaletteSlot(slot);
                    }
                    if (!loaded36) {
                        func_ov000_021e7b44(charId, 0, data_ov000_0227db98);
                    }
                    loaded36 = TRUE;
                    break;
                case 0x37:
                    if (!FieldActorGfx_FindMainPaletteSlot(slot, 0x33) &&
                        !FieldActorGfx_FindMainPaletteSlot(slot, 0x3B)) {
                        FieldActorGfx_AllocMainPaletteSlot(slot);
                    }
                    if (!loaded37) {
                        func_ov000_021e7b44(charId, 0, data_ov000_02281b98);
                    }
                    loaded37 = TRUE;
                    break;
                case 0x38:
                    if (!FieldActorGfx_FindMainPaletteSlot(slot, 0x2D) &&
                        !FieldActorGfx_FindMainPaletteSlot(slot, 0x3C) &&
                        !FieldActorGfx_FindMainPaletteSlot(slot, 0x3E)) {
                        FieldActorGfx_AllocMainPaletteSlot(slot);
                    }
                    if (!loaded38) {
                        func_ov000_021e7b44(charId, 0, data_ov000_0227eb98);
                    }
                    loaded38 = TRUE;
                    break;
                case 0x55:
                    FieldActorGfx_AllocMainPaletteSlot(slot);
                    if (!loaded55) {
                        func_ov000_021e7b44(charId, 0, data_ov000_0227fb98);
                    }
                    loaded55 = TRUE;
                    break;
                case 0x3F:
                case 0x40:
                case 0x41:
                case 0x42:
                case 0x43:
                case 0x44:
                case 0x45:
                    slot->unk_4E = hasHeroPal ? 0xA : 0xB;
                    func_ov000_021e7be4(charId, g_FieldMapState.unk_0C, g_FieldMainActorPalBuf + slot->unk_4E * 0x20);
                    func_02002f34(g_FieldMainBgWork, g_FieldMainActorPalBuf + slot->unk_4E * 0x20, (slot->unk_4E + 0x10) & 0xFFFF, 0x20);
                    func_ov000_021e7b44(charId, 0, data_ov000_0227cb98);
                    *(u16 *)((u8 *)&g_FieldMapState + 0x16) = slot->unk_4E;
                    break;
                default:
                    slot->unk_4E = hasHeroPal ? 0xA : 0xB;
                    func_ov000_021e7be4(charId, g_FieldMapState.unk_0C, g_FieldMainActorPalBuf + slot->unk_4E * 0x20);
                    func_02002f34(g_FieldMainBgWork, g_FieldMainActorPalBuf + slot->unk_4E * 0x20, (slot->unk_4E + 0x10) & 0xFFFF, 0x20);
                    func_ov000_021e7b44(charId, 0, data_ov000_0227bb98);
                    break;
                }

                if (j == 3 && rawId != 0x38) {
                    slot->unk_40 = NULL;
                } else {
                    slot->unk_40 = FieldSubEffect_SampleAnim(charId, (u16)data_ov000_021f9188[j]);
                }

                tiles = info->tileCount;
                vramOff += tiles * 0x20;
                oamIdx = (u16)(oamIdx + ((tiles + 1) >> 1));
                if ((tiles & 1) != 0) {
                    vramOff += 0x20;
                }
            }
            slot++;
        } while (++j < 4);

        if (rawId >= 0x3E && rawId <= 0x45) {
            hasHeroPal = TRUE;
        }
    } while (++i < 3);

    *(u32 *)(g_GameFrameState + 0xEEC) = vramOff;
    *(u16 *)(data_02185460 + 0xF4) = oamIdx;
}

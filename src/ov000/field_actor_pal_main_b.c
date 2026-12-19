/* Reverse emission order for mwccarm 1.2/sp4 */

#include "arm9_common.h"
#include "field_actor.h"
#include "field_core.h"
#include "field_map.h"
#include "game_state.h"
#include "types.h"

typedef struct Ov000ActorInfo {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 widthBlocksMinus1 : 4;
            u32 heightBlocksMinus1 : 4;
            u32 unk_8_13 : 6;
            u32 tileCount : 10;
            u32 unk_24_27 : 4;
            u32 bit28 : 1;
            u32 bit29 : 1;
            u32 bit30 : 1;
            u32 bit31 : 1;
        } bits;
    } flags;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
} Ov000ActorInfo;

typedef union FieldActorFlagsB4Local {
    u32 raw;
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bit2 : 1;
        u32 bits3_16 : 14;
        u32 bit17 : 1;
        u32 bits18_21 : 4;
        u32 bit22 : 1;
        u32 bit23 : 1;
        u32 bit24 : 1;
        u32 bit25 : 1;
        u32 rest : 6;
    } bits;
} FieldActorFlagsB4Local;

typedef struct FieldMainOamWorkLocal {
    u8 unk_00[0x68];
    u16 unk_68;
} FieldMainOamWorkLocal;

extern u8 g_FieldHdmaWork[];
extern u8 g_GameFrameState[];
extern u8 data_02185460[];

extern u8 *data_ov000_02200310;
extern u8 *data_ov000_02200314;
extern u8 *data_ov000_02200318;
extern u8 *data_ov000_0220031c;
extern u8 *data_ov000_02200320;
extern u8 g_FieldMainActorPalBuf[];
extern u8 *data_ov000_0227a760[];
extern u8 *data_ov000_0227a7a4[];
extern u8 data_ov000_0227b7f8[];
extern u16 g_FieldMainActorPalOwners[];
extern u8 data_ov000_02283210[];
extern u8 data_ov000_022ab390[];
extern u8 data_ov000_022bc390[];
extern u8 data_ov000_022cd418[];
extern u8 data_ov000_022cdc18[];
extern u8 g_FieldSubPalAnimSlots[];
extern u8 data_ov000_022d57c8[];
extern u8 data_ov000_022d57ea[];
extern u8 data_ov000_022d5e7c[];

void FieldActor_ApplyMapGfxFlags(FieldActor *actor, s32 param1);
void FieldActor_LoadSubSpriteSheet(FieldActor *actor);
void FieldActor_LoadSubOamGfx(FieldActor *actor);
void FieldActor_LoadSubPalette(Ov000ActorInfo *info, FieldActor *actor);
s32 FieldActorPal_TryShareMain(FieldActor *actor);
void FieldActorPal_LoadMain(FieldActor *actor, u16 palSlot, u16 count, s32 param3, s32 param4);
void FieldPalAnim_ClearSlots(void *work);
Ov000ActorInfo *func_ov000_021e797c(u16 index);
s32 func_ov000_021e79f4(u16 index, s32 slot);
u32 func_ov000_021e7a4c(u16 index, s32 slot);
void func_ov000_021e7b44(u16 index, s32 slot, void *dst);
void func_ov000_021e7be4(u16 index, u16 palIdx, void *dst);
void func_ov000_021e7d0c(u16 index, s32 slot, void *dst);
FieldActor *func_ov000_021e8180(u16 index);
FieldActor *func_ov000_021e8194(u16 index);
s32 func_ov000_021e8410(u16 charId, s32 param1);
void func_ov000_021e9be8(void *work);

void FieldActor_RebuildAllMainGfx(void)
{
    void *buf;
    u16 i;
    u16 tileIdx;
    u8 *vramDst;
    u16 j;

    if (!g_FieldCtrlState.flags_12C.bits.bit0) {
        return;
    }

    buf = Heap_Alloc(0x8000);
    data_ov000_02200318 = data_ov000_022ab390;
    data_ov000_02200314 = data_ov000_022bc390;
    data_ov000_02200320 = data_ov000_022cd418;
    data_ov000_02200310 = data_ov000_022cdc18;
    data_ov000_0220031c = data_ov000_02283210;
    Mem_Zero(data_ov000_022d57c8, 0x22);
    Mem_Zero(data_ov000_022d57ea, 0x0A);

    *(u16 *)(g_FieldSubOamWork + 0x96) = 0;
    *(u16 *)(g_FieldSubOamWork + 0x98) = 0;

    i = 0;
    do {
        func_ov000_021e9be8(data_ov000_0227b7f8 + i * 0x80);
        i++;
    } while (i < 2);

    FieldPalAnim_ClearSlots(g_FieldSubPalAnimSlots);

    tileIdx = *(u16 *)(data_02185460 + 0xF6);
    vramDst = *(u8 **)(g_GameFrameState + 0xEF0);

    j = 0;
    do {
        FieldActor *actor = func_ov000_021e8180(j);
        if (actor->flags_A8.bit1) {
            Ov000ActorInfo *info = func_ov000_021e797c(actor->unk_6E);
            FieldActorFlagsB4Local *b4 = (FieldActorFlagsB4Local *)&actor->flags_B4;

            *(s16 *)actor->unk_74 = -1;
            *(u32 *)(actor->unk_20 + 0x04) = 0;
            *(u32 *)(actor->unk_20 + 0x08) = 0;
            *(u16 *)(actor->unk_78 + 0x02) = 0;
            *(u8 **)(actor->unk_20 + 0x0C) = vramDst;
            *(u16 *)(actor->unk_7E + 0x00) = tileIdx;
            *(u32 *)(actor->unk_58 + 0x00) = 0;
            *(u8 **)(actor->unk_4A + 0x06) = data_ov000_022d5e7c + j * 0x40;

            b4->bits.bit17 = info->flags.bits.bit29;
            b4->bits.bits18_21 = info->flags.bits.unk_24_27;
            b4->bits.bit22 = info->flags.bits.bit28;

            actor->unk_61[0] = info->unk_06;
            actor->unk_61[1] = actor->unk_61[0] + info->unk_07;
            actor->unk_88 = (u32)info->unk_04 >> 1;
            actor->unk_8A = (u32)info->unk_05 >> 1;
            *(s16 *)(actor->unk_8C + 0x00) = actor->unk_88 << 4;
            *(s16 *)(actor->unk_8C + 0x02) = actor->unk_8A << 4;
            *(u16 *)(actor->unk_9C + 0x00) = info->flags.bits.unk_8_13;
            *(u16 *)(actor->unk_9C + 0x02) = 0;
            actor->width = (info->flags.bits.widthBlocksMinus1 + 1) << 3;
            actor->height = (info->flags.bits.heightBlocksMinus1 + 1) << 3;

            FieldActor_LoadSubPalette(info, actor);

            if (info->flags.bits.bit30) {
                u32 size;
                FieldActor_LoadSubOamGfx(actor);
                size = (u16)func_ov000_021e7a4c(actor->unk_6E, 0);
                func_ov000_021e7d0c(actor->unk_6E, 0, buf);
                Mem_Copy(buf, vramDst, size);
                vramDst += size;
                tileIdx += (s32)(size >> 5) / 2;
            } else if (info->flags.bits.bit28) {
                u32 count;
                FieldActor_LoadSubSpriteSheet(actor);
                *(s16 *)(actor->unk_68 + 0x02) = -1;
                count = info->flags.bits.tileCount;
                tileIdx += (count + 1) >> 1;
                vramDst += count * 0x20;
                if (count & 1) {
                    vramDst += 0x20;
                }
            } else {
                u32 count;
                *(s16 *)(actor->unk_68 + 0x02) = -1;
                count = info->flags.bits.tileCount;
                tileIdx += (count + 1) >> 1;
                vramDst += count * 0x20;
                if (count & 1) {
                    vramDst += 0x20;
                }
            }

            FieldActor_ApplyMapGfxFlags(actor, 1);
        }
        j++;
    } while (j < 0x1A);

    *(u8 **)(g_GameFrameState + 0xEF0) = vramDst;
    *(u16 *)(data_02185460 + 0xF6) = tileIdx;
    Heap_Free(buf);
}

#define MAIN_OAM_PAL_COUNT (((FieldMainOamWorkLocal *)g_FieldMainOamWork)->unk_68)

void FieldActor_AllocMainCharGfxAndPal(Ov000ActorInfo *info, FieldActor *actor)
{
    s32 res;
    BOOL foundDup;
    BOOL palDone;
    u16 i;
    u16 charId;

    res = FieldActorPal_TryShareMain(actor);
    foundDup = FALSE;
    palDone = FALSE;
    charId = actor->unk_6E;
    i = 0;

    do {
        u16 entry = *(u16 *)(g_FieldHdmaWork + i * 2 + 0x82838);
        if (charId == (entry & ~0x8000)) {
            s32 other = func_ov000_021e8410(charId, 1);
            if (other != -1 && actor->unk_64 != other) {
                FieldActor *otherActor = func_ov000_021e8194((u16)other);
                foundDup = TRUE;
                actor->unk_70 = otherActor->unk_70;
            }
            break;
        }
        if (entry == 0) {
            g_FieldMainActorPalOwners[i] = charId;
            if (info->flags.bits.bit28) {
                g_FieldMainActorPalOwners[i] |= 0x8000;
            }
            data_ov000_0227a760[i] = data_ov000_02200318;
            data_ov000_0227a7a4[i] = data_ov000_02200314;
            func_ov000_021e7b44(actor->unk_6E, 0, data_ov000_02200318);
            func_ov000_021e7b44(actor->unk_6E, 1, data_ov000_02200314);
            data_ov000_02200318 += func_ov000_021e79f4(actor->unk_6E, 0);
            data_ov000_02200314 += func_ov000_021e79f4(actor->unk_6E, 1);

            if (MAIN_OAM_PAL_COUNT < 0xC && res == 0) {
                func_ov000_021e7be4(actor->unk_6E, g_FieldMapState.unk_0C,
                                    g_FieldMainActorPalBuf + MAIN_OAM_PAL_COUNT * 0x20);
                func_02002f34(g_FieldMainBgWork,
                              g_FieldMainActorPalBuf + MAIN_OAM_PAL_COUNT * 0x20,
                              (u16)(MAIN_OAM_PAL_COUNT + 0x10),
                              0x20);
                switch (actor->unk_6E) {
                case 0x92:
                    FieldActorPal_LoadMain(actor, MAIN_OAM_PAL_COUNT, 4, 4, 0);
                    palDone = TRUE;
                    actor->unk_70 = MAIN_OAM_PAL_COUNT;
                    MAIN_OAM_PAL_COUNT += 4;
                    break;
                case 0xA5:
                    FieldActorPal_LoadMain(actor, MAIN_OAM_PAL_COUNT, 4, 0xD, 1);
                    palDone = TRUE;
                    actor->unk_70 = MAIN_OAM_PAL_COUNT;
                    MAIN_OAM_PAL_COUNT += 4;
                    break;
                case 0xB0:
                    if (StoryFlag_Get(0x45E) != 0) {
                        func_ov000_021e7be4(actor->unk_6E, 0,
                                            g_FieldMainActorPalBuf + MAIN_OAM_PAL_COUNT * 0x20);
                    } else {
                        func_ov000_021e7be4(actor->unk_6E, 1,
                                            g_FieldMainActorPalBuf + MAIN_OAM_PAL_COUNT * 0x20);
                    }
                    func_02002f34(g_FieldMainBgWork,
                                  g_FieldMainActorPalBuf + MAIN_OAM_PAL_COUNT * 0x20,
                                  (u16)(MAIN_OAM_PAL_COUNT + 0x10),
                                  0x20);
                    break;
                case 0xC4:
                    FieldActorPal_LoadMain(actor, MAIN_OAM_PAL_COUNT, 3, 3, 2);
                    palDone = TRUE;
                    actor->unk_70 = MAIN_OAM_PAL_COUNT;
                    MAIN_OAM_PAL_COUNT += 3;
                    break;
                case 0xF0:
                    FieldActorPal_LoadMain(actor, MAIN_OAM_PAL_COUNT, 2, 2, 3);
                    palDone = TRUE;
                    actor->unk_70 = MAIN_OAM_PAL_COUNT;
                    MAIN_OAM_PAL_COUNT += 2;
                    break;
                }
            }
            break;
        }
        i++;
    } while (i < 0x11);

    *(u16 *)(actor->unk_68 + 0x00) = i;
    if (res != 0) {
        return;
    }
    if (foundDup) {
        return;
    }
    if (palDone) {
        return;
    }
    actor->unk_70 = MAIN_OAM_PAL_COUNT;
    MAIN_OAM_PAL_COUNT += 1;
}

/* Reverse emission order for mwccarm 1.2/sp4 */

#include "types.h"
#include "arm9_common.h"
#include "field_map.h"
#include "field_actor.h"

typedef struct FieldActorFlagsB4Split {
    u32 bits0_16 : 17;
    u32 bit17 : 1;
    u32 bits18_21 : 4;
    u32 bit22 : 1;
    u32 rest : 9;
} FieldActorFlagsB4Split;

typedef struct Ov000ActorInfo {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 widthMinus1 : 4;
            u32 heightMinus1 : 4;
            u32 bits8_13 : 6;
            u32 tileCount : 10;
            u32 bits24_27 : 4;
            u32 bit28 : 1;
            u32 bit29 : 1;
            u32 bit30 : 1;
            u32 bit31 : 1;
        } bits;
    } flags_00;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
} Ov000ActorInfo;

extern u8 g_GameFrameState[];
extern u8 data_02185460[];

extern u8 data_ov000_02258760[];
extern void *data_ov000_02200318;
extern u8 data_ov000_02269760[];
extern void *data_ov000_02200314;
extern u8 data_ov000_0227a7e8[];
extern void *data_ov000_02200320;
extern u8 data_ov000_0227afe8[];
extern void *data_ov000_02200310;
extern u8 data_ov000_022305e0[];
extern void *data_ov000_0220031c;
extern u8 g_FieldMainActorPalOwners[];
extern u8 data_ov000_02282bba[];
extern u8 data_ov000_0227b7f8[];
extern u8 g_FieldMainPalAnimSlots[];
extern u8 data_ov000_022d57fc[];

extern void func_ov000_021e9be8(void *arg);
extern void FieldPalAnim_ClearSlots(void *arg);
extern FieldActor *func_ov000_021e8194(u16 index);
extern Ov000ActorInfo *func_ov000_021e797c(u16 index);
extern void FieldActor_LoadMainPalette(Ov000ActorInfo *info, FieldActor *actor);
extern void FieldActor_AllocMainCharGfxAndPal(Ov000ActorInfo *info, FieldActor *actor);
extern void FieldActor_LoadMainOamGfx(FieldActor *actor);
extern u32 func_ov000_021e7a4c(u16 index, u32 unk);
extern void func_ov000_021e7d0c(u16 index, u32 unk, void *dst);
extern void FieldActor_LoadMainSpriteSheet(FieldActor *actor);
extern void FieldActor_ApplyMapGfxFlags(FieldActor *actor, u32 unk);
extern void FieldPartyPortrait_LoadGfx(void);
extern void FieldActor_RebuildAllMainGfx(void);
extern void FieldActorGfx_LoadSubSpritesheets(void);

void FieldActor_RebuildMainGfx(void);
void FieldActor_InitSubGfx(void);
void FieldActor_InitMainGfx(void);
void FieldActor_InitAllGfx(void);

void FieldActor_InitAllGfx(void) {
    FieldActor_InitMainGfx();
    FieldActor_InitSubGfx();
}

void FieldActor_InitMainGfx(void) {
    *(u32 *)(g_GameFrameState + 0xEEC) = 0x06400000;
    *(u16 *)(data_02185460 + 0xF4) = 0;
    FieldActor_RebuildMainGfx();
    FieldPartyPortrait_LoadGfx();
}

void FieldActor_InitSubGfx(void) {
    *(u32 *)(g_GameFrameState + 0xEF0) = 0x06600000;
    *(u16 *)(data_02185460 + 0xF6) = 0;
    FieldActor_RebuildAllMainGfx();
    FieldActorGfx_LoadSubSpritesheets();
}

void FieldActor_RebuildMainGfx(void) {
    void *tmpBuf;
    u16 i;
    u16 vramSlot;
    u32 vramAddr;
    u16 idx;
    FieldActor *actor;
    Ov000ActorInfo *info;

    tmpBuf = Heap_Alloc(0x8000);
    data_ov000_02200318 = data_ov000_02258760;
    data_ov000_02200314 = data_ov000_02269760;
    data_ov000_02200320 = data_ov000_0227a7e8;
    data_ov000_02200310 = data_ov000_0227afe8;
    data_ov000_0220031c = data_ov000_022305e0;
    Mem_Zero(g_FieldMainActorPalOwners, 0x22);
    Mem_Zero(data_ov000_02282bba, 10);

    *(u16 *)(g_FieldMainOamWork + 0x66) = 0;
    *(u16 *)(g_FieldMainOamWork + 0x68) = 0;

    i = 0;
    do {
        func_ov000_021e9be8(data_ov000_0227b7f8 + i * 0x80);
        i++;
    } while (i < 2);

    FieldPalAnim_ClearSlots(g_FieldMainPalAnimSlots);

    vramSlot = *(u16 *)(data_02185460 + 0xF4);
    vramAddr = *(u32 *)(g_GameFrameState + 0xEEC);
    idx = 0;
    do {
        actor = func_ov000_021e8194(idx);
        if (actor->flags_A8.bit1) {
            info = func_ov000_021e797c(actor->unk_6E);
            *(s16 *)((u8 *)actor + 0x74) = -1;
            *(u32 *)((u8 *)actor + 0x24) = 0;
            *(u32 *)((u8 *)actor + 0x28) = 0;
            *(u16 *)((u8 *)actor + 0x7A) = 0;
            *(u32 *)((u8 *)actor + 0x2C) = vramAddr;
            *(u16 *)((u8 *)actor + 0x7E) = vramSlot;
            *(u32 *)((u8 *)actor + 0x58) = 0;
            *(u32 *)((u8 *)actor + 0x50) = (u32)(data_ov000_022d57fc + idx * 0x40);

            ((FieldActorFlagsB4Split *)&actor->flags_B4)->bit17 = info->flags_00.bits.bit29;
            actor->flags_B4.bits18_21 = info->flags_00.bits.bits24_27;
            actor->flags_B4.bit22 = info->flags_00.bits.bit28;

            actor->unk_61[0] = info->unk_06;
            actor->unk_61[1] = actor->unk_61[0] + info->unk_07;

            actor->unk_88 = (u32)info->unk_04 >> 1;
            actor->unk_8A = (u32)info->unk_05 >> 1;
            *(u16 *)((u8 *)actor + 0x8C) = actor->unk_88 << 4;
            *(u16 *)((u8 *)actor + 0x8E) = actor->unk_8A << 4;

            *(u16 *)((u8 *)actor + 0x9C) = info->flags_00.bits.bits8_13;
            *(u16 *)((u8 *)actor + 0x9E) = 0;
            actor->width = (info->flags_00.bits.widthMinus1 + 1) * 8;
            actor->height = (info->flags_00.bits.heightMinus1 + 1) * 8;

            if (g_FieldGfxState.flags_00.bits.bit29) {
                if (actor->unk_64 == 0 || actor->unk_64 >= 0x14) {
                    FieldActor_LoadMainPalette(info, actor);
                } else {
                    FieldActor_AllocMainCharGfxAndPal(info, actor);
                }
            } else {
                FieldActor_AllocMainCharGfxAndPal(info, actor);
            }

            if (info->flags_00.bits.bit30) {
                u16 size;
                FieldActor_LoadMainOamGfx(actor);
                size = func_ov000_021e7a4c(actor->unk_6E, 0);
                func_ov000_021e7d0c(actor->unk_6E, 0, tmpBuf);
                Mem_Copy(tmpBuf, (void *)vramAddr, size);
                vramAddr += size;
                vramSlot += ((u32)size >> 5) / 2;
            } else if (info->flags_00.bits.bit28) {
                u32 count;
                FieldActor_LoadMainSpriteSheet(actor);
                *(s16 *)((u8 *)actor + 0x6A) = -1;
                count = info->flags_00.bits.tileCount;
                vramSlot += (count + 1) >> 1;
                vramAddr += count * 0x20;
                if (count & 1) {
                    vramAddr += 0x20;
                }
            } else {
                u32 count;
                *(s16 *)((u8 *)actor + 0x6A) = -1;
                count = info->flags_00.bits.tileCount;
                vramSlot += (count + 1) >> 1;
                vramAddr += count * 0x20;
                if (count & 1) {
                    vramAddr += 0x20;
                }
            }

            FieldActor_ApplyMapGfxFlags(actor, 0);
        }
        idx++;
    } while (idx < 0x1A);

    *(u32 *)(g_GameFrameState + 0xEEC) = vramAddr;
    *(u16 *)(data_02185460 + 0xF4) = vramSlot;
    Heap_Free(tmpBuf);
}

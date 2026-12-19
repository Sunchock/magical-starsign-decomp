#ifndef OV010_SNAPSHOT_H
#define OV010_SNAPSHOT_H

#include "types.h"

typedef struct Ov010FieldBlock {
    u8 unk_00[0x2EA7E];
    u8 arrA[6];
    u8 arrB[8];
} Ov010FieldBlock;

typedef struct Ov010Src2060 {
    u8 unk_00[0x8C];
    u16 unk_8C;
    u16 unk_8E;
    u8 unk_90[4];
    s16 unk_94;
    u16 unk_96;
    struct {
        u16 b0 : 1;
        u16 b1_2 : 2;
        u16 b3 : 1;
        u16 b4 : 1;
        u16 b5 : 1;
        u16 rest : 10;
    } flags;
} Ov010Src2060;

typedef struct Ov010Entry3 {
    u16 a;
    u16 b;
    u16 c;
} Ov010Entry3;

typedef struct Ov010Entry4 {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
} Ov010Entry4;

typedef struct Ov010Dst58ac {
    Ov010Entry3 entries[0x60];
    u8 arrA[6];
    u8 arrB[8];
    u16 unk_24E;
    u16 unk_250;
    s16 unk_252;
    u16 unk_254;
    struct {
        u16 b0 : 1;
        u16 b1 : 1;
        u16 b2 : 1;
        u16 b3 : 1;
        u16 rest : 12;
    } flags;
} Ov010Dst58ac;

typedef struct Ov010ActorState {
    s16 unk_00[6];
    u16 unk_0C[2];
    s16 pairs[2][2];
    u8 unk_18[0x28];
    u32 unk_40;
    u8 unk_44[0x28];
    u16 unk_6C;
    u16 unk_6E;
    u16 unk_70;
    u16 unk_72;
    u16 unk_74;
    s16 unk_76;
    u16 unk_78;
    u16 unk_7A;
    u16 unk_7C;
    u16 unk_7E;
    u16 unk_80;
    u16 unk_82;
    u16 unk_84;
    u16 unk_86;
    u8 unk_88[0x18];
    u16 unk_A0;
    u16 unk_A2;
    u16 unk_A4;
    u16 unk_A6;
    struct {
        u32 b0 : 1;
        u32 b1 : 1;
        u32 b2_4 : 3;
        u32 b5 : 1;
        u32 unk_6_9 : 4;
        u32 b10 : 1;
        u32 unk_11_15 : 5;
        u32 b16 : 1;
        u32 b17 : 1;
        u32 b18 : 1;
        u32 unk_19_23 : 5;
        u32 b24 : 1;
        u32 b25 : 1;
        u32 b26_27 : 2;
        u32 unk_28_29 : 2;
        u32 b30 : 1;
        u32 unk_31 : 1;
    } flagsA8;
    struct {
        u32 b0 : 1;
        u32 b1 : 1;
        u32 b2 : 1;
        u32 b3 : 1;
        u32 b4 : 1;
        u32 b5_12 : 8;
        u32 b13_17 : 5;
        u32 b18_23 : 6;
        u32 b24 : 1;
        u32 b25_29 : 5;
        u32 unk_30_31 : 2;
    } flagsAC;
    u8 unk_B0[4];
    struct {
        u32 unk_0_22 : 23;
        u32 b23 : 1;
        u32 unk_24_31 : 8;
    } flagsB4;
    u8 unk_B8[4];
} Ov010ActorState;

typedef struct Ov010PackedActor {
    s16 unk_00[6];
    s16 pairs[2][2];
    u32 unk_14;
    u16 unk_18;
    u16 unk_1A;
    u16 unk_1C;
    s16 unk_1E;
    u16 unk_20;
    u16 unk_22;
    u16 unk_24;
    u16 unk_26;
    u16 unk_28;
    u16 unk_2A;
    u16 unk_2C;
    u16 unk_2E;
    u16 unk_30;
    u16 unk_32;
    struct {
        u32 b0 : 1;
        u32 b1 : 1;
        u32 b2_4 : 3;
        u32 b5 : 1;
        u32 b6 : 1;
        u32 b7 : 1;
        u32 b8 : 1;
        u32 b9 : 1;
        u32 b10 : 1;
        u32 b11 : 1;
        u32 b12_13 : 2;
        u32 b14 : 1;
        u32 b15 : 1;
        u32 b16 : 1;
        u32 b17 : 1;
        u32 unk_18_31 : 14;
    } flags34;
    struct {
        u32 b0 : 1;
        u32 b1 : 1;
        u32 b2 : 1;
        u32 b3_10 : 8;
        u32 b11_15 : 5;
        u32 b16_21 : 6;
        u32 b22 : 1;
        u32 b23_27 : 5;
        u32 unk_28_31 : 4;
    } flags38;
} Ov010PackedActor;

extern void Mem_Copy(const void *src, void *dst, s32 size);

extern Ov010Entry4 data_02181e98[];
extern Ov010FieldBlock g_FieldGfxState;
extern Ov010Src2060 g_FieldWarpState;
extern u8 g_FieldScriptArchiveState[];
extern u8 g_FieldActorListState[];
extern u8 data_0218219c[];
extern Ov010ActorState data_0217f790[];
extern Ov010ActorState data_02180aa8[];

#endif

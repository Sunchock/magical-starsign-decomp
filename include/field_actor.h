#ifndef MAGICAL_STARSIGN_FIELD_ACTOR_H
#define MAGICAL_STARSIGN_FIELD_ACTOR_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct FieldActorSub {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x02];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u8 unk_08[0x04];
    /* 0x0C */ u16 unk_0C;
} FieldActorSub;

typedef struct FieldActor {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 subX;
    /* 0x06 */ s16 subY;
    /* 0x08 */ u8 unk_08[0x14];
    /* 0x1C */ u16 width;
    /* 0x1E */ u16 height;
    /* 0x20 */ u8 unk_20[0x18];
    /* 0x38 */ u32 unk_38;
    /* 0x3C */ u8 unk_3C[0x0A];
    /* 0x46 */ u16 unk_46;
    /* 0x48 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bits3_7 : 5;
        u16 bits8_9 : 2;
        u16 rest : 6;
    } flags_48;
    /* 0x4A */ u8 unk_4A[0x0A];
    /* 0x54 */ FieldActorSub *unk_54;
    /* 0x58 */ u8 unk_58[0x04];
    /* 0x5C */ s8 unk_5C[5];
    /* 0x61 */ u8 unk_61[0x03];
    /* 0x64 */ u16 unk_64;
    /* 0x66 */ u16 charId;
    /* 0x68 */ u8 unk_68[0x04];
    /* 0x6C */ u16 unk_6C;
    /* 0x6E */ u16 unk_6E;
    /* 0x70 */ u16 unk_70;
    /* 0x72 */ u16 unk_72;
    /* 0x74 */ u8 unk_74[0x02];
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u8 unk_78[0x04];
    /* 0x7C */ u16 unk_7C;
    /* 0x7E */ u8 unk_7E[0x0A];
    /* 0x88 */ u16 unk_88;
    /* 0x8A */ u16 unk_8A;
    /* 0x8C */ u8 unk_8C[0x04];
    /* 0x90 */ s16 unk_90;
    /* 0x92 */ u16 unk_92;
    /* 0x94 */ u16 unk_94;
    /* 0x96 */ s16 unk_96;
    /* 0x98 */ s16 unk_98;
    /* 0x9A */ s16 unk_9A;
    /* 0x9C */ u8 unk_9C[0x04];
    /* 0xA0 */ u16 unk_A0;
    /* 0xA2 */ u8 unk_A2[0x06];
    /* 0xA8 */ struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bits2_4 : 3;
        u32 bit5 : 1;
        u32 bits6_9 : 4;
        u32 bit10 : 1;
        u32 bit11 : 1;
        u32 bit12 : 1;
        u32 bit13 : 1;
        u32 bits14_15 : 2;
        u32 bit16 : 1;
        u32 bit17 : 1;
        u32 bit18 : 1;
        u32 bit19 : 1;
        u32 bit20 : 1;
        u32 bit21 : 1;
        u32 bit22 : 1;
        u32 bit23 : 1;
        u32 bit24 : 1;
        u32 bit25 : 1;
        u32 bits26_27 : 2;
        u32 bits28_29 : 2;
        u32 bit30 : 1;
        u32 bit31 : 1;
    } flags_A8;
    /* 0xAC */ struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bit2 : 1;
        u32 bit3 : 1;
        u32 bit4 : 1;
        u32 bits5_12 : 8;
        u32 bits13_17 : 5;
        u32 bits18_23 : 6;
        u32 bit24 : 1;
        u32 bits25_29 : 5;
        u32 rest : 2;
    } flags_AC;
    /* 0xB0 */ u8 unk_B0[0x04];
    /* 0xB4 */ struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bit2 : 1;
        u32 bits3_4 : 2;
        u32 bits5_7 : 3;
        u32 bits8_16 : 9;
        u32 bit17 : 1;
        u32 bits18_21 : 4;
        u32 bit22 : 1;
        u32 bit23 : 1;
        u32 bit24 : 1;
        u32 bit25 : 1;
        u32 rest : 6;
    } flags_B4;
    /* 0xB8 */ u8 unk_B8[0x04];
} FieldActor;

STATIC_ASSERT(sizeof(FieldActor) == 0xBC, FieldActor_size);

#ifdef __cplusplus
}
#endif

#endif /* MAGICAL_STARSIGN_FIELD_ACTOR_H */

#ifndef MAGICAL_STARSIGN_FIELD_H
#define MAGICAL_STARSIGN_FIELD_H

#include "file.h"
#include "gfx.h"
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef union FieldFlagsCB0 {
    u32 raw;
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bit2 : 1;
        u32 bit3 : 1;
        u32 bit4 : 1;
        u32 bit5 : 1;
        u32 bit6 : 1;
        u32 bit7 : 1;
        u32 bit8 : 1;
        u32 bit9 : 1;
        u32 bits10_13 : 4;
        u32 bit14 : 1;
        u32 bit15 : 1;
        u32 bits16_17 : 2;
        u32 bits18_19 : 2;
        u32 bit20 : 1;
        u32 bit21 : 1;
        u32 bit22 : 1;
        u32 bit23 : 1;
        u32 bit24 : 1;
        u32 bit25 : 1;
        u32 bit26 : 1;
        u32 bits27_30 : 4;
        u32 bit31 : 1;
    } bits;
} FieldFlagsCB0;

typedef struct FieldState {
    /* 0x000 */ u32 flags_00;
    /* 0x004 */ u8 unk_04[0x06];
    /* 0x00A */ u16 mapId;
    /* 0x00C */ s16 partyPosX[6];
    /* 0x018 */ s16 partyPosY[6];
    /* 0x024 */ u16 partyDir[6];
    /* 0x030 */ u8 unk_30[0x1B4];
    /* 0x1E4 */ u32 flags_1E4;
    /* 0x1E8 */ u8 unk_1E8[0x724];
    /* 0x90C */ u32 flags_90C;
    /* 0x910 */ u8 unk_910[0x154];
    /* 0xA64 */ u32 flags_A64;
    /* 0xA68 */ u8 unk_A68[0x1A0];
    /* 0xC08 */ void *unk_C08;
    /* 0xC0C */ u8 unk_C0C[0x2C];
    /* 0xC38 */ void *unk_C38;
    /* 0xC3C */ u8 unk_C3C[0x6C];
    /* 0xCA8 */ u32 unk_CA8;
    /* 0xCAC */ u32 unk_CAC;
    /* 0xCB0 */ FieldFlagsCB0 flags_CB0;
    /* 0xCB4 */ u32 flags_CB4;
    /* 0xCB8 */ u8 unk_CB8[0x1C];
    /* 0xCD4 */ const u8 *mainScriptPtr;
    /* 0xCD8 */ const u8 *curInstrPtr;
    /* 0xCDC */ const u8 *activeScriptPtr;
} FieldState;

typedef struct FieldWarpState {
    /* 0x000 */ u8 unk_00[0x8C];
    /* 0x08C */ u16 unk_8C;
    /* 0x08E */ u16 unk_8E;
    /* 0x090 */ u8 unk_90[0x08];
    /* 0x098 */ struct {
        u16 bit0 : 1;
        u16 bits1_4 : 4;
        u16 bit5 : 1;
        u16 bit6 : 1;
        u16 rest : 9;
    } flags_98;
    /* 0x09A */ u8 unk_9A[0x52];
    /* 0x0EC */ s16 unk_EC;
    /* 0x0EE */ s16 unk_EE;
    /* 0x0F0 */ s16 unk_F0;
    /* 0x0F2 */ s16 unk_F2;
    /* 0x0F4 */ s16 unk_F4;
    /* 0x0F6 */ s16 unk_F6;
    /* 0x0F8 */ u8 unk_F8[0x34];
    /* 0x12C */ u32 flags_12C;
} FieldWarpState;

typedef struct FieldScriptArchiveState {
    /* 0x000 */ u8 unk_00[0xDC];
    /* 0x0DC */ u32 mapBytecodeOffset;
    /* 0x0E0 */ u32 commonBytecodeSize;
    /* 0x0E4 */ u32 commonMsgSize;
    /* 0x0E8 */ u32 unk_E8;
    /* 0x0EC */ s16 unk_EC;
    /* 0x0EE */ u16 unk_EE;
    /* 0x0F0 */ u16 unk_F0;
} FieldScriptArchiveState;

typedef struct FieldFadeState {
    /* 0x00 */ u8 unk_00[0x06];
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ Vec2s unk_16;
    /* 0x1A */ union {
        u16 raw;
        struct {
            u16 bits0_2 : 3;
            u16 bit3 : 1;
            u16 bit4 : 1;
            u16 bit5 : 1;
            u16 bit6 : 1;
            u16 rest : 9;
        } bits;
    } flags_1A;
} FieldFadeState;

typedef struct FieldMapState {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u16 mapId;
    /* 0x0A */ u16 subMapId;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ u8 unk_10[0x0A];
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ u16 unk_22;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ s16 unk_28;
} FieldMapState;

typedef struct MapSlotInfo {
    /* 0x00 */ union {
        u16 raw;
        struct {
            u16 pagesXMinus1 : 3;
            u16 pagesYMinus1 : 3;
            u16 scrollModeX : 3;
            u16 scrollModeY : 3;
            u16 bit12 : 1;
            u16 bit13 : 1;
            u16 rest : 2;
        } bits;
    } dims;
    /* 0x02 */ s8 speedX;
    /* 0x03 */ s8 speedY;
} MapSlotInfo;

typedef union FieldGfxBankFlags {
    u32 raw;
    struct {
        u32 mode : 2;
        u32 eva : 5;
        u32 evb : 5;
        u32 evy : 4;
        u32 b16 : 1;
        u32 b17 : 1;
        u32 b18 : 1;
        u32 b19 : 1;
        u32 b20 : 1;
        u32 b21 : 1;
        u32 b22 : 1;
        u32 b23 : 1;
        u32 activeSlot : 2;
        u32 bit26 : 1;
        u32 rest : 5;
    } bits;
} FieldGfxBankFlags;

typedef union FieldGfxScrollFlags {
    u32 raw;
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 rest : 30;
    } bits;
} FieldGfxScrollFlags;

typedef struct FieldGfxState {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 mode : 4;
            u32 bit4 : 1;
            u32 bit5 : 1;
            u32 bit6 : 1;
            u32 bit7 : 1;
            u32 bits8_11 : 4;
            u32 bits12_15 : 4;
            u32 bits16_19 : 4;
            u32 bits20_23 : 4;
            u32 bits24_25 : 2;
            u32 bits26_27 : 2;
            u32 bit28 : 1;
            u32 bit29 : 1;
            u32 rest : 2;
        } bits;
    } flags_00;
    /* 0x04 */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 bit1 : 1;
            u16 bit2 : 1;
            u16 bit3 : 1;
            u16 bits4_5 : 2;
            u16 bits6_7 : 2;
            u16 rest : 8;
        } bits;
    } flags_04;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ FieldGfxBankFlags flags_08;
    /* 0x0C */ FieldGfxScrollFlags flags_0C;
    /* 0x10 */ MapSlotInfo mainSlots[3];
    /* 0x1C */ FieldGfxBankFlags flags_1C;
    /* 0x20 */ FieldGfxScrollFlags flags_20;
    /* 0x24 */ MapSlotInfo subSlots[3];
    /* 0x30 */ void *unk_30;
    /* 0x34 */ void *unk_34;
} FieldGfxState;

STATIC_ASSERT(sizeof(FieldGfxState) == 0x38, FieldGfxState_size);

typedef struct FieldCtrlState {
    /* 0x000 */ u8 unk_00[0xEC];
    /* 0x0EC */ vu16 unk_EC;
    /* 0x0EE */ vu16 unk_EE;
    /* 0x0F0 */ vu16 unk_F0;
    /* 0x0F2 */ vu16 unk_F2;
    /* 0x0F4 */ vu16 unk_F4;
    /* 0x0F6 */ vu16 unk_F6;
    /* 0x0F8 */ s16 unk_F8;
    /* 0x0FA */ s16 unk_FA;
    /* 0x0FC */ s16 unk_FC;
    /* 0x0FE */ s16 unk_FE;
    /* 0x100 */ u8 unk_100[0x2C];
    /* 0x12C */ union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 bit1 : 1;
            u32 bit2 : 1;
            u32 bit3 : 1;
            u32 bit4 : 1;
            u32 bit5 : 1;
            u32 bit6 : 1;
            u32 bit7 : 1;
            u32 bit8 : 1;
            u32 bit9 : 1;
            u32 bit10 : 1;
            u32 bit11 : 1;
            u32 bit12 : 1;
            u32 bit13 : 1;
            u32 rest : 18;
        } bits;
    } flags_12C;
} FieldCtrlState;

STATIC_ASSERT(sizeof(FieldCtrlState) == 0x130, FieldCtrlState_size);

typedef struct FieldEventPalFade {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_0C;
} FieldEventPalFade;

typedef struct FieldEventState {
    /* 0x00 */ u8 unk_00[0x0C];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u8 unk_12[0x2A];
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ u8 unk_42[0x06];
    /* 0x48 */ FieldEventPalFade mainPalFade;
    /* 0x56 */ FieldEventPalFade subPalFade;
    /* 0x64 */ u8 unk_64[0x04];
    /* 0x68 */ u16 unk_68;
    /* 0x6A */ u16 unk_6A;
    /* 0x6C */ u16 unk_6C;
    /* 0x6E */ u16 unk_6E;
    /* 0x70 */ u16 unk_70;
    /* 0x72 */ u16 unk_72;
    /* 0x74 */ u16 unk_74;
    /* 0x76 */ u16 unk_76;
    /* 0x78 */ u16 unk_78;
    /* 0x7A */ u16 unk_7A;
    /* 0x7C */ u16 unk_7C;
    /* 0x7E */ u16 unk_7E;
    /* 0x80 */ u16 unk_80;
    /* 0x82 */ u16 unk_82;
    /* 0x84 */ u16 unk_84;
    /* 0x86 */ u16 unk_86;
    /* 0x88 */ s16 speakerActorIdx;
    /* 0x8A */ s16 unk_8A;
    /* 0x8C */ s16 unk_8C;
    /* 0x8E */ u8 unk_8E[0x02];
    /* 0x90 */ u16 unk_90;
    /* 0x92 */ u16 unk_92;
    /* 0x94 */ u16 unk_94;
    /* 0x96 */ u16 unk_96;
    /* 0x98 */ u16 unk_98;
    /* 0x9A */ u8 unk_9A[0x04];
    /* 0x9E */ u16 unk_9E;
    /* 0xA0 */ u16 unk_A0;
    /* 0xA2 */ u16 unk_A2;
    /* 0xA4 */ u8 unk_A4[0x02];
    /* 0xA6 */ u16 unk_A6;
} FieldEventState;

STATIC_ASSERT(sizeof(FieldEventState) == 0xA8, FieldEventState_size);

typedef struct FieldTransitionState {
    /* 0x00 */ u8 unk_00[0xEC];
    /* 0xEC */ u16 unk_EC;
    /* 0xEE */ u16 unk_EE;
    /* 0xF0 */ u16 unk_F0;
    /* 0xF2 */ u16 unk_F2;
    /* 0xF4 */ u16 unk_F4;
    /* 0xF6 */ u8 unk_F6[0x02];
    /* 0xF8 */ u16 unk_F8;
    /* 0xFA */ u8 unk_FA[0x02];
    /* 0xFC */ s16 unk_FC;
    /* 0xFE */ s16 unk_FE;
} FieldTransitionState;

STATIC_ASSERT(sizeof(FieldTransitionState) == 0x100, FieldTransitionState_size);

typedef struct FieldMapRenderState {
    /* 0x000 */ u8 unk_00[0x1E4];
    /* 0x1E4 */ union {
        u32 raw;
        struct {
            u32 bits0_3 : 4;
            u32 bit4 : 1;
            u32 bit5 : 1;
            u32 bits6_7 : 2;
            u32 bit8 : 1;
            u32 bit9 : 1;
            u32 bit10 : 1;
            u32 bit11 : 1;
            u32 rest : 20;
        } bits;
    } flags_1E4;
    /* 0x1E8 */ u8 unk_1E8[0x0C];
    /* 0x1F4 */ u32 flags_1F4;
} FieldMapRenderState;

typedef struct FieldWorkState {
    /* 0x000 */ u8 unk_00[0x90C];
    /* 0x90C */ union {
        u32 raw;
        struct {
            u32 unk_0 : 31;
            u32 bit31 : 1;
        } bits;
    } flags_90C;
    /* 0x910 */ union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 bit1 : 1;
            u32 bit2 : 1;
            u32 rest : 29;
        } bits;
    } flags_910;
    /* 0x914 */ const void *unk_914;
} FieldWorkState;

typedef struct FieldSubState {
    /* 0x000 */ u8 unk_00[0xA64];
    /* 0xA64 */ volatile union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 bit1 : 1;
            u32 bit2 : 1;
            u32 bit3 : 1;
            u32 rest : 28;
        } bits;
    } flags_A64;
} FieldSubState;

typedef struct FieldRect16 {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
} FieldRect16;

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
    /* 0x04 */ u8 unk_04[0x18];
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
    /* 0x9A */ u16 unk_9A;
    /* 0x9C */ u8 unk_9C[0x0C];
    /* 0xA8 */ struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bits2_4 : 3;
        u32 bit5 : 1;
        u32 bits6_9 : 4;
        u32 bit10 : 1;
        u32 bit11 : 1;
        u32 bits12_23 : 12;
        u32 bit24 : 1;
        u32 bits25_27 : 3;
        u32 bits28_29 : 2;
        u32 bit30 : 1;
        u32 bit31 : 1;
    } flags_A8;
    /* 0xAC */ struct {
        u32 bit0 : 1;
        u32 bits1_3 : 3;
        u32 bit4 : 1;
        u32 rest : 27;
    } flags_AC;
    /* 0xB0 */ u8 unk_B0[0x04];
    /* 0xB4 */ struct {
        u32 bits0_17 : 18;
        u32 bits18_21 : 4;
        u32 rest : 10;
    } flags_B4;
    /* 0xB8 */ u8 unk_B8[0x04];
} FieldActor;

STATIC_ASSERT(sizeof(FieldActor) == 0xBC, FieldActor_size);

typedef struct FieldWarpEntry {
    /* 0x00 */ struct {
        u32 xOff : 5;
        u32 yOff : 5;
        u32 dir : 4;
        u32 arg1 : 2;
        u32 arg5 : 5;
        u32 arg6 : 5;
        u32 rest : 6;
    } bits;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u16 mapId;
    /* 0x0A */ u8 x;
    /* 0x0B */ u8 y;
} FieldWarpEntry;

typedef struct FieldMapEntry {
    /* 0x00 */ u32 unk_0_23 : 24;
    /* 0x00 */ u32 unk_24_25 : 2;
    /* 0x00 */ u32 unk_26_31 : 6;
} FieldMapEntry;

typedef struct FieldMapTileAttr {
    u16 encounterTier : 2;
    u16 areaIdx : 2;
    u16 bits4_9 : 6;
    u16 bit10 : 1;
    u16 bit11 : 1;
    u16 rest : 4;
} FieldMapTileAttr;

typedef union FieldDialogFlags30 {
    u16 raw;
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 bit4 : 1;
        u16 bit5 : 1;
        u16 bit6 : 1;
        u16 bit7 : 1;
        u16 bits8_9 : 2;
        u16 bit10 : 1;
        u16 bit11 : 1;
        u16 bit12 : 1;
        u16 bits13_14 : 2;
        u16 bit15 : 1;
    } bits;
} FieldDialogFlags30;

typedef struct FieldDialogueState {
    /* 0x00 */ u8 unk_00[0x04];
    /* 0x04 */ u16 waitTimer;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 unk_0A[0x06];
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u16 unk_16;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ u16 unk_22;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ s16 unk_2E;
    /* 0x30 */ FieldDialogFlags30 flags_30;
    /* 0x32 */ u8 unk_32[0x58];
    /* 0x8A */ s16 unk_8A;
    /* 0x8C */ s16 unk_8C;
} FieldDialogueState;

typedef struct FieldDialogRenderState {
    /* 0x00 */ u8 unk_00[0x6C];
    /* 0x6C */ u16 zeroChar;
    /* 0x6E */ u8 unk_6E[0x08];
    /* 0x76 */ u16 unk_76;
    /* 0x78 */ u16 unk_78;
    /* 0x7A */ u16 unk_7A;
    /* 0x7C */ u8 unk_7C[0x04];
    /* 0x80 */ u16 unk_80;
    /* 0x82 */ union {
        u16 raw;
        struct {
            u16 bits0_6 : 7;
            u16 bit7 : 1;
            u16 rest : 8;
        } bits;
    } flags_82;
} FieldDialogRenderState;

typedef struct FieldDialogMiscState {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ union {
        u16 raw;
        struct {
            u16 bits0_4 : 5;
            u16 bit5 : 1;
            u16 rest : 10;
        } bits;
    } flags_78;
    /* 0x7A */ u8 unk_7A[0x7E];
    /* 0xF8 */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 unk_1_3 : 3;
            u16 bit4 : 1;
            u16 rest : 11;
        } bits;
    } flags_F8;
} FieldDialogMiscState;

typedef struct FieldOverlayFlagA {
    /* 0x00 */ u8 unk_00[0x8C];
    /* 0x8C */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_8C;
} FieldOverlayFlagA;

typedef struct FieldOverlayFlagB {
    /* 0x00 */ u8 unk_00[0x06];
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u8 unk_08[0x28];
    /* 0x30 */ union {
        u16 raw;
        struct {
            u16 bits0_12 : 13;
            u16 bits13_14 : 2;
            u16 bit15 : 1;
        } bits;
    } flags_30;
    /* 0x32 */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u16 unk_36;
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_3A;
} FieldOverlayFlagB;

typedef struct FieldMapSubState {
    /* 0x00 */ u8 unk_00[0xEC];
    /* 0xEC */ s16 unk_EC;
    /* 0xEE */ u8 unk_EE[0x04];
    /* 0xF2 */ u16 unk_F2;
    /* 0xF4 */ u8 unk_F4[0x0A];
    /* 0xFE */ u16 unk_FE;
} FieldMapSubState;

typedef struct FieldPadExtState {
    /* 0x00 */ u16 trig;
    /* 0x02 */ u16 held;
    /* 0x04 */ u8 unk_04[0x10];
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u8 unk_16[0x24];
    /* 0x3A */ u16 unk_3A;
    /* 0x3C */ u8 unk_3C[0x8A];
    /* 0xC6 */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_C6;
} FieldPadExtState;

typedef struct FieldDialogBufSub {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u16 unk_46;
    /* 0x48 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 rest : 14;
    } flags_48;
} FieldDialogBufSub;

typedef struct FieldDialogBuf {
    /* 0x0000 */ u32 unk_00;
    /* 0x0004 */ u32 unk_04;
    /* 0x0008 */ const u16 *textPtr;
    /* 0x000C */ u8 unk_000C[0x1038];
    /* 0x1044 */ FieldDialogBufSub sub[8];
    /* 0x1294 */ u16 unk_1294;
    /* 0x1296 */ u16 unk_1296;
    /* 0x1298 */ u16 unk_1298;
    /* 0x129A */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 bit4 : 1;
        u16 unk_5_15 : 11;
    } flags_129A;
    /* 0x129C */ s16 startX;
    /* 0x129E */ s16 startY;
    /* 0x12A0 */ u16 curX;
    /* 0x12A2 */ s16 curY;
    /* 0x12A4 */ u16 unk_12A4[8];
    /* 0x12B4 */ u16 unk_12B4;
    /* 0x12B6 */ s16 voiceSeId;
    /* 0x12B8 */ u16 voiceInterval;
    /* 0x12BA */ u16 pad_12BA;
    /* 0x12BC */ u32 charTick;
    /* 0x12C0 */ u16 textColor;
    /* 0x12C2 */ u16 charsPerStep;
    /* 0x12C4 */ u16 unk_12C4;
    /* 0x12C6 */ u16 lineWrapCount;
    /* 0x12C8 */ u16 unk_12C8;
    /* 0x12CA */ u16 unk_12CA;
    /* 0x12CC */ u16 unk_12CC;
    /* 0x12CE */ u16 unk_12CE;
    /* 0x12D0 */ u16 unk_12D0;
    /* 0x12D2 */ u16 unk_12D2;
    /* 0x12D4 */ u16 unk_12D4;
    /* 0x12D6 */ u16 unk_12D6;
    /* 0x12D8 */ u16 unk_12D8;
    /* 0x12DA */ u16 unk_12DA;
    /* 0x12DC */ u16 unk_12DC;
    /* 0x12DE */ u16 unk_12DE;
    /* 0x12E0 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 bit4 : 1;
        u16 bit5 : 1;
        u16 bit6 : 1;
        u16 bit7 : 1;
        u16 bits_8_9 : 2;
        u16 bit10 : 1;
        u16 bit11 : 1;
        u16 bit12 : 1;
        u16 bit13 : 1;
        u16 bit14 : 1;
        u16 bit15 : 1;
    } flags_12E0;
} FieldDialogBuf;

typedef struct FieldBubbleSubB {
    /* 0x00 */ u8 unk_00[0x04];
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_0C;
    /* 0x0E */ u16 unk_0E;
} FieldBubbleSubB;

typedef struct FieldBubbleSubA {
    /* 0x00 */ FieldBubbleSubB *unk_00;
    /* 0x04 */ u8 unk_04[0x04];
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ const u16 *textPtr;
    /* 0x14 */ u16 textBuf[0x3C];
    /* 0x8C */ s16 startX;
    /* 0x8E */ s16 startY;
    /* 0x90 */ u16 curX;
    /* 0x92 */ s16 curY;
    /* 0x94 */ u16 textColor;
    /* 0x96 */ u16 charsPerStep;
    /* 0x98 */ u16 unk_98;
    /* 0x9A */ u16 unk_9A;
    /* 0x9C */ u16 unk_9C;
    /* 0x9E */ u16 unk_9E;
    /* 0xA0 */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_A0;
    /* 0xA2 */ u16 unk_A2;
} FieldBubbleSubA;

typedef struct FieldBubbleState {
    /* 0x000 */ FieldBubbleSubA subA[18];
    /* 0xB88 */ FieldBubbleSubA *unk_B88;
    /* 0xB8C */ FieldBubbleSubB subB[18];
    /* 0xCAC */ s16 unk_CAC;
    /* 0xCAE */ s16 unk_CAE;
    /* 0xCB0 */ s16 unk_CB0;
    /* 0xCB2 */ s16 unk_CB2;
    /* 0xCB4 */ u16 unk_CB4[8];
    /* 0xCC4 */ u16 unk_CC4;
    /* 0xCC6 */ u16 unk_CC6;
    /* 0xCC8 */ u16 unk_CC8;
    /* 0xCCA */ u16 unk_CCA;
    /* 0xCCC */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 rest : 14;
    } flags_CCC;
} FieldBubbleState;

typedef struct FieldActiveObjState {
    /* 0x000 */ u8 unk_00[0xC2];
    /* 0x0C2 */ u16 unk_C2;
    /* 0x0C4 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 rest : 13;
    } flags_C4;
    /* 0x0C6 */ u16 unk_C6;
    /* 0x0C8 */ u8 unk_C8[0xCDC];
    /* 0xDA4 */ FieldBubbleSubA *unk_DA4;
} FieldActiveObjState;

extern FieldGfxState g_FieldGfxState;
extern MapSlotInfo g_MapSlotBankA[];
extern MapSlotInfo g_MapSlotBankB[];
extern FieldTransitionState g_FieldTransitionState;
extern FieldFadeState g_FieldFadeState;
extern FieldCtrlState g_FieldCtrlState;
extern FieldMapState g_FieldMapState;
extern FieldState g_FieldState;
extern FieldWarpState g_FieldWarpState;
extern FieldScriptArchiveState g_FieldScriptArchiveState;
extern FieldEventState g_FieldEventState;
extern FieldSubState g_FieldSubState;
extern FieldMapRenderState g_FieldMapRenderState;
extern FieldWorkState g_FieldWorkState;
extern FieldDialogueState g_FieldDialogueState;
extern FieldDialogRenderState g_FieldDialogRenderState;
extern FieldDialogMiscState g_FieldDialogMiscState;
extern FieldOverlayFlagA g_FieldOverlayFlagA;
extern FieldOverlayFlagB g_FieldOverlayFlagB;
extern FieldMapSubState g_FieldMapSubState;
extern FieldActiveObjState data_02183660;
extern u8 g_FieldMainPalWork[];
extern u8 g_FieldSubPalWork[];
extern u8 g_FieldMainPalBackup[];
extern u8 g_FieldSubPalBackup[];

void Field_Main(void);
void Field_RunSession(void);
void Field_RunMainLoop(void);
void Field_SavePartyPositions(void);
void Field_ExitCleanup(void);
void Field_LoadMapScriptsAndDialogues(void);

void Map_LoadEventData(u32 mapId, s32 type, void *dst);
void Map_OpenArchives(void);

#ifdef __cplusplus
}
#endif

#endif /* MAGICAL_STARSIGN_FIELD_H */

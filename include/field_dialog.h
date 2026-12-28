#ifndef MAGICAL_STARSIGN_FIELD_DIALOG_H
#define MAGICAL_STARSIGN_FIELD_DIALOG_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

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
    /* 0x0C8 */ u8 unk_C8[0x150];
    /* 0x218 */ u32 flags_218;
    /* 0x21C */ u8 unk_21C[0xB88];
    /* 0xDA4 */ FieldBubbleSubA *unk_DA4;
} FieldActiveObjState;

extern FieldDialogueState g_FieldDialogueState;
extern FieldDialogRenderState g_FieldDialogRenderState;
extern FieldDialogMiscState g_FieldDialogMiscState;
extern FieldActiveObjState g_FieldActiveObjState;
extern const u16 *g_DialogTokenPtr;

#ifdef __cplusplus
}
#endif

#endif /* MAGICAL_STARSIGN_FIELD_DIALOG_H */

#ifndef MAGICAL_STARSIGN_FIELD_CORE_H
#define MAGICAL_STARSIGN_FIELD_CORE_H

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
    /* 0x090 */ u8 unk_90[0x04];
    /* 0x094 */ s16 unk_94;
    /* 0x096 */ u8 unk_96[0x02];
    /* 0x098 */ struct {
        u16 bit0 : 1;
        u16 bits1_4 : 4;
        u16 bit5 : 1;
        u16 bit6 : 1;
        u16 bit7 : 1;
        u16 bit8 : 1;
        u16 bit9 : 1;
        u16 rest : 6;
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
    /* 0x8E */ u16 unk_8E;
    /* 0x90 */ u16 unk_90;
    /* 0x92 */ u16 unk_92;
    /* 0x94 */ u16 unk_94;
    /* 0x96 */ u16 unk_96;
    /* 0x98 */ u16 unk_98;
    /* 0x9A */ u8 unk_9A[0x04];
    /* 0x9E */ u16 unk_9E;
    /* 0xA0 */ u16 unk_A0;
    /* 0xA2 */ u16 unk_A2;
    /* 0xA4 */ u16 unk_A4;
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

typedef struct FieldWorkState {
    /* 0x000 */ u8 unk_00[0x90C];
    /* 0x90C */ union {
        u32 raw;
        struct {
            u32 bits0_14 : 15;
            u32 bit15 : 1;
            u32 bit16 : 1;
            u32 bits17_22 : 6;
            u32 bit23 : 1;
            u32 bit24 : 1;
            u32 bits25_30 : 6;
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

typedef struct FieldOverlayFlagA {
    /* 0x00 */ u8 unk_00[0x7C];
    /* 0x7C */ s16 unk_7C;
    /* 0x7E */ u16 templateCount;
    /* 0x80 */ u16 pathACount;
    /* 0x82 */ u16 pathBCount;
    /* 0x84 */ u16 frameCounter;
    /* 0x86 */ u16 drawCounter;
    /* 0x88 */ u16 activeParticleCount;
    /* 0x8A */ u16 maxParticleCount;
    /* 0x8C */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 rest : 14;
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
        u16 bit1 : 1;
        u16 rest : 14;
    } flags_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u16 unk_36;
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_3A;
} FieldOverlayFlagB;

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

extern FieldTransitionState g_FieldTransitionState;
extern FieldFadeState g_FieldFadeState;
extern FieldCtrlState g_FieldCtrlState;
extern FieldState g_FieldState;
extern FieldWarpState g_FieldWarpState;
extern FieldScriptArchiveState g_FieldScriptArchiveState;
extern FieldEventState g_FieldEventState;
extern FieldSubState g_FieldSubState;
extern FieldWorkState g_FieldWorkState;
extern FieldOverlayFlagA g_FieldOverlayFlagA;
extern FieldOverlayFlagB g_FieldOverlayFlagB;

void Field_Main(void);
void Field_RunSession(void);
void Field_RunMainLoop(void);
void Field_SavePartyPositions(void);
void Field_ExitCleanup(void);
void Field_LoadMapScriptsAndDialogues(void);

#ifdef __cplusplus
}
#endif

#endif /* MAGICAL_STARSIGN_FIELD_CORE_H */

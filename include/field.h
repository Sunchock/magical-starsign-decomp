#ifndef MAGICAL_STARSIGN_FIELD_H
#define MAGICAL_STARSIGN_FIELD_H

#include "file.h"
#include "gfx.h"
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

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
    /* 0xA68 */ u8 unk_A68[0x240];
    /* 0xCA8 */ u32 unk_CA8;
    /* 0xCAC */ u32 unk_CAC;
    /* 0xCB0 */ u32 flags_CB0;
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
    /* 0x090 */ u8 unk_90[0x5C];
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

extern FieldGfxState g_FieldGfxState;
extern MapSlotInfo g_MapSlotBankA[];
extern MapSlotInfo g_MapSlotBankB[];
extern FieldFadeState g_FieldFadeState;
extern FieldCtrlState g_FieldCtrlState;
extern FieldMapState g_FieldMapState;
extern FieldState g_FieldState;
extern FieldWarpState g_FieldWarpState;
extern FieldScriptArchiveState g_FieldScriptArchiveState;
extern u8 data_02182260[];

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

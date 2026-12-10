#ifndef MAGICAL_STARSIGN_FIELD_H
#define MAGICAL_STARSIGN_FIELD_H

#include "file.h"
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
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ u16 unk_10;
    /* 0x012 */ u8 unk_12[0x08];
    /* 0x01A */ u16 flags_1A;
} FieldFadeState;

extern FieldState data_02181660;
extern FieldWarpState data_02182060;
extern FieldScriptArchiveState data_02182160;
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

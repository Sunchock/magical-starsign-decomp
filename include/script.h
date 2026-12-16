#ifndef MAGICAL_STARSIGN_SCRIPT_H
#define MAGICAL_STARSIGN_SCRIPT_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ScriptVMContext {
    /* 0x00 */ u8 unk_00[0x90];
    /* 0x90 */ u16 sp;
    /* 0x92 */ u16 eventIndex;
    /* 0x94 */ u16 savedSp;
    /* 0x96 */ u16 waitFrames;
    /* 0x98 */ u16 unk_98;
    /* 0x9A */ u16 flags;
} ScriptVMContext;

typedef struct ScriptVMContextBits {
    /* 0x00 */ u8 unk_00[0x9A];
    /* 0x9A */ u16 state : 3;
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6 : 1;
    u16 b7_8 : 2;
    u16 b9 : 1;
    u16 rest : 6;
} ScriptVMContextBits;

typedef struct ScriptVMPcHolder {
    /* 0x000 */ u8 unk_00[0xC8C];
    /* 0xC8C */ u16 *pcPtr;
} ScriptVMPcHolder;

typedef struct ScriptArchiveState {
    /* 0x00 */ u8 unk_00[0xDC];
    /* 0xDC */ s32 mapBytecodeOffset;
    /* 0xE0 */ s32 commonBytecodeSize;
} ScriptArchiveState;

typedef struct DialogueArchiveState {
    /* 0x00 */ u8 unk_00[0xE4];
    /* 0xE4 */ s32 mapMsgHeaderSize;
    /* 0xE8 */ s32 commonMsgSize;
} DialogueArchiveState;

typedef s32 (*ScriptSyscallFunc)(s32 *args);

extern ScriptVMPcHolder g_ScriptVMPcHolder;
extern ScriptVMContext g_ScriptVM;
extern s32 g_ScriptVMVars[];
extern u16 data_021832e0[];
extern ScriptArchiveState data_ov000_02342360;
extern DialogueArchiveState data_ov000_02360360;

void ScriptVM_FetchInstruction(const u8 *code, u8 *outBytes, u16 *pc);
void ScriptVM_Execute(const u8 *code, u16 *pc);
void ScriptVM_Update(void);
void ScriptVM_InitContext(const u8 *code, u16 eventIndex);
s32 ScriptVM_End(void);
u8 ScriptVM_GetSyscallArgCount(s32 syscallId);
s32 ScriptVM_CallSyscall(u32 syscallId, s32 *args);

void Script_StartEvent(s32 eventId);
void Script_GetEventBytecode(s32 eventId, const u8 **outPtr, u16 *outPc);
void Script_LoadMapBytecode(s32 mapId, u8 *dst);
void Script_InitArchiveHeaders(void);
void func_ov000_021cc14c(u8 *dst);
void func_ov000_021cc01c(u8 *dst);
const void *func_ov000_021cbf30(s32 index);
const u8 *func_ov000_021cbf14(s32 entryIndex, s32 subIndex);
s32 func_ov000_021cbf04(s32 a, s32 b);
const char *Dialogue_GetLocalizedFilePath(void);
void Dialogue_LoadMapMessages(s32 mapId, u8 *dst);
const u8 *Script_GetCommonBytecodePtr(void);
void Script_GetMapSlotBytecode(u16 arg0, u32 slot, const u8 **outPtr, u16 *outPc);
u32 Script_GetMapSlotFlags(u16 arg0, s32 slot, u16 mask);
const u8 *Dialogue_GetCommonMessagePtr(s32 index);
const u8 *Dialogue_GetMapMessagePtr(s32 index);
u16 func_ov000_021cbdb4(void);
u16 func_ov000_021cbd90(void);

#ifdef __cplusplus
}
#endif

#endif /* MAGICAL_STARSIGN_SCRIPT_H */

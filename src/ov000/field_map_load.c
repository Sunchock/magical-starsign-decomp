#include "types.h"
#include "field_core.h"
#include "field_map.h"
#include "field_dialog.h"
#include "script.h"
#include "game_state.h"
#include "file.h"

extern u8 g_FieldMainPalFade[];
extern const u8 *g_FieldScriptWork[];
extern u8 g_FieldBubbleState[];
extern const char data_ov000_021f8e0c[];
extern const char data_ov000_021f8e28[];
extern const char data_ov000_021f8e44[];
extern const char data_ov000_021f8e60[];
extern const char data_ov000_021f8e7c[];
extern u8 g_FieldDialogBuf[];
extern u8 g_FieldSndFadeChannels[];
extern u8 data_ov000_0222ff94[];
extern u8 g_MapEventDataA[];
extern u8 g_MapEventDataB[];
extern u8 g_MapScriptBuf[];
extern u8 g_CommonScriptBuf[];
extern u8 g_MapMessageBuf[];
extern u8 data_ov000_0236a44c[];

extern void func_ov000_021bc770(u32 slot);
extern void func_ov000_021cb14c(void *arg0);
extern void func_ov000_021cb164(void *arg0);
extern void func_ov000_021cb1e0(void *arg0);
extern void func_ov000_021cb2e8(void *arg0);
extern void func_ov000_021cb440(void *arg0, s32 arg1);
extern void func_ov000_021cb528(void *arg0);
extern void Field_RestoreMapEventFlags(void);
extern void FieldEff_ResetAll(void);
extern void FieldParticle_ResetSystem(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

const u8 *Script_GetCommonBytecodePtr(void) {
    return g_CommonScriptBuf + data_ov000_02342360.commonBytecodeSize;
}

void Script_GetMapSlotBytecode(u16 arg0, u32 slot, const u8 **outPtr, u16 *outPc) {
    (void)arg0;
    if (data_ov000_02342360.mapBytecodeOffset == 0) {
        *outPtr = NULL;
        *outPc = 0;
        return;
    }
    *outPtr = g_MapScriptBuf + data_ov000_02342360.mapBytecodeOffset;
    *outPc = ((u16 *)g_MapScriptBuf)[slot + 1] & 0x3FFF;
    if (((s16 *)g_MapScriptBuf)[slot + 1] == -1) {
        *outPtr = NULL;
        *outPc = 0;
    }
}

u32 Script_GetMapSlotFlags(u16 arg0, s32 slot, u16 mask) {
    (void)arg0;
    return mask & ((u16 *)g_MapScriptBuf)[slot + 1];
}

const u8 *Dialogue_GetCommonMessagePtr(s32 index) {
    return data_ov000_0236a44c + data_ov000_02360360.commonMsgSize + ((u32 *)data_ov000_0236a44c)[index];
}

const u8 *Dialogue_GetMapMessagePtr(s32 index) {
    if (data_ov000_02360360.mapMsgHeaderSize == 0) {
        return NULL;
    }
    return g_MapMessageBuf + data_ov000_02360360.mapMsgHeaderSize + ((u16 *)g_MapMessageBuf)[index];
}

u16 func_ov000_021cbdb4(void) {
    return *(u16 *)(data_ov000_0236a44c + data_ov000_02360360.commonMsgSize);
}

u16 func_ov000_021cbd90(void) {
    if (data_ov000_02360360.mapMsgHeaderSize == 0) {
        return 0;
    }
    return *(u16 *)(g_MapMessageBuf + data_ov000_02360360.mapMsgHeaderSize);
}

const char *Dialogue_GetLocalizedFilePath(void) {
    switch (g_GameState.flags.bits.language) {
    case 0:
        return data_ov000_021f8e60;
    case 1:
        return data_ov000_021f8e7c;
    case 2:
        return data_ov000_021f8e0c;
    case 3:
        return data_ov000_021f8e28;
    case 4:
        return data_ov000_021f8e44;
    default:
        g_GameState.flags.bits.language = 0;
        return data_ov000_021f8e60;
    }
}

void Field_LoadMapScriptsAndDialogues(void) {
    u16 prevUnk8;

    prevUnk8 = g_FieldGfxState.flags_00.bits.bits8_11;
    Map_LoadEventData(g_FieldMapState.mapId, 7, g_MapEventDataA);
    Map_LoadEventData(g_FieldMapState.mapId, 4, g_MapEventDataB);
    func_ov000_021cc14c(g_CommonScriptBuf);
    Script_LoadMapBytecode(g_FieldMapState.mapId, g_MapScriptBuf);
    func_ov000_021cc01c(data_ov000_0236a44c);
    Dialogue_LoadMapMessages(g_FieldMapState.mapId, g_MapMessageBuf);
    func_ov000_021cb2e8(g_FieldDialogBuf);
    func_ov000_021cb164(g_FieldSndFadeChannels);
    func_ov000_021cb14c(data_ov000_0222ff94);
    if (g_SceneSubState == 6) {
        func_ov000_021cb1e0(g_FieldBubbleState);
    }
    Field_RestoreMapEventFlags();

    g_FieldState.flags_CB0.raw &= ~0x80000000U;
    if (g_FieldState.flags_CB0.bits.bit0) {
        g_FieldState.flags_CB0.raw &= ~0x00000002U;
        g_FieldState.flags_CB0.raw &= ~0x00000040U;
        g_FieldState.flags_CB0.raw &= ~0x00000200U;
        g_FieldState.flags_CB0.raw &= ~0x00000080U;
        g_FieldState.flags_CB0.raw &= ~0x00000100U;
        g_FieldState.flags_CB0.raw &= ~0x00004000U;
        g_FieldState.flags_CB0.raw &= ~0x00008000U;
        g_FieldState.flags_CB0.raw &= ~0x00100000U;
        g_FieldState.flags_CB0.raw &= ~0x00200000U;
        g_FieldState.flags_CB0.raw &= ~0x00400000U;
        g_FieldState.flags_CB0.raw &= ~0x00800000U;
        g_FieldState.flags_CB0.raw &= ~0x01000000U;
        g_FieldState.flags_CB0.raw &= ~0x02000000U;
        g_FieldState.flags_CB0.raw &= ~0x04000000U;
        g_FieldGfxState.flags_00.bits.mode = 1;
        g_FieldState.flags_CB4 &= ~0x00000002U;
        g_FieldState.unk_CAC = 0;
        g_FieldEventState.unk_A6 = 0;
        FieldParticle_ResetSystem();
        FieldEff_ResetAll();
    } else {
        func_ov000_021cb528(g_FieldMainPalFade);
        if (g_SceneSubState == 0 || g_SceneSubState == 6) {
            func_ov000_021cb440(g_FieldScriptWork, 1);
        } else {
            func_ov000_021cb440(g_FieldScriptWork, 0);
        }
        if (g_SceneSubState != 7) {
            g_FieldGfxState.flags_00.bits.bits8_11 = 0;
            g_FieldGfxState.flags_00.bits.bits12_15 = 0;
            g_FieldGfxState.flags_00.bits.bits16_19 = 0;
            g_FieldGfxState.flags_00.bits.bits20_23 = 0;
            if (g_SceneSubState == 0 || g_SceneSubState == 4 || g_SceneSubState == 6) {
                g_FieldGfxState.flags_00.bits.bits24_25 = 0;
            }
            func_ov000_021bc770(1);
        }
    }

    if (g_FieldGfxState.flags_00.bits.bits8_11 != prevUnk8) {
        Map_LoadEventData(g_FieldMapState.mapId, 7, g_MapEventDataA);
        Field_RestoreMapEventFlags();
    }
}

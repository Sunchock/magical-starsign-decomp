#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"
#include "file.h"

typedef union FieldScriptFlags {
    u32 raw;
    struct {
        u32 mode : 4;
        u32 unk_4_7 : 4;
        u32 unk_8_11 : 4;
        u32 unk_12_15 : 4;
        u32 unk_16_19 : 4;
        u32 unk_20_23 : 4;
        u32 unk_24_25 : 2;
        u32 unk_26_31 : 6;
    } bits;
} FieldScriptFlags;

typedef struct FieldMapIdHolder {
    u8 unk_00[0x08];
    u16 mapId;
} FieldMapIdHolder;

typedef struct FieldFlagsCB0 {
    u32 bit0 : 1;
    u32 bit1 : 1;
    u32 unk_2_5 : 4;
    u32 bit6 : 1;
    u32 bit7 : 1;
    u32 bit8 : 1;
    u32 bit9 : 1;
    u32 unk_10_13 : 4;
    u32 bit14 : 1;
    u32 bit15 : 1;
    u32 unk_16_19 : 4;
    u32 bit20 : 1;
    u32 bit21 : 1;
    u32 bit22 : 1;
    u32 bit23 : 1;
    u32 bit24 : 1;
    u32 bit25 : 1;
    u32 bit26 : 1;
    u32 unk_27_30 : 4;
    u32 bit31 : 1;
} FieldFlagsCB0;

typedef struct FieldUnk2182260 {
    u8 unk_00[0xA6];
    u16 unk_A6;
} FieldUnk2182260;

extern FieldScriptFlags data_02153660;
extern FieldMapIdHolder data_0217f760;
extern u8 data_02182248[];
extern const u8 *data_0218231c[];
extern u8 data_0218387c[];
extern const char data_ov000_021f8e0c[];
extern const char data_ov000_021f8e28[];
extern const char data_ov000_021f8e44[];
extern const char data_ov000_021f8e60[];
extern const char data_ov000_021f8e7c[];
extern u8 data_ov000_02209bb0[];
extern u8 data_ov000_0220b9d4[];
extern u8 data_ov000_0222ff94[];
extern u8 data_ov000_0233b7c4[];
extern u8 data_ov000_0233b8f0[];
extern u8 data_ov000_02342444[];
extern u8 data_ov000_0234c444[];
extern u8 data_ov000_0236044c[];
extern u8 data_ov000_0236a44c[];

extern void func_ov000_021bc770(u32 slot);
extern void func_ov000_021cb14c(void *arg0);
extern void func_ov000_021cb164(void *arg0);
extern void func_ov000_021cb1e0(void *arg0);
extern void func_ov000_021cb2e8(void *arg0);
extern void func_ov000_021cb440(void *arg0, s32 arg1);
extern void func_ov000_021cb528(void *arg0);
extern void func_ov000_021cddd4(void);
extern void func_ov000_021d3f7c(void);
extern void func_ov000_021d409c(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

const u8 *Script_GetCommonBytecodePtr(void) {
    return data_ov000_0234c444 + data_ov000_02342360.commonBytecodeSize;
}

void Script_GetMapSlotBytecode(u16 arg0, u32 slot, const u8 **outPtr, u16 *outPc) {
    (void)arg0;
    if (data_ov000_02342360.mapBytecodeOffset == 0) {
        *outPtr = NULL;
        *outPc = 0;
        return;
    }
    *outPtr = data_ov000_02342444 + data_ov000_02342360.mapBytecodeOffset;
    *outPc = ((u16 *)data_ov000_02342444)[slot + 1] & 0x3FFF;
    if (((s16 *)data_ov000_02342444)[slot + 1] == -1) {
        *outPtr = NULL;
        *outPc = 0;
    }
}

u32 Script_GetMapSlotFlags(u16 arg0, s32 slot, u16 mask) {
    (void)arg0;
    return mask & ((u16 *)data_ov000_02342444)[slot + 1];
}

const u8 *Dialogue_GetCommonMessagePtr(s32 index) {
    return data_ov000_0236a44c + data_ov000_02360360.commonMsgSize + ((u32 *)data_ov000_0236a44c)[index];
}

const u8 *Dialogue_GetMapMessagePtr(s32 index) {
    if (data_ov000_02360360.mapMsgHeaderSize == 0) {
        return NULL;
    }
    return data_ov000_0236044c + data_ov000_02360360.mapMsgHeaderSize + ((u16 *)data_ov000_0236044c)[index];
}

u16 func_ov000_021cbdb4(void) {
    return *(u16 *)(data_ov000_0236a44c + data_ov000_02360360.commonMsgSize);
}

u16 func_ov000_021cbd90(void) {
    if (data_ov000_02360360.mapMsgHeaderSize == 0) {
        return 0;
    }
    return *(u16 *)(data_ov000_0236044c + data_ov000_02360360.mapMsgHeaderSize);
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

    prevUnk8 = data_02153660.bits.unk_8_11;
    Map_LoadEventData(data_0217f760.mapId, 7, data_ov000_0233b7c4);
    Map_LoadEventData(data_0217f760.mapId, 4, data_ov000_0233b8f0);
    func_ov000_021cc14c(data_ov000_0234c444);
    Script_LoadMapBytecode(data_0217f760.mapId, data_ov000_02342444);
    func_ov000_021cc01c(data_ov000_0236a44c);
    Dialogue_LoadMapMessages(data_0217f760.mapId, data_ov000_0236044c);
    func_ov000_021cb2e8(data_ov000_02209bb0);
    func_ov000_021cb164(data_ov000_0220b9d4);
    func_ov000_021cb14c(data_ov000_0222ff94);
    if (g_SceneSubState == 6) {
        func_ov000_021cb1e0(data_0218387c);
    }
    func_ov000_021cddd4();

    data_02181660.flags_CB0 &= ~0x80000000U;
    if (((FieldFlagsCB0 *)&data_02181660.flags_CB0)->bit0) {
        data_02181660.flags_CB0 &= ~0x00000002U;
        data_02181660.flags_CB0 &= ~0x00000040U;
        data_02181660.flags_CB0 &= ~0x00000200U;
        data_02181660.flags_CB0 &= ~0x00000080U;
        data_02181660.flags_CB0 &= ~0x00000100U;
        data_02181660.flags_CB0 &= ~0x00004000U;
        data_02181660.flags_CB0 &= ~0x00008000U;
        data_02181660.flags_CB0 &= ~0x00100000U;
        data_02181660.flags_CB0 &= ~0x00200000U;
        data_02181660.flags_CB0 &= ~0x00400000U;
        data_02181660.flags_CB0 &= ~0x00800000U;
        data_02181660.flags_CB0 &= ~0x01000000U;
        data_02181660.flags_CB0 &= ~0x02000000U;
        data_02181660.flags_CB0 &= ~0x04000000U;
        data_02153660.bits.mode = 1;
        data_02181660.flags_CB4 &= ~0x00000002U;
        data_02181660.unk_CAC = 0;
        ((FieldUnk2182260 *)data_02182260)->unk_A6 = 0;
        func_ov000_021d409c();
        func_ov000_021d3f7c();
    } else {
        func_ov000_021cb528(data_02182248);
        if (g_SceneSubState == 0 || g_SceneSubState == 6) {
            func_ov000_021cb440(data_0218231c, 1);
        } else {
            func_ov000_021cb440(data_0218231c, 0);
        }
        if (g_SceneSubState != 7) {
            data_02153660.bits.unk_8_11 = 0;
            data_02153660.bits.unk_12_15 = 0;
            data_02153660.bits.unk_16_19 = 0;
            data_02153660.bits.unk_20_23 = 0;
            if (g_SceneSubState == 0 || g_SceneSubState == 4 || g_SceneSubState == 6) {
                data_02153660.bits.unk_24_25 = 0;
            }
            func_ov000_021bc770(1);
        }
    }

    if (data_02153660.bits.unk_8_11 != prevUnk8) {
        Map_LoadEventData(data_0217f760.mapId, 7, data_ov000_0233b7c4);
        func_ov000_021cddd4();
    }
}

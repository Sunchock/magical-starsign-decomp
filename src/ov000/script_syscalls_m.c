/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "field_dialog.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000ActorInfo {
    /* 0x00 */ struct {
        u32 bits0_23 : 24;
        u32 bits24_27 : 4;
        u32 rest : 4;
    } flags_00;
} Ov000ActorInfo;

extern u16 g_Inventory[];
extern u8 data_ov000_02200428[];
extern u16 data_ov000_0220ae54[];
extern u8 g_MapMessageBuf[];

extern void Field_FadeOutToWhiteAndClear(void);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern void Dialog_Open(const void *msg);
extern void Dialogue_LayoutLines(const void *textPtr);
extern void func_ov000_021cdd58(u16 arg0);
extern s16 func_ov000_021da858(u16 itemId);
extern Ov000ActorInfo *func_ov000_021e797c(u16 index);
extern FieldActor *func_ov000_021e80b4(s32 index);

s32 func_ov000_021c51e4(void);
s32 ScriptSys_GetTotalItemCount(s32 *args);
s32 ScriptSys_ShowMapMessage(s32 *args);
s32 ScriptSys_ShowCommonMessage(s32 *args);
s32 ScriptSys_ShowFullscreenMessage(s32 *args);
s32 func_ov000_021c4cf4(void);
s32 func_ov000_021c4bdc(s32 *args);
s32 func_ov000_021c4b90(s32 *args);
s32 func_ov000_021c4b68(s32 *args);
s32 func_ov000_021c4b10(s32 *args);
s32 ScriptSys_LoadMapMessages(s32 *args);

s32 func_ov000_021c51e4(void) {
    func_ov000_021bbe98(g_GameState.flags.bits.unk_7);
    return 0;
}

s32 ScriptSys_GetTotalItemCount(s32 *args) {
    u16 itemId = func_ov000_021bbe8c(args, 0);
    u16 count = g_Inventory[itemId];

    if (count >= 99) {
        count = 99;
    }
    func_ov000_021bbe98((u16)(func_ov000_021da858(itemId) + count));
    return 0;
}

s32 ScriptSys_ShowMapMessage(s32 *args) {
    s32 arg1;
    s32 speaker;
    u16 arg2;
    u16 msgId;
    FieldActor *actor;
    const u8 *msg;
    u32 portrait;

    if (((ScriptVMContextBits *)&g_ScriptVM)->state != 4) {
        return 0;
    }
    g_FieldMapRenderState.flags_1E4.bits.bit11 = g_FieldOverlayFlagB.flags_32.bit0;
    speaker = func_ov000_021bbe8c(args, 3);
    arg2 = func_ov000_021bbe8c(args, 2);
    arg1 = func_ov000_021bbe8c(args, 1);
    msgId = func_ov000_021bbe8c(args, 0);

    if (speaker >= 100) {
        actor = func_ov000_021e80b4(speaker);
        if (actor != NULL) {
            g_FieldDialogueState.unk_8A = actor->unk_64;
            goto msg_lookup;
        }
        g_FieldDialogueState.unk_8C = speaker - 100;
        speaker = -3;
    }
    actor = func_ov000_021e80b4(speaker);
    if (actor != NULL) {
        g_FieldDialogueState.unk_8A = actor->unk_64;
    } else {
        g_FieldDialogueState.unk_8A = -1;
    }

msg_lookup:
    msg = Dialogue_GetMapMessagePtr(msgId);
    if (msg != NULL) {
        func_ov000_021cdd58(arg2);
        if (g_FieldOverlayFlagB.flags_30.bits.bits13_14 < 2) {
            g_FieldMapRenderState.flags_1E4.bits.bit4 = 1;
            if (arg1 == -1 && actor != NULL) {
                g_FieldMapSubState.unk_EC = actor->unk_6E;
            } else {
                g_FieldMapSubState.unk_EC = arg1;
            }
        }
        Dialog_Open(msg);
        g_FieldMapRenderState.flags_1E4.bits.bit10 = 1;
        g_FieldMapRenderState.flags_1E4.bits.bit5 = 1;
        if (g_FieldDialogueState.unk_8A == -1) {
            g_FieldOverlayFlagB.unk_06 = -1;
            if (g_FieldDialogueState.unk_8C >= 0) {
                portrait = func_ov000_021e797c(g_FieldDialogueState.unk_8C)->flags_00.bits24_27;
                if (portrait != 0) {
                    g_FieldOverlayFlagB.unk_06 = portrait + 0x7A;
                }
            }
        } else {
            portrait = actor->flags_B4.bits18_21;
            if (portrait != 0) {
                g_FieldOverlayFlagB.unk_06 = portrait + 0x7A;
            }
        }
        return 1;
    }
    return 0;
}

s32 ScriptSys_ShowCommonMessage(s32 *args) {
    s32 arg1;
    s32 speaker;
    u16 arg2;
    u16 msgId;
    FieldActor *actor;
    const u8 *msg;
    u32 portrait;

    if (((ScriptVMContextBits *)&g_ScriptVM)->state != 4) {
        return 0;
    }
    g_FieldMapRenderState.flags_1E4.bits.bit11 = g_FieldOverlayFlagB.flags_32.bit0;
    speaker = func_ov000_021bbe8c(args, 3);
    arg2 = func_ov000_021bbe8c(args, 2);
    arg1 = func_ov000_021bbe8c(args, 1);
    msgId = func_ov000_021bbe8c(args, 0);

    if (speaker >= 100) {
        actor = func_ov000_021e80b4(speaker);
        if (actor != NULL) {
            g_FieldDialogueState.unk_8A = actor->unk_64;
            goto msg_lookup;
        }
        g_FieldDialogueState.unk_8C = speaker - 100;
        speaker = -3;
    }
    actor = func_ov000_021e80b4(speaker);
    if (actor != NULL) {
        g_FieldDialogueState.unk_8A = actor->unk_64;
    } else {
        g_FieldDialogueState.unk_8A = -1;
    }

msg_lookup:
    msg = Dialogue_GetCommonMessagePtr(msgId);
    if (msg != NULL) {
        func_ov000_021cdd58(arg2);
        if (g_FieldOverlayFlagB.flags_30.bits.bits13_14 < 2) {
            g_FieldMapRenderState.flags_1E4.bits.bit4 = 1;
            if (arg1 == -1 && actor != NULL) {
                g_FieldMapSubState.unk_EC = actor->unk_6E;
            } else {
                g_FieldMapSubState.unk_EC = arg1;
            }
        }
        Dialog_Open(msg);
        g_FieldMapRenderState.flags_1E4.bits.bit10 = 1;
        g_FieldMapRenderState.flags_1E4.bits.bit5 = 1;
        if (g_FieldDialogueState.unk_8A == -1) {
            g_FieldOverlayFlagB.unk_06 = -1;
            if (g_FieldDialogueState.unk_8C >= 0) {
                portrait = func_ov000_021e797c(g_FieldDialogueState.unk_8C)->flags_00.bits24_27;
                if (portrait != 0) {
                    g_FieldOverlayFlagB.unk_06 = portrait + 0x7A;
                }
            }
        } else {
            portrait = actor->flags_B4.bits18_21;
            if (portrait != 0) {
                g_FieldOverlayFlagB.unk_06 = portrait + 0x7A;
            }
        }
        return 1;
    }
    return 0;
}

s32 ScriptSys_ShowFullscreenMessage(s32 *args) {
    u16 msgId = func_ov000_021bbe8c(args, 1);
    s32 isCommon = func_ov000_021bbe8c(args, 0);
    const u8 *msg;

    if (isCommon != 0) {
        msg = Dialogue_GetCommonMessagePtr(msgId);
    } else {
        msg = Dialogue_GetMapMessagePtr(msgId);
    }
    Mem_Zero((void *)0x06000000, 0x8000);
    Gx2d_ClearBgRect(data_ov000_02200428, NULL, 0, 1);
    Dialogue_LayoutLines(msg);
    Field_FadeOutToWhiteAndClear();
    return 0;
}

s32 func_ov000_021c4cf4(void) {
    func_ov000_021bbe98(g_FieldDialogueState.unk_1C);
    return 0;
}

s32 func_ov000_021c4bdc(s32 *args) {
    s16 arg4 = func_ov000_021bbe8c(args, 4);
    s16 arg3 = func_ov000_021bbe8c(args, 3);
    s16 arg2 = func_ov000_021bbe8c(args, 2);
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    s16 arg0 = func_ov000_021bbe8c(args, 0);

    g_FieldDialogueState.flags_30.bits.bit10 = 0;
    if (arg4 & 0x80) {
        g_FieldDialogueState.flags_30.bits.bit10 = 1;
        arg4 &= ~0x80;
    }
    if (arg4 != -1) {
        g_FieldDialogueState.flags_30.bits.bits8_9 = arg4;
    }
    if (arg3 != -1) {
        g_FieldDialogueState.unk_28 = arg3;
    }
    if (arg2 != -1) {
        g_FieldDialogueState.unk_2A = arg2;
    }
    if (arg1 != -1) {
        g_FieldDialogueState.unk_2C = arg1;
    }
    if (arg0 != -1) {
        g_FieldDialogueState.unk_2E = arg0;
    }
    return 0;
}

s32 func_ov000_021c4b90(s32 *args) {
    u16 idx = func_ov000_021bbe8c(args, 1);

    if (idx < 8) {
        data_ov000_0220ae54[idx] = func_ov000_021bbe8c(args, 0);
    }
    return 0;
}

s32 func_ov000_021c4b68(s32 *args) {
    g_FieldDialogueState.unk_26 = func_ov000_021bbe8c(args, 0);
    return 0;
}

s32 func_ov000_021c4b10(s32 *args) {
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg0 < 2) {
        g_FieldMapRenderState.flags_1E4.bits.bit8 = 1;
        g_FieldMapSubState.unk_F2 = arg0;
        g_FieldEventState.unk_96 = arg0;
    }
    return 0;
}

s32 ScriptSys_LoadMapMessages(s32 *args) {
    s16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg0 == -1) {
        Dialogue_LoadMapMessages(g_FieldMapState.mapId, g_MapMessageBuf);
    } else if (arg0 < 800) {
        Dialogue_LoadMapMessages((u16)arg0, g_MapMessageBuf);
    }
    return 0;
}

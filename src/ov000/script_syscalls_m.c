/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000Unk217F760 {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u16 mapId;
} Ov000Unk217F760;

typedef struct Ov000Unk2182260 {
    /* 0x00 */ u8 unk_00[0x96];
    /* 0x96 */ u16 unk_96;
} Ov000Unk2182260;

typedef struct ScriptVMContextBits {
    /* 0x00 */ u8 unk_00[0x9A];
    /* 0x9A */ u16 state : 3;
    u16 rest : 13;
} ScriptVMContextBits;

typedef struct Ov000Actor {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ u16 unk_64;
    /* 0x66 */ u8 unk_66[0x08];
    /* 0x6E */ u16 unk_6E;
    /* 0x70 */ u8 unk_70[0x44];
    /* 0xB4 */ struct {
        u32 bits0_17 : 18;
        u32 bits18_21 : 4;
        u32 rest : 10;
    } flags_B4;
} Ov000Actor;

typedef struct Ov000ActorInfo {
    /* 0x00 */ struct {
        u32 bits0_23 : 24;
        u32 bits24_27 : 4;
        u32 rest : 4;
    } flags_00;
} Ov000ActorInfo;

typedef struct Ov000DialogueState {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ u8 unk_1E[0x08];
    /* 0x26 */ u16 unk_26;
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ s16 unk_2E;
    /* 0x30 */ struct {
        u16 bits0_7 : 8;
        u16 bits8_9 : 2;
        u16 bit10 : 1;
        u16 rest : 5;
    } flags_30;
    /* 0x32 */ u8 unk_32[0x58];
    /* 0x8A */ s16 unk_8A;
    /* 0x8C */ s16 unk_8C;
} Ov000DialogueState;

typedef struct Ov000Unk222FF60 {
    /* 0x00 */ u8 unk_00[0x06];
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u8 unk_08[0x28];
    /* 0x30 */ struct {
        u16 bits0_12 : 13;
        u16 bits13_14 : 2;
        u16 bit15 : 1;
    } flags_30;
    /* 0x32 */ u16 bit0 : 1;
} Ov000Unk222FF60;

typedef struct Ov000Unk22E1360 {
    /* 0x000 */ u8 unk_00[0x1E4];
    /* 0x1E4 */ struct {
        u32 bits0_3 : 4;
        u32 bit4 : 1;
        u32 bit5 : 1;
        u32 bits6_7 : 2;
        u32 bit8 : 1;
        u32 bit9 : 1;
        u32 bit10 : 1;
        u32 bit11 : 1;
        u32 rest : 20;
    } flags_1E4;
} Ov000Unk22E1360;

typedef struct Ov000Unk22E1460 {
    /* 0x00 */ u8 unk_00[0xEC];
    /* 0xEC */ s16 unk_EC;
    /* 0xEE */ u8 unk_EE[0x04];
    /* 0xF2 */ u16 unk_F2;
} Ov000Unk22E1460;

extern u16 g_Inventory[];
extern Ov000Unk217F760 data_0217f760;
extern u8 data_ov000_02200428[];
extern u16 data_ov000_0220ae54[];
extern Ov000DialogueState data_ov000_0220ae60;
extern Ov000Unk222FF60 data_ov000_0222ff60;
extern Ov000Unk22E1360 data_ov000_022e1360;
extern Ov000Unk22E1460 data_ov000_022e1460;
extern u8 data_ov000_0236044c[];

extern void Gx2d_ClearBgRect(u8 *gx, const void *rect, s32 bg, s32 markDirty);
extern void Field_FadeOutToWhiteAndClear(void);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern void func_ov000_021c9c90(const void *msg);
extern void Dialogue_LayoutLines(const void *textPtr);
extern void func_ov000_021cdd58(u16 arg0);
extern s16 func_ov000_021da858(u16 itemId);
extern Ov000ActorInfo *func_ov000_021e797c(u16 index);
extern Ov000Actor *func_ov000_021e80b4(s32 index);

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
    Ov000Actor *actor;
    const u8 *msg;
    u32 portrait;

    if (((ScriptVMContextBits *)&data_02183260)->state != 4) {
        return 0;
    }
    data_ov000_022e1360.flags_1E4.bit11 = data_ov000_0222ff60.bit0;
    speaker = func_ov000_021bbe8c(args, 3);
    arg2 = func_ov000_021bbe8c(args, 2);
    arg1 = func_ov000_021bbe8c(args, 1);
    msgId = func_ov000_021bbe8c(args, 0);

    if (speaker >= 100) {
        actor = func_ov000_021e80b4(speaker);
        if (actor != NULL) {
            data_ov000_0220ae60.unk_8A = actor->unk_64;
            goto msg_lookup;
        }
        data_ov000_0220ae60.unk_8C = speaker - 100;
        speaker = -3;
    }
    actor = func_ov000_021e80b4(speaker);
    if (actor != NULL) {
        data_ov000_0220ae60.unk_8A = actor->unk_64;
    } else {
        data_ov000_0220ae60.unk_8A = -1;
    }

msg_lookup:
    msg = Dialogue_GetMapMessagePtr(msgId);
    if (msg != NULL) {
        func_ov000_021cdd58(arg2);
        if (data_ov000_0222ff60.flags_30.bits13_14 < 2) {
            data_ov000_022e1360.flags_1E4.bit4 = 1;
            if (arg1 == -1 && actor != NULL) {
                data_ov000_022e1460.unk_EC = actor->unk_6E;
            } else {
                data_ov000_022e1460.unk_EC = arg1;
            }
        }
        func_ov000_021c9c90(msg);
        data_ov000_022e1360.flags_1E4.bit10 = 1;
        data_ov000_022e1360.flags_1E4.bit5 = 1;
        if (data_ov000_0220ae60.unk_8A == -1) {
            data_ov000_0222ff60.unk_06 = -1;
            if (data_ov000_0220ae60.unk_8C >= 0) {
                portrait = func_ov000_021e797c(data_ov000_0220ae60.unk_8C)->flags_00.bits24_27;
                if (portrait != 0) {
                    data_ov000_0222ff60.unk_06 = portrait + 0x7A;
                }
            }
        } else {
            portrait = actor->flags_B4.bits18_21;
            if (portrait != 0) {
                data_ov000_0222ff60.unk_06 = portrait + 0x7A;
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
    Ov000Actor *actor;
    const u8 *msg;
    u32 portrait;

    if (((ScriptVMContextBits *)&data_02183260)->state != 4) {
        return 0;
    }
    data_ov000_022e1360.flags_1E4.bit11 = data_ov000_0222ff60.bit0;
    speaker = func_ov000_021bbe8c(args, 3);
    arg2 = func_ov000_021bbe8c(args, 2);
    arg1 = func_ov000_021bbe8c(args, 1);
    msgId = func_ov000_021bbe8c(args, 0);

    if (speaker >= 100) {
        actor = func_ov000_021e80b4(speaker);
        if (actor != NULL) {
            data_ov000_0220ae60.unk_8A = actor->unk_64;
            goto msg_lookup;
        }
        data_ov000_0220ae60.unk_8C = speaker - 100;
        speaker = -3;
    }
    actor = func_ov000_021e80b4(speaker);
    if (actor != NULL) {
        data_ov000_0220ae60.unk_8A = actor->unk_64;
    } else {
        data_ov000_0220ae60.unk_8A = -1;
    }

msg_lookup:
    msg = Dialogue_GetCommonMessagePtr(msgId);
    if (msg != NULL) {
        func_ov000_021cdd58(arg2);
        if (data_ov000_0222ff60.flags_30.bits13_14 < 2) {
            data_ov000_022e1360.flags_1E4.bit4 = 1;
            if (arg1 == -1 && actor != NULL) {
                data_ov000_022e1460.unk_EC = actor->unk_6E;
            } else {
                data_ov000_022e1460.unk_EC = arg1;
            }
        }
        func_ov000_021c9c90(msg);
        data_ov000_022e1360.flags_1E4.bit10 = 1;
        data_ov000_022e1360.flags_1E4.bit5 = 1;
        if (data_ov000_0220ae60.unk_8A == -1) {
            data_ov000_0222ff60.unk_06 = -1;
            if (data_ov000_0220ae60.unk_8C >= 0) {
                portrait = func_ov000_021e797c(data_ov000_0220ae60.unk_8C)->flags_00.bits24_27;
                if (portrait != 0) {
                    data_ov000_0222ff60.unk_06 = portrait + 0x7A;
                }
            }
        } else {
            portrait = actor->flags_B4.bits18_21;
            if (portrait != 0) {
                data_ov000_0222ff60.unk_06 = portrait + 0x7A;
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
    func_ov000_021bbe98(data_ov000_0220ae60.unk_1C);
    return 0;
}

s32 func_ov000_021c4bdc(s32 *args) {
    s16 arg4 = func_ov000_021bbe8c(args, 4);
    s16 arg3 = func_ov000_021bbe8c(args, 3);
    s16 arg2 = func_ov000_021bbe8c(args, 2);
    s16 arg1 = func_ov000_021bbe8c(args, 1);
    s16 arg0 = func_ov000_021bbe8c(args, 0);

    data_ov000_0220ae60.flags_30.bit10 = 0;
    if (arg4 & 0x80) {
        data_ov000_0220ae60.flags_30.bit10 = 1;
        arg4 &= ~0x80;
    }
    if (arg4 != -1) {
        data_ov000_0220ae60.flags_30.bits8_9 = arg4;
    }
    if (arg3 != -1) {
        data_ov000_0220ae60.unk_28 = arg3;
    }
    if (arg2 != -1) {
        data_ov000_0220ae60.unk_2A = arg2;
    }
    if (arg1 != -1) {
        data_ov000_0220ae60.unk_2C = arg1;
    }
    if (arg0 != -1) {
        data_ov000_0220ae60.unk_2E = arg0;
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
    data_ov000_0220ae60.unk_26 = func_ov000_021bbe8c(args, 0);
    return 0;
}

s32 func_ov000_021c4b10(s32 *args) {
    u16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg0 < 2) {
        data_ov000_022e1360.flags_1E4.bit8 = 1;
        data_ov000_022e1460.unk_F2 = arg0;
        ((Ov000Unk2182260 *)data_02182260)->unk_96 = arg0;
    }
    return 0;
}

s32 ScriptSys_LoadMapMessages(s32 *args) {
    s16 arg0 = func_ov000_021bbe8c(args, 0);

    if (arg0 == -1) {
        Dialogue_LoadMapMessages(data_0217f760.mapId, data_ov000_0236044c);
    } else if (arg0 < 800) {
        Dialogue_LoadMapMessages((u16)arg0, data_ov000_0236044c);
    }
    return 0;
}

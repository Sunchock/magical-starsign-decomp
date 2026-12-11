/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"
#include "gfx.h"

typedef struct Rect16 {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
} Rect16;

typedef struct Point16 {
    s16 x;
    s16 y;
} Point16;

typedef union Ov000GfxFlags00 {
    u32 raw;
    struct {
        u32 mode : 4;
        u32 unk_4_28 : 25;
        u32 bit29 : 1;
        u32 rest : 2;
    } bits;
} Ov000GfxFlags00;

typedef struct Ov000GfxState {
    /* 0x00 */ Ov000GfxFlags00 flags_00;
} Ov000GfxState;

typedef struct Ov000SubState {
    /* 0x000 */ u8 unk_00[0xA64];
    /* 0xA64 */ union {
        u32 raw;
        struct {
            u32 unk_0_2 : 3;
            u32 bit3 : 1;
            u32 rest : 28;
        } bits;
    } flags_A64;
} Ov000SubState;

typedef union Ov000FieldFlagsCB0 {
    u32 raw;
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bit2 : 1;
        u32 bit3 : 1;
        u32 bit4 : 1;
        u32 unk_5_6 : 2;
        u32 bit7 : 1;
        u32 bit8 : 1;
        u32 bit9 : 1;
        u32 unk_10_13 : 4;
        u32 bit14 : 1;
        u32 bit15 : 1;
        u32 bits16_17 : 2;
        u32 bits18_19 : 2;
        u32 bit20 : 1;
        u32 bit21 : 1;
        u32 rest : 10;
    } bits;
} Ov000FieldFlagsCB0;

typedef struct Ov000Unk217F760 {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u16 mapId;
} Ov000Unk217F760;

typedef struct Ov000Unk2182260 {
    /* 0x00 */ u8 unk_00[0x68];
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
    /* 0x88 */ u8 unk_88[0x08];
    /* 0x90 */ u16 unk_90;
    /* 0x92 */ u16 unk_92;
    /* 0x94 */ u8 unk_94[0x04];
    /* 0x98 */ u16 unk_98;
} Ov000Unk2182260;

typedef struct ScriptVMContextBits {
    /* 0x00 */ u8 unk_00[0x9A];
    /* 0x9A */ struct {
        u16 state : 3;
        u16 b3 : 1;
        u16 b4 : 1;
        u16 b5 : 1;
        u16 rest : 10;
    } bits;
} ScriptVMContextBits;

typedef struct Ov000DialogCursor {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ struct {
        u16 bit0 : 1;
        u16 bits1_3 : 3;
        u16 rest : 12;
    } flags;
} Ov000DialogCursor;

typedef struct Ov000DialogBoxState {
    /* 0x00 */ u8 unk_00[0x5C];
    /* 0x5C */ u16 speakerName[0x18];
    /* 0x8C */ Ov000DialogCursor cursor;
} Ov000DialogBoxState;

typedef struct Ov000DialogChoiceBox {
    /* 0x00 */ u8 unk_00[0x3E];
    /* 0x3E */ s16 x;
    /* 0x40 */ s16 y;
    /* 0x42 */ u16 unk_42;
    /* 0x44 */ u16 id;
    /* 0x46 */ u16 unk_46;
    /* 0x48 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 rest : 14;
    } flags;
} Ov000DialogChoiceBox;

STATIC_ASSERT(sizeof(Ov000DialogChoiceBox) == 0x4A, Ov000DialogChoiceBox_size);

typedef struct Ov000DialogueState {
    /* 0x00 */ u8 unk_00[0x18];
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
    /* 0x30 */ struct {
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
    } flags_30;
    /* 0x32 */ u8 unk_32[0x58];
    /* 0x8A */ s16 unk_8A;
    /* 0x8C */ s16 unk_8C;
} Ov000DialogueState;

typedef struct Ov000Unk2217660 {
    /* 0x00 */ u8 unk_00[0x82];
    /* 0x82 */ struct {
        u16 unk_0_6 : 7;
        u16 bit7 : 1;
        u16 rest : 8;
    } flags_82;
} Ov000Unk2217660;

typedef struct Ov000Unk2225A60 {
    /* 0x00 */ u8 unk_00[0xF8];
    /* 0xF8 */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_F8;
} Ov000Unk2225A60;

typedef struct Ov000Actor {
    /* 0x00 */ u8 unk_00[0x6E];
    /* 0x6E */ u16 unk_6E;
} Ov000Actor;

extern Ov000GfxState data_02153660;
extern Ov000Unk217F760 data_0217f760;
extern u8 data_021820fc[];
extern Ov000SubState data_02187660;
extern PadState data_ov000_02209a60;
extern TouchState data_ov000_02209a70;
extern Ov000DialogBoxState data_ov000_0220ab60;
extern u16 data_ov000_0220abbc[];
extern Ov000DialogCursor data_ov000_0220abec;
extern Ov000DialogChoiceBox data_ov000_0220abf4[8];
extern Ov000DialogueState data_ov000_0220ae60;
extern Ov000Unk2217660 data_ov000_02217660;
extern Ov000Unk2225A60 data_ov000_02225a60;

extern BOOL Rect16_ContainsPoint(const Rect16 *r, const Point16 *pt);
extern const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);
extern const u16 *NameTable_GetPartyOrNpcName(u16 id);
extern void func_020060fc(s32 ch, s16 seId);

extern void func_ov000_0219d3ac(s16 x, s16 y, u16 unk);
extern void MapLayer_UpdateBlendPingPong(u16 arg0, u16 arg1, u16 arg2, u16 arg3);
extern void MapLayerBankB_SetAllShakeOffsets(u16 arg0, u16 arg1, u16 arg2);
extern void MapLayerBankA_SetAllShakeOffsets(u16 arg0, u16 arg1, u16 arg2);
extern void func_ov000_021bc770(u32 slot);
extern s32 DialogStr_MeasureLineWidth(const u16 *start, const u16 *end);
extern void DialogBox_Update(void);
extern void DialogLabel_AddListA(const u16 *start, const u16 *end, u16 x, u16 y, u16 arg4, u16 arg5);
extern void func_ov000_021ca220(void);
extern void Dialog_ResetState(void);
extern void func_ov000_021cdc48(void);
extern void func_ov000_021cf1d4(Ov000Actor *actor, s32 arg1, u16 arg2);
extern void func_ov000_021db170(void *arg0);
extern void func_ov000_021db2dc(void *arg0);
extern void func_ov000_021db504(void *arg0);
extern Ov000Actor *func_ov000_021e8194(u16 index);
extern void func_ov000_021e8480(u16 arg0, u16 arg1, u16 arg2);
extern void func_ov000_021e84f0(u16 arg0, u16 arg1, u16 arg2);
extern void func_ov000_021edd20(s32 arg0, u16 arg1, s32 x, s16 y);
extern void func_ov000_021edebc(Ov000DialogCursor *cursor);

void Field_UpdateDialogueFrame(void);
void Field_TickFlaggedMapSlot(void);
void Field_StepEventState(void);
void Field_UpdateEventAndDialogue(void);
void Dialogue_HandleInput(PadState *pad, TouchState *touch);
BOOL Dialogue_HandleChoiceTouch(TouchState *touch);
void Dialogue_UpdateChoiceCursor(void);
void Dialogue_DrawContinuePrompt(void);
void Dialogue_DrawSpeakerName(void);

void Field_UpdateDialogueFrame(void) {
    if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit14) {
        if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bits16_17 != 3) {
            MapLayerBankA_SetAllShakeOffsets(
                ((Ov000Unk2182260 *)data_02182260)->unk_70,
                ((Ov000Unk2182260 *)data_02182260)->unk_68,
                ((Ov000Unk2182260 *)data_02182260)->unk_6A);
        }
        if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bits16_17 != 2) {
            func_ov000_021e84f0(
                ((Ov000Unk2182260 *)data_02182260)->unk_70,
                ((Ov000Unk2182260 *)data_02182260)->unk_68,
                ((Ov000Unk2182260 *)data_02182260)->unk_6A);
        }
    }
    if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit15) {
        if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bits18_19 != 3) {
            MapLayerBankB_SetAllShakeOffsets(
                ((Ov000Unk2182260 *)data_02182260)->unk_72,
                ((Ov000Unk2182260 *)data_02182260)->unk_6C,
                ((Ov000Unk2182260 *)data_02182260)->unk_6E);
        }
        if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bits18_19 != 2) {
            func_ov000_021e8480(
                ((Ov000Unk2182260 *)data_02182260)->unk_72,
                ((Ov000Unk2182260 *)data_02182260)->unk_6C,
                ((Ov000Unk2182260 *)data_02182260)->unk_6E);
        }
    }
    if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit20) {
        MapLayer_UpdateBlendPingPong(
            ((Ov000Unk2182260 *)data_02182260)->unk_78,
            ((Ov000Unk2182260 *)data_02182260)->unk_7A,
            ((Ov000Unk2182260 *)data_02182260)->unk_7C,
            ((Ov000Unk2182260 *)data_02182260)->unk_7E);
        ((Ov000Unk2182260 *)data_02182260)->unk_7A++;
    }
    if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit21) {
        MapLayer_UpdateBlendPingPong(
            ((Ov000Unk2182260 *)data_02182260)->unk_80,
            ((Ov000Unk2182260 *)data_02182260)->unk_82,
            ((Ov000Unk2182260 *)data_02182260)->unk_84,
            ((Ov000Unk2182260 *)data_02182260)->unk_86);
        ((Ov000Unk2182260 *)data_02182260)->unk_82++;
    }

    switch (data_02153660.flags_00.bits.mode) {
    case 0:
    case 1:
    default:
        break;
    case 2:
        return;
    case 3:
        if (data_02187660.flags_A64.bits.bit3 && data_02153660.flags_00.bits.bit29) {
            break;
        }
        /* fallthrough */
    case 4:
        if (!((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit4) {
            return;
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        return;
    case 11:
    case 12:
        if (!data_02187660.flags_A64.bits.bit3 || !data_02153660.flags_00.bits.bit29) {
            return;
        }
        break;
    case 13:
    case 14:
        return;
    }

    if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit0) {
        if (!((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit1) {
            Field_StepEventState();
            if (!((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit0 &&
                ((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit9) {
                func_ov000_021cf1d4(func_ov000_021e8194(0), 0, ((Ov000Unk2182260 *)data_02182260)->unk_98);
            }
        }
        if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit3) {
            func_ov000_021bc770(0);
        }
    } else {
        func_ov000_021bc770(0);
    }

    func_ov000_021db504(data_021820fc);
    func_ov000_021db2dc(data_021820fc);
    func_ov000_021db170(data_021820fc);
    ((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit7 = 0;
    data_02181660.unk_CAC++;
}

void Field_TickFlaggedMapSlot(void) {
    if (Script_GetMapSlotFlags(data_0217f760.mapId, (u16)(((Ov000Unk2182260 *)data_02182260)->unk_92 + 4), 0x8000) != 0) {
        ((ScriptVMContextBits *)&data_02183260)->bits.b3 = 1;
        Field_StepEventState();
        ((ScriptVMContextBits *)&data_02183260)->bits.b3 = 0;
    }
}

void Field_StepEventState(void) {
    switch (((Ov000Unk2182260 *)data_02182260)->unk_90) {
    case 0:
    case 6:
        Field_UpdateEventAndDialogue();
        if (((ScriptVMContextBits *)&data_02183260)->bits.b5) {
            return;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    data_02181660.unk_CA8++;
}

void Field_UpdateEventAndDialogue(void) {
    const u8 *code;
    u16 eventIndex;

    if (data_02181660.unk_CA8 == -1) {
        data_02181660.unk_CA8 = 0;
        if (((Ov000Unk2182260 *)data_02182260)->unk_90 == 0) {
            Script_GetMapSlotBytecode(data_0217f760.mapId, (u16)(((Ov000Unk2182260 *)data_02182260)->unk_92 + 4), &code, &eventIndex);
        } else {
            Script_GetEventBytecode(((Ov000Unk2182260 *)data_02182260)->unk_92, &code, &eventIndex);
        }
        if (code != NULL) {
            ScriptVM_InitContext(code, eventIndex);
        } else {
            func_ov000_021ca220();
        }
    }

    func_ov000_021cdc48();
    if (data_ov000_0220ae60.flags_30.bit0) {
        if (data_ov000_0220ae60.unk_22 == 2) {
            DialogBox_Update();
            Dialogue_HandleInput(&data_ov000_02209a60, &data_ov000_02209a70);
        }
        if (data_ov000_0220ae60.flags_30.bit0) {
            data_02183260.waitFrames = 1;
        }
    } else {
        if (data_02153660.flags_00.bits.mode != 1) {
            switch (data_02153660.flags_00.bits.mode) {
            case 3:
            case 11:
            case 12:
                if (data_02187660.flags_A64.bits.bit3 && data_02153660.flags_00.bits.bit29) {
                    ScriptVM_Update();
                    return;
                }
                break;
            }
            if (data_ov000_0220ae60.flags_30.bit0) {
                data_02183260.waitFrames = 1;
            }
        } else {
            ScriptVM_Update();
        }
    }
    Dialogue_DrawSpeakerName();
}

void Dialogue_HandleInput(PadState *pad, TouchState *touch) {
    if (data_ov000_0220ae60.flags_30.bit3 | data_ov000_0220ae60.flags_30.bit7) {
        if (data_ov000_0220ae60.flags_30.bit3) {
            Dialogue_HandleChoiceTouch(touch);
        }
        if (data_ov000_0220ae60.flags_30.bit0 && data_ov000_0220ae60.flags_30.bit3) {
            Dialogue_UpdateChoiceCursor();
        }
        return;
    }

    if (data_ov000_0220ae60.flags_30.bit2) {
        if ((pad->trig & 0x300) != 0 || touch->flags.bits.bit2) {
            data_ov000_0220ae60.flags_30.bit2 = 0;
            data_ov000_02217660.flags_82.bit7 = data_ov000_0220ae60.flags_30.bit6;
        } else {
            Dialogue_DrawContinuePrompt();
        }
        return;
    }

    if (!data_ov000_0220ae60.flags_30.bit1) {
        return;
    }

    if (data_ov000_0220ae60.flags_30.bit5 || data_ov000_0220ae60.flags_30.bit11) {
        Dialog_ResetState();
        touch->flags.bits.bit3 = 1;
        return;
    }

    if ((pad->trig & 0x300) != 0 || touch->flags.bits.bit2) {
        Dialog_ResetState();
        touch->flags.bits.bit3 = 1;
    } else {
        Dialogue_DrawContinuePrompt();
    }
}

BOOL Dialogue_HandleChoiceTouch(TouchState *touch) {
    Rect16 rect;
    u16 choiceIdx = 0;
    u16 i = 0;

    do {
        Ov000DialogChoiceBox *box = &data_ov000_0220abf4[i];
        if (box->flags.bit0 && box->id >= 0xFE0 && box->id <= 0xFE3) {
            switch (box->id) {
            case 0xFE0:
                rect.x = box->x + 4;
                rect.y = box->y - 0x10;
                rect.w = 0x30;
                rect.h = 0x10;
                break;
            case 0xFE1:
                rect.x = box->x + 4;
                rect.y = box->y - 0x10;
                rect.w = 0x40;
                rect.h = 0x10;
                break;
            case 0xFE2:
                rect.x = box->x + 8;
                rect.y = box->y - 0x10;
                rect.w = 0x60;
                rect.h = 0x10;
                break;
            case 0xFE3:
                rect.x = box->x + 8;
                rect.y = box->y - 0x10;
                rect.w = 0x80;
                rect.h = 0x10;
                break;
            }
            if (Rect16_ContainsPoint(&rect, (const Point16 *)&touch->unk_08)) {
                if (touch->flags.bits.bit2) {
                    if (data_ov000_0220ae60.unk_18 == 2) {
                        if (data_ov000_0220ae60.flags_30.bit10) {
                            func_020060fc(4, 0x65);
                        } else if (data_ov000_0220ae60.unk_1C == 0) {
                            func_020060fc(4, 0x65);
                        } else {
                            func_020060fc(4, 0x66);
                        }
                    } else {
                        func_020060fc(4, 0x65);
                    }
                    Dialog_ResetState();
                    return TRUE;
                }
                if (touch->unk_04 != 0) {
                    data_ov000_0220ae60.unk_1C = choiceIdx;
                    box->flags.bit1 = 1;
                    return TRUE;
                }
            }
            choiceIdx++;
        }
    } while (++i < 8);
    return FALSE;
}

void Dialogue_UpdateChoiceCursor(void) {
    data_ov000_0220ab60.cursor.flags.bit0 = 1;
    data_ov000_0220ab60.cursor.flags.bits1_3 = 0;
    data_ov000_0220ab60.cursor.x = data_ov000_0220ae60.unk_28;
    data_ov000_0220ab60.cursor.y = data_ov000_0220ae60.unk_2A;
    if (data_ov000_0220ae60.flags_30.bits8_9 == 2) {
        s32 baseY = data_ov000_0220ae60.unk_1E * 16 + 14;
        u32 idx = data_ov000_0220ae60.unk_1C;
        data_ov000_0220ab60.cursor.x += (idx & 1) * data_ov000_0220ae60.unk_2C;
        data_ov000_0220ab60.cursor.y += (s32)((idx >> 1) * data_ov000_0220ae60.unk_2E + baseY);
    } else {
        s32 baseY = data_ov000_0220ae60.unk_1E * 16 + 14;
        u32 idx = data_ov000_0220ae60.unk_1C;
        data_ov000_0220ab60.cursor.x += idx * data_ov000_0220ae60.unk_2C;
        data_ov000_0220ab60.cursor.y += (s32)(idx * data_ov000_0220ae60.unk_2E + baseY);
    }
    data_ov000_0220ab60.cursor.y -= data_ov000_0220ae60.unk_26;
    func_ov000_021edebc(&data_ov000_0220abec);
}

void Dialogue_DrawContinuePrompt(void) {
    s32 x;
    s32 y;

    switch (data_ov000_0220ae60.flags_30.bits13_14) {
    case 0:
    case 1:
    case 2:
    case 3:
        x = 0xE8;
        y = 0xB4;
        break;
    }
    func_ov000_021edd20(0x11, data_ov000_0220ae60.unk_20, x, (s16)(y - data_ov000_0220ae60.unk_26));
    data_ov000_0220ae60.unk_20++;
}

void Dialogue_DrawSpeakerName(void) {
    u16 speakerId;
    const u16 *start;
    const u16 *end;
    s32 width;
    s32 x;

    if (!((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bits.bit0) {
        return;
    }
    if (!data_ov000_0220ae60.flags_30.bit0 && !data_ov000_0220ae60.flags_30.bit11) {
        return;
    }
    if (!data_ov000_02225a60.flags_F8.bit0) {
        return;
    }
    if (data_ov000_0220ae60.flags_30.bits13_14 >= 2) {
        return;
    }

    start = NULL;
    end = NULL;
    if (data_ov000_0220ab60.speakerName[0] != 0xFFFF) {
        start = data_ov000_0220abbc;
        end = (const u16 *)&data_ov000_0220abec;
    } else {
        if (data_ov000_0220ae60.unk_8A >= 0) {
            speakerId = func_ov000_021e8194((u16)data_ov000_0220ae60.unk_8A)->unk_6E;
        } else if (data_ov000_0220ae60.unk_8C >= 0) {
            speakerId = data_ov000_0220ae60.unk_8C;
        } else {
            return;
        }
    }

    func_ov000_0219d3ac(
        (data_ov000_0220ae60.flags_30.bits13_14 == 1) ? 0xB9 : 7,
        (s16)(0x33 - data_ov000_0220ae60.unk_26),
        (data_ov000_0220ae60.flags_30.bits13_14 == 1) ? 1 : 0);

    if (start == NULL) {
        if (speakerId >= 1 && speakerId <= 7) {
            start = NameTable_GetPartyOrNpcName(speakerId);
            end = NameTable_GetPartyOrNpcName((u16)(speakerId + 1));
        } else {
            start = NameTable_GetStringPtr(1, speakerId);
            end = NameTable_GetStringPtr(1, (u16)(speakerId + 1));
        }
    }

    width = DialogStr_MeasureLineWidth(start, end);
    if (data_ov000_0220ae60.flags_30.bits13_14 == 1) {
        x = 0xB0 - width;
    } else {
        x = 0x50 - (width >> 1);
    }
    DialogLabel_AddListA(start, end, (u16)x, (u16)(0x76 - data_ov000_0220ae60.unk_26), 0xF, 0);
}

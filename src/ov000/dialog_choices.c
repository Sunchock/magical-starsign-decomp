/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "field_dialog.h"
#include "script.h"
#include "game_state.h"
#include "gfx.h"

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

extern u8 g_FieldActorListState[];
extern PadState g_FieldPadState;
extern TouchState g_FieldTouchState;
extern Ov000DialogBoxState g_FieldDialogChoiceBox;
extern u16 data_ov000_0220abbc[];
extern Ov000DialogCursor data_ov000_0220abec;
extern Ov000DialogChoiceBox g_FieldDialogBufSubs[8];

extern BOOL Rect16_ContainsPoint(const FieldRect16 *r, const Vec2s *pt);
extern const u16 *NameTable_GetPartyOrNpcName(u16 id);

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
extern void func_ov000_021cf1d4(FieldActor *actor, s32 arg1, u16 arg2);
extern void FieldActor_UpdateActiveMoves(void *arg0);
extern void FieldActor_UpdateSubEvents(void *arg0);
extern void FieldActor_UpdateMainEvents(void *arg0);
extern FieldActor *func_ov000_021e8194(u16 index);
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
    if (g_FieldState.flags_CB0.bits.bit14) {
        if (g_FieldState.flags_CB0.bits.bits16_17 != 3) {
            MapLayerBankA_SetAllShakeOffsets(
                g_FieldEventState.unk_70,
                g_FieldEventState.unk_68,
                g_FieldEventState.unk_6A);
        }
        if (g_FieldState.flags_CB0.bits.bits16_17 != 2) {
            func_ov000_021e84f0(
                g_FieldEventState.unk_70,
                g_FieldEventState.unk_68,
                g_FieldEventState.unk_6A);
        }
    }
    if (g_FieldState.flags_CB0.bits.bit15) {
        if (g_FieldState.flags_CB0.bits.bits18_19 != 3) {
            MapLayerBankB_SetAllShakeOffsets(
                g_FieldEventState.unk_72,
                g_FieldEventState.unk_6C,
                g_FieldEventState.unk_6E);
        }
        if (g_FieldState.flags_CB0.bits.bits18_19 != 2) {
            func_ov000_021e8480(
                g_FieldEventState.unk_72,
                g_FieldEventState.unk_6C,
                g_FieldEventState.unk_6E);
        }
    }
    if (g_FieldState.flags_CB0.bits.bit20) {
        MapLayer_UpdateBlendPingPong(
            g_FieldEventState.unk_78,
            g_FieldEventState.unk_7A,
            g_FieldEventState.unk_7C,
            g_FieldEventState.unk_7E);
        g_FieldEventState.unk_7A++;
    }
    if (g_FieldState.flags_CB0.bits.bit21) {
        MapLayer_UpdateBlendPingPong(
            g_FieldEventState.unk_80,
            g_FieldEventState.unk_82,
            g_FieldEventState.unk_84,
            g_FieldEventState.unk_86);
        g_FieldEventState.unk_82++;
    }

    switch (g_FieldGfxState.flags_00.bits.mode) {
    case 0:
    case 1:
    default:
        break;
    case 2:
        return;
    case 3:
        if (g_FieldSubState.flags_A64.bits.bit3 && g_FieldGfxState.flags_00.bits.bit29) {
            break;
        }
        /* fallthrough */
    case 4:
        if (!g_FieldState.flags_CB0.bits.bit4) {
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
        if (!g_FieldSubState.flags_A64.bits.bit3 || !g_FieldGfxState.flags_00.bits.bit29) {
            return;
        }
        break;
    case 13:
    case 14:
        return;
    }

    if (g_FieldState.flags_CB0.bits.bit0) {
        if (!g_FieldState.flags_CB0.bits.bit1) {
            Field_StepEventState();
            if (!g_FieldState.flags_CB0.bits.bit0 &&
                g_FieldState.flags_CB0.bits.bit9) {
                func_ov000_021cf1d4(func_ov000_021e8194(0), 0, g_FieldEventState.unk_98);
            }
        }
        if (g_FieldState.flags_CB0.bits.bit3) {
            func_ov000_021bc770(0);
        }
    } else {
        func_ov000_021bc770(0);
    }

    FieldActor_UpdateMainEvents(g_FieldActorListState);
    FieldActor_UpdateSubEvents(g_FieldActorListState);
    FieldActor_UpdateActiveMoves(g_FieldActorListState);
    g_FieldState.flags_CB0.bits.bit7 = 0;
    g_FieldState.unk_CAC++;
}

void Field_TickFlaggedMapSlot(void) {
    if (Script_GetMapSlotFlags(g_FieldMapState.mapId, (u16)(g_FieldEventState.unk_92 + 4), 0x8000) != 0) {
        ((ScriptVMContextBits *)&g_ScriptVM)->b3 = 1;
        Field_StepEventState();
        ((ScriptVMContextBits *)&g_ScriptVM)->b3 = 0;
    }
}

void Field_StepEventState(void) {
    switch (g_FieldEventState.unk_90) {
    case 0:
    case 6:
        Field_UpdateEventAndDialogue();
        if (((ScriptVMContextBits *)&g_ScriptVM)->b5) {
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
    g_FieldState.unk_CA8++;
}

void Field_UpdateEventAndDialogue(void) {
    const u8 *code;
    u16 eventIndex;

    if (g_FieldState.unk_CA8 == -1) {
        g_FieldState.unk_CA8 = 0;
        if (g_FieldEventState.unk_90 == 0) {
            Script_GetMapSlotBytecode(g_FieldMapState.mapId, (u16)(g_FieldEventState.unk_92 + 4), &code, &eventIndex);
        } else {
            Script_GetEventBytecode(g_FieldEventState.unk_92, &code, &eventIndex);
        }
        if (code != NULL) {
            ScriptVM_InitContext(code, eventIndex);
        } else {
            func_ov000_021ca220();
        }
    }

    func_ov000_021cdc48();
    if (g_FieldDialogueState.flags_30.bits.bit0) {
        if (g_FieldDialogueState.unk_22 == 2) {
            DialogBox_Update();
            Dialogue_HandleInput(&g_FieldPadState, &g_FieldTouchState);
        }
        if (g_FieldDialogueState.flags_30.bits.bit0) {
            g_ScriptVM.waitFrames = 1;
        }
    } else {
        if (g_FieldGfxState.flags_00.bits.mode != 1) {
            switch (g_FieldGfxState.flags_00.bits.mode) {
            case 3:
            case 11:
            case 12:
                if (g_FieldSubState.flags_A64.bits.bit3 && g_FieldGfxState.flags_00.bits.bit29) {
                    ScriptVM_Update();
                    return;
                }
                break;
            }
            if (g_FieldDialogueState.flags_30.bits.bit0) {
                g_ScriptVM.waitFrames = 1;
            }
        } else {
            ScriptVM_Update();
        }
    }
    Dialogue_DrawSpeakerName();
}

void Dialogue_HandleInput(PadState *pad, TouchState *touch) {
    if (g_FieldDialogueState.flags_30.bits.bit3 | g_FieldDialogueState.flags_30.bits.bit7) {
        if (g_FieldDialogueState.flags_30.bits.bit3) {
            Dialogue_HandleChoiceTouch(touch);
        }
        if (g_FieldDialogueState.flags_30.bits.bit0 && g_FieldDialogueState.flags_30.bits.bit3) {
            Dialogue_UpdateChoiceCursor();
        }
        return;
    }

    if (g_FieldDialogueState.flags_30.bits.bit2) {
        if ((pad->trig & 0x300) != 0 || touch->flags.bits.bit2) {
            g_FieldDialogueState.flags_30.bits.bit2 = 0;
            g_FieldDialogRenderState.flags_82.bits.bit7 = g_FieldDialogueState.flags_30.bits.bit6;
        } else {
            Dialogue_DrawContinuePrompt();
        }
        return;
    }

    if (!g_FieldDialogueState.flags_30.bits.bit1) {
        return;
    }

    if (g_FieldDialogueState.flags_30.bits.bit5 || g_FieldDialogueState.flags_30.bits.bit11) {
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
    FieldRect16 rect;
    u16 choiceIdx = 0;
    u16 i = 0;

    do {
        Ov000DialogChoiceBox *box = &g_FieldDialogBufSubs[i];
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
            if (Rect16_ContainsPoint(&rect, (const Vec2s *)&touch->unk_08)) {
                if (touch->flags.bits.bit2) {
                    if (g_FieldDialogueState.unk_18 == 2) {
                        if (g_FieldDialogueState.flags_30.bits.bit10) {
                            func_020060fc(4, 0x65);
                        } else if (g_FieldDialogueState.unk_1C == 0) {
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
                    g_FieldDialogueState.unk_1C = choiceIdx;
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
    g_FieldDialogChoiceBox.cursor.flags.bit0 = 1;
    g_FieldDialogChoiceBox.cursor.flags.bits1_3 = 0;
    g_FieldDialogChoiceBox.cursor.x = g_FieldDialogueState.unk_28;
    g_FieldDialogChoiceBox.cursor.y = g_FieldDialogueState.unk_2A;
    if (g_FieldDialogueState.flags_30.bits.bits8_9 == 2) {
        s32 baseY = g_FieldDialogueState.unk_1E * 16 + 14;
        u32 idx = g_FieldDialogueState.unk_1C;
        g_FieldDialogChoiceBox.cursor.x += (idx & 1) * g_FieldDialogueState.unk_2C;
        g_FieldDialogChoiceBox.cursor.y += (s32)((idx >> 1) * g_FieldDialogueState.unk_2E + baseY);
    } else {
        s32 baseY = g_FieldDialogueState.unk_1E * 16 + 14;
        u32 idx = g_FieldDialogueState.unk_1C;
        g_FieldDialogChoiceBox.cursor.x += idx * g_FieldDialogueState.unk_2C;
        g_FieldDialogChoiceBox.cursor.y += (s32)(idx * g_FieldDialogueState.unk_2E + baseY);
    }
    g_FieldDialogChoiceBox.cursor.y -= g_FieldDialogueState.unk_26;
    func_ov000_021edebc(&data_ov000_0220abec);
}

void Dialogue_DrawContinuePrompt(void) {
    s32 x;
    s32 y;

    switch (g_FieldDialogueState.flags_30.bits.bits13_14) {
    case 0:
    case 1:
    case 2:
    case 3:
        x = 0xE8;
        y = 0xB4;
        break;
    }
    func_ov000_021edd20(0x11, g_FieldDialogueState.unk_20, x, (s16)(y - g_FieldDialogueState.unk_26));
    g_FieldDialogueState.unk_20++;
}

void Dialogue_DrawSpeakerName(void) {
    u16 speakerId;
    const u16 *start;
    const u16 *end;
    s32 width;
    s32 x;

    if (!g_FieldState.flags_CB0.bits.bit0) {
        return;
    }
    if (!g_FieldDialogueState.flags_30.bits.bit0 && !g_FieldDialogueState.flags_30.bits.bit11) {
        return;
    }
    if (!g_FieldDialogMiscState.flags_F8.bits.bit0) {
        return;
    }
    if (g_FieldDialogueState.flags_30.bits.bits13_14 >= 2) {
        return;
    }

    start = NULL;
    end = NULL;
    if (g_FieldDialogChoiceBox.speakerName[0] != 0xFFFF) {
        start = data_ov000_0220abbc;
        end = (const u16 *)&data_ov000_0220abec;
    } else {
        if (g_FieldDialogueState.unk_8A >= 0) {
            speakerId = func_ov000_021e8194((u16)g_FieldDialogueState.unk_8A)->unk_6E;
        } else if (g_FieldDialogueState.unk_8C >= 0) {
            speakerId = g_FieldDialogueState.unk_8C;
        } else {
            return;
        }
    }

    func_ov000_0219d3ac(
        (g_FieldDialogueState.flags_30.bits.bits13_14 == 1) ? 0xB9 : 7,
        (s16)(0x33 - g_FieldDialogueState.unk_26),
        (g_FieldDialogueState.flags_30.bits.bits13_14 == 1) ? 1 : 0);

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
    if (g_FieldDialogueState.flags_30.bits.bits13_14 == 1) {
        x = 0xB0 - width;
    } else {
        x = 0x50 - (width >> 1);
    }
    DialogLabel_AddListA(start, end, (u16)x, (u16)(0x76 - g_FieldDialogueState.unk_26), 0xF, 0);
}

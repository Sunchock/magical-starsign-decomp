/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "field_dialog.h"
#include "gfx.h"
#include "script.h"
#include "game_state.h"

typedef struct DialogLabelEntry {
    /* 0x00 */ u16 *curPtr;
    /* 0x04 */ u16 buf[0x32];
    /* 0x68 */ u8 unk_68[4];
    /* 0x6C */ s16 x;
    /* 0x6E */ s16 y;
    /* 0x70 */ u16 charCount;
    /* 0x72 */ struct {
        u16 color : 4;
        u16 bits4_5 : 2;
        u16 bit6 : 1;
        u16 bit7 : 1;
        u16 rest : 8;
    } flags_72;
} DialogLabelEntry;

typedef struct DialogLabelList {
    /* 0x00 */ DialogLabelEntry *entries;
    /* 0x04 */ u16 count;
} DialogLabelList;

typedef struct Ov000Unk2216360 {
    /* 0x000 */ u8 unk_000[0x4DC];
    /* 0x4DC */ DialogLabelList *labelListC;
    /* 0x4E0 */ u8 unk_4E0[0x08];
    /* 0x4E8 */ DialogLabelList *labelListA;
} Ov000Unk2216360;

typedef struct Ov000Unk2224360 {
    /* 0x000 */ u8 unk_000[0x8E0];
    /* 0x8E0 */ DialogLabelList *labelListB;
} Ov000Unk2224360;

typedef struct DialogChoiceSlot {
    /* 0x00 */ u8 unk_00[0x0C];
    /* 0x0C */ const u16 *srcPtr;
    /* 0x10 */ u16 *bufStart;
    /* 0x14 */ u16 *bufEnd;
} DialogChoiceSlot;

typedef struct Ov000Unk220A360 {
    /* 0x000 */ u8 unk_000[0xB0C];
    /* 0xB0C */ u32 unk_B0C;
} Ov000Unk220A360;

extern FieldBubbleState g_FieldBubbleState;
extern FieldBubbleSubA data_02184360;
extern FieldDialogBuf g_FieldDialogBuf;
extern Ov000Unk220A360 g_FieldDialogAnimWork;
extern FieldDialogBufSub g_FieldDialogBufSubs[8];
extern Ov000Unk2216360 data_ov000_02216360;
extern u16 data_ov000_022176e4;
extern Ov000Unk2224360 data_ov000_02224360;

extern s32 HW_DivMod(s32 num, s32 den);
extern void func_ov000_0219dc98(void *arg0);
extern void func_ov000_021a0380(u32 ch, u32 x, u32 y, u32 color);
extern void func_ov000_021a043c(u32 ch, u32 x, u32 y, u32 color);
extern void func_ov000_021c6a18(u16 arg0);
extern void DialogRuby_SetTextFromStream(const u16 *textPtr);
extern u16 DialogStr_LenUntilDelim(const u16 *start, const u16 *end);
extern s32 DialogCtrl_GetArgCount(u16 code);
extern s32 DialogStr_ReadCharOrNameSlot(const u16 *args, s32 index);
extern void func_ov000_021c7120(void);
extern void DialogCharObj_HandleControlTag(FieldBubbleSubA *sub, u32 code, const u16 *args);
extern u16 *Dialog_ExpandTag(u32 code, const u16 *args, u16 *dst);
extern void DialogBuf_ApplyTextSpeed(FieldDialogBuf *arg0);
extern void func_ov000_021edd98(FieldDialogBufSub *arg0);

void DialogBox_UpdateInlineIcons(void);
void DialogBox_StepText(FieldDialogBuf *arg0);
void DialogBox_DispatchCode(FieldDialogBuf *arg0, u32 code, const u16 *args);
void DialogBox_HandleCtrlCode(FieldDialogBuf *arg0, u32 code, const u16 *args);
void DialogBox_HandleIconCode(FieldDialogBuf *arg0, u32 code);
void DialogBubble_StepText(FieldBubbleState *arg0, FieldBubbleSubA *sub);
void DialogBubble_HandleCtrlCode(FieldBubbleSubA *sub, u32 code, const u16 *args);

void DialogChoice_ExpandSlot(DialogChoiceSlot *slot, u16 *dst) {
    u16 i;
    const u16 *src;
    u16 *out;

    if (slot->srcPtr == NULL) {
        return;
    }

    out = dst;
    slot->bufStart = out;
    slot->bufEnd = out + 0x1E;
    Mem_Fill(slot->bufStart, 0x3C, 0xFFFFFFFF);

    src = slot->srcPtr;
    i = 0;
    do {
        if (*src == 0xFFFF || *src == 0xFF01) {
            if (i == 0) {
                *out++ = 0;
            }
            *out = 0xFFFF;
            return;
        }

        if (*src < 0xFF00) {
            *out++ = *src++;
        } else {
            out = Dialog_ExpandTag(*src, src + 1, out);
            src += DialogCtrl_GetArgCount(*src) + 1;
        }
        i++;
    } while (i < 0x1D);

    *out = 0xFFFF;
}

void DialogLabel_AddListC(const u16 *start, const u16 *end, s16 x, s16 y, u16 color) {
    u16 count = data_ov000_02216360.labelListC->count;

    if (count < 16) {
        DialogLabelEntry *entries = data_ov000_02216360.labelListC->entries;
        DialogLabelEntry *entry = &entries[count];

        Mem_Fill(entry->buf, 100, 0xFFFFFFFF);
        Mem_Copy(start, entry->buf, (u32)end - (u32)start);
        entries[count].curPtr = entry->buf;
        entry->charCount = DialogStr_LenUntilDelim(start, end);
        entry->flags_72.color = color;
        entry->flags_72.bits4_5 = 1;
        entry->flags_72.bit6 = 0;
        entry->flags_72.bit7 = 0;
        entry->x = x;
        entry->y = y;
        data_ov000_02216360.labelListC->count++;
    }
}

void DialogLabel_AddListA(const u16 *start, const u16 *end, s16 x, s16 y, u16 color, u16 mode) {
    u16 count = data_ov000_02216360.labelListA->count;

    if (count < 16) {
        DialogLabelEntry *entries = data_ov000_02216360.labelListA->entries;
        DialogLabelEntry *entry = &entries[count];

        Mem_Fill(entry->buf, 100, 0xFFFFFFFF);
        Mem_Copy(start, entry->buf, (u32)end - (u32)start);
        entries[count].curPtr = entry->buf;
        entry->charCount = DialogStr_LenUntilDelim(start, end);
        entry->flags_72.color = color;
        entry->flags_72.bits4_5 = mode;
        entry->flags_72.bit6 = 0;
        entry->flags_72.bit7 = 0;
        entry->x = x;
        entry->y = y;
        data_ov000_02216360.labelListA->count++;
    }
}

void DialogLabel_AddListB(const u16 *start, const u16 *end, s16 x, s16 y, u16 color, u16 mode) {
    u16 count = data_ov000_02224360.labelListB->count;

    if (count < 16) {
        DialogLabelEntry *entries = data_ov000_02224360.labelListB->entries;
        DialogLabelEntry *entry = &entries[count];

        Mem_Fill(entry->buf, 100, 0xFFFFFFFF);
        Mem_Copy(start, entry->buf, (u32)end - (u32)start);
        entries[count].curPtr = entry->buf;
        entry->charCount = DialogStr_LenUntilDelim(start, end);
        entry->flags_72.color = color;
        entry->flags_72.bits4_5 = mode;
        entry->flags_72.bit6 = 0;
        entry->flags_72.bit7 = 1;
        entry->x = x;
        entry->y = y;
        data_ov000_02224360.labelListB->count++;
    }
}

void DialogBox_Update(void) {
    DialogBox_UpdateInlineIcons();
    if (g_FieldDialogueState.flags_30.bits.bit2) {
        g_FieldDialogAnimWork.unk_B0C = 0;
        return;
    }
    if (g_FieldDialogueState.waitTimer != 0) {
        g_FieldDialogueState.waitTimer--;
        g_FieldDialogAnimWork.unk_B0C = 0;
        return;
    }

    if (g_FieldDialogueState.flags_30.bits.bit15) {
        if (g_FieldDialogueState.unk_14 != 0 &&
            HW_DivMod(g_FieldDialogAnimWork.unk_B0C, g_FieldDialogueState.unk_14) != 0) {
            goto inc_tick;
        }
    } else if (g_FieldGfxState.flags_04.bits.bits6_7 == 0) {
        if (g_FieldDialogAnimWork.unk_B0C & 1) {
            goto inc_tick;
        }
    }
    DialogBox_StepText(&g_FieldDialogBuf);

inc_tick:
    g_FieldDialogAnimWork.unk_B0C++;
}

void DialogBox_UpdateInlineIcons(void) {
    FieldDialogBufSub *entry = g_FieldDialogBufSubs;
    u16 i = 0;

    do {
        if (entry->flags_48.bit0) {
            switch (entry->unk_44) {
            case 0xFE0:
            case 0xFE1:
            case 0xFE2:
            case 0xFE3:
                func_ov000_021edd98(entry);
                entry->flags_48.bit1 = 0;
                break;
            }
        }
        i++;
        entry++;
    } while (i < 8);
}

void DialogBox_StepText(FieldDialogBuf *arg0) {
    u16 i;
    u16 curX = arg0->curX;
    u16 curY = arg0->curY;
    const u16 *textPtr = arg0->textPtr;

    for (i = 0; i < arg0->charsPerStep; i++) {
        u16 ch;

        if (g_FieldDialogRenderState.flags_82.bits.bit7) {
            break;
        }

        ch = *textPtr;
        if (ch == 0xFFFF) {
            arg0->flags_12E0.bit1 = 1;
            break;
        }

        if (ch == 0xFF0) {
            func_ov000_021a043c(ch, curX, curY, textPtr[1]);
            textPtr++;
        } else if (ch >= 0xFF00) {
            arg0->curX = curX;
            arg0->curY = curY;
            DialogBox_DispatchCode(arg0, *textPtr, textPtr + 1);
            textPtr += DialogCtrl_GetArgCount(*textPtr) + 1;
            curX = arg0->curX;
            curY = arg0->curY;
        } else {
            s16 seId = arg0->voiceSeId;
            if (seId != -1 && (arg0->charTick % arg0->voiceInterval) == 0) {
                func_020060fc(4, (u16)seId);
            }

            func_ov000_021a043c(*textPtr, curX, curY, arg0->textColor);
            if (*textPtr >= 0xFE0 && *textPtr <= 0xFE3) {
                DialogRuby_SetTextFromStream(textPtr + 1);
            }

            curX++;
            textPtr++;
            if (curX >= g_FieldDialogRenderState.unk_78) {
                curX = arg0->startX;
                arg0->lineWrapCount++;
                if (arg0->lineWrapCount >= 3) {
                    if (!arg0->flags_12E0.bit5) {
                        arg0->flags_12E0.bit2 = 1;
                    }
                    arg0->lineWrapCount = 0;
                }
                curY++;
                if ((s32)curY - arg0->startY >= 3) {
                    if (arg0->flags_12E0.bit2) {
                        arg0->flags_12E0.bit6 = 1;
                    } else {
                        g_FieldDialogRenderState.flags_82.bits.bit7 = 1;
                    }
                    curY = arg0->startY + 2;
                }
            }
        }
    }

    arg0->curX = curX;
    arg0->curY = curY;
    arg0->textPtr = textPtr;
}

void DialogBox_DispatchCode(FieldDialogBuf *arg0, u32 code, const u16 *args) {
    if (code >= 0xFF00 && code <= 0xFF1F) {
        DialogBox_HandleCtrlCode(arg0, code, args);
        return;
    }
    if (code >= 0xFFA5 && code <= 0xFFA9) {
        DialogBox_HandleIconCode(arg0, code);
    }
}

void DialogBox_HandleCtrlCode(FieldDialogBuf *arg0, u32 code, const u16 *args) {
    s32 val;

    switch (code) {
    case 0xFF00:
        arg0->curX = arg0->startX;
        arg0->lineWrapCount = 0;
        arg0->curY++;
        if (arg0->curY - arg0->startY >= 3) {
            if (arg0->flags_12E0.bit2) {
                arg0->flags_12E0.bit6 = 1;
            } else {
                g_FieldDialogRenderState.flags_82.bits.bit7 = 1;
            }
            arg0->curY = arg0->startY + 2;
        }
        g_FieldDialogRenderState.unk_80 = 0;
        break;

    case 0xFF01:
        if (arg0->flags_12E0.bit7) {
            arg0->unk_12CA++;
            switch (arg0->flags_12E0.bits_8_9) {
            case 0:
                if (arg0->unk_12CA == arg0->unk_12C8) {
                    return;
                }
                break;
            case 1:
                return;
            case 2:
                if ((arg0->unk_12C8 & 1) == 0) {
                    if (arg0->unk_12CA == (arg0->unk_12C8 >> 1)) {
                        return;
                    }
                } else {
                    if (arg0->unk_12CA == (s32)(arg0->unk_12C8 + 1) / 2) {
                        return;
                    }
                }
                break;
            }
        }
        arg0->curX = arg0->startX;
        arg0->lineWrapCount++;
        if (arg0->lineWrapCount >= 3) {
            arg0->lineWrapCount = 0;
        }
        arg0->curY++;
        if (arg0->curY - arg0->startY >= 3) {
            if (arg0->flags_12E0.bit2) {
                arg0->flags_12E0.bit6 = 1;
            } else {
                g_FieldDialogRenderState.flags_82.bits.bit7 = 1;
            }
            arg0->curY = arg0->startY + 2;
        }
        g_FieldDialogRenderState.unk_80 = 0;
        break;

    case 0xFF02:
        if (!arg0->flags_12E0.bit7) {
            return;
        }
        arg0->flags_12E0.bit3 = 1;
        arg0->flags_12E0.bit7 = 0;
        arg0->unk_12CE = arg0->curY - arg0->startY;
        switch (arg0->flags_12E0.bits_8_9) {
        case 0:
            arg0->unk_12CE -= arg0->unk_12C8 - 1;
            break;
        case 2:
            if (arg0->unk_12C8 & 1) {
                arg0->unk_12CE -= ((s32)(arg0->unk_12C8 + 1) / 2) - 1;
            } else {
                arg0->unk_12CE -= (arg0->unk_12C8 >> 1) - 1;
            }
            break;
        }
        break;

    case 0xFF03:
        if (arg0->flags_12E0.bit5) {
            return;
        }
        arg0->flags_12E0.bit2 = 1;
        arg0->flags_12E0.bit6 = 0;
        break;

    case 0xFF04:
        arg0->unk_12B4 = DialogStr_ReadCharOrNameSlot(args, 0);
        break;

    case 0xFF05:
        switch (DialogStr_ReadCharOrNameSlot(args, 0)) {
        case 1:
            arg0->textColor = 10;
            break;
        case 2:
            arg0->textColor = 9;
            break;
        case 3:
            arg0->textColor = 14;
            break;
        default:
            arg0->textColor = 13;
            break;
        }
        break;

    case 0xFF06:
        arg0->flags_12E0.bit7 = 1;
        arg0->unk_12C8 = DialogStr_ReadCharOrNameSlot(args, 0);
        arg0->unk_12CA = 0;
        arg0->unk_12CC = 0;
        break;

    case 0xFF07:
        arg0->flags_12E0.bit11 = 1;
        break;

    case 0xFF08:
        val = DialogStr_ReadCharOrNameSlot(args, 0);
        if (val == 0) {
            arg0->voiceSeId = -1;
        } else {
            arg0->voiceSeId = val + 0x7A;
        }
        break;

    case 0xFF09:
        break;

    case 0xFF0A:
        arg0->flags_12E0.bit5 = 1;
        break;

    case 0xFF0B:
        break;

    case 0xFF0C: {
        s16 speed = DialogStr_ReadCharOrNameSlot(args, 0);
        if (speed == 0) {
            DialogBuf_ApplyTextSpeed(arg0);
            return;
        }
        if (speed < 10) {
            arg0->flags_12E0.bit15 = 1;
            arg0->charsPerStep = speed;
            arg0->unk_12C4 = 0;
        } else {
            arg0->flags_12E0.bit15 = 1;
            arg0->charsPerStep = 1;
            arg0->unk_12C4 = speed - 10;
        }
        break;
    }
    }
}

void DialogBox_HandleIconCode(FieldDialogBuf *arg0, u32 code) {
    switch (code) {
    case 0xFFA5:
    case 0xFFA6:
    case 0xFFA7:
    case 0xFFA8:
    case 0xFFA9:
        func_ov000_021c6a18((u16)(code - 0xFFA5));
        break;
    }
}

void DialogBubble_UpdateActive(void) {
    if (g_FieldActiveObjState.unk_DA4 != NULL) {
        DialogBubble_StepText(&g_FieldBubbleState, g_FieldActiveObjState.unk_DA4);
    }
}

void DialogBubble_StepText(FieldBubbleState *arg0, FieldBubbleSubA *sub) {
    u16 i;
    u16 curX;
    u16 curY;
    const u16 *textPtr;

    if (sub < &g_FieldBubbleState.subA[0] || sub > &data_02184360) {
        arg0->unk_B88 = NULL;
        return;
    }
    if (!sub->flags_A0.bit0 || sub->textPtr == NULL) {
        arg0->unk_B88 = NULL;
        return;
    }
    if (arg0->flags_CCC.bit1) {
        g_FieldDialogMiscState.flags_78.bits.bit5 = 1;
        arg0->flags_CCC.bit1 = 0;
        return;
    }
    if (g_FieldSubState.flags_A64.bits.bit0 && g_FieldExitReason == 1) {
        return;
    }
    if (sub->textBuf == sub->textPtr && sub->unk_00 != NULL) {
        sub->unk_00->flags_0C.bit0 = 1;
        sub->unk_00->unk_04 = 8;
        sub->unk_00->unk_06 = sub->curY << 4;
    }

    curX = sub->curX;
    curY = sub->curY;
    textPtr = sub->textPtr;
    i = 0;

    for (i = 0; i < sub->charsPerStep; i++) {
        if (g_FieldDialogMiscState.flags_78.bits.bit5) {
            break;
        }

        if (*textPtr == 0xFFFF) {
            sub->flags_A0.bit0 = 0;
            sub->curX = curX;
            sub->curY = curY;
            DialogBubble_HandleCtrlCode(sub, 0xFF01, textPtr + 1);
            arg0->unk_CB2 = sub->curY;
            if (g_FieldDialogMiscState.flags_78.bits.bit5) {
                g_FieldDialogMiscState.flags_78.bits.bit5 = 0;
                arg0->flags_CCC.bit1 = 1;
            }
            func_ov000_021c7120();
            func_ov000_0219dc98(&data_ov000_022176e4);
            return;
        }

        if (*textPtr >= 0xFF00) {
            sub->curX = curX;
            sub->curY = curY;
            DialogBubble_HandleCtrlCode(sub, *textPtr, textPtr + 1);
            textPtr += DialogCtrl_GetArgCount(*textPtr) + 1;
            curX = sub->curX;
            curY = sub->curY;
        } else {
            func_ov000_021a0380(*textPtr, curX, curY, sub->textColor);
            curX++;
            textPtr++;
            if ((s32)curX >= arg0->unk_CAC + 0x28) {
                curX = sub->startX;
                arg0->unk_CC4++;
                if (arg0->unk_CC4 >= 5) {
                    arg0->unk_CC4 = 0;
                }
                curY++;
                if ((s32)curY - arg0->unk_CAE >= 5) {
                    g_FieldDialogMiscState.flags_78.bits.bit5 = 1;
                    curY = arg0->unk_CAE + 4;
                }
            }
        }
    }

    sub->curX = curX;
    sub->curY = curY;
    sub->textPtr = textPtr;
}

void DialogBubble_HandleCtrlCode(FieldBubbleSubA *sub, u32 code, const u16 *args) {
    if (code >= 0xFF00 && code <= 0xFF1F) {
        DialogCharObj_HandleControlTag(sub, code, args);
    }
}

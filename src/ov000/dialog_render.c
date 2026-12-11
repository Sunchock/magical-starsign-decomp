/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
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

typedef struct Unk2209BB0Sub {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u16 unk_46;
    /* 0x48 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 rest : 14;
    } flags_48;
} Unk2209BB0Sub;

typedef struct Unk2209BB0 {
    /* 0x0000 */ u8 unk_0000[0x08];
    /* 0x0008 */ const u16 *textPtr;
    /* 0x000C */ u8 unk_000C[0x1290];
    /* 0x129C */ s16 startX;
    /* 0x129E */ s16 startY;
    /* 0x12A0 */ u16 curX;
    /* 0x12A2 */ s16 curY;
    /* 0x12A4 */ u16 unk_12A4[8];
    /* 0x12B4 */ u16 unk_12B4;
    /* 0x12B6 */ s16 voiceSeId;
    /* 0x12B8 */ u16 voiceInterval;
    /* 0x12BA */ u16 pad_12BA;
    /* 0x12BC */ u32 charTick;
    /* 0x12C0 */ u16 textColor;
    /* 0x12C2 */ u16 charsPerStep;
    /* 0x12C4 */ u16 unk_12C4;
    /* 0x12C6 */ u16 lineWrapCount;
    /* 0x12C8 */ u16 unk_12C8;
    /* 0x12CA */ u16 unk_12CA;
    /* 0x12CC */ u16 unk_12CC;
    /* 0x12CE */ u16 unk_12CE;
    /* 0x12D0 */ u8 unk_12D0[0x10];
    /* 0x12E0 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 bit4 : 1;
        u16 bit5 : 1;
        u16 bit6 : 1;
        u16 bit7 : 1;
        u16 bits_8_9 : 2;
        u16 bit10 : 1;
        u16 bit11 : 1;
        u16 bits_12_14 : 3;
        u16 bit15 : 1;
    } flags_12E0;
} Unk2209BB0;

typedef struct Ov000DialogueState {
    /* 0x00 */ u8 unk_00[0x04];
    /* 0x04 */ u16 waitTimer;
    /* 0x06 */ u8 unk_06[0x0E];
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u8 unk_16[0x1A];
    /* 0x30 */ struct {
        u16 bits0_1 : 2;
        u16 bit2 : 1;
        u16 bits3_14 : 12;
        u16 bit15 : 1;
    } flags_30;
} Ov000DialogueState;

typedef struct Ov000Unk220A360 {
    /* 0x000 */ u8 unk_000[0xB0C];
    /* 0xB0C */ u32 unk_B0C;
} Ov000Unk220A360;

typedef struct Ov000GfxState {
    /* 0x00 */ u32 flags_00;
    /* 0x04 */ struct {
        u16 bits0_5 : 6;
        u16 bits6_7 : 2;
        u16 rest : 8;
    } flags_04;
    /* 0x06 */ u16 unk_06;
} Ov000GfxState;

typedef struct Ov000Unk2217660 {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ u16 unk_78;
    /* 0x7A */ u8 unk_7A[0x06];
    /* 0x80 */ u16 unk_80;
    /* 0x82 */ struct {
        u16 bits0_6 : 7;
        u16 bit7 : 1;
        u16 rest : 8;
    } flags_82;
} Ov000Unk2217660;

typedef struct Unk218387CSubOwner {
    /* 0x00 */ u8 unk_00[0x04];
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u8 unk_08[0x04];
    /* 0x0C */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_0C;
} Unk218387CSubOwner;

typedef struct Unk218387CSubA {
    /* 0x00 */ Unk218387CSubOwner *unk_00;
    /* 0x04 */ u8 unk_04[0x0C];
    /* 0x10 */ const u16 *textPtr;
    /* 0x14 */ u16 textBuf[0x3C];
    /* 0x8C */ s16 startX;
    /* 0x8E */ s16 startY;
    /* 0x90 */ u16 curX;
    /* 0x92 */ s16 curY;
    /* 0x94 */ u16 textColor;
    /* 0x96 */ u16 charsPerStep;
    /* 0x98 */ u8 unk_98[0x08];
    /* 0xA0 */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_A0;
    /* 0xA2 */ u16 unk_A2;
} Unk218387CSubA;

typedef struct Unk218387C {
    /* 0x000 */ Unk218387CSubA subA[18];
    /* 0xB88 */ Unk218387CSubA *unk_B88;
    /* 0xB8C */ u8 unk_B8C[0x120];
    /* 0xCAC */ s16 unk_CAC;
    /* 0xCAE */ s16 unk_CAE;
    /* 0xCB0 */ s16 unk_CB0;
    /* 0xCB2 */ s16 unk_CB2;
    /* 0xCB4 */ u16 unk_CB4[8];
    /* 0xCC4 */ u16 unk_CC4;
    /* 0xCC6 */ u16 unk_CC6[3];
    /* 0xCCC */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 rest : 14;
    } flags_CCC;
} Unk218387C;

typedef struct Ov000Unk2183660 {
    /* 0x000 */ u8 unk_000[0xDA4];
    /* 0xDA4 */ Unk218387CSubA *unk_DA4;
} Ov000Unk2183660;

typedef struct Ov000Unk2187660 {
    /* 0x000 */ u8 unk_000[0xA64];
    /* 0xA64 */ struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags_A64;
} Ov000Unk2187660;

typedef struct Ov000Unk2225A60 {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ struct {
        u16 bits0_4 : 5;
        u16 bit5 : 1;
        u16 rest : 10;
    } flags_78;
} Ov000Unk2225A60;

extern Ov000GfxState data_02153660;
extern Ov000Unk2183660 data_02183660;
extern Unk218387C data_0218387c;
extern Unk218387CSubA data_02184360;
extern Ov000Unk2187660 data_02187660;
extern Unk2209BB0 data_ov000_02209bb0;
extern Ov000Unk220A360 data_ov000_0220a360;
extern Unk2209BB0Sub data_ov000_0220abf4[8];
extern Ov000DialogueState data_ov000_0220ae60;
extern Ov000Unk2216360 data_ov000_02216360;
extern Ov000Unk2217660 data_ov000_02217660;
extern u16 data_ov000_022176e4;
extern Ov000Unk2224360 data_ov000_02224360;
extern Ov000Unk2225A60 data_ov000_02225a60;

extern void Mem_Copy(const void *src, void *dst, u32 size);
extern s32 HW_DivMod(s32 num, s32 den);
extern void func_020060fc(s32 ch, u16 seId);
extern void func_ov000_0219dc98(void *arg0);
extern void func_ov000_021a0380(u32 ch, u32 x, u32 y, u32 color);
extern void func_ov000_021a043c(u32 ch, u32 x, u32 y, u32 color);
extern void func_ov000_021c6a18(u16 arg0);
extern void DialogRuby_SetTextFromStream(const u16 *textPtr);
extern u16 DialogStr_LenUntilDelim(const u16 *start, const u16 *end);
extern s32 DialogCtrl_GetArgCount(u16 code);
extern s32 DialogStr_ReadCharOrNameSlot(const u16 *args, s32 index);
extern void func_ov000_021c7120(void);
extern void DialogCharObj_HandleControlTag(Unk218387CSubA *sub, u32 code, const u16 *args);
extern u16 *Dialog_ExpandTag(u32 code, const u16 *args, u16 *dst);
extern void DialogBuf_ApplyTextSpeed(Unk2209BB0 *arg0);
extern void func_ov000_021edd98(Unk2209BB0Sub *arg0);

void DialogBox_UpdateInlineIcons(void);
void DialogBox_StepText(Unk2209BB0 *arg0);
void DialogBox_DispatchCode(Unk2209BB0 *arg0, u32 code, const u16 *args);
void DialogBox_HandleCtrlCode(Unk2209BB0 *arg0, u32 code, const u16 *args);
void DialogBox_HandleIconCode(Unk2209BB0 *arg0, u32 code);
void DialogBubble_StepText(Unk218387C *arg0, Unk218387CSubA *sub);
void DialogBubble_HandleCtrlCode(Unk218387CSubA *sub, u32 code, const u16 *args);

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
    if (data_ov000_0220ae60.flags_30.bit2) {
        data_ov000_0220a360.unk_B0C = 0;
        return;
    }
    if (data_ov000_0220ae60.waitTimer != 0) {
        data_ov000_0220ae60.waitTimer--;
        data_ov000_0220a360.unk_B0C = 0;
        return;
    }

    if (data_ov000_0220ae60.flags_30.bit15) {
        if (data_ov000_0220ae60.unk_14 != 0 &&
            HW_DivMod(data_ov000_0220a360.unk_B0C, data_ov000_0220ae60.unk_14) != 0) {
            goto inc_tick;
        }
    } else if (data_02153660.flags_04.bits6_7 == 0) {
        if (data_ov000_0220a360.unk_B0C & 1) {
            goto inc_tick;
        }
    }
    DialogBox_StepText(&data_ov000_02209bb0);

inc_tick:
    data_ov000_0220a360.unk_B0C++;
}

void DialogBox_UpdateInlineIcons(void) {
    Unk2209BB0Sub *entry = data_ov000_0220abf4;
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

void DialogBox_StepText(Unk2209BB0 *arg0) {
    u16 i;
    u16 curX = arg0->curX;
    u16 curY = arg0->curY;
    const u16 *textPtr = arg0->textPtr;

    for (i = 0; i < arg0->charsPerStep; i++) {
        u16 ch;

        if (data_ov000_02217660.flags_82.bit7) {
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
            if (curX >= data_ov000_02217660.unk_78) {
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
                        data_ov000_02217660.flags_82.bit7 = 1;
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

void DialogBox_DispatchCode(Unk2209BB0 *arg0, u32 code, const u16 *args) {
    if (code >= 0xFF00 && code <= 0xFF1F) {
        DialogBox_HandleCtrlCode(arg0, code, args);
        return;
    }
    if (code >= 0xFFA5 && code <= 0xFFA9) {
        DialogBox_HandleIconCode(arg0, code);
    }
}

void DialogBox_HandleCtrlCode(Unk2209BB0 *arg0, u32 code, const u16 *args) {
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
                data_ov000_02217660.flags_82.bit7 = 1;
            }
            arg0->curY = arg0->startY + 2;
        }
        data_ov000_02217660.unk_80 = 0;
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
                data_ov000_02217660.flags_82.bit7 = 1;
            }
            arg0->curY = arg0->startY + 2;
        }
        data_ov000_02217660.unk_80 = 0;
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

void DialogBox_HandleIconCode(Unk2209BB0 *arg0, u32 code) {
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
    if (data_02183660.unk_DA4 != NULL) {
        DialogBubble_StepText(&data_0218387c, data_02183660.unk_DA4);
    }
}

void DialogBubble_StepText(Unk218387C *arg0, Unk218387CSubA *sub) {
    u16 i;
    u16 curX;
    u16 curY;
    const u16 *textPtr;

    if (sub < &data_0218387c.subA[0] || sub > &data_02184360) {
        arg0->unk_B88 = NULL;
        return;
    }
    if (!sub->flags_A0.bit0 || sub->textPtr == NULL) {
        arg0->unk_B88 = NULL;
        return;
    }
    if (arg0->flags_CCC.bit1) {
        data_ov000_02225a60.flags_78.bit5 = 1;
        arg0->flags_CCC.bit1 = 0;
        return;
    }
    if (data_02187660.flags_A64.bit0 && g_FieldExitReason == 1) {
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
        if (data_ov000_02225a60.flags_78.bit5) {
            break;
        }

        if (*textPtr == 0xFFFF) {
            sub->flags_A0.bit0 = 0;
            sub->curX = curX;
            sub->curY = curY;
            DialogBubble_HandleCtrlCode(sub, 0xFF01, textPtr + 1);
            arg0->unk_CB2 = sub->curY;
            if (data_ov000_02225a60.flags_78.bit5) {
                data_ov000_02225a60.flags_78.bit5 = 0;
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
                    data_ov000_02225a60.flags_78.bit5 = 1;
                    curY = arg0->unk_CAE + 4;
                }
            }
        }
    }

    sub->curX = curX;
    sub->curY = curY;
    sub->textPtr = textPtr;
}

void DialogBubble_HandleCtrlCode(Unk218387CSubA *sub, u32 code, const u16 *args) {
    if (code >= 0xFF00 && code <= 0xFF1F) {
        DialogCharObj_HandleControlTag(sub, code, args);
    }
}

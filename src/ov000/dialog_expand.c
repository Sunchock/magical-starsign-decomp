#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000DialogEntry {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u16 *textPtr;
    /* 0x14 */ u16 buf[60];
    /* 0x8C */ u8 unk_8C[0x0C];
    /* 0x98 */ u16 unk_98;
    /* 0x9A */ u16 unk_9A;
    /* 0x9C */ u16 unk_9C;
} Ov000DialogEntry;

typedef struct Ov000Unk2182260 {
    /* 0x00 */ u8 unk_00[0x9E];
    /* 0x9E */ u16 unk_9E;
    /* 0xA0 */ u16 unk_A0;
    /* 0xA2 */ u16 unk_A2;
} Ov000Unk2182260;

typedef struct Ov000Unk2183776Entry {
    /* 0x00 */ u8 unk_00[0x04];
    /* 0x04 */ u16 name[8];
    /* 0x14 */ u8 unk_14[0x10];
} Ov000Unk2183776Entry;

typedef struct Ov000Actor {
    /* 0x00 */ u8 unk_00[0x66];
    /* 0x66 */ u16 charId;
} Ov000Actor;

typedef struct Ov000DialogExpandState {
    /* 0x00 */ u8 unk_00[0xE4];
    /* 0xE4 */ u16 unk_E4;
    /* 0xE6 */ u16 unk_E6;
    /* 0xE8 */ u16 unk_E8;
    /* 0xEA */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 bit4 : 1;
        u16 rest : 11;
    } flags_EA;
    /* 0xEC */ s16 unk_EC;
} Ov000DialogExpandState;

typedef struct Ov000DialogueState {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ struct {
        u16 bits0_3 : 4;
        u16 bit4 : 1;
        u16 bits5_12 : 8;
        u16 bits13_14 : 2;
        u16 bit15 : 1;
    } flags_30;
} Ov000DialogueState;

typedef struct Ov000DialogRenderState {
    /* 0x00 */ u8 unk_00[0x6C];
    /* 0x6C */ u16 zeroChar;
    /* 0x6E */ u8 unk_6E[0x14];
    /* 0x82 */ u16 unk_82;
} Ov000DialogRenderState;

extern u16 data_02074de0[];
extern u16 data_02074df0[];
extern Ov000Unk2183776Entry data_02183776[];
extern const u16 *data_ov000_02200300;
extern s32 data_ov000_02200304;
extern u16 *data_ov000_02200308;
extern Ov000DialogEntry *data_ov000_0220030c;
extern u16 data_ov000_0220abbc[];
extern Ov000DialogExpandState data_ov000_0220ad60;
extern Ov000DialogueState data_ov000_0220ae60;
extern Ov000DialogRenderState data_ov000_02217660;

extern BOOL func_02004010(u16 ch);
extern BOOL func_0200402c(u16 ch);
extern void GlyphStr_FormatDecimal(u16 *out, s32 val, u16 zeroChar, u16 digits);
extern u16 *func_020046d4(u16 *dst, const u16 *src, const u16 *srcEnd, BOOL writeTerminator);
extern const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);
extern const u16 *NameTable_GetPartyOrNpcName(u16 charId);

extern void DialogStr_SkipToCondBranchOrEnd(const u16 *src);
extern BOOL DialogStr_EvalPartyCondition(s32 cond);
extern void func_ov000_021c6a18(u16 idx);
extern u16 *DialogStr_CopyRangeWithCase(u16 *dst, const u16 *src, const u16 *srcEnd, BOOL writeTerminator);
extern s16 DialogStr_MeasureLineWidth(const u16 *start, const u16 *end);
extern s16 DialogStr_CountChars(const u16 *start, const u16 *end);
extern u16 DialogCtrl_GetArgCount(u16 opcode);
extern u16 DialogStr_ReadCharOrNameSlot(const u16 *src, s32 index);
extern Ov000Actor *func_ov000_021e8194(s32 index);

void Dialog_ExpandText(Ov000DialogEntry *entry, const u16 *src);
u16 *Dialog_ExpandTag(u16 opcode, const u16 *src, u16 *dst);
u16 *Dialog_ExpandControlCode0(u16 opcode, const u16 *src, u16 *dst);
u16 *Dialog_ExpandControlCode2(u16 opcode, const u16 *src, u16 *dst);
u16 *Dialog_ExpandControlCode6(u16 opcode, const u16 *src, u16 *dst);
u16 *Dialog_ExpandControlCodeA(u16 opcode, const u16 *src, u16 *dst);
u16 *Dialog_ExpandControlCodeC(u16 opcode, const u16 *src, u16 *dst);
u16 *Dialog_WritePartyName(u16 idx, u16 *dst);
u16 *Dialog_WriteArticle(u16 *dst, u16 idx);
u16 *Dialog_WriteDecimal(u16 *dst, s32 val, u16 padChar, u16 digits);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Dialog_ExpandText(Ov000DialogEntry *entry, const u16 *src) {
    u16 *dst;

    entry->textPtr = entry->buf;
    data_ov000_02200308 = entry->textPtr;
    Mem_Fill(entry->buf, 0x78, 0xFFFFFFFF);
    data_ov000_0220030c = entry;
    dst = entry->buf;
    while (1) {
        u16 ch = *src;
        if (ch == 0xFFFF) {
            break;
        }
        if (ch >= 0xFF00) {
            data_ov000_02200300 = NULL;
            dst = Dialog_ExpandTag(*src, src + 1, dst);
            if (data_ov000_02200300 != NULL) {
                src = data_ov000_02200300;
            } else {
                src += DialogCtrl_GetArgCount(*src) + 1;
            }
        } else {
            src++;
            *dst++ = ch;
        }
    }
}

u16 *Dialog_ExpandTag(u16 opcode, const u16 *src, u16 *dst) {
    if (opcode >= 0xFF00 && opcode <= 0xFF1F) {
        return Dialog_ExpandControlCode0(opcode, src, dst);
    }
    if (opcode >= 0xFF20 && opcode <= 0xFF5F) {
        return Dialog_ExpandControlCode2(opcode, src, dst);
    }
    if (opcode >= 0xFF60 && opcode <= 0xFF7F) {
        return Dialog_ExpandControlCode6(opcode, src, dst);
    }
    if (opcode >= 0xFFA0 && opcode <= 0xFFBF) {
        return Dialog_ExpandControlCodeA(opcode, src, dst);
    }
    if (opcode >= 0xFFC0 && opcode <= 0xFFCF) {
        return Dialog_ExpandControlCodeC(opcode, src, dst);
    }
    return dst + 1;
}

u16 *Dialog_ExpandControlCode0(u16 opcode, const u16 *src, u16 *dst) {
    u16 buf[50];
    u16 argCount;
    u16 i;

    switch ((s32)opcode) {
    case 0xFF00:
    case 0xFF01:
        data_ov000_0220ad60.unk_E6 = 2;
        data_ov000_0220ad60.flags_EA.bit1 = 0;
        data_ov000_0220ad60.flags_EA.bit2 = data_ov000_0220ad60.flags_EA.bit1;
        break;
    case 0xFF09:
        if (data_ov000_0220ae60.flags_30.bit4 != 0) {
            *dst = 0xF0;
            return dst + 1;
        }
        Mem_Fill(data_ov000_0220abbc, 0x30, 0xFFFFFFFF);
        data_ov000_02200304 = 1;
        {
            u16 *choiceDst = data_ov000_0220abbc;
            while (1) {
                u16 ch = *src;
                if (ch == 0xFFFF || ch == 0xFF01) {
                    break;
                }
                if (ch < 0xFF00) {
                    src++;
                    *choiceDst++ = ch;
                } else {
                    choiceDst = Dialog_ExpandTag(ch, src + 1, choiceDst);
                    src += DialogCtrl_GetArgCount(*src) + 1;
                }
            }
            data_ov000_02200300 = src + 1;
            data_ov000_02200304 = 0;
            return dst;
        }
    case 0xFF0B: {
        u16 *bufPtr;
        u16 len;
        u16 pad;

        Mem_Fill(buf, 0x64, 0xFFFFFFFF);
        bufPtr = buf;
        while (1) {
            u16 ch = *src;
            if (ch == 0xFFFF || ch == 0xFF00 || ch == 0xFF01 || ch == 0xFF03) {
                break;
            }
            if (ch < 0xFF00) {
                src++;
                *bufPtr++ = ch;
            } else {
                bufPtr = Dialog_ExpandTag(ch, src + 1, bufPtr);
                src += DialogCtrl_GetArgCount(*src) + 1;
            }
        }
        len = (u16)DialogStr_CountChars(buf, &buf[49]);
        if (len > 0x11) {
            return dst;
        }
        pad = (u16)((0x12 - len) >> 1);
        if (len > 0xC && (len & 1)) {
            pad++;
        }
        for (i = 0; i < pad; i++) {
            *dst++ = 0;
        }
        return dst;
    }
    case 0xFF0D: {
        u16 *bufPtr;
        s16 width;
        u16 pad;

        Mem_Fill(buf, 0x64, 0xFFFFFFFF);
        bufPtr = buf;
        while (1) {
            u16 ch = *src;
            if (ch == 0xFFFF || ch == 0xFF00 || ch == 0xFF01 || ch == 0xFF03) {
                break;
            }
            if (ch < 0xFF00) {
                src++;
                *bufPtr++ = ch;
            } else {
                bufPtr = Dialog_ExpandTag(ch, src + 1, bufPtr);
                src += DialogCtrl_GetArgCount(*src) + 1;
            }
        }
        width = DialogStr_MeasureLineWidth(buf, &buf[49]);
        if ((u16)width > 0xFF) {
            return dst;
        }
        pad = (u16)(0x80 - (width >> 1));
        if ((u16)(data_ov000_0220ad60.unk_EC * 12) < pad) {
            pad -= (u16)(data_ov000_0220ad60.unk_EC * 12);
        }
        switch (data_ov000_0220ae60.flags_30.bits13_14) {
        case 0:
        case 1:
            break;
        case 2:
        case 3:
            if (pad > 10) {
                pad -= 10;
            } else if (pad > 5) {
                pad -= 5;
            } else {
                pad = 0;
            }
            break;
        }
        if (pad != 0) {
            *dst++ = 0xFF0;
            *dst++ = pad;
        }
        return dst;
    }
    }

    *dst++ = opcode;
    argCount = DialogCtrl_GetArgCount(opcode);
    for (i = 0; i < argCount; i++) {
        *dst++ = *src++;
    }
    return dst;
}

u16 *Dialog_ExpandControlCode2(u16 opcode, const u16 *src, u16 *dst) {
    u16 idx;

    if (opcode >= 0xFF40 && opcode <= 0xFF4C) {
        return Dialog_WritePartyName((u16)(opcode - 0xFF40), dst);
    }
    idx = DialogStr_ReadCharOrNameSlot(src, 0);
    switch ((s32)opcode) {
    case 0xFF20:
        return DialogStr_CopyRangeWithCase(dst, NameTable_GetStringPtr(0, idx),
                                   NameTable_GetStringPtr(0, (u16)(idx + 1)), FALSE);
    case 0xFF21:
        if (idx == 1 && g_GameState.flags.bits.heroGender == 0) {
            return DialogStr_CopyRangeWithCase(dst, data_02074de0, data_02074df0, FALSE);
        }
        if (idx == 2 && g_GameState.flags.bits.heroGender == 1) {
            return DialogStr_CopyRangeWithCase(dst, data_02074de0, data_02074df0, FALSE);
        }
        return DialogStr_CopyRangeWithCase(dst, NameTable_GetStringPtr(1, idx),
                                   NameTable_GetStringPtr(1, (u16)(idx + 1)), FALSE);
    case 0xFF22:
        if (data_ov000_0220ad60.flags_EA.bit0 != 0) {
            dst = Dialog_WriteArticle(dst, idx);
            data_ov000_0220ad60.flags_EA.bit0 = 0;
        }
        return DialogStr_CopyRangeWithCase(dst, NameTable_GetStringPtr(8, idx),
                                   NameTable_GetStringPtr(8, (u16)(idx + 1)), FALSE);
    case 0xFF23:
        return DialogStr_CopyRangeWithCase(dst, NameTable_GetStringPtr(5, idx),
                                   NameTable_GetStringPtr(5, (u16)(idx + 1)), FALSE);
    case 0xFF30:
        return DialogStr_CopyRangeWithCase(dst, NameTable_GetStringPtr(9, idx),
                                   NameTable_GetStringPtr(9, (u16)(idx + 1)), FALSE);
    case 0xFF31:
        dst = Dialog_WriteArticle(dst, idx);
        return DialogStr_CopyRangeWithCase(dst, NameTable_GetStringPtr(8, idx),
                                   NameTable_GetStringPtr(8, (u16)(idx + 1)), FALSE);
    case 0xFF32:
        if (data_ov000_0220ad60.unk_E4 == 1) {
            if (data_ov000_0220ad60.flags_EA.bit0 != 0) {
                dst = Dialog_WriteArticle(dst, idx);
                data_ov000_0220ad60.flags_EA.bit0 = 0;
            }
            return DialogStr_CopyRangeWithCase(dst, NameTable_GetStringPtr(8, idx),
                                       NameTable_GetStringPtr(8, (u16)(idx + 1)), FALSE);
        } else {
            return DialogStr_CopyRangeWithCase(dst, NameTable_GetStringPtr(9, idx),
                                       NameTable_GetStringPtr(9, (u16)(idx + 1)), FALSE);
        }
    case 0xFF33:
        if (data_ov000_0220ad60.unk_E4 == 1) {
            dst = Dialog_WriteArticle(dst, idx);
            return DialogStr_CopyRangeWithCase(dst, NameTable_GetStringPtr(8, idx),
                                       NameTable_GetStringPtr(8, (u16)(idx + 1)), FALSE);
        } else {
            dst = Dialog_WriteDecimal(dst, data_ov000_0220ad60.unk_E4,
                                      data_ov000_02217660.zeroChar, 10);
            *dst++ = 0;
            return DialogStr_CopyRangeWithCase(dst, NameTable_GetStringPtr(9, idx),
                                       NameTable_GetStringPtr(9, (u16)(idx + 1)), FALSE);
        }
    case 0xFF34:
        dst = Dialog_WriteArticle(dst, idx);
        return DialogStr_CopyRangeWithCase(dst, NameTable_GetStringPtr(9, idx),
                                   NameTable_GetStringPtr(9, (u16)(idx + 1)), FALSE);
    default:
        return dst;
    }
}

u16 *Dialog_ExpandControlCode6(u16 opcode, const u16 *src, u16 *dst) {
    switch ((s32)opcode) {
    case 0xFF60:
        data_ov000_0220ad60.unk_E4 = (u16)g_GameState.money;
        return Dialog_WriteDecimal(dst, data_ov000_0220ad60.unk_E4,
                                  data_ov000_02217660.zeroChar, 10);
    case 0xFF61: {
        u16 charId = func_ov000_021e8194(DialogStr_ReadCharOrNameSlot(src, 0))->charId;
        if (charId == 1 && g_GameState.flags.bits.heroGender == 0) {
            return DialogStr_CopyRangeWithCase(dst, data_02074de0, data_02074df0, FALSE);
        }
        if (charId == 2 && g_GameState.flags.bits.heroGender == 1) {
            return DialogStr_CopyRangeWithCase(dst, data_02074de0, data_02074df0, FALSE);
        }
        {
            const u16 *name = NameTable_GetPartyOrNpcName(charId);
            return DialogStr_CopyRangeWithCase(dst, name, name + 8, FALSE);
        }
    }
    }
    return dst;
}

u16 *Dialog_ExpandControlCodeA(u16 opcode, const u16 *src, u16 *dst) {
    switch ((s32)opcode) {
    case 0xFFA0:
        data_ov000_0220ad60.unk_E4 = DialogStr_ReadCharOrNameSlot(src, 0);
        return Dialog_WriteDecimal(dst, data_ov000_0220ad60.unk_E4,
                                  data_ov000_02217660.zeroChar, 10);
    case 0xFFA1:
        *dst = (u16)(*src + 0xFE0);
        if (*src + 0xFE0 <= 0xFE3) {
            data_ov000_0220ae60.flags_30.bit4 = 1;
        }
        return dst + 1;
    case 0xFFA2:
        data_ov000_0220ad60.unk_E4 = ((Ov000Unk2182260 *)data_02182260)->unk_A2;
        return Dialog_WriteDecimal(dst, data_ov000_0220ad60.unk_E4,
                                  data_ov000_02217660.zeroChar, 10);
    case 0xFFA3:
        if (data_ov000_0220ad60.flags_EA.bit0 != 0) {
            dst = Dialog_WriteArticle(dst, ((Ov000Unk2182260 *)data_02182260)->unk_9E);
            data_ov000_0220ad60.flags_EA.bit0 = 0;
        }
        return DialogStr_CopyRangeWithCase(dst,
                                   NameTable_GetStringPtr(8, ((Ov000Unk2182260 *)data_02182260)->unk_9E),
                                   NameTable_GetStringPtr(8, (u16)(((Ov000Unk2182260 *)data_02182260)->unk_9E + 1)),
                                   FALSE);
    case 0xFFA4:
        data_ov000_0220ad60.unk_E4 = ((Ov000Unk2182260 *)data_02182260)->unk_A0;
        return Dialog_WriteDecimal(dst, data_ov000_0220ad60.unk_E4,
                                  data_ov000_02217660.zeroChar, 10);
    case 0xFFA5:
    case 0xFFA6:
    case 0xFFA7:
    case 0xFFA8:
    case 0xFFA9:
        if (dst == data_ov000_02200308) {
            func_ov000_021c6a18((u16)(opcode - 0xFFA5));
        } else {
            *dst++ = opcode;
        }
        return dst;
    case 0xFFAA:
        data_ov000_02217660.unk_82 |= 0x10;
        return dst;
    case 0xFFAB:
        if (data_ov000_0220030c != NULL) {
            Ov000Unk2183776Entry *entry = &data_02183776[data_ov000_0220030c->unk_98];
            return DialogStr_CopyRangeWithCase(dst, entry->name, entry->name + 8, FALSE);
        }
        /* fallthrough */
    case 0xFFAC:
        if (data_ov000_0220030c != NULL) {
            data_ov000_0220ad60.unk_E4 = data_ov000_0220030c->unk_9A;
            return Dialog_WriteDecimal(dst, data_ov000_0220ad60.unk_E4,
                                      data_ov000_02217660.zeroChar, 10);
        }
        /* fallthrough */
    case 0xFFAD:
        if (data_ov000_0220030c != NULL) {
            data_ov000_0220ad60.unk_E4 = data_ov000_0220030c->unk_9C;
            return Dialog_WriteDecimal(dst, data_ov000_0220ad60.unk_E4,
                                      data_ov000_02217660.zeroChar, 10);
        }
        /* fallthrough */
    case 0xFFB0:
        if (data_ov000_0220ad60.unk_E4 == 1) {
            data_ov000_0220ad60.flags_EA.bit0 = 1;
        }
        return dst;
    case 0xFFB1:
        *dst++ = (u16)(DialogStr_ReadCharOrNameSlot(src, 0) + 0xE0);
        return dst;
    case 0xFFB2:
        data_ov000_0220ad60.unk_E4 = DialogStr_ReadCharOrNameSlot(src, 0);
        return dst;
    case 0xFFB3:
        if (data_ov000_0220ad60.unk_E4 != 1) {
            u16 prev = dst[-1];
            if (func_02004010(prev)) {
                if (prev == 0x31) {
                    *dst++ = 0x23;
                }
                *dst++ = 0x31;
            } else if (func_0200402c(prev)) {
                if (prev == 0x13) {
                    *dst++ = 5;
                }
                *dst++ = 0x13;
            }
            return dst;
        }
        /* fallthrough */
    case 0xFFB4:
        data_ov000_0220ad60.unk_E6 = 3;
        data_ov000_0220ad60.flags_EA.bit2 = 1;
        return dst;
    case 0xFFB5:
        data_ov000_0220ad60.unk_E6 = *src;
        if (data_ov000_0220ad60.unk_E6 == 2) {
            data_ov000_0220ad60.flags_EA.bit1 = 0;
            data_ov000_0220ad60.flags_EA.bit2 = data_ov000_0220ad60.flags_EA.bit1;
        } else {
            data_ov000_0220ad60.flags_EA.bit2 = 1;
            data_ov000_0220ad60.flags_EA.bit1 = 0;
        }
        return dst;
    case 0xFFB6:
        data_ov000_0220ad60.unk_E6 = *src;
        if (data_ov000_0220ad60.unk_E6 == 2) {
            data_ov000_0220ad60.flags_EA.bit1 = 0;
            data_ov000_0220ad60.flags_EA.bit2 = data_ov000_0220ad60.flags_EA.bit1;
        } else {
            data_ov000_0220ad60.flags_EA.bit2 = 0;
            data_ov000_0220ad60.flags_EA.bit1 = 1;
        }
        return dst;
    case 0xFFB7:
        return DialogStr_CopyRangeWithCase(dst,
                                   NameTable_GetStringPtr(9, ((Ov000Unk2182260 *)data_02182260)->unk_9E),
                                   NameTable_GetStringPtr(9, (u16)(((Ov000Unk2182260 *)data_02182260)->unk_9E + 1)),
                                   FALSE);
    case 0xFFB8:
        dst = Dialog_WriteArticle(dst, ((Ov000Unk2182260 *)data_02182260)->unk_9E);
        return DialogStr_CopyRangeWithCase(dst,
                                   NameTable_GetStringPtr(8, ((Ov000Unk2182260 *)data_02182260)->unk_9E),
                                   NameTable_GetStringPtr(8, (u16)(((Ov000Unk2182260 *)data_02182260)->unk_9E + 1)),
                                   FALSE);
    case 0xFFB9:
        data_ov000_0220ad60.unk_E4 = ((Ov000Unk2182260 *)data_02182260)->unk_A0;
        if (data_ov000_0220ad60.unk_E4 == 1) {
            if (data_ov000_0220ad60.flags_EA.bit0 != 0) {
                dst = Dialog_WriteArticle(dst, ((Ov000Unk2182260 *)data_02182260)->unk_9E);
                data_ov000_0220ad60.flags_EA.bit0 = 0;
            }
            return DialogStr_CopyRangeWithCase(dst,
                                       NameTable_GetStringPtr(8, ((Ov000Unk2182260 *)data_02182260)->unk_9E),
                                       NameTable_GetStringPtr(8, (u16)(((Ov000Unk2182260 *)data_02182260)->unk_9E + 1)),
                                       FALSE);
        } else {
            return DialogStr_CopyRangeWithCase(dst,
                                       NameTable_GetStringPtr(9, ((Ov000Unk2182260 *)data_02182260)->unk_9E),
                                       NameTable_GetStringPtr(9, (u16)(((Ov000Unk2182260 *)data_02182260)->unk_9E + 1)),
                                       FALSE);
        }
    case 0xFFBA:
        data_ov000_0220ad60.unk_E4 = ((Ov000Unk2182260 *)data_02182260)->unk_A0;
        if (data_ov000_0220ad60.unk_E4 == 1) {
            dst = Dialog_WriteArticle(dst, ((Ov000Unk2182260 *)data_02182260)->unk_9E);
            return DialogStr_CopyRangeWithCase(dst,
                                       NameTable_GetStringPtr(8, ((Ov000Unk2182260 *)data_02182260)->unk_9E),
                                       NameTable_GetStringPtr(8, (u16)(((Ov000Unk2182260 *)data_02182260)->unk_9E + 1)),
                                       FALSE);
        } else {
            dst = Dialog_WriteDecimal(dst, data_ov000_0220ad60.unk_E4,
                                      data_ov000_02217660.zeroChar, 10);
            *dst++ = 0;
            return DialogStr_CopyRangeWithCase(dst,
                                       NameTable_GetStringPtr(9, ((Ov000Unk2182260 *)data_02182260)->unk_9E),
                                       NameTable_GetStringPtr(9, (u16)(((Ov000Unk2182260 *)data_02182260)->unk_9E + 1)),
                                       FALSE);
        }
    default:
        return dst;
    }
}

u16 *Dialog_ExpandControlCodeC(u16 opcode, const u16 *src, u16 *dst) {
    switch ((s32)opcode) {
    case 0xFFC0:
        break;
    case 0xFFC1:
    case 0xFFC2:
    case 0xFFC3:
    case 0xFFC4:
    case 0xFFC5:
    case 0xFFC6:
        if (data_ov000_0220ad60.flags_EA.bit3 != 0) {
            if (data_ov000_0220ad60.flags_EA.bit4 == 0) {
                data_ov000_0220ad60.flags_EA.bit4 = 1;
            }
            DialogStr_SkipToCondBranchOrEnd(src);
            return dst;
        } else {
            u16 cond = (u16)(opcode - 0xFFC1);
            if (!DialogStr_EvalPartyCondition(cond)) {
                DialogStr_SkipToCondBranchOrEnd(src);
                return dst;
            }
            data_ov000_0220ad60.unk_E8 = cond;
            data_ov000_0220ad60.flags_EA.bit3 = 1;
            data_ov000_0220ad60.flags_EA.bit4 = 0;
        }
        break;
    case 0xFFC8:
        data_ov000_0220ad60.unk_E8 = 5;
        data_ov000_0220ad60.flags_EA.bit3 = 0;
        data_ov000_0220ad60.flags_EA.bit4 = 0;
        break;
    }
    return dst;
}

u16 *Dialog_WritePartyName(u16 idx, u16 *dst) {
    if (idx == 0) {
        if (g_GameState.flags.bits.heroGender == 0) {
            return DialogStr_CopyRangeWithCase(dst, data_02074de0, data_02074df0, FALSE);
        }
        if (g_GameState.flags.bits.heroGender == 1) {
            return DialogStr_CopyRangeWithCase(dst, data_02074de0, data_02074df0, FALSE);
        }
        {
            const u16 *s0 = NameTable_GetStringPtr(1, 1);
            const u16 *s1 = NameTable_GetStringPtr(1, 2);
            return DialogStr_CopyRangeWithCase(dst, s0, s1, FALSE);
        }
    } else {
        const u16 *name;
        if (data_ov000_02200304 != 0 && idx == 1) {
            data_ov000_02217660.unk_82 |= 0x10;
        }
        name = NameTable_GetPartyOrNpcName((u16)(idx + 2));
        return DialogStr_CopyRangeWithCase(dst, name, name + 8, FALSE);
    }
}

u16 *Dialog_WriteArticle(u16 *dst, u16 idx) {
    const u16 *s0;
    const u16 *s1;
    u16 *end;

    if (g_GameState.flags.bits.language == 1) {
        return dst;
    }
    s0 = NameTable_GetStringPtr(7, idx);
    s1 = NameTable_GetStringPtr(7, (u16)(idx + 1));
    end = func_020046d4(dst, s0, s1, FALSE);
    if (end != dst) {
        if (s1[-2] != 0x50) {
            *end++ = 0;
        }
    }
    return end;
}

u16 *Dialog_WriteDecimal(u16 *dst, s32 val, u16 padChar, u16 digits) {
    u16 buf[12];
    BOOL started;
    u16 i;
    u16 *ptr;

    GlyphStr_FormatDecimal(buf, val, data_ov000_02217660.zeroChar, digits);
    started = FALSE;
    ptr = buf;
    for (i = 0; i < digits; i++, ptr++) {
        if (started || i == digits - 1 || *ptr != padChar) {
            *dst++ = *ptr;
            started = TRUE;
        }
    }
    return dst;
}

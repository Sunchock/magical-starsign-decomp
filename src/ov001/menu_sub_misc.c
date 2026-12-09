#include "character.h"
#include "game_state.h"
#include "types.h"

typedef struct MenuTextQueueEntry {
    /* 0x000 */ u16 *textPtr;
    /* 0x004 */ u16 buf[350];
    /* 0x2C0 */ u32 unk_2C0;
    /* 0x2C4 */ s16 x;
    /* 0x2C6 */ s16 y;
    /* 0x2C8 */ u16 len;
    /* 0x2CA */ struct {
        u16 color : 4;
        u16 align : 2;
        u16 bit6  : 1;
        u16 bit7  : 1;
        u16 bit8  : 1;
        u16 bit9  : 1;
        u16 bit10 : 1;
        u16 pad   : 5;
    } flags;
} MenuTextQueueEntry;

typedef struct MenuTextQueueCtrl {
    MenuTextQueueEntry *entries;
    u16 count;
    u16 unk_06;
} MenuTextQueueCtrl;

typedef struct MenuTextMgrMain {
    u8 unk_00[0x96C];
    MenuTextQueueCtrl *oamQueue;
    u8 unk_970[0x8];
    MenuTextQueueCtrl *bgQueue;
} MenuTextMgrMain;

typedef struct MenuTextMgrSub {
    u8 unk_00[0xD00];
    MenuTextQueueCtrl *oamQueue;
    u8 unk_D04[0x8];
    MenuTextQueueCtrl *bgQueue;
} MenuTextMgrSub;

typedef struct MenuTextVarsState {
    u16 unk_00;         /* +0x00 */
    u16 lineCount;      /* +0x02 */
    u8 unk_04[0x24];
    u16 slots[8];       /* +0x28 */
    u16 caseMode;       /* +0x38 */
    u16 condActive;     /* +0x3A */
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 rest : 12;
    } flags3C;          /* +0x3C */
} MenuTextVarsState;

typedef struct BestiaryDescView {
    u8 unk_00[0x88];
    u16 descBuf[800];   /* +0x88 == 0x021ed4e0 */
} BestiaryDescView;

typedef struct GlyphRenderMiscState {
    u8 unk_00[0x90];
    u16 zeroChar;       /* +0x90 */
} GlyphRenderMiscState;

typedef struct EncyclopediaCharProfile {
    u16 text[0x29];     /* +0x00..+0x52 */
    u8 unk_52[0x22];
} EncyclopediaCharProfile;

extern u16 data_02074de0[];
extern u16 data_02074df0[];
extern const u16 *data_ov001_021d3140;
extern EncyclopediaCharProfile data_ov001_021ea63c[];
extern BestiaryDescView data_ov001_021ed458;
extern MenuTextVarsState data_ov001_021edb58;
extern MenuTextMgrSub data_ov001_02203158;
extern GlyphRenderMiscState data_ov001_02209758;
extern MenuTextMgrMain data_ov001_0221f158;

extern void Mem_Copy(const void *src, void *dst, u32 size);
extern void Mem_Fill(void *dst, u32 size, u32 value);
extern u16 func_02004048(u16 ch);
extern u16 func_02004064(u16 ch);
extern void GlyphStr_FormatDecimal(u16 *out, s32 val, u16 zeroChar, u16 digits);
extern u16 GlyphStr_CountLines(const u16 *str);
extern const u16 *func_02004694(const u16 *str, u16 lineIndex);
extern u16 *func_020046d4(u16 *dst, const u16 *src, const u16 *srcEnd, BOOL writeTerminator);
extern void GlyphStr_CopyRange(u16 *dst, const u16 *start, const u16 *end);
extern const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);
extern const u16 *NameTable_GetPartyOrNpcName(s32 id);
extern void GlyphStr_SkipToCondBranchOrEnd(const u16 *str);
extern BOOL GlyphStr_EvalPartyCondition(u16 cond);
extern u16 GlyphStr_LenUntilDelim(const u16 *start, const u16 *end);
extern u16 GlyphCtrl_GetArgCount(u16 opcode);
extern u16 GlyphStr_ReadCharOrNameSlot(const u16 *str, s32 index);
extern const u16 *EncyclopediaMsg_GetSpellSkillDescPtr(u16 index);
extern const u16 *EncyclopediaMsg_GetOrbItemDescPtr(u16 index);
extern Character *Party_GetCharacter(s32 index);

void Encyclopedia_LoadOrbItemDesc(s32 id, s16 lineIdx);
void Encyclopedia_LoadSpellSkillDesc(s32 id, s16 lineIdx);
void Encyclopedia_LoadCharProfileDesc(s32 id);
void MenuText_QueueFormattedRangeOamSub(const u16 *start, const u16 *end, s16 x, s16 y, u16 color);
void GlyphStr_FormatAndExpand(u16 *dst, const u16 *src);
u16 *GlyphStr_DispatchCtrlCode(u16 opcode, const u16 *src, u16 *dst);
u16 *GlyphStr_CopyCtrlCodeWithArgs(u16 opcode, const u16 *src, u16 *dst);
u16 *GlyphStr_HandleNameCtrlCode(u16 opcode, const u16 *src, u16 *dst);
u16 *GlyphStr_HandleMoneyOrCharCtrlCode(u16 opcode, const u16 *src, u16 *dst);
u16 *GlyphStr_HandleVarOrCaseCtrlCode(u16 opcode, const u16 *src, u16 *dst);
u16 *GlyphStr_HandleCondCtrlCode(u16 opcode, const u16 *src, u16 *dst);
u16 *GlyphStr_AppendPartyMemberName(u16 idx, u16 *dst);
u16 *GlyphStr_AppendDecimalTrimmed(u16 *dst, s32 val, u16 padChar, u16 digits);
void MenuText_SetLastOamEntryFlagsSub(s32 bit6, s32 bit9);
void MenuText_SetLastOamEntryFlagsMain(s32 bit6, s32 bit9);
void MenuText_SetLastBgEntryFlagsSub(s32 bit7, s32 mode);
void MenuText_SetLastBgEntryFlagsMain(s32 bit7, s32 mode);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Encyclopedia_LoadOrbItemDesc(s32 id, s16 lineIdx) {
    u16 buf[800];
    const u16 *text;
    const u16 *start;
    const u16 *end;
    u16 len;
    u16 *descBuf;

    data_ov001_021ed458.descBuf[0] = 0xFFFF;
    text = EncyclopediaMsg_GetOrbItemDescPtr((u16)(id + 0x32));
    data_ov001_021edb58.lineCount = GlyphStr_CountLines(text);
    start = func_02004694(text, (u16)lineIdx);
    if (start == NULL) {
        return;
    }
    end = func_02004694(text, (u16)(lineIdx + 1));
    if (end == NULL) {
        return;
    }
    len = (u16)((u32)end - (u32)start);
    Mem_Copy(start, buf, len);
    buf[(u16)(len / 2)] = 0xFFFF;
    descBuf = data_ov001_021ed458.descBuf;
    Mem_Fill(descBuf, 0x640, 0xFFFFFFFF);
    GlyphStr_FormatAndExpand(descBuf, buf);
}

void Encyclopedia_LoadSpellSkillDesc(s32 id, s16 lineIdx) {
    u16 buf[800];
    const u16 *text;
    const u16 *start;
    const u16 *end;
    u16 len;
    u16 *descBuf;

    data_ov001_021ed458.descBuf[0] = 0xFFFF;
    text = EncyclopediaMsg_GetSpellSkillDescPtr((u16)(id + 0x32));
    data_ov001_021edb58.lineCount = GlyphStr_CountLines(text);
    start = func_02004694(text, (u16)lineIdx);
    if (start == NULL) {
        return;
    }
    end = func_02004694(text, (u16)(lineIdx + 1));
    if (end == NULL) {
        return;
    }
    len = (u16)((u32)end - (u32)start);
    Mem_Copy(start, buf, len);
    buf[(u16)(len / 2)] = 0xFFFF;
    descBuf = data_ov001_021ed458.descBuf;
    Mem_Fill(descBuf, 0x640, 0xFFFFFFFF);
    GlyphStr_FormatAndExpand(descBuf, buf);
}

void Encyclopedia_LoadCharProfileDesc(s32 id) {
    u16 *buf = data_ov001_021ed458.descBuf;

    Mem_Fill(buf, 0x640, 0xFFFFFFFF);
    GlyphStr_CopyRange(buf, data_ov001_021ea63c[id].text,
                       data_ov001_021ea63c[id].text + 0x29);
}

void MenuText_QueueFormattedRangeOamSub(const u16 *start, const u16 *end, s16 x, s16 y, u16 color) {
    u16 buf[250];
    u16 len;
    MenuTextQueueEntry *entry;
    u32 idx = data_ov001_02203158.oamQueue->count;

    if (idx >= 16) {
        return;
    }
    len = (u16)((u32)end - (u32)start);
    entry = &data_ov001_02203158.oamQueue->entries[idx];
    Mem_Copy(start, buf, len);
    buf[(u16)(len >> 1)] = 0xFFFF;
    Mem_Fill(entry->buf, 700, 0xFFFFFFFF);
    GlyphStr_FormatAndExpand(entry->buf, buf);
    entry->textPtr = entry->buf;
    entry->len = GlyphStr_LenUntilDelim(entry->buf, (const u16 *)&entry->unk_2C0);
    entry->flags.color = color;
    entry->flags.align = 1;
    entry->flags.bit6 = 0;
    entry->flags.bit7 = 0;
    entry->flags.bit8 = 0;
    entry->flags.bit10 = 0;
    entry->x = x;
    entry->y = y;
    data_ov001_02203158.oamQueue->count++;
}

void GlyphStr_FormatAndExpand(u16 *dst, const u16 *src) {
    data_ov001_021edb58.flags3C.bit0 = 0;
    data_ov001_021edb58.caseMode = 2;
    data_ov001_021edb58.flags3C.bit1 = 0;
    data_ov001_021edb58.condActive = 5;
    data_ov001_021edb58.flags3C.bit2 = 0;
    data_ov001_021edb58.flags3C.bit3 = 0;

    while (1) {
        u16 ch = *src;
        if (ch == 0xFFFF) {
            return;
        }
        if (ch >= 0xFF00) {
            data_ov001_021d3140 = NULL;
            dst = GlyphStr_DispatchCtrlCode(*src, src + 1, dst);
            if (data_ov001_021d3140 != NULL) {
                src = data_ov001_021d3140;
            } else {
                src += GlyphCtrl_GetArgCount(*src) + 1;
            }
        } else if (data_ov001_021edb58.flags3C.bit1 != 0 || data_ov001_021edb58.flags3C.bit0 != 0) {
            if (data_ov001_021edb58.flags3C.bit1 != 0) {
                *dst = func_02004064(ch);
            } else {
                *dst = func_02004048(ch);
            }
            if (data_ov001_021edb58.caseMode == 0) {
                if (*dst == 0) {
                    data_ov001_021edb58.caseMode = 2;
                    data_ov001_021edb58.flags3C.bit0 = 0;
                    data_ov001_021edb58.flags3C.bit1 = data_ov001_021edb58.flags3C.bit0;
                }
            } else if (data_ov001_021edb58.caseMode == 3) {
                data_ov001_021edb58.caseMode = 2;
                data_ov001_021edb58.flags3C.bit0 = 0;
                data_ov001_021edb58.flags3C.bit1 = data_ov001_021edb58.flags3C.bit0;
            }
            src++;
            dst++;
        } else {
            src++;
            *dst++ = ch;
        }
    }
}

u16 *GlyphStr_DispatchCtrlCode(u16 opcode, const u16 *src, u16 *dst) {
    if (opcode >= 0xFF00 && opcode <= 0xFF1F) {
        return GlyphStr_CopyCtrlCodeWithArgs(opcode, src, dst);
    }
    if (opcode >= 0xFF20 && opcode <= 0xFF5F) {
        return GlyphStr_HandleNameCtrlCode(opcode, src, dst);
    }
    if (opcode >= 0xFF60 && opcode <= 0xFF7F) {
        return GlyphStr_HandleMoneyOrCharCtrlCode(opcode, src, dst);
    }
    if (opcode >= 0xFFA0 && opcode <= 0xFFBF) {
        return GlyphStr_HandleVarOrCaseCtrlCode(opcode, src, dst);
    }
    if (opcode >= 0xFFC0 && opcode <= 0xFFCF) {
        return GlyphStr_HandleCondCtrlCode(opcode, src, dst);
    }
    return dst + 1;
}

u16 *GlyphStr_CopyCtrlCodeWithArgs(u16 opcode, const u16 *src, u16 *dst) {
    u16 argCount;
    u16 i;

    *dst++ = opcode;
    argCount = GlyphCtrl_GetArgCount(opcode);
    for (i = 0; i < argCount; i++) {
        *dst++ = *src++;
    }
    return dst;
}

u16 *GlyphStr_HandleNameCtrlCode(u16 opcode, const u16 *src, u16 *dst) {
    u16 idx = GlyphStr_ReadCharOrNameSlot(src, 0);

    if (opcode >= 0xFF40 && opcode <= 0xFF45) {
        return GlyphStr_AppendPartyMemberName((u16)(opcode - 0xFF40), dst);
    }
    switch (opcode) {
    case 0xFF20:
        return func_020046d4(dst, NameTable_GetStringPtr(0, idx),
                             NameTable_GetStringPtr(0, (u16)(idx + 1)), FALSE);
    case 0xFF21:
        if (idx == 1 && g_GameState.flags.bits.heroGender == 0) {
            return func_020046d4(dst, data_02074de0, data_02074df0, FALSE);
        }
        if (idx == 2 && g_GameState.flags.bits.heroGender == 1) {
            return func_020046d4(dst, data_02074de0, data_02074df0, FALSE);
        }
        return func_020046d4(dst, NameTable_GetStringPtr(1, idx),
                             NameTable_GetStringPtr(1, (u16)(idx + 1)), FALSE);
    case 0xFF22:
        return func_020046d4(dst, NameTable_GetStringPtr(8, idx),
                             NameTable_GetStringPtr(8, (u16)(idx + 1)), FALSE);
    case 0xFF23:
        return func_020046d4(dst, NameTable_GetStringPtr(5, idx),
                             NameTable_GetStringPtr(5, (u16)(idx + 1)), FALSE);
    default:
        return dst;
    }
}

u16 *GlyphStr_HandleMoneyOrCharCtrlCode(u16 opcode, const u16 *src, u16 *dst) {
    switch (opcode) {
    case 0xFF60:
        return GlyphStr_AppendDecimalTrimmed(dst, g_GameState.money, data_ov001_02209758.zeroChar, 10);
    case 0xFF61: {
        u16 partyIdx = GlyphStr_ReadCharOrNameSlot(src, 0);
        u8 charId = Party_GetCharacter(partyIdx)->charId;

        switch (charId) {
        case 1:
        case 2:
            return func_020046d4(dst, data_02074de0, data_02074df0, FALSE);
        default: {
            const u16 *name = NameTable_GetPartyOrNpcName(charId);
            return func_020046d4(dst, name, name + 8, FALSE);
        }
        }
    }
    default:
        return dst;
    }
}

u16 *GlyphStr_HandleVarOrCaseCtrlCode(u16 opcode, const u16 *src, u16 *dst) {
    switch ((s32)opcode) {
    case 0xFFA0: {
        u16 val = GlyphStr_ReadCharOrNameSlot(src, 0);
        return GlyphStr_AppendDecimalTrimmed(dst, val, data_ov001_02209758.zeroChar, 10);
    }
    case 0xFFB1:
        *dst++ = (u16)(GlyphStr_ReadCharOrNameSlot(src, 0) + 0xE0);
        return dst;
    case 0xFFB4:
        data_ov001_021edb58.caseMode = 3;
        data_ov001_021edb58.flags3C.bit1 = 1;
        return dst;
    case 0xFFB5:
        data_ov001_021edb58.caseMode = *src;
        if (data_ov001_021edb58.caseMode == 2) {
            data_ov001_021edb58.flags3C.bit0 = 0;
            data_ov001_021edb58.flags3C.bit1 = data_ov001_021edb58.flags3C.bit0;
        } else {
            data_ov001_021edb58.flags3C.bit1 = 1;
            data_ov001_021edb58.flags3C.bit0 = 0;
        }
        return dst;
    case 0xFFB6:
        data_ov001_021edb58.caseMode = *src;
        if (data_ov001_021edb58.caseMode == 2) {
            data_ov001_021edb58.flags3C.bit0 = 0;
            data_ov001_021edb58.flags3C.bit1 = data_ov001_021edb58.flags3C.bit0;
        } else {
            data_ov001_021edb58.flags3C.bit1 = 0;
            data_ov001_021edb58.flags3C.bit0 = 1;
        }
        return dst;
    default:
        return dst;
    }
}

u16 *GlyphStr_HandleCondCtrlCode(u16 opcode, const u16 *src, u16 *dst) {
    switch (opcode) {
    case 0xFFC0:
        break;
    case 0xFFC1:
    case 0xFFC2:
    case 0xFFC3:
    case 0xFFC4:
    case 0xFFC5:
    case 0xFFC6:
        if (data_ov001_021edb58.flags3C.bit2 != 0) {
            if (data_ov001_021edb58.flags3C.bit3 == 0) {
                data_ov001_021edb58.flags3C.bit3 = 1;
            }
            GlyphStr_SkipToCondBranchOrEnd(src);
            return dst;
        } else {
            u16 cond = (u16)(opcode - 0xFFC1);
            if (!GlyphStr_EvalPartyCondition(cond)) {
                GlyphStr_SkipToCondBranchOrEnd(src);
                return dst;
            }
            data_ov001_021edb58.condActive = cond;
            data_ov001_021edb58.flags3C.bit2 = 1;
            data_ov001_021edb58.flags3C.bit3 = 0;
        }
        break;
    case 0xFFC8:
        data_ov001_021edb58.condActive = 5;
        data_ov001_021edb58.flags3C.bit2 = 0;
        data_ov001_021edb58.flags3C.bit3 = 0;
        break;
    }
    return dst;
}

u16 *GlyphStr_AppendPartyMemberName(u16 idx, u16 *dst) {
    if (idx == 0) {
        if (g_GameState.flags.bits.heroGender == 0) {
            return func_020046d4(dst, data_02074de0, data_02074df0, FALSE);
        }
        if (g_GameState.flags.bits.heroGender == 1) {
            return func_020046d4(dst, data_02074de0, data_02074df0, FALSE);
        }
        {
            const u16 *s0 = NameTable_GetStringPtr(1, 1);
            const u16 *s1 = NameTable_GetStringPtr(1, 2);
            return func_020046d4(dst, s0, s1, FALSE);
        }
    } else {
        const u16 *name = NameTable_GetPartyOrNpcName((u16)(idx + 2));
        return func_020046d4(dst, name, name + 8, FALSE);
    }
}

u16 *GlyphStr_AppendDecimalTrimmed(u16 *dst, s32 val, u16 padChar, u16 digits) {
    u16 buf[12];
    BOOL started;
    u16 i;
    u16 *ptr;

    GlyphStr_FormatDecimal(buf, val, data_ov001_02209758.zeroChar, digits);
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

void MenuText_SetLastOamEntryFlagsSub(s32 bit6, s32 bit9) {
    MenuTextQueueCtrl *queue = data_ov001_02203158.oamQueue;
    MenuTextQueueEntry *entry;

    if (queue->count == 0) {
        return;
    }
    entry = &queue->entries[queue->count];
    entry[-1].flags.bit6 = (u16)bit6;
    entry[-1].flags.bit9 = (u16)bit9;
}

void MenuText_SetLastOamEntryFlagsMain(s32 bit6, s32 bit9) {
    MenuTextQueueCtrl *queue = data_ov001_0221f158.oamQueue;
    MenuTextQueueEntry *entry;

    if (queue->count == 0) {
        return;
    }
    entry = &queue->entries[queue->count];
    entry[-1].flags.bit6 = (u16)bit6;
    entry[-1].flags.bit9 = (u16)bit9;
}

void MenuText_SetLastBgEntryFlagsSub(s32 bit7, s32 mode) {
    MenuTextQueueCtrl *queue = data_ov001_02203158.bgQueue;
    MenuTextQueueEntry *entry;

    if (queue->count == 0) {
        return;
    }
    entry = &queue->entries[queue->count];
    entry[-1].flags.bit7 = (u16)bit7;
    entry[-1].flags.bit8 = (u16)(mode == 0);
    entry[-1].flags.bit10 = (u16)mode;
}

void MenuText_SetLastBgEntryFlagsMain(s32 bit7, s32 mode) {
    MenuTextQueueCtrl *queue = data_ov001_0221f158.bgQueue;
    MenuTextQueueEntry *entry;

    if (queue->count == 0) {
        return;
    }
    entry = &queue->entries[queue->count];
    entry[-1].flags.bit7 = (u16)bit7;
    entry[-1].flags.bit8 = (u16)(mode == 0);
    entry[-1].flags.bit10 = (u16)mode;
}

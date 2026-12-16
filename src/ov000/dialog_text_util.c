/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "character.h"
#include "field.h"
#include "script.h"
#include "game_state.h"
#include "gfx.h"

typedef struct DialogCtrlTagInfo {
    /* 0x00 */ u16 argCount;
    /* 0x02 */ u16 opcode;
} DialogCtrlTagInfo;

typedef struct DialogActorIconEntry {
    /* 0x00 */ s16 actorId;
    /* 0x02 */ s16 values[5];
} DialogActorIconEntry;

typedef struct DialogGlyphSlot {
    /* 0x00 */ u8 unk_00[0x04];
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u8 unk_08[0x04];
    /* 0x0C */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 rest : 15;
        } bits;
    } flags_0C;
    /* 0x0E */ u16 unk_0E;
} DialogGlyphSlot;

typedef struct DialogRubyEntry {
    /* 0x00 */ u16 text[31];
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 rest : 15;
        } bits;
    } flags_42;
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u16 unk_46;
    /* 0x48 */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 bit1 : 1;
            u16 rest : 14;
        } bits;
    } flags_48;
} DialogRubyEntry;

typedef struct DialogCharObj {
    /* 0x00 */ DialogGlyphSlot *unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u8 unk_08[0x84];
    /* 0x8C */ s16 unk_8C;
    /* 0x8E */ s16 unk_8E;
    /* 0x90 */ s16 unk_90;
    /* 0x92 */ s16 unk_92;
    /* 0x94 */ s16 unk_94;
    /* 0x96 */ u8 unk_96[0x0A];
    /* 0xA0 */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 bit1 : 1;
            u16 rest : 14;
        } bits;
    } flags_A0;
    /* 0xA2 */ u16 unk_A2;
} DialogCharObj;

typedef struct DialogCursorState {
    /* 0x00 */ u8 unk_00[0xCA];
    /* 0xCA */ s16 unk_CA;
    /* 0xCC */ s16 unk_CC;
    /* 0xCE */ s16 unk_CE;
    /* 0xD0 */ u8 unk_D0[0x10];
    /* 0xE0 */ u16 unk_E0;
    /* 0xE2 */ u8 unk_E2[0x06];
    /* 0xE8 */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 bit1 : 1;
            u16 rest : 14;
        } bits;
    } flags_E8;
} DialogCursorState;

typedef struct DialogActiveObjHolder {
    /* 0x000 */ u8 unk_00[0xDA4];
    /* 0xDA4 */ DialogCharObj *unk_DA4;
} DialogActiveObjHolder;

typedef struct DialogCaseState {
    /* 0x00 */ u8 unk_00[0xE6];
    /* 0xE6 */ u16 unk_E6;
    /* 0xE8 */ u8 unk_E8[0x02];
    /* 0xEA */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 bit1 : 1;
            u16 bit2 : 1;
            u16 rest : 13;
        } bits;
    } flags_EA;
} DialogCaseState;

typedef struct Ov000Unk2182260 {
    /* 0x00 */ u8 unk_00[0x8A];
    /* 0x8A */ s16 unk_8A;
    /* 0x8C */ s16 unk_8C;
} Ov000Unk2182260;

typedef struct DialogWindowState {
    /* 0x00 */ u8 unk_00[0x26];
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ s16 unk_2E;
    /* 0x30 */ union {
        u16 raw;
        struct {
            u16 bits0_3 : 4;
            u16 bit4 : 1;
            u16 bits5_7 : 3;
            u16 bits8_9 : 2;
            u16 bits10_12 : 3;
            u16 bits13_14 : 2;
            u16 bit15 : 1;
        } bits;
    } flags_30;
} DialogWindowState;

typedef struct DialogActor {
    /* 0x00 */ u8 unk_00[0x6E];
    /* 0x6E */ u16 unk_6E;
} DialogActor;

typedef struct DialogMiscState2217660 {
    /* 0x00 */ u8 unk_00[0x76];
    /* 0x76 */ u16 unk_76;
} DialogMiscState2217660;

typedef struct DialogMiscState2225A60 {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ u16 flags_78;
} DialogMiscState2225A60;

typedef struct DialogMapRenderState {
    /* 0x000 */ u8 unk_00[0x1E4];
    /* 0x1E4 */ u32 flags_1E4;
} DialogMapRenderState;

typedef struct DialogMapSubState {
    /* 0x00 */ u8 unk_00[0xEC];
    /* 0xEC */ s16 unk_EC;
} DialogMapSubState;

extern DialogActiveObjHolder data_02183660;
extern DialogCharObj data_0218387c[18];
extern DialogGlyphSlot data_02184408[18];
extern DialogCursorState data_02184460;
extern const DialogActorIconEntry data_ov000_021f7e0c[];
extern const s32 data_ov000_021f8c80[];
extern const DialogCtrlTagInfo data_ov000_021f8cbc[];
extern const u16 *data_ov000_02200300;
extern DialogRubyEntry data_ov000_0220abf4[8];
extern DialogCaseState data_ov000_0220ad60;
extern u16 data_ov000_0220ae54[];
extern DialogWindowState data_ov000_0220ae60;
extern DialogMiscState2217660 data_ov000_02217660;
extern DialogMiscState2225A60 data_ov000_02225a60;
extern DialogMapRenderState g_FieldMapRenderState;
extern DialogMapSubState data_ov000_022e1460;

extern void Mem_Fill(void *dst, u32 size, u32 value);
extern u16 func_02004048(u16 ch);
extern u16 func_02004064(u16 ch);
extern u16 *func_020046d4(u16 *dst, const u16 *src, const u16 *srcEnd, BOOL writeTerminator);
extern s32 func_ov000_0219deac(u16 ch);
extern Character *func_ov000_021da838(s32 slot);
extern DialogActor *func_ov000_021e8194(u16 index);

void DialogCharObj_HandleControlTag(DialogCharObj *obj, s32 tag, const u16 *arg2);
void func_ov000_021c7120(void);
void DialogGlyph_ScrollUpAll(void);
u16 DialogStr_ReadCharOrNameSlot(const u16 *str, s32 index);
u16 DialogCtrl_GetArgCount(u16 opcode);
u16 DialogStr_LenUntilDelim(const u16 *start, const u16 *end);
u16 DialogStr_CountChars(const u16 *start, const u16 *end);
u16 DialogStr_MeasureLineWidth(u16 *start, const u16 *end);
const u16 *DialogStr_FindNextLine(u16 *str);
u16 *DialogStr_CopyRangeWithCase(u16 *dst, const u16 *src, const u16 *srcEnd, BOOL writeTerminator);
void DialogRuby_InitSlot(u32 arg0, s16 arg1, s16 arg2);
void DialogRuby_SetTextFromStream(const u16 *src);
DialogRubyEntry *DialogRuby_AllocFreeSlot(void);
void DialogRuby_UpdateOrClearAll(s32 mode);
void func_ov000_021c6a18(s32 arg0);
BOOL DialogStr_EvalPartyCondition(s32 cond);
void DialogStr_SkipToCondBranchOrEnd(const u16 *str);

void DialogCharObj_HandleControlTag(DialogCharObj *obj, s32 tag, const u16 *arg2) {
    s16 baseLine;

    switch (tag) {
    case 0xFF01:
        obj->unk_90 = obj->unk_8C;
        data_02184460.unk_E0++;
        if (data_02184460.unk_E0 >= 5) {
            data_02184460.unk_E0 = 0;
        }
        obj->unk_92++;
        baseLine = data_02184460.unk_CA;
        if (obj->unk_92 - baseLine >= 5) {
            data_ov000_02225a60.flags_78 |= 0x20;
            obj->unk_92 = baseLine + 4;
        }
        break;
    case 0xFF05:
        switch (DialogStr_ReadCharOrNameSlot(arg2, 0)) {
        case 1:
            obj->unk_94 = 10;
            break;
        case 2:
            obj->unk_94 = 9;
            break;
        case 3:
            obj->unk_94 = 14;
            break;
        default:
            obj->unk_94 = 13;
            break;
        }
        break;
    }
}

void func_ov000_021c7120(void) {
    BOOL found = FALSE;
    u16 i = 0;
    u32 minVal = 0xFFFFFFFF;
    DialogCharObj *entry = data_0218387c;

    data_02183660.unk_DA4 = NULL;

    do {
        if (entry->flags_A0.bits.bit0 && entry->unk_04 < minVal) {
            data_02183660.unk_DA4 = entry;
            minVal = entry->unk_04;
            if (entry->flags_A0.bits.bit1) {
                entry->unk_8C = data_02184460.unk_CC;
                entry->unk_8E = data_02184460.unk_CE;
                entry->unk_90 = data_02184460.unk_CC;
                entry->unk_92 = data_02184460.unk_CE;
                if (entry->unk_00 != NULL) {
                    entry->unk_00->unk_04 = 8;
                    found = TRUE;
                    entry->unk_00->unk_06 = data_02184460.unk_CE << 4;
                }
            }
        }
        i++;
        entry++;
    } while (i < 18);

    if (!found) {
        return;
    }
    if (!data_02184460.flags_E8.bits.bit1) {
        return;
    }
    if (data_02183660.unk_DA4 != NULL && data_02183660.unk_DA4->unk_00 != NULL) {
        data_02183660.unk_DA4->unk_00->unk_06 += 0x10;
    }
}

void DialogGlyph_ScrollUpAll(void) {
    u16 i = 0;
    DialogGlyphSlot *entry = data_02184408;

    do {
        if (entry->flags_0C.bits.bit0) {
            entry->unk_06 -= 0x10;
            if (entry->unk_06 < data_02184460.unk_CA * 0x10) {
                entry->flags_0C.bits.bit0 = 0;
            }
        }
        i++;
        entry++;
    } while (i < 18);
}

u16 DialogStr_ReadCharOrNameSlot(const u16 *str, s32 index) {
    u16 ch = str[index];

    if (ch >= 0xFFF0) {
        u16 slot = (u16)(ch - 0xFFF0);
        if (slot < 8) {
            return data_ov000_0220ae54[slot];
        }
        return 0;
    }
    return ch;
}

u16 DialogCtrl_GetArgCount(u16 opcode) {
    u16 i = 0;

    do {
        u16 entryOp = data_ov000_021f8cbc[i].opcode;
        if (entryOp == 0xFFFF) {
            break;
        }
        if (opcode == entryOp) {
            break;
        }
        i++;
    } while (1);
    return data_ov000_021f8cbc[i].argCount;
}

u16 DialogStr_LenUntilDelim(const u16 *start, const u16 *end) {
    u16 count = 0;
    u16 i = 0;
    u16 len = (u16)(((u32)end - (u32)start) >> 1);

    if (len != 0) {
        do {
            if (*start++ == 0xFFFF) {
                break;
            }
            i++;
            count++;
        } while (i < len);
    }
    return count;
}

u16 DialogStr_CountChars(const u16 *start, const u16 *end) {
    u16 i;
    u16 count = 0;
    u16 len = (u16)(((u32)end - (u32)start) >> 1);

    for (i = 0; i < len; i++) {
        if (*start == 0xFFFF) {
            break;
        }
        if (*start < 0xFF00) {
            start++;
            count++;
        } else {
            start += DialogCtrl_GetArgCount(*start) + 1;
        }
    }
    return count;
}

u16 DialogStr_MeasureLineWidth(u16 *start, const u16 *end) {
    u16 i;
    u16 width = 0;
    u16 len = (u16)(((u32)end - (u32)start) >> 1);

    for (i = 0; i < len; i++) {
        if (*start == 0xFFFF) {
            break;
        }
        if (*start >= 0xFF00) {
            *start += DialogCtrl_GetArgCount(*start) + 1;
        } else {
            width += func_ov000_0219deac(*start);
            start++;
        }
    }
    return width;
}

const u16 *DialogStr_FindNextLine(u16 *str) {
    if (*str == 0xFFFF) {
        return NULL;
    }
    while (*str != 0xFF01) {
        if (*str == 0xFFFF) {
            return NULL;
        }
        if (*str >= 0xFF00) {
            *str += DialogCtrl_GetArgCount(*str);
        }
        str++;
    }
    return str + 1;
}

u16 *DialogStr_CopyRangeWithCase(u16 *dst, const u16 *src, const u16 *srcEnd, BOOL writeTerminator) {
    u16 i;
    u16 count = (u16)(((u32)srcEnd - (u32)src) >> 1);

    if (data_ov000_0220ad60.flags_EA.bits.bit2 || data_ov000_0220ad60.flags_EA.bits.bit1) {
        for (i = 0; i < count; i++) {
            if (*src == 0xFFFF) {
                if (writeTerminator) {
                    *dst++ = 0xFFFF;
                }
                break;
            }
            if (data_ov000_0220ad60.flags_EA.bits.bit2) {
                *dst = func_02004064(*src);
            } else if (data_ov000_0220ad60.flags_EA.bits.bit1) {
                *dst = func_02004048(*src);
            } else {
                *dst = *src;
            }
            dst++;
            src++;
            if (data_ov000_0220ad60.unk_E6 == 3) {
                data_ov000_0220ad60.unk_E6 = 2;
                data_ov000_0220ad60.flags_EA.bits.bit1 = 0;
                data_ov000_0220ad60.flags_EA.bits.bit2 = data_ov000_0220ad60.flags_EA.bits.bit1;
            }
        }

        if (data_ov000_0220ad60.unk_E6 == 0) {
            data_ov000_0220ad60.unk_E6 = 2;
            data_ov000_0220ad60.flags_EA.bits.bit1 = 0;
            data_ov000_0220ad60.flags_EA.bits.bit2 = data_ov000_0220ad60.flags_EA.bits.bit1;
        }

        return dst;
    }

    return func_020046d4(dst, src, srcEnd, writeTerminator);
}

void DialogRuby_InitSlot(u32 arg0, s16 arg1, s16 arg2) {
    DialogRubyEntry *entry = DialogRuby_AllocFreeSlot();

    if (entry == NULL) {
        return;
    }
    entry->flags_48.bits.bit0 = 1;
    entry->flags_48.bits.bit1 = 0;
    entry->unk_44 = (u16)arg0;
    entry->unk_46 = 0;
    entry->unk_3E = arg1;
    entry->unk_40 = arg2 - data_ov000_0220ae60.unk_26;
    if (arg0 <= 0xFE3) {
        data_ov000_0220ae60.flags_30.bits.bit4 = 1;
    }
    if (data_ov000_0220ae60.flags_30.bits.bits8_9 == 2) {
        entry->unk_3E = data_ov000_0220ae60.unk_28 + 8;
        if (entry->flags_42.raw & 1) {
            entry->unk_3E += data_ov000_0220ae60.unk_2C;
        }
    }
}

void DialogRuby_SetTextFromStream(const u16 *src) {
    DialogRubyEntry *entry = DialogRuby_AllocFreeSlot();
    u16 *dst;
    u16 i;

    if (entry == NULL) {
        return;
    }
    Mem_Fill(entry, 0x3E, 0xFFFFFFFF);
    dst = entry->text;
    i = 0;
    while (1) {
        u16 ch = *src;
        if (ch == 0xFFFF || ch == 0xFF01) {
            return;
        }
        if (data_ov000_0220ae60.flags_30.bits.bits8_9 == 2 && ch == 0xF0) {
            return;
        }
        *dst++ = *src++;
        i++;
        if (i >= 30) {
            return;
        }
    }
}

DialogRubyEntry *DialogRuby_AllocFreeSlot(void) {
    DialogRubyEntry *entry = data_ov000_0220abf4;
    u16 i = 0;

    do {
        if (!entry->flags_48.bits.bit0) {
            return entry;
        }
        i++;
        entry++;
    } while (i < 8);
    return NULL;
}

void DialogRuby_UpdateOrClearAll(s32 mode) {
    DialogRubyEntry *entry = data_ov000_0220abf4;
    u16 i = 0;

    do {
        if (entry->flags_48.bits.bit0) {
            switch (mode) {
            case 0:
                entry->flags_48.bits.bit0 = 0;
                break;
            case 1:
                entry->unk_40 -= data_ov000_02217660.unk_76;
                if (entry->unk_40 < 0x88) {
                    entry->flags_48.bits.bit0 = 0;
                }
                break;
            }
        }
        i++;
        entry++;
    } while (i < 8);
}

void func_ov000_021c6a18(s32 arg0) {
    const DialogActorIconEntry *entry;
    u16 iconId;

    if (data_ov000_0220ae60.flags_30.bits.bits13_14 >= 2) {
        return;
    }
    if (((Ov000Unk2182260 *)data_02182260)->unk_8A >= 0) {
        iconId = func_ov000_021e8194((u16)((Ov000Unk2182260 *)data_02182260)->unk_8A)->unk_6E;
    } else if (((Ov000Unk2182260 *)data_02182260)->unk_8C >= 0) {
        iconId = (u16)((Ov000Unk2182260 *)data_02182260)->unk_8C;
    } else {
        return;
    }

    entry = data_ov000_021f7e0c;
    while (1) {
        if (entry->actorId == -1) {
            return;
        }
        if (entry->actorId == iconId) {
            if (entry->values[arg0] == -1) {
                return;
            }
            g_FieldMapRenderState.flags_1E4 |= 0x10;
            data_ov000_022e1460.unk_EC = entry->values[arg0];
            return;
        }
        entry++;
    }
}

BOOL DialogStr_EvalPartyCondition(s32 cond) {
    u16 i;

    if (cond == 5) {
        return TRUE;
    }
    if (cond == 4) {
        return g_FieldWarpState.unk_8C > 1;
    }
    switch (cond) {
    case 0:
        return func_ov000_021da838(0)->flags.bits.unk_0 == 0;
    case 1:
        return func_ov000_021da838(0)->flags.bits.unk_0 == 1;
    case 2:
    case 3:
        for (i = 0; i < g_FieldWarpState.unk_8C; i++) {
            if (cond - 2 != data_ov000_021f8c80[func_ov000_021da838(i)->charId]) {
                return FALSE;
            }
        }
        return TRUE;
    default:
        return FALSE;
    }
}

void DialogStr_SkipToCondBranchOrEnd(const u16 *str) {
    while (1) {
        u16 ch = *str;
        if (ch == 0xFFFF) {
            break;
        }
        if (ch >= 0xFF00) {
            switch (ch) {
            case 0xFFC1:
            case 0xFFC2:
            case 0xFFC3:
            case 0xFFC4:
            case 0xFFC5:
            case 0xFFC6:
            case 0xFFC7:
            case 0xFFC8:
                data_ov000_02200300 = str;
                return;
            default:
                str += DialogCtrl_GetArgCount(ch) + 1;
                break;
            }
        } else {
            str++;
        }
    }
    data_ov000_02200300 = str + 1;
}

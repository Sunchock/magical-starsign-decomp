#include "character.h"
#include "gfx.h"
#include "menu.h"

typedef struct Rect16 {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
} Rect16;

typedef struct GlyphVarsState {
    u16 slots[8];       /* +0x00 */
    u16 unk_10;         /* +0x10 */
    u16 unk_12;         /* +0x12 */
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 rest : 12;
    } flags14;          /* +0x14 */
} GlyphVarsState;

typedef struct MenuPartyCounter {
    u8 unk_00[0xA2];
    u16 count;          /* +0xA2 */
} MenuPartyCounter;

typedef struct MenuWidgetHUIFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00 : 3;
        u32 bit3   : 1;
        u32 rest   : 28;
    } flagsA24;         /* +0xA24 */
} MenuWidgetHUIFlags;

typedef struct MenuWidgetSelectedState {
    u8 unk_00[0x8C];
    u16 unk_8C;         /* +0x8C */
    u8 unk_8E[0x04];
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags92;          /* +0x92 */
} MenuWidgetSelectedState;

typedef void (*MenuWidgetDescFunc)(MenuStateDesc *desc);

extern MenuWidgetDescFunc data_ov001_021c77c0[];
extern MenuWidgetDescFunc data_ov001_021c77dc[];
extern const s32 data_ov001_021c7874[];
extern const u16 *data_ov001_021d3140;
extern ScreenBuf data_ov001_021e0d3c;
extern MenuPartyCounter data_ov001_021e5958;
extern MenuStateDesc data_ov001_021e59fc[];
extern MenuStateDesc data_ov001_021e5c5c;
extern MenuWidgetHUIFlags data_ov001_021ed158;
extern MenuWidgetSelectedState data_ov001_021ed358;
extern Rect16 data_ov001_021ed410;
extern MenuState data_ov001_021eda58;

extern void Gx2d_ClearBgRect(ScreenBuf *screen, const Rect16 *rect, s32 bg, s32 markDirty);
extern u16 GlyphCtrl_GetArgCount(u16 opcode);
extern Character *Party_GetCharacter(s32 index);

void GlyphVars_Reset(GlyphVarsState *state);
BOOL GlyphStr_EvalPartyCondition(u16 cond);
void GlyphStr_SkipToCondBranchOrEnd(const u16 *str);
void Menu_UpdateMainBg1AltText(void);
void Menu_DispatchMainBg1AltPreviewState(u32 state);

/* Reverse emission order for mwccarm 1.2/sp4 */

void GlyphVars_Reset(GlyphVarsState *state) {
    u16 i = 0;

    do {
        state->slots[i] = 0;
        i++;
    } while (i < 8);
    state->unk_10 = 2;
    state->unk_12 = 5;
    state->flags14.bit0 = 0;
    state->flags14.bit1 = 0;
    state->flags14.bit2 = 0;
    state->flags14.bit3 = 0;
}

BOOL GlyphStr_EvalPartyCondition(u16 cond) {
    if (cond == 5) {
        return TRUE;
    }
    if (cond == 4) {
        return data_ov001_021e5958.count > 1;
    }
    switch (cond) {
    case 0:
        return Party_GetCharacter(0)->flags.bits.unk_0 == 0;
    case 1:
        return Party_GetCharacter(0)->flags.bits.unk_0 == 1;
    case 2:
    case 3: {
        u16 i = 0;

        if (data_ov001_021e5958.count > 0) {
            do {
                if ((s32)(cond - 2) != data_ov001_021c7874[Party_GetCharacter(i)->charId]) {
                    return FALSE;
                }
                i++;
            } while (i < data_ov001_021e5958.count);
        }
        return TRUE;
    }
    default:
        return FALSE;
    }
}

void GlyphStr_SkipToCondBranchOrEnd(const u16 *str) {
    while (1) {
        u16 ch = *str;

        if (ch == 0xFFFF) {
            data_ov001_021d3140 = str + 1;
            return;
        }
        if (ch < 0xFF00) {
            str++;
        } else {
            switch (ch) {
            case 0xFFC1:
            case 0xFFC2:
            case 0xFFC3:
            case 0xFFC4:
            case 0xFFC5:
            case 0xFFC6:
            case 0xFFC7:
            case 0xFFC8:
                data_ov001_021d3140 = str;
                return;
            default:
                str += GlyphCtrl_GetArgCount(ch) + 1;
                break;
            }
        }
    }
}

void Menu_UpdateMainBg1AltText(void) {
    if (data_ov001_021ed158.flagsA24.bit3 != 0) {
        return;
    }
    data_ov001_021ed158.flagsA24.bit3 = 1;

    switch (data_ov001_021eda58.state) {
    case 0:
    case 1:
    case 2:
        Gx2d_ClearBgRect(&data_ov001_021e0d3c, NULL, 1, 0);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        Gx2d_ClearBgRect(&data_ov001_021e0d3c, &data_ov001_021ed410, 1, 0);
        break;
    case 0x0A:
    case 0x0B:
    case 0x0C:
    case 0x0D:
    case 0x0E:
    case 0x0F:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
        break;
    case 0x24:
    case 0x25:
        Gx2d_ClearBgRect(&data_ov001_021e0d3c, NULL, 1, 0);
        break;
    }

    if (data_ov001_021ed358.flags92.bit0 != 0) {
        if (data_ov001_021ed358.unk_8C < 7) {
            data_ov001_021c77c0[data_ov001_021ed358.unk_8C](&data_ov001_021e5c5c);
        }
    } else {
        if (data_ov001_021eda58.state < 0x26) {
            data_ov001_021c77dc[data_ov001_021eda58.state](
                &data_ov001_021e59fc[data_ov001_021eda58.state]);
        }
    }
}

void Menu_DispatchMainBg1AltPreviewState(u32 state) {
    switch (state) {
    case 0:
    case 1:
    case 2:
        Gx2d_ClearBgRect(&data_ov001_021e0d3c, NULL, 1, 0);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        Gx2d_ClearBgRect(&data_ov001_021e0d3c, &data_ov001_021ed410, 1, 0);
        break;
    case 0x0A:
    case 0x0B:
    case 0x0C:
    case 0x0D:
    case 0x0E:
    case 0x0F:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
        break;
    }

    if (data_ov001_021ed358.flags92.bit0 != 0) {
        if (data_ov001_021ed358.unk_8C < 7) {
            data_ov001_021c77c0[data_ov001_021ed358.unk_8C](&data_ov001_021e5c5c);
        }
    } else {
        if (data_ov001_021eda58.state < 0x26) {
            data_ov001_021c77dc[state](&data_ov001_021e59fc[state]);
        }
    }
}

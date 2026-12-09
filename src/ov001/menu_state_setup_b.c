#include "game_state.h"
#include "menu.h"

typedef struct MenuSetupState {
    u8 unk_00[0xC8];
    u16 state;          /* +0xC8 */
    u8 unk_CA[0x0A];
    s16 unk_D4;         /* +0xD4 */
    s16 unk_D6;         /* +0xD6 */
    s16 unk_D8;         /* +0xD8 */
    u8 unk_DA[0x22];
    u16 unk_FC;         /* +0xFC */
    s16 unk_FE;         /* +0xFE */
} MenuSetupState;

typedef struct MenuSetupUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00 : 6;
        u32 bit6   : 1;
        u32 bit7   : 1;
        u32 bit8   : 1;
        u32 bit9   : 1;
        u32 bit10  : 1;
        u32 unk_0B : 21;
    } flagsA24;         /* +0xA24 */
} MenuSetupUiFlags;

typedef struct MenuSetupSubBg3C {
    u8 unk_00[0x3A];
    s16 unk_3A;         /* +0x3A */
    struct {
        u16 unk_00 : 6;
        u16 unk_06 : 4;
        u16 unk_0A : 6;
    } flags3C;          /* +0x3C */
} MenuSetupSubBg3C;

typedef struct MenuSetupListState {
    u8 unk_00[0x1C];
    u16 unk_1C;         /* +0x1C */
} MenuSetupListState;

extern MenuSetupState data_ov001_021eda58;
extern MenuStateDesc data_ov001_021e59fc[];
extern MenuSetupUiFlags data_ov001_021ed158;
extern MenuSetupSubBg3C data_ov001_021e9d58;
extern MenuSetupListState data_ov001_021edb58;
extern u16 data_ov001_021e9c8c[];
extern u16 data_ov001_021ea63c[];

extern void GlyphStr_CopyRange(u16 *dst, const u16 *start, const u16 *end);
extern s16 GlyphStr_CountChars(const u16 *start, const u16 *end);
extern void Menu_InitScrollbar(u32 totalRows, u32 visibleRows);
extern BOOL AmigoMsg_CanInsertNewline(void);
extern void AmigoMsg_LoadKeyboardPage(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_EnterState14(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0x14;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
    desc->unk_08 = data_ov001_021eda58.unk_FE;
    desc->unk_02 = data_ov001_021eda58.unk_FC;
    Menu_InitScrollbar(desc->unk_02, 8);
}

void Menu_EnterState15_NameInput(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0x15;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
    data_ov001_021e9d58.flags3C.unk_06 = 0;
    data_ov001_021e9d58.unk_3A = -1;
    Mem_Fill(data_ov001_021e9c8c, 0x52, 0xFFFFFFFF);
    GlyphStr_CopyRange(data_ov001_021e9c8c, data_ov001_021ea63c, data_ov001_021ea63c + 0x29);
    data_ov001_021e9d58.flags3C.unk_00 = GlyphStr_CountChars(data_ov001_021ea63c, data_ov001_021ea63c + 0x29);
    if (data_ov001_021e9d58.flags3C.unk_00 != 0 &&
        data_ov001_021e9d58.flags3C.unk_00 < 0x29 &&
        AmigoMsg_CanInsertNewline() == 0) {
        if (data_ov001_021e9c8c[data_ov001_021e9d58.flags3C.unk_00 - 1] == 0xFF01) {
            if (data_ov001_021e9c8c[data_ov001_021e9d58.flags3C.unk_00] != 0xFFFF) {
                data_ov001_021e9d58.flags3C.unk_00++;
            }
        } else {
            data_ov001_021e9d58.flags3C.unk_00++;
        }
    }
    AmigoMsg_LoadKeyboardPage();
}

void Menu_EnterState16(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0x16;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
    data_ov001_021eda58.unk_D8 = -1;
    data_ov001_021ed158.flagsA24.bit9 = 0;
    data_ov001_021ed158.flagsA24.bit10 = 1;
}

void Menu_EnterState17(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0x17;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
    desc->unk_08 = data_ov001_021eda58.unk_FE;
    desc->unk_02 = data_ov001_021eda58.unk_FC;
    Menu_InitScrollbar(desc->unk_02, 8);
}

void Menu_EnterState18_NameInput(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0x18;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
    data_ov001_021e9d58.flags3C.unk_06 = 0;
    data_ov001_021e9d58.unk_3A = -1;
    Mem_Fill(data_ov001_021e9c8c, 0x52, 0xFFFFFFFF);
    GlyphStr_CopyRange(data_ov001_021e9c8c, data_ov001_021ea63c, data_ov001_021ea63c + 0x29);
    data_ov001_021e9d58.flags3C.unk_00 = GlyphStr_CountChars(data_ov001_021ea63c, data_ov001_021ea63c + 0x29);
    if (data_ov001_021e9d58.flags3C.unk_00 != 0 &&
        data_ov001_021e9d58.flags3C.unk_00 < 0x29 &&
        AmigoMsg_CanInsertNewline() == 0) {
        if (data_ov001_021e9c8c[data_ov001_021e9d58.flags3C.unk_00 - 1] == 0xFF01) {
            if (data_ov001_021e9c8c[data_ov001_021e9d58.flags3C.unk_00] != 0xFFFF) {
                data_ov001_021e9d58.flags3C.unk_00++;
            }
        } else {
            data_ov001_021e9d58.flags3C.unk_00++;
        }
    }
    AmigoMsg_LoadKeyboardPage();
}

void Menu_EnterState19(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0x19;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
}

void Menu_EnterState1A(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0x1A;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
    desc->unk_08 = 0;
    desc->unk_02 = data_ov001_021edb58.unk_1C;
    data_ov001_021eda58.unk_D4 = -1;
    data_ov001_021ed158.flagsA24.bit6 = 0;
    data_ov001_021ed158.flagsA24.bit7 = 0;
    data_ov001_021eda58.unk_D6 = -1;
}

void Menu_EnterState1B(void) {
    MenuStateDesc *desc;

    data_ov001_021eda58.state = 0x1B;
    desc = &data_ov001_021e59fc[data_ov001_021eda58.state];
    desc->unk_04 = -1;
    desc->unk_0A = 0;
}

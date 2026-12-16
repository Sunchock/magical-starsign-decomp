/* Reverse emission order for mwccarm 1.2/sp4 */

#include "field.h"
#include "gfx.h"
#include "types.h"

void Mem_Copy(void *dst, const void *src, u32 size);
void Mem_Fill(void *dst, u32 size, u32 value);
void Mem_Zero(void *dst, u32 size);
void func_02002f34(void *dst, const void *src, u16 idx, u32 size);

extern u8 data_ov000_02200428[];
extern u8 data_ov000_02204f44[];
extern u8 data_ov000_022585e0[];
extern u8 data_ov000_022ab210[];

typedef struct FieldPalCtrlMain {
    /* 0x00 */ u8 unk_00[0xDC];
    /* 0xDC */ u16 unk_DC;
    /* 0xDE */ u16 unk_DE;
    /* 0xE0 */ u16 unk_E0;
} FieldPalCtrlMain;

typedef struct FieldPalCtrlSub {
    /* 0x00 */ u8 unk_00[0xF8];
    /* 0xF8 */ u16 unk_F8;
    /* 0xFA */ u16 unk_FA;
    /* 0xFC */ u16 unk_FC;
} FieldPalCtrlSub;

extern FieldPalCtrlMain data_ov000_02204e60;
extern FieldPalCtrlSub data_ov000_02209960;

void Field_PalResetMain(void) {
    u8 *work = g_FieldMainPalWork;

    Mem_Copy(work, g_FieldMainPalBackup, 0x400);

    switch (g_FieldTransitionState.unk_F0) {
    case 0:
    case 4:
        Mem_Zero(work, 0x400);
        break;
    case 2:
        Mem_Fill(work, 0x400, 0xFFFFFFFF);
        data_ov000_02204e60.unk_DC = 0;
        data_ov000_02204e60.unk_DE = 0;
        data_ov000_02204e60.unk_E0 = 0;
        break;
    }
}

void Field_PalResetSub(void) {
    u8 *work = g_FieldSubPalWork;

    Mem_Copy(work, g_FieldSubPalBackup, 0x400);

    switch (g_FieldTransitionState.unk_F0) {
    case 0:
    case 4:
        Mem_Zero(work, 0x400);
        break;
    case 2:
        Mem_Fill(work, 0x400, 0xFFFFFFFF);
        data_ov000_02209960.unk_F8 = 0;
        data_ov000_02209960.unk_FA = 0;
        data_ov000_02209960.unk_FC = 0;
        break;
    }
}

void Field_PalLoadMainBg(void) {
    func_02002f34(data_ov000_02200428, g_FieldGfxState.unk_30, 0, 0x1C0);
    Mem_Copy(g_FieldMainPalWork, g_FieldMainPalBackup, 0x1C0);
}

void Field_PalLoadSubBg(void) {
    func_02002f34(data_ov000_02204f44, g_FieldGfxState.unk_34, 0, 0x1C0);
    Mem_Copy(g_FieldSubPalWork, g_FieldSubPalBackup, 0x1C0);
}

void Field_PalLoadMainActor(FieldActor *actor) {
    func_02002f34(data_ov000_02200428, data_ov000_022585e0 + actor->unk_70 * 0x20,
                  (u16)(actor->unk_70 + 0x10), 0x20);
    Mem_Copy(g_FieldMainPalWork + (actor->unk_70 + 0x10) * 0x20,
             g_FieldMainPalBackup + (actor->unk_70 + 0x10) * 0x20, 0x20);
}

void Field_PalLoadSubActor(FieldActor *actor) {
    func_02002f34(data_ov000_02204f44, data_ov000_022ab210 + actor->unk_70 * 0x20,
                  (u16)(actor->unk_70 + 0x10), 0x20);
    Mem_Copy(g_FieldSubPalWork + (actor->unk_70 + 0x10) * 0x20,
             g_FieldSubPalBackup + (actor->unk_70 + 0x10) * 0x20, 0x20);
}

void Field_EventSetMainPalFade(u16 arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4) {
    g_FieldEventState.mainPalFade.unk_02 = 0;
    g_FieldEventState.mainPalFade.flags_0C.bit0 = 1;
    g_FieldEventState.mainPalFade.unk_00 = arg0;
    g_FieldEventState.mainPalFade.unk_04 = arg1;
    g_FieldEventState.mainPalFade.unk_06 = arg2;
    g_FieldEventState.mainPalFade.unk_08 = arg3;
    g_FieldEventState.mainPalFade.unk_0A = arg4;
}

void Field_EventSetSubPalFade(u16 arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4) {
    g_FieldEventState.subPalFade.unk_02 = 0;
    g_FieldEventState.subPalFade.flags_0C.bit0 = 1;
    g_FieldEventState.subPalFade.unk_00 = arg0;
    g_FieldEventState.subPalFade.unk_04 = arg1;
    g_FieldEventState.subPalFade.unk_06 = arg2;
    g_FieldEventState.subPalFade.unk_08 = arg3;
    g_FieldEventState.subPalFade.unk_0A = arg4;
}

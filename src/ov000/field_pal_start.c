/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "gfx.h"
#include "field.h"

void Mem_Copy(const void *src, void *dst, u32 size);
void func_02005eb8(BgAnimObj *obj, const void *src, void *dst, u32 arg3, u32 arg4, u16 arg5, u16 arg6, u16 arg7);
void Field_UpdateSubPalFade(BgAnimObj *obj);
void Field_UpdateMainPalFade(BgAnimObj *obj);
FieldActor *func_ov000_021e7fe8(u16 idx);
FieldActor *func_ov000_021e80b4(u16 idx);
u16 func_ov000_021e922c(u16 charId);

extern BgAnimObj data_02182248;
extern BgAnimObj data_02182278;
extern u8 data_021846cc[];
extern u8 data_021848cc[];
extern u8 data_02184acc[];
extern u8 data_02184ccc[];
extern u8 data_ov000_02204ca8[];
extern u8 data_ov000_02204ea8[];
extern u8 data_ov000_022097c4[];
extern u8 data_ov000_022099c4[];

typedef union PalStartFlags {
    u16 raw;
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } bits;
} PalStartFlags;

void Field_StartMainPalFade(s32 param_1, u32 param_2, u32 param_3, u32 param_4) {
    FieldActor *actor;

    if (param_3 <= 1) {
        Mem_Copy(g_FieldMainPalBackup, g_FieldMainPalWork, 0x400);
    } else {
        switch (param_2) {
        case 4:
        case 6:
        case 8:
        case 10:
            if (param_1 == 2) {
                Mem_Copy(data_ov000_02204ea8, data_021848cc, 0x80);
                Mem_Copy(data_ov000_02204ca8, data_021846cc, 0x80);
            } else {
                Mem_Copy(g_FieldMainPalWork, g_FieldMainPalBackup, 0x400);
            }
            break;
        case 5:
        case 7:
        case 9:
        case 11:
            Mem_Copy(g_FieldMainPalBackup, g_FieldMainPalWork, 0x400);
            break;
        default:
            return;
        }
    }

    switch (param_4) {
    case 0:
        *(u16 *)((u8 *)&g_FieldEventState + 0x12) = 0;
        *(u16 *)((u8 *)&g_FieldEventState + 0x14) = 0x20;
        break;
    case 1:
        *(u16 *)((u8 *)&g_FieldEventState + 0x12) = 0;
        *(u16 *)((u8 *)&g_FieldEventState + 0x14) = 0x10;
        break;
    case 2:
        *(u16 *)((u8 *)&g_FieldEventState + 0x12) = 0x10;
        *(u16 *)((u8 *)&g_FieldEventState + 0x14) = 0x10;
        break;
    default:
        if (param_4 & 0x80) {
            *(u16 *)((u8 *)&g_FieldEventState + 0x12) = param_4 & 0xF;
            *(u16 *)((u8 *)&g_FieldEventState + 0x14) = 1;
        } else if (param_4 & 0x40) {
            *(u16 *)((u8 *)&g_FieldEventState + 0x12) = (param_4 & 0xF) + 0x10;
            *(u16 *)((u8 *)&g_FieldEventState + 0x14) = 1;
        } else if (param_4 & 0x20) {
            actor = func_ov000_021e80b4((u16)(param_4 & ~0x20));
            *(u16 *)((u8 *)&g_FieldEventState + 0x12) = actor->unk_70 + 0x10;
            *(u16 *)((u8 *)&g_FieldEventState + 0x14) = func_ov000_021e922c(actor->unk_6E);
        } else {
            return;
        }
        break;
    }

    func_02005eb8(&data_02182248, g_FieldMainPalBackup, g_FieldState.unk_C08, param_3, param_2, (u16)g_FieldEventState.unk_0C, (u16)g_FieldEventState.unk_0E, (u16)g_FieldEventState.unk_10);
    ((PalStartFlags *)((u8 *)&g_FieldEventState + 0x16))->bits.bit0 = 1;
    if (param_3 <= 1) {
        *(u16 *)((u8 *)&g_FieldScriptArchiveState + 0xFA) = 0;
        *(u16 *)((u8 *)&g_FieldScriptArchiveState + 0xFC) = 1;
        Field_UpdateMainPalFade(&data_02182248);
    }
}

void Field_StartSubPalFade(s32 param_1, u32 param_2, u32 param_3, u32 param_4) {
    FieldActor *actor;

    if (param_3 <= 1) {
        Mem_Copy(g_FieldSubPalBackup, g_FieldSubPalWork, 0x400);
    } else {
        switch (param_2) {
        case 4:
        case 6:
        case 8:
        case 10:
            if (param_1 == 2) {
                Mem_Copy(data_ov000_022099c4, data_02184ccc, 0x80);
                Mem_Copy(data_ov000_022097c4, data_02184acc, 0x80);
            } else {
                Mem_Copy(g_FieldSubPalWork, g_FieldSubPalBackup, 0x400);
            }
            break;
        case 5:
        case 7:
        case 9:
        case 11:
            Mem_Copy(g_FieldSubPalBackup, g_FieldSubPalWork, 0x400);
            break;
        default:
            return;
        }
    }

    switch (param_4) {
    case 0:
        *(u16 *)((u8 *)&g_FieldEventState + 0x42) = 0;
        *(u16 *)((u8 *)&g_FieldEventState + 0x44) = 0x20;
        break;
    case 1:
        *(u16 *)((u8 *)&g_FieldEventState + 0x42) = 0;
        *(u16 *)((u8 *)&g_FieldEventState + 0x44) = 0x10;
        break;
    case 2:
        *(u16 *)((u8 *)&g_FieldEventState + 0x42) = 0x10;
        *(u16 *)((u8 *)&g_FieldEventState + 0x44) = 0x10;
        break;
    default:
        if (param_4 & 0x80) {
            *(u16 *)((u8 *)&g_FieldEventState + 0x42) = param_4 & 0xF;
            *(u16 *)((u8 *)&g_FieldEventState + 0x44) = 1;
        } else if (param_4 & 0x40) {
            *(u16 *)((u8 *)&g_FieldEventState + 0x42) = (param_4 & 0xF) + 0x10;
            *(u16 *)((u8 *)&g_FieldEventState + 0x44) = 1;
        } else if (param_4 & 0x20) {
            actor = func_ov000_021e7fe8((u16)(param_4 & ~0x20));
            *(u16 *)((u8 *)&g_FieldEventState + 0x42) = actor->unk_70 + 0x10;
            *(u16 *)((u8 *)&g_FieldEventState + 0x44) = func_ov000_021e922c(actor->unk_6E);
        } else {
            return;
        }
        break;
    }

    func_02005eb8(&data_02182278, g_FieldSubPalBackup, g_FieldState.unk_C38, param_3, param_2, (u16)g_FieldEventState.unk_3C, (u16)g_FieldEventState.unk_3E, (u16)g_FieldEventState.unk_40);
    ((PalStartFlags *)((u8 *)&g_FieldEventState + 0x46))->bits.bit0 = 1;
    if (param_3 <= 1) {
        *(u16 *)((u8 *)&g_FieldEventState + 0x2A) = 0;
        *(u16 *)((u8 *)&g_FieldEventState + 0x2C) = 1;
        Field_UpdateSubPalFade(&data_02182278);
    }
}

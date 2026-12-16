/* Reverse emission order for mwccarm 1.2/sp4 */

#include "field.h"
#include "gfx.h"
#include "types.h"

typedef union FieldPalFadeFlags {
    u16 raw;
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } bits;
} FieldPalFadeFlags;

typedef struct FieldPalFadeObj {
    /* 0x00 */ BgAnimObj base;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ u16 unk_2A;
    /* 0x2C */ u16 unk_2C;
    /* 0x2E */ FieldPalFadeFlags flags_2E;
} FieldPalFadeObj;

STATIC_ASSERT(sizeof(FieldPalFadeObj) == 0x30, FieldPalFadeObj_size);

extern BgAnimObj data_02182248;
extern BgAnimObj data_02182278;
extern u8 data_ov000_02204d28[];
extern u8 data_0218474c[];
extern u8 data_ov000_02209844[];
extern u8 data_02184b4c[];

void *Heap_Alloc(u32 size);
void Heap_Free(void *ptr);
void Mem_Copy(const void *src, void *dst, u32 size);
void func_02005eb8(BgAnimObj *obj, const void *src, void *dst, u16 arg3, u16 arg4, u16 arg5, u16 arg6, u16 arg7);
FieldActor *func_ov000_021e7fe8(u16 idx);
FieldActor *func_ov000_021e80b4(u16 idx);
u16 func_ov000_021e922c(u16 charId);
void func_ov000_021b5358(BgAnimObj *obj, u16 startPal, u16 count, s32 arg3, s32 arg4);
void func_ov000_021b55c0(BgAnimObj *obj, u16 startPal, u16 count, s32 arg3, s32 arg4);
void func_ov000_021ace38(s32 arg0, s32 arg1);
void func_ov000_021acf2c(s32 arg0, s32 arg1);

void Field_ApplyMainPalBlend(u16 mode, u32 target) {
    u16 *buf;
    u8 *palWork;
    u8 *palBackup;
    FieldActor *actor;

    buf = (u16 *)Heap_Alloc(0x400);
    palWork = g_FieldMainPalWork;
    Mem_Copy(palWork, buf, 0x400);

    switch (target) {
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
        if (target & 0x80) {
            *(u16 *)((u8 *)&g_FieldEventState + 0x12) = target & 0xF;
            *(u16 *)((u8 *)&g_FieldEventState + 0x14) = 1;
        } else if (target & 0x40) {
            *(u16 *)((u8 *)&g_FieldEventState + 0x12) = (target & 0xF) + 0x10;
            *(u16 *)((u8 *)&g_FieldEventState + 0x14) = 1;
        } else if (target & 0x20) {
            actor = func_ov000_021e80b4((u16)(target & ~0x20));
            *(u16 *)((u8 *)&g_FieldEventState + 0x12) = actor->unk_70 + 0x10;
            *(u16 *)((u8 *)&g_FieldEventState + 0x14) = func_ov000_021e922c(actor->unk_6E);
        } else {
            return;
        }
        break;
    }

    palBackup = g_FieldMainPalBackup;
    func_02005eb8(&data_02182248, palBackup, NULL, 1, mode,
                  (u16)g_FieldEventState.unk_0C, (u16)g_FieldEventState.unk_0E,
                  (u16)g_FieldEventState.unk_10);

    ((FieldPalFadeFlags *)((u8 *)&g_FieldEventState + 0x16))->bits.bit0 = 1;
    *(u16 *)((u8 *)&g_FieldScriptArchiveState + 0xFA) = 0;
    *(u16 *)((u8 *)&g_FieldScriptArchiveState + 0xFC) = 1;
    func_ov000_021b55c0(&data_02182248,
                        *(u16 *)((u8 *)&g_FieldEventState + 0x12),
                        *(u16 *)((u8 *)&g_FieldEventState + 0x14),
                        0, 0);
    ((FieldPalFadeFlags *)((u8 *)&g_FieldEventState + 0x16))->bits.bit0 = 0;

    switch (target) {
    case 0:
        Mem_Copy(palWork, palBackup, 0x400);
        Mem_Copy(buf, palWork, 0x400);
        break;
    case 1:
        Mem_Copy(palWork, palBackup, 0x200);
        Mem_Copy(buf, palWork, 0x200);
        break;
    case 2:
        palWork = data_ov000_02204d28;
        Mem_Copy(palWork, data_0218474c, 0x200);
        Mem_Copy(buf + 0x200, palWork, 0x200);
        break;
    default:
        if (target & 0x80) {
            Mem_Copy(palWork + *(u16 *)((u8 *)&g_FieldEventState + 0x12) * 0x20,
                     palBackup + *(u16 *)((u8 *)&g_FieldEventState + 0x12) * 0x20, 0x20);
            Mem_Copy(buf + *(u16 *)((u8 *)&g_FieldEventState + 0x12) * 0x20,
                     palWork + *(u16 *)((u8 *)&g_FieldEventState + 0x12) * 0x20, 0x20);
        } else if (target & 0x40) {
            Mem_Copy(palWork + (*(u16 *)((u8 *)&g_FieldEventState + 0x12) + 0x10) * 0x20,
                     palBackup + (*(u16 *)((u8 *)&g_FieldEventState + 0x12) + 0x10) * 0x20, 0x20);
            Mem_Copy(buf + (*(u16 *)((u8 *)&g_FieldEventState + 0x12) + 0x10) * 0x20,
                     palWork + (*(u16 *)((u8 *)&g_FieldEventState + 0x12) + 0x10) * 0x20, 0x20);
        } else if (target & 0x20) {
            Mem_Copy(palWork + (*(u16 *)((u8 *)&g_FieldEventState + 0x12) + 0x10) * 0x20,
                     palBackup + (*(u16 *)((u8 *)&g_FieldEventState + 0x12) + 0x10) * 0x20,
                     *(u16 *)((u8 *)&g_FieldEventState + 0x14) * 0x20);
            Mem_Copy(buf + (*(u16 *)((u8 *)&g_FieldEventState + 0x12) + 0x10) * 0x20,
                     palWork + (*(u16 *)((u8 *)&g_FieldEventState + 0x12) + 0x10) * 0x20,
                     *(u16 *)((u8 *)&g_FieldEventState + 0x14) * 0x20);
        }
        break;
    }

    Heap_Free(buf);
}

void Field_ApplySubPalBlend(u16 mode, u32 target) {
    u16 *buf;
    u8 *palWork;
    u8 *palBackup;
    FieldActor *actor;

    buf = (u16 *)Heap_Alloc(0x400);
    palWork = g_FieldSubPalWork;
    Mem_Copy(palWork, buf, 0x400);

    switch (target) {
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
        if (target & 0x80) {
            *(u16 *)((u8 *)&g_FieldEventState + 0x42) = target & 0xF;
            *(u16 *)((u8 *)&g_FieldEventState + 0x44) = 1;
        } else if (target & 0x40) {
            *(u16 *)((u8 *)&g_FieldEventState + 0x42) = (target & 0xF) + 0x10;
            *(u16 *)((u8 *)&g_FieldEventState + 0x44) = 1;
        } else if (target & 0x20) {
            actor = func_ov000_021e7fe8((u16)(target & ~0x20));
            *(u16 *)((u8 *)&g_FieldEventState + 0x42) = actor->unk_70 + 0x10;
            *(u16 *)((u8 *)&g_FieldEventState + 0x44) = func_ov000_021e922c(actor->unk_6E);
        } else {
            return;
        }
        break;
    }

    palBackup = g_FieldSubPalBackup;
    func_02005eb8(&data_02182278, palBackup, NULL, 1, mode,
                  (u16)g_FieldEventState.unk_3C, (u16)g_FieldEventState.unk_3E,
                  (u16)g_FieldEventState.unk_40);

    ((FieldPalFadeFlags *)((u8 *)&g_FieldEventState + 0x46))->bits.bit0 = 1;
    *(u16 *)((u8 *)&g_FieldEventState + 0x2A) = 0;
    *(u16 *)((u8 *)&g_FieldEventState + 0x2C) = 1;
    func_ov000_021b5358(&data_02182278,
                        *(u16 *)((u8 *)&g_FieldEventState + 0x42),
                        *(u16 *)((u8 *)&g_FieldEventState + 0x44),
                        0, 0);
    ((FieldPalFadeFlags *)((u8 *)&g_FieldEventState + 0x46))->bits.bit0 = 0;

    switch (target) {
    case 0:
        Mem_Copy(palWork, palBackup, 0x400);
        Mem_Copy(buf, palWork, 0x400);
        break;
    case 1:
        Mem_Copy(palWork, palBackup, 0x200);
        Mem_Copy(buf, palWork, 0x200);
        break;
    case 2:
        palWork = data_ov000_02209844;
        Mem_Copy(palWork, data_02184b4c, 0x200);
        Mem_Copy(buf + 0x200, palWork, 0x200);
        break;
    default:
        if (target & 0x80) {
            Mem_Copy(palWork + *(u16 *)((u8 *)&g_FieldEventState + 0x12) * 0x20,
                     palBackup + *(u16 *)((u8 *)&g_FieldEventState + 0x12) * 0x20, 0x20);
            Mem_Copy(buf + *(u16 *)((u8 *)&g_FieldEventState + 0x12) * 0x20,
                     palWork + *(u16 *)((u8 *)&g_FieldEventState + 0x12) * 0x20, 0x20);
        } else if (target & 0x40) {
            Mem_Copy(palWork + (*(u16 *)((u8 *)&g_FieldEventState + 0x12) + 0x10) * 0x20,
                     palBackup + (*(u16 *)((u8 *)&g_FieldEventState + 0x12) + 0x10) * 0x20, 0x20);
            Mem_Copy(buf + (*(u16 *)((u8 *)&g_FieldEventState + 0x12) + 0x10) * 0x20,
                     palWork + (*(u16 *)((u8 *)&g_FieldEventState + 0x12) + 0x10) * 0x20, 0x20);
        } else if (target & 0x20) {
            Mem_Copy(palWork + (*(u16 *)((u8 *)&g_FieldEventState + 0x12) + 0x10) * 0x20,
                     palBackup + (*(u16 *)((u8 *)&g_FieldEventState + 0x12) + 0x10) * 0x20,
                     *(u16 *)((u8 *)&g_FieldEventState + 0x44) * 0x20);
            Mem_Copy(buf + (*(u16 *)((u8 *)&g_FieldEventState + 0x12) + 0x10) * 0x20,
                     palWork + (*(u16 *)((u8 *)&g_FieldEventState + 0x12) + 0x10) * 0x20,
                     *(u16 *)((u8 *)&g_FieldEventState + 0x44) * 0x20);
        }
        break;
    }

    Heap_Free(buf);
}

void Field_UpdateMainPalFade(FieldPalFadeObj *obj) {
    if (!obj->flags_2E.bits.bit0) {
        return;
    }
    if (obj->base.flags_1e.bits.bit0) {
        return;
    }

    if (obj->unk_2A == 0 && obj->unk_2C == 0x10) {
        func_ov000_021b55c0(&obj->base, obj->unk_2A, 0x20, 1, 1);
    } else {
        func_ov000_021b55c0(&obj->base, obj->unk_2A, obj->unk_2C, 1, 0);
    }

    if (!obj->base.flags_1e.bits.bit0) {
        return;
    }

    if (obj->base.field_14 <= 1) {
        obj->flags_2E.bits.bit0 = 0;
        Mem_Copy(g_FieldMainPalWork, g_FieldMainPalBackup, 0x400);
        return;
    }

    switch (obj->base.type_1c) {
    case 4:
    case 6:
    case 8:
    case 10:
        func_ov000_021acf2c(-2, 1);
        break;
    case 5:
    case 7:
    case 9:
    case 11:
        func_ov000_021acf2c(-2, 0);
        break;
    }
}

void Field_UpdateSubPalFade(FieldPalFadeObj *obj) {
    if (!obj->flags_2E.bits.bit0) {
        return;
    }
    if (obj->base.flags_1e.bits.bit0) {
        return;
    }

    if (obj->unk_2A == 0 && obj->unk_2C == 0x10) {
        func_ov000_021b5358(&obj->base, obj->unk_2A, 0x20, 1, 1);
    } else {
        func_ov000_021b5358(&obj->base, obj->unk_2A, obj->unk_2C, 1, 0);
    }

    if (!obj->base.flags_1e.bits.bit0) {
        return;
    }

    if (obj->base.field_14 <= 1) {
        obj->flags_2E.bits.bit0 = 0;
        Mem_Copy(g_FieldSubPalWork, g_FieldSubPalBackup, 0x400);
        return;
    }

    switch (obj->base.type_1c) {
    case 4:
    case 6:
    case 8:
    case 10:
        func_ov000_021ace38(-2, 1);
        break;
    case 5:
    case 7:
    case 9:
    case 11:
        func_ov000_021ace38(-2, 0);
        break;
    }
}

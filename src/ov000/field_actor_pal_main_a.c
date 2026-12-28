/* Reverse emission order for mwccarm 1.2/sp4 */
#include "arm9_common.h"
#include "field_map.h"
#include "types.h"

extern u8 g_FieldHdmaWork[];
extern u8 data_ov000_0227b8f8[];

void func_ov000_021b5b28(s32 index, void *dst, s32 size);
s32 FieldActor_FindMainSpecialPalSlot(void *actor);
s32 FieldActor_ReuseMainPalBySpriteId(void *actor, s32 spriteId);

/* 0x021e06cc */
void FieldActorPal_LoadMain(void *actor, u16 startSlot, u16 count, s32 srcSize, u16 palIndex) {
    u16 i;
    void *palBuf = data_ov000_0227b8f8;

    for (i = startSlot; i < startSlot + count; i++) {
        *(u16 *)((u8 *)((u16 *)g_FieldHdmaWork + i) + 0x82838) = *(u16 *)((u8 *)actor + 0x6E) | 0x8000;
        if (i >= 12) {
            break;
        }
    }

    func_ov000_021b5b28((u16)(palIndex + 0x3A), palBuf, srcSize << 5);
    func_02002f34(g_FieldMainBgWork, palBuf, (u16)(startSlot + 0x10), (u16)(count << 5));
}

/* 0x021dff1c */
s32 FieldActorPal_TryShareMain(void *actor) {
    switch (*(u16 *)((u8 *)actor + 0x6E)) {
    case 3:
        return FieldActor_ReuseMainPalBySpriteId(actor, 9);
    case 9:
        return FieldActor_ReuseMainPalBySpriteId(actor, 3);
    case 0x25:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x26);
    case 0x26:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x25);
    case 0x36:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x39)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x108);
    case 0x39:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x36)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x108);
    case 0x108:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x36)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x39);
    case 0x2D:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x38)) {
            return 1;
        }
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x3C)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x3E);
    case 0x38:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x2D)) {
            return 1;
        }
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x3C)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x3E);
    case 0x3C:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x2D)) {
            return 1;
        }
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x38)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x3E);
    case 0x3E:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x2D)) {
            return 1;
        }
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x38)) {
            return 1;
        }
        FieldActor_ReuseMainPalBySpriteId(actor, 0x3C);
    case 0x33:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x37)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x3B);
    case 0x37:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x33)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x3B);
    case 0x3B:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x33)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x37);
    case 0x34:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x3D)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0xC5);
    case 0x3D:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x34)) {
            return 1;
        }
        FieldActor_ReuseMainPalBySpriteId(actor, 0xC5);
    case 0xC5:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x34)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x3D);
    case 0x1F:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x20)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x98);
    case 0x20:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x1F)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x98);
    case 0x98:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x1F)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x20);
    case 0x21:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x22)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x4B);
    case 0x22:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x21)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x4B);
    case 0x4B:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x21)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x22);
    case 0x59:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x73);
    case 0x73:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x59);
    case 0x5A:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x84);
    case 0x84:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x5A);
    case 0x7C:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x88)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x90);
    case 0x88:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x7C)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x90);
    case 0x90:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0x7C)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x88);
    case 0xB2:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x106);
    case 0x106:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0xB2);
    case 0xB6:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0xEB)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x105);
    case 0xEB:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0xB6)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x105);
    case 0x105:
        if (FieldActor_ReuseMainPalBySpriteId(actor, 0xB6)) {
            return 1;
        }
        return FieldActor_ReuseMainPalBySpriteId(actor, 0xEB);
    case 0xC2:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0xC3);
    case 0xC3:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0xC2);
    case 0xCE:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0xCF);
    case 0xCF:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0xCE);
    case 0xD0:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0xD1);
    case 0xD1:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0xD0);
    case 0xD2:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x102);
    case 0x102:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0xD2);
    case 0xF2:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0x10A);
    case 0x10A:
        return FieldActor_ReuseMainPalBySpriteId(actor, 0xF2);
    case 0xF0:
    case 0xFD:
    case 0xFE:
    case 0xFF:
    case 0x100:
        return FieldActor_FindMainSpecialPalSlot(actor);
    default:
        return 0;
    }
}

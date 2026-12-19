/* Reverse emission order for mwccarm 1.2/sp4 */

#include "arm9_common.h"
#include "field_actor.h"
#include "field_map.h"
#include "types.h"

extern u8 g_FieldHdmaWork[];
extern u8 data_ov000_022ce528[];

void func_ov000_021b5b28(s32 index, void *dst, s32 size);
BOOL FieldActor_FindFreePalSlot(FieldActor *actor);
FieldActor *func_ov000_021e8180(u16 index);

BOOL FieldActorPalSub_FindExisting(FieldActor *actor, u16 charId);

void FieldActorPalSub_LoadSlot(FieldActor *actor, u16 palIdx, u16 count, s32 size, u16 resIdx) {
    u16 i;
    u8 *buf = data_ov000_022ce528;

    for (i = palIdx; i < palIdx + count; i++) {
        *(u16 *)((g_FieldHdmaWork + i * 2) + 0xd5468) = actor->unk_6E | 0x8000;
        if (i >= 12) {
            break;
        }
    }
    func_ov000_021b5b28((u16)(resIdx + 0x3a), buf, size << 5);
    func_02002f34(g_FieldSubBgWork, buf, (u16)(palIdx + 0x10), (u16)(count << 5));
}

BOOL FieldActorPalSub_TryShare(FieldActor *actor) {
    switch (actor->unk_6E) {
    case 0x03:
        return FieldActorPalSub_FindExisting(actor, 0x09);
    case 0x09:
        return FieldActorPalSub_FindExisting(actor, 0x03);
    case 0x25:
        return FieldActorPalSub_FindExisting(actor, 0x26);
    case 0x26:
        return FieldActorPalSub_FindExisting(actor, 0x25);
    case 0x36:
        if (FieldActorPalSub_FindExisting(actor, 0x39)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x108);
    case 0x39:
        if (FieldActorPalSub_FindExisting(actor, 0x36)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x108);
    case 0x108:
        if (FieldActorPalSub_FindExisting(actor, 0x36)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x39);
    case 0x2d:
        if (FieldActorPalSub_FindExisting(actor, 0x38)) {
            return TRUE;
        }
        if (FieldActorPalSub_FindExisting(actor, 0x3c)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x3e);
    case 0x38:
        if (FieldActorPalSub_FindExisting(actor, 0x2d)) {
            return TRUE;
        }
        if (FieldActorPalSub_FindExisting(actor, 0x3c)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x3e);
    case 0x3c:
        if (FieldActorPalSub_FindExisting(actor, 0x2d)) {
            return TRUE;
        }
        if (FieldActorPalSub_FindExisting(actor, 0x38)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x3e);
    case 0x3e:
        if (FieldActorPalSub_FindExisting(actor, 0x2d)) {
            return TRUE;
        }
        if (FieldActorPalSub_FindExisting(actor, 0x38)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x3c);
    case 0x33:
        if (FieldActorPalSub_FindExisting(actor, 0x37)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x3b);
    case 0x37:
        if (FieldActorPalSub_FindExisting(actor, 0x33)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x3b);
    case 0x3b:
        if (FieldActorPalSub_FindExisting(actor, 0x33)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x37);
    case 0x34:
        if (FieldActorPalSub_FindExisting(actor, 0x3d)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0xc5);
    case 0x3d:
        if (FieldActorPalSub_FindExisting(actor, 0x34)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0xc5);
    case 0xc5:
        if (FieldActorPalSub_FindExisting(actor, 0x34)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x3d);
    case 0x1f:
        if (FieldActorPalSub_FindExisting(actor, 0x20)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x98);
    case 0x20:
        if (FieldActorPalSub_FindExisting(actor, 0x1f)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x98);
    case 0x98:
        if (FieldActorPalSub_FindExisting(actor, 0x1f)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x20);
    case 0x21:
        if (FieldActorPalSub_FindExisting(actor, 0x22)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x4b);
    case 0x22:
        if (FieldActorPalSub_FindExisting(actor, 0x21)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x4b);
    case 0x4b:
        if (FieldActorPalSub_FindExisting(actor, 0x21)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x22);
    case 0x59:
        return FieldActorPalSub_FindExisting(actor, 0x73);
    case 0x73:
        return FieldActorPalSub_FindExisting(actor, 0x59);
    case 0x5a:
        return FieldActorPalSub_FindExisting(actor, 0x84);
    case 0x84:
        return FieldActorPalSub_FindExisting(actor, 0x5a);
    case 0x7c:
        if (FieldActorPalSub_FindExisting(actor, 0x88)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x90);
    case 0x88:
        if (FieldActorPalSub_FindExisting(actor, 0x7c)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x90);
    case 0x90:
        if (FieldActorPalSub_FindExisting(actor, 0x7c)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x88);
    case 0xb2:
        return FieldActorPalSub_FindExisting(actor, 0x106);
    case 0x106:
        return FieldActorPalSub_FindExisting(actor, 0xb2);
    case 0xb6:
        if (FieldActorPalSub_FindExisting(actor, 0xeb)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x105);
    case 0xeb:
        if (FieldActorPalSub_FindExisting(actor, 0xb6)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0x105);
    case 0x105:
        if (FieldActorPalSub_FindExisting(actor, 0xb6)) {
            return TRUE;
        }
        return FieldActorPalSub_FindExisting(actor, 0xeb);
    case 0xc2:
        return FieldActorPalSub_FindExisting(actor, 0xc3);
    case 0xc3:
        return FieldActorPalSub_FindExisting(actor, 0xc2);
    case 0xce:
        return FieldActorPalSub_FindExisting(actor, 0xcf);
    case 0xcf:
        return FieldActorPalSub_FindExisting(actor, 0xce);
    case 0xd0:
        return FieldActorPalSub_FindExisting(actor, 0xd1);
    case 0xd1:
        return FieldActorPalSub_FindExisting(actor, 0xd0);
    case 0xd2:
        return FieldActorPalSub_FindExisting(actor, 0x102);
    case 0x102:
        return FieldActorPalSub_FindExisting(actor, 0xd2);
    case 0xf2:
        return FieldActorPalSub_FindExisting(actor, 0x10a);
    case 0x10a:
        return FieldActorPalSub_FindExisting(actor, 0xf2);
    case 0xf0:
    case 0xfd:
    case 0xfe:
    case 0xff:
    case 0x100:
        return FieldActor_FindFreePalSlot(actor);
    default:
        return FALSE;
    }
}

BOOL FieldActorPalSub_FindExisting(FieldActor *actor, u16 charId) {
    u16 i = 0;

    do {
        FieldActor *other = func_ov000_021e8180(i);
        if (other >= actor) {
            break;
        }
        if (other->unk_6E == charId) {
            actor->unk_70 = other->unk_70;
            return TRUE;
        }
    } while (++i < 0x1A);
    return FALSE;
}

/* Reverse emission order for mwccarm 1.2/sp4 */

#include "arm9_common.h"
#include "field_actor.h"
#include "field_dialog.h"
#include "field_map.h"
#include "game_state.h"
#include "types.h"

typedef struct FieldActorPalFlags {
    u32 bits0_27 : 28;
    u32 bit28 : 1;
    u32 rest : 3;
} FieldActorPalFlags;

typedef struct FieldActiveObjFlags218 {
    u32 bits0_1 : 2;
    u32 bits2_4 : 3;
    u32 rest : 27;
} FieldActiveObjFlags218;

typedef struct FieldHdmaSubPalWork {
    u8 unk_00[0x82838];
    u16 mainSlots[17];
    u8 unk_8285A[0xD5468 - 0x8285A];
    u16 subSlots[17];
} FieldHdmaSubPalWork;

typedef struct FieldMainOamWorkTmp {
    u8 unk_00[0x68];
    u16 unk_68;
} FieldMainOamWorkTmp;

typedef struct FieldSubOamWorkTmp {
    u8 unk_00[0x98];
    u16 unk_98;
} FieldSubOamWorkTmp;

extern u8 g_FieldHdmaWork[];

extern u32 data_ov000_02200314;
extern u32 data_ov000_02200318;
extern u8 g_FieldMainActorPalBuf[];
extern u32 data_ov000_0227a760[];
extern u32 data_ov000_0227a7a4[];
extern u16 g_FieldMainActorPalOwners[];
extern u8 g_FieldSubActorPalBuf[];
extern u32 data_ov000_022cd390[];
extern u32 data_ov000_022cd3d4[];
extern u16 data_ov000_022d57c8[];

s32 FieldActorPalSub_TryShare(FieldActor *actor);
void FieldActorPalSub_LoadSlot(FieldActor *actor, u16 slot, s32 count, s32 unk3, s32 unk4);
s32 func_ov000_021e79f4(u16 charId, s32 type);
void func_ov000_021e7b44(u16 charId, s32 type, u32 offset);
void func_ov000_021e7be4(u16 charId, u16 param1, void *dst);
FieldActor *func_ov000_021e8180(u16 index);
FieldActor *func_ov000_021e8194(u16 index);
s32 func_ov000_021e83a0(u16 charId, s32 param1);
s32 func_ov000_021e8410(u16 charId, s32 param1);

BOOL FieldActor_ReuseMainPalBySpriteId(FieldActor *actor, u16 unk6E) {
    u16 i;

    for (i = 0; i < 0x1A; i++) {
        FieldActor *other = func_ov000_021e8194(i);
        if (other >= actor) {
            break;
        }
        if (other->unk_6E == unk6E) {
            actor->unk_70 = other->unk_70;
            return TRUE;
        }
    }

    return FALSE;
}

BOOL FieldActor_FindMainSpecialPalSlot(FieldActor *actor) {
    u16 i;

    for (i = 0; i < 0x11; i++) {
        u16 val = ((FieldHdmaSubPalWork *)g_FieldHdmaWork)->mainSlots[i] & ~0x8000;
        switch (val) {
        case 0xF0:
        case 0xFD:
        case 0xFE:
        case 0xFF:
        case 0x100:
            *(u16 *)actor->unk_68 = i;
            actor->unk_70 = i;
            return TRUE;
        }
    }

    return FALSE;
}

void FieldActor_LoadMainPalette(void *param_1, FieldActor *actor) {
    u16 id;
    BOOL found;
    u16 i;

    if (actor->unk_64 - 0x14 == ((FieldActiveObjFlags218 *)&g_FieldActiveObjState.flags_218)->bits2_4) {
        return;
    }

    id = actor->unk_6E;
    found = FALSE;

    for (i = 0; i < 0x11; i++) {
        u16 slot = ((FieldHdmaSubPalWork *)g_FieldHdmaWork)->mainSlots[i];
        if (id == (slot & ~0x8000)) {
            s32 idx = func_ov000_021e8410(id, 1);
            if (idx != -1 && actor->unk_64 != idx) {
                FieldActor *other = func_ov000_021e8194((u16)idx);
                found = TRUE;
                actor->unk_70 = other->unk_70;
            }
            break;
        }
        if (slot == 0) {
            u16 palCnt;
            u8 *palBuf;
            g_FieldMainActorPalOwners[i] = id;
            data_ov000_0227a760[i] = data_ov000_02200318;
            data_ov000_0227a7a4[i] = data_ov000_02200314;
            func_ov000_021e7b44(actor->unk_6E, 0, data_ov000_02200318);
            func_ov000_021e7b44(actor->unk_6E, 1, data_ov000_02200314);
            data_ov000_02200318 += func_ov000_021e79f4(actor->unk_6E, 0);
            data_ov000_02200314 += func_ov000_021e79f4(actor->unk_6E, 1);
            palCnt = ((FieldMainOamWorkTmp *)g_FieldMainOamWork)->unk_68;
            palBuf = g_FieldMainActorPalBuf;
            if (palCnt < 0xC) {
                func_ov000_021e7be4(actor->unk_6E, g_FieldMapState.unk_0C, palBuf + palCnt * 0x20);
                func_02002f34(g_FieldMainBgWork,
                              palBuf + ((FieldMainOamWorkTmp *)g_FieldMainOamWork)->unk_68 * 0x20,
                              (u16)(((FieldMainOamWorkTmp *)g_FieldMainOamWork)->unk_68 + 0x10), 0x20);
            }
            break;
        }
    }

    *(u16 *)actor->unk_68 = i;
    if (!found) {
        actor->unk_70 = ((FieldMainOamWorkTmp *)g_FieldMainOamWork)->unk_68;
        ((FieldMainOamWorkTmp *)g_FieldMainOamWork)->unk_68++;
    }
}

void FieldActor_LoadSubPalette(FieldActorPalFlags *flags, FieldActor *actor) {
    s32 skipPal = FieldActorPalSub_TryShare(actor);
    BOOL found = FALSE;
    u16 id = actor->unk_6E;
    BOOL special = FALSE;
    u16 i;

    for (i = 0; i < 0x11; i++) {
        u16 slot = ((FieldHdmaSubPalWork *)g_FieldHdmaWork)->subSlots[i];
        if (id == (slot & ~0x8000)) {
            s32 idx = func_ov000_021e83a0(id, 1);
            if (idx != -1 && actor->unk_64 != idx) {
                FieldActor *other = func_ov000_021e8180((u16)idx);
                found = TRUE;
                actor->unk_70 = other->unk_70;
            }
            break;
        }
        if (slot == 0) {
            u16 palCnt;
            u8 *palBuf;
            data_ov000_022d57c8[i] = id;
            if (flags->bit28) {
                data_ov000_022d57c8[i] |= 0x8000;
            }
            data_ov000_022cd390[i] = data_ov000_02200318;
            data_ov000_022cd3d4[i] = data_ov000_02200314;
            func_ov000_021e7b44(actor->unk_6E, 0, data_ov000_022cd390[i]);
            func_ov000_021e7b44(actor->unk_6E, 1, data_ov000_022cd3d4[i]);
            data_ov000_02200318 += func_ov000_021e79f4(actor->unk_6E, 0);
            data_ov000_02200314 += func_ov000_021e79f4(actor->unk_6E, 1);
            palCnt = ((FieldSubOamWorkTmp *)g_FieldSubOamWork)->unk_98;
            palBuf = g_FieldSubActorPalBuf;
            if (palCnt < 0xC && skipPal == 0) {
                func_ov000_021e7be4(actor->unk_6E, g_FieldMapState.unk_0E, palBuf + palCnt * 0x20);
                func_02002f34(g_FieldSubBgWork,
                              palBuf + ((FieldSubOamWorkTmp *)g_FieldSubOamWork)->unk_98 * 0x20,
                              (u16)(((FieldSubOamWorkTmp *)g_FieldSubOamWork)->unk_98 + 0x10), 0x20);
                switch (actor->unk_6E) {
                case 0x92:
                    FieldActorPalSub_LoadSlot(actor, i, 4, 4, 0);
                    special = TRUE;
                    actor->unk_70 = ((FieldSubOamWorkTmp *)g_FieldSubOamWork)->unk_98;
                    ((FieldSubOamWorkTmp *)g_FieldSubOamWork)->unk_98 += 4;
                    break;
                case 0xA5:
                    special = TRUE;
                    FieldActorPalSub_LoadSlot(actor, i, 4, 0xD, 1);
                    actor->unk_70 = ((FieldSubOamWorkTmp *)g_FieldSubOamWork)->unk_98;
                    ((FieldSubOamWorkTmp *)g_FieldSubOamWork)->unk_98 += 4;
                    break;
                case 0xB0:
                    StoryFlag_Get(0x45E);
                    func_ov000_021e7be4(actor->unk_6E, 0,
                                        palBuf + ((FieldSubOamWorkTmp *)g_FieldSubOamWork)->unk_98 * 0x20);
                    func_02002f34(g_FieldSubBgWork,
                                  palBuf + ((FieldSubOamWorkTmp *)g_FieldSubOamWork)->unk_98 * 0x20,
                                  (u16)(i + 0x10), 0x20);
                    break;
                case 0xC4:
                    FieldActorPalSub_LoadSlot(actor, i, 3, 3, 2);
                    special = TRUE;
                    actor->unk_70 = ((FieldSubOamWorkTmp *)g_FieldSubOamWork)->unk_98;
                    ((FieldSubOamWorkTmp *)g_FieldSubOamWork)->unk_98 += 3;
                    break;
                case 0xF0:
                    FieldActorPalSub_LoadSlot(actor, i, 2, 2, 3);
                    special = TRUE;
                    actor->unk_70 = ((FieldSubOamWorkTmp *)g_FieldSubOamWork)->unk_98;
                    ((FieldSubOamWorkTmp *)g_FieldSubOamWork)->unk_98 += 2;
                    break;
                }
            }
            break;
        }
    }

    *(u16 *)actor->unk_68 = i;
    if (skipPal != 0) {
        return;
    }
    if (found) {
        return;
    }
    if (special) {
        return;
    }
    actor->unk_70 = ((FieldSubOamWorkTmp *)g_FieldSubOamWork)->unk_98;
    ((FieldSubOamWorkTmp *)g_FieldSubOamWork)->unk_98++;
}

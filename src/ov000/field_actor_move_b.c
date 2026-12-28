/* Reverse emission order for mwccarm 1.2/sp4 */

#include "types.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"

typedef struct FieldActorMoveMgr {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ u16 mainActorCount;
    /* 0x142 */ u16 subActorCount;
} FieldActorMoveMgr;

typedef struct FieldActorArchiveCount {
    /* 0x00 */ u8 unk_00[0xDC];
    /* 0xDC */ u16 count;
    /* 0xDE */ u16 unk_DE;
    /* 0xE0 */ u16 activeCount;
    /* 0xE2 */ u16 prevActiveCount;
} FieldActorArchiveCount;

typedef struct FieldActorSpawnEntry {
    /* 0x00 */ struct {
        u32 bit0 : 1;
        u32 bits1_3 : 3;
        u32 bits4_5 : 2;
        u32 bit6 : 1;
        u32 bit7 : 1;
        u32 rest : 24;
    } flags;
    /* 0x04 */ u8 unk_04[0x0A];
    /* 0x0E */ u8 x;
    /* 0x0F */ u8 y;
} FieldActorSpawnEntry;

typedef struct FieldActorMoveCtrl {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_08;
} FieldActorMoveCtrl;

typedef struct FieldActorView {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 subX;
    /* 0x06 */ s16 subY;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u8 unk_0C[0x18];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[0x0C];
    /* 0x38 */ FieldActorMoveCtrl *unk_38;
    /* 0x3C */ u8 unk_3C[0x36];
    /* 0x72 */ u16 unk_72;
    /* 0x74 */ s16 unk_74;
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u16 unk_78;
    /* 0x7A */ u8 unk_7A[0x02];
    /* 0x7C */ u16 unk_7C;
    /* 0x7E */ u8 unk_7E[0x2A];
    /* 0xA8 */ struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bits2_4 : 3;
        u32 bits5_23 : 19;
        u32 bit24 : 1;
        u32 bit25 : 1;
        u32 bits26_27 : 2;
        u32 bits28_29 : 2;
        u32 bits30_31 : 2;
    } flags_A8;
    /* 0xAC */ struct {
        u32 bits0_3 : 4;
        u32 bit4 : 1;
        u32 rest : 27;
    } flags_AC;
    /* 0xB0 */ struct {
        u32 bits0_30 : 31;
        u32 bit31 : 1;
    } flags_B0;
    /* 0xB4 */ struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bit2 : 1;
        u32 rest : 29;
    } flags_B4;
} FieldActorView;

extern FieldActorSpawnEntry g_FieldMainSpawnEntries[];
extern FieldActorSpawnEntry g_FieldSubSpawnEntries[];

extern FieldActor *func_ov000_021e8194(u16 index);
extern FieldActor *func_ov000_021e8180(u16 index);
extern void func_ov000_021e8d94(FieldActor *actor);
extern u16 func_ov000_021e7f20(u16);
extern void func_ov000_021b5dd4(s32 index, void *dst);
extern void func_ov000_021b5e7c(s32 index, void *dst);
extern void FieldActor_UpdateMove(FieldActor *actor);
extern void FieldActor_UpdateSimpleMove(FieldActor *actor);
extern void func_ov000_021e75e4(FieldActor *actor);

void FieldActor_CleanupMainEvents(FieldActorMoveMgr *mgr) {
    u16 i;

    for (i = 0; i < mgr->mainActorCount; i++) {
        FieldActor *actor = func_ov000_021e8194(i + 6);
        if (actor->flags_A8.bit0) {
            func_ov000_021e8d94(actor);
        }
    }
}

void FieldActor_CleanupSubEvents(FieldActorMoveMgr *mgr) {
    u16 i;

    if (!g_FieldCtrlState.flags_12C.bits.bit0) {
        return;
    }
    for (i = 0; i < mgr->subActorCount; i++) {
        FieldActor *actor = func_ov000_021e8180(i + 6);
        if (actor->flags_A8.bit0) {
            func_ov000_021e8d94(actor);
        }
    }
}

void FieldActor_ResetMainEventPositions(FieldActorMoveMgr *mgr) {
    u16 i;
    FieldActorView *actor;
    FieldActorSpawnEntry *entry;

    func_ov000_021b5e7c(g_FieldMapState.mapId, g_FieldMainSpawnEntries);
    entry = g_FieldMainSpawnEntries;
    for (i = 0; i < mgr->mainActorCount; i++, entry++) {
        actor = (FieldActorView *)func_ov000_021e8194(i + 6);
        if (actor->flags_A8.bit0) {
            actor->unk_72 = entry->flags.bits1_3;
            actor->unk_74 = -1;
            actor->unk_24 = 0;
            actor->unk_28 = 0;
            actor->unk_7C = 0;
            actor->unk_76 = 1;
            actor->unk_78 = 0;
            actor->flags_A8.bits2_4 = entry->flags.bits1_3;
            actor->flags_A8.bit24 = 0;
            actor->flags_A8.bit25 = 0;
            actor->flags_A8.bits26_27 = entry->flags.bits4_5;
            actor->flags_A8.bits28_29 = func_ov000_021e7f20(actor->flags_A8.bits26_27);
            actor->x = (entry->x * 16 + 8) * 16;
            actor->y = (entry->y * 16 + 16) * 16;
            if (entry->flags.bit6) {
                actor->x += 0x80;
            }
            if (entry->flags.bit7) {
                actor->y += 0x80;
            }
            actor->subX = 0;
            actor->subY = 0;
            actor->unk_08 = actor->x;
            actor->unk_0A = actor->y;
        }
    }
}

void FieldActor_ResetSubEventPositions(FieldActorMoveMgr *mgr) {
    u16 i;
    FieldActorView *actor;
    FieldActorSpawnEntry *entry;

    if (!g_FieldCtrlState.flags_12C.bits.bit0) {
        return;
    }
    func_ov000_021b5dd4(g_FieldMapState.subMapId, g_FieldSubSpawnEntries);
    entry = g_FieldSubSpawnEntries;
    for (i = 0; i < mgr->mainActorCount; i++, entry++) {
        actor = (FieldActorView *)func_ov000_021e8180(i + 6);
        if (actor->flags_A8.bit0) {
            actor->unk_72 = entry->flags.bits1_3;
            actor->unk_74 = -1;
            actor->unk_24 = 0;
            actor->unk_28 = 0;
            actor->unk_7C = 0;
            actor->unk_76 = 1;
            actor->unk_78 = 0;
            actor->flags_A8.bits2_4 = entry->flags.bits1_3;
            actor->flags_A8.bit24 = 0;
            actor->flags_A8.bit25 = 0;
            actor->flags_A8.bits26_27 = entry->flags.bits4_5;
            actor->flags_A8.bits28_29 = func_ov000_021e7f20(actor->flags_A8.bits26_27);
            actor->x = (entry->x * 16 + 8) * 16;
            actor->y = (entry->y * 16 + 16) * 16;
            if (entry->flags.bit6) {
                actor->x += 0x80;
            }
            if (entry->flags.bit7) {
                actor->y += 0x80;
            }
            actor->subX = 0;
            actor->subY = 0;
            actor->unk_08 = actor->x;
            actor->unk_0A = actor->y;
        }
    }
}

void FieldActor_CountActiveMainEvents(void) {
    u16 i = 0;

    ((FieldActorArchiveCount *)&g_FieldScriptArchiveState)->prevActiveCount =
        ((FieldActorArchiveCount *)&g_FieldScriptArchiveState)->activeCount;
    ((FieldActorArchiveCount *)&g_FieldScriptArchiveState)->activeCount = 0;
    if (((FieldActorArchiveCount *)&g_FieldScriptArchiveState)->count > 0) {
        do {
            FieldActor *actor = func_ov000_021e8194(i + 6);
            if (actor->flags_A8.bit0) {
                ((FieldActorArchiveCount *)&g_FieldScriptArchiveState)->activeCount =
                    ((FieldActorArchiveCount *)&g_FieldScriptArchiveState)->activeCount + 1;
            }
            i++;
        } while (i < ((FieldActorArchiveCount *)&g_FieldScriptArchiveState)->count);
    }
}

void FieldActor_UpdateMainEvents(FieldActorMoveMgr *mgr) {
    FieldActorView *actor;
    u16 i;
    BOOL savedBit0;
    u32 mode;

    FieldActor_CountActiveMainEvents();
    savedBit0 = g_FieldGfxState.flags_04.bits.bit0;
    g_FieldGfxState.flags_00.bits.bit7 = 1;
    g_FieldGfxState.flags_04.bits.bit0 = 1;
    for (i = 0; i < mgr->mainActorCount; i++) {
        actor = (FieldActorView *)func_ov000_021e8194(i + 6);

        if (!actor->flags_A8.bit0) {
            continue;
        }
        actor->flags_B0.bit31 = 0;
        actor->flags_B4.bit0 = 0;
        actor->flags_B4.bit1 = 0;
        mode = g_FieldGfxState.flags_00.bits.mode;
        switch (mode) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        default:
            if (actor->unk_38 != NULL) {
                if (actor->unk_38->flags_08.bit0) {
                    FieldActor_UpdateMove((FieldActor *)actor);
                } else {
                    if (g_FieldState.flags_CB0.bits.bit0 && actor->flags_A8.bit24) {
                        continue;
                    }
                    FieldActor_UpdateSimpleMove((FieldActor *)actor);
                }
            } else {
                if (actor->flags_A8.bit24) {
                    continue;
                }
                if (mode == 1) {
                    if (actor->flags_AC.bit4) {
                        func_ov000_021e75e4((FieldActor *)actor);
                        actor->flags_B4.bit2 = 0;
                    }
                } else {
                    func_ov000_021e75e4((FieldActor *)actor);
                    if (actor->unk_38 != NULL) {
                        if (!g_FieldState.flags_CB0.bits.bit0 || !actor->flags_A8.bit24) {
                            FieldActor_UpdateSimpleMove((FieldActor *)actor);
                        }
                    }
                    actor->flags_B4.bit2 = 0;
                }
            }
            if (g_FieldSubState.flags_A64.bits.bit0) {
                goto done;
            }
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            break;
        }
    }
done:
    g_FieldGfxState.flags_00.bits.bit7 = 0;
    g_FieldGfxState.flags_04.bits.bit0 = savedBit0;
}

void FieldActor_UpdateSubEvents(FieldActorMoveMgr *mgr) {
    FieldActorView *actor;
    u16 i;
    BOOL savedBit0;
    u32 mode;

    if (!g_FieldCtrlState.flags_12C.bits.bit0) {
        return;
    }
    savedBit0 = g_FieldGfxState.flags_04.bits.bit0;
    g_FieldGfxState.flags_00.bits.bit7 = 1;
    g_FieldGfxState.flags_04.bits.bit0 = 1;
    for (i = 0; i < mgr->subActorCount; i++) {
        actor = (FieldActorView *)func_ov000_021e8180(i + 6);

        if (!actor->flags_A8.bit0) {
            continue;
        }
        actor->flags_B0.bit31 = 0;
        actor->flags_B4.bit0 = 0;
        actor->flags_B4.bit1 = 0;
        mode = g_FieldGfxState.flags_00.bits.mode;
        switch (mode) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        default:
            if (actor->unk_38 != NULL) {
                if (actor->unk_38->flags_08.bit0) {
                    FieldActor_UpdateMove((FieldActor *)actor);
                } else {
                    if (g_FieldState.flags_CB0.bits.bit0 && actor->flags_A8.bit24) {
                        continue;
                    }
                    FieldActor_UpdateSimpleMove((FieldActor *)actor);
                }
            } else {
                if (actor->flags_A8.bit24) {
                    continue;
                }
                if (mode == 1) {
                    if (actor->flags_AC.bit4) {
                        func_ov000_021e75e4((FieldActor *)actor);
                        actor->flags_B4.bit2 = 0;
                    }
                } else {
                    func_ov000_021e75e4((FieldActor *)actor);
                    if (actor->unk_38 != NULL) {
                        if (!g_FieldState.flags_CB0.bits.bit0 || !actor->flags_A8.bit24) {
                            FieldActor_UpdateSimpleMove((FieldActor *)actor);
                        }
                    }
                    actor->flags_B4.bit2 = 0;
                }
            }
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            break;
        }
    }
    g_FieldGfxState.flags_00.bits.bit7 = 0;
    g_FieldGfxState.flags_04.bits.bit0 = savedBit0;
}

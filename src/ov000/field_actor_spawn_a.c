/* Reverse emission order for mwccarm 1.2/sp4 */

#include "types.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "field_dialog.h"

typedef struct FieldActorSpawnEntry {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
} FieldActorSpawnEntry;

typedef struct FieldActorSpawnTable {
    /* 0x000 */ FieldActorSpawnEntry mainEntries[20];
    /* 0x0A0 */ FieldActorSpawnEntry subEntries[20];
    /* 0x140 */ u16 mainCount;
    /* 0x142 */ u16 subCount;
} FieldActorSpawnTable;

typedef struct FieldMapActorData {
    /* 0x00 */ struct {
        u32 bit0 : 1;
        u32 bits1_8 : 8;
        u32 bit9 : 1;
        u32 bit10 : 1;
        u32 bit11 : 1;
        u32 bits12_27 : 16;
        u32 bit28 : 1;
        u32 bit29 : 1;
        u32 rest : 2;
    } flags_00;
    /* 0x04 */ struct {
        u32 bits0_2 : 3;
        u32 bits3_5 : 3;
        u32 bits6_14 : 9;
        u32 bits15_23 : 9;
        u32 rest : 8;
    } flags_04;
    /* 0x08 */ struct {
        u32 bits0_2 : 3;
        u32 bits3_11 : 9;
        u32 rest : 20;
    } flags_08;
    /* 0x0C */ u32 unk_0C;
} FieldMapActorData;

typedef struct FieldActiveObjFlags218 {
    u32 bits0_4 : 5;
    u32 bits5_7 : 3;
    u32 rest : 24;
} FieldActiveObjFlags218;

typedef struct FieldActiveObjEntry {
    /* 0x00 */ u8 unk_00[0x22];
    /* 0x22 */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_22;
} FieldActiveObjEntry;

typedef struct FieldActorFlags4E {
    u16 bit0 : 1;
    u16 rest : 15;
} FieldActorFlags4E;

typedef struct FieldActorFlagsB0 {
    u32 bits0_4 : 5;
    u32 bits5_8 : 4;
    u32 bits9_12 : 4;
    u32 bits13_21 : 9;
    u32 bits22_30 : 9;
    u32 bit31 : 1;
} FieldActorFlagsB0;

typedef struct FieldActorFlagsB4Ex {
    u32 bit0 : 1;
    u32 bit1 : 1;
    u32 bit2 : 1;
    u32 bits3_4 : 2;
    u32 bits5_7 : 3;
    u32 bits8_16 : 9;
    u32 bit17 : 1;
    u32 bits18_21 : 4;
    u32 bit22 : 1;
    u32 bit23 : 1;
    u32 bit24 : 1;
    u32 bit25 : 1;
    u32 rest : 6;
} FieldActorFlagsB4Ex;

extern FieldActiveObjEntry g_FieldActiveObjEntries[];
extern FieldMapActorData g_FieldMainSpawnEntries[];
extern FieldMapActorData g_FieldSubSpawnEntries[];

extern void func_ov000_021b5dd4(s32 index, void *dst);
extern void func_ov000_021b5e7c(s32 index, void *dst);
extern void func_ov000_021e72b8(FieldActor *actor);
extern u16 func_ov000_021e7f20(u16);
extern FieldActor *func_ov000_021e8180(u16 index);
extern FieldActor *func_ov000_021e8194(u16 index);

#define ACTOR_S16(actor, off) (*(s16 *)((u8 *)(actor) + (off)))
#define ACTOR_U16(actor, off) (*(u16 *)((u8 *)(actor) + (off)))
#define ACTOR_U32(actor, off) (*(u32 *)((u8 *)(actor) + (off)))
#define ACTOR_FLAGS_4E(actor) ((FieldActorFlags4E *)((u8 *)(actor) + 0x4E))
#define ACTOR_FLAGS_B0(actor) ((FieldActorFlagsB0 *)((actor)->unk_B0))
#define ACTOR_FLAGS_B4(actor) ((FieldActorFlagsB4Ex *)(&(actor)->flags_B4))

void FieldActor_ResetMainMapActors(FieldActorSpawnTable *spawn) {
    u16 i;
    FieldActor *actor;

    for (i = 0; i < spawn->mainCount; i++) {
        actor = func_ov000_021e8194((u16)(i + 6));
        if (actor->flags_A8.bit0) {
            ACTOR_S16(actor, 0x74) = -1;
            ACTOR_U32(actor, 0x24) = 0;
            ACTOR_U32(actor, 0x28) = 0;
            ACTOR_U16(actor, 0x86) = 0;
            actor->flags_A8.bit24 = 0;
            ACTOR_U32(actor, 0x34) = 0;
            actor->unk_38 = 0;
            actor->x = ACTOR_S16(actor, 0x08);
            actor->y = ACTOR_S16(actor, 0x0A);
        }
    }
}

void FieldActor_ResetSubMapActors(FieldActorSpawnTable *spawn) {
    u16 i;
    FieldActor *actor;

    if (!g_FieldCtrlState.flags_12C.bits.bit0) {
        return;
    }

    for (i = 0; i < spawn->subCount; i++) {
        actor = func_ov000_021e8180((u16)(i + 6));
        if (actor->flags_A8.bit0) {
            ACTOR_S16(actor, 0x74) = -1;
            ACTOR_U32(actor, 0x24) = 0;
            ACTOR_U32(actor, 0x28) = 0;
            ACTOR_U16(actor, 0x86) = 0;
            actor->flags_A8.bit24 = 0;
            ACTOR_U32(actor, 0x34) = 0;
            actor->unk_38 = 0;
            actor->x = ACTOR_S16(actor, 0x08);
            actor->y = ACTOR_S16(actor, 0x0A);
        }
    }
}

void FieldActor_ResetActiveObjs(void) {
    FieldActiveObjEntry *entry = g_FieldActiveObjEntries;
    u16 i;
    FieldActor *actor;

    for (i = 0; i < ((g_FieldActiveObjState.flags_218 & 0xFF) >> 5); i++, entry++) {
        actor = func_ov000_021e8194((u16)(i + 0x14));
        if (actor->flags_A8.bit0) {
            entry->flags_22.bit0 = 0;
            ACTOR_S16(actor, 0x74) = -1;
            ACTOR_U32(actor, 0x24) = 0;
            ACTOR_U32(actor, 0x28) = 0;
            ACTOR_U16(actor, 0x86) = 0;
            actor->flags_A8.bit24 = 0;
            ACTOR_U32(actor, 0x34) = 0;
            actor->unk_38 = 0;
        }
    }
}

void FieldActor_SpawnMainMapActors(FieldActorSpawnTable *spawn) {
    u16 i;
    u16 j;
    FieldActor *actor;
    FieldMapActorData *data;

    func_ov000_021b5e7c(g_FieldMapState.mapId, g_FieldMainSpawnEntries);
    data = g_FieldMainSpawnEntries;

    for (i = 0; i < 20; i++, data++) {
        if (!data->flags_00.bit0) {
            break;
        }
        actor = func_ov000_021e8194((u16)(i + 6));
        actor->unk_64 = (u16)(i + 6);
        actor->charId = 0;
        ACTOR_S16(actor, 0x74) = -1;
        ACTOR_U32(actor, 0x24) = 0;
        ACTOR_U32(actor, 0x28) = 0;
        actor->flags_A8.bits6_9 = 8;
        actor->flags_B4.bit25 = 0;
        actor->flags_A8.bit11 = 0;
        actor->flags_A8.bit12 = 0;
        actor->flags_A8.bit13 = 0;
        actor->flags_A8.bit19 = data->flags_00.bit9;
        actor->flags_A8.bit20 = data->flags_00.bit10;
        actor->flags_A8.bit21 = data->flags_00.bit11;
        actor->flags_A8.bit22 = data->flags_00.bit28;
        actor->flags_A8.bit23 = data->flags_00.bit29;
        actor->flags_A8.bits28_29 = func_ov000_021e7f20(actor->flags_A8.bits26_27);
        actor->flags_A8.bit31 = 0;
        actor->flags_B4.bit24 = 0;
        ACTOR_FLAGS_B0(actor)->bits5_8 = data->flags_04.bits0_2;
        ACTOR_FLAGS_B0(actor)->bits13_21 = data->flags_04.bits6_14;
        ACTOR_FLAGS_B0(actor)->bits9_12 = data->flags_04.bits3_5;
        ACTOR_FLAGS_B0(actor)->bits22_30 = data->flags_04.bits15_23;
        ACTOR_FLAGS_B4(actor)->bits5_7 = data->flags_08.bits0_2;
        ACTOR_FLAGS_B4(actor)->bits8_16 = data->flags_08.bits3_11;
        ACTOR_FLAGS_B0(actor)->bit31 = 0;
        actor->flags_B4.bit0 = 0;
        actor->flags_B4.bit1 = 0;
        actor->flags_B4.bit2 = 0;
        ACTOR_U32(actor, 0x30) = (u32)&spawn->mainEntries[i];
        ACTOR_U32(actor, 0x34) = 0;
        actor->unk_38 = 0;
        actor->unk_90 = actor->unk_92 = actor->unk_94 = actor->unk_96 = actor->unk_98 = actor->unk_9A = 0;
        ACTOR_U16(actor, 0xA6) = 0;
        actor->unk_54 = NULL;
        actor->flags_48.bit0 = 0;
        ACTOR_FLAGS_4E(actor)->bit0 = 0;
        actor->x = ACTOR_S16(actor, 0x08);
        actor->y = ACTOR_S16(actor, 0x0A);
        for (j = 0; j < 5; j++) {
            actor->unk_5C[j] = -1;
        }
        func_ov000_021e72b8(actor);
    }

    for (i = spawn->mainCount; i < 20; i++) {
        actor = func_ov000_021e8194((u16)(i + 6));
        actor->unk_64 = (u16)(i + 6);
        actor->flags_A8.bit0 = 0;
        actor->flags_A8.bit1 = 0;
    }
}

void FieldActor_SpawnSubMapActors(FieldActorSpawnTable *spawn) {
    u16 i;
    u16 j;
    FieldActor *actor;
    FieldMapActorData *data;

    func_ov000_021b5dd4(g_FieldMapState.subMapId, g_FieldSubSpawnEntries);
    data = g_FieldSubSpawnEntries;

    for (i = 0; i < 20; i++, data++) {
        if (!data->flags_00.bit0) {
            break;
        }
        actor = func_ov000_021e8180((u16)(i + 6));
        actor->unk_64 = (u16)(i + 6);
        actor->charId = 0;
        ACTOR_S16(actor, 0x74) = -1;
        ACTOR_U32(actor, 0x24) = 0;
        ACTOR_U32(actor, 0x28) = 0;
        actor->flags_A8.bits6_9 = 8;
        actor->flags_B4.bit25 = 0;
        actor->flags_A8.bit19 = data->flags_00.bit9;
        actor->flags_A8.bit20 = data->flags_00.bit10;
        actor->flags_A8.bit21 = data->flags_00.bit11;
        actor->flags_A8.bit22 = data->flags_00.bit28;
        actor->flags_A8.bit23 = data->flags_00.bit29;
        actor->flags_A8.bits28_29 = func_ov000_021e7f20(actor->flags_A8.bits26_27);
        actor->flags_A8.bit31 = 0;
        ACTOR_FLAGS_B0(actor)->bits5_8 = data->flags_04.bits0_2;
        ACTOR_FLAGS_B0(actor)->bits13_21 = data->flags_04.bits6_14;
        ACTOR_FLAGS_B0(actor)->bits9_12 = data->flags_04.bits3_5;
        ACTOR_FLAGS_B0(actor)->bits22_30 = data->flags_04.bits15_23;
        ACTOR_FLAGS_B4(actor)->bits5_7 = data->flags_08.bits0_2;
        ACTOR_FLAGS_B4(actor)->bits8_16 = data->flags_08.bits3_11;
        ACTOR_FLAGS_B0(actor)->bit31 = 0;
        actor->flags_B4.bit0 = 0;
        actor->flags_B4.bit1 = 0;
        actor->flags_B4.bit2 = 0;
        ACTOR_U32(actor, 0x30) = (u32)(g_FieldGfxState.flags_00.bits.bits24_25 == 2
            ? &spawn->subEntries[i]
            : &spawn->mainEntries[i]);
        ACTOR_U32(actor, 0x34) = 0;
        actor->unk_38 = 0;
        actor->unk_90 = actor->unk_92 = actor->unk_94 = actor->unk_96 = actor->unk_98 = actor->unk_9A = 0;
        actor->unk_54 = NULL;
        actor->flags_48.bit0 = 0;
        ACTOR_FLAGS_4E(actor)->bit0 = 0;
        actor->x = ACTOR_S16(actor, 0x08);
        actor->y = ACTOR_S16(actor, 0x0A);
        for (j = 0; j < 5; j++) {
            actor->unk_5C[j] = -1;
        }
        func_ov000_021e72b8(actor);
    }

    for (i = spawn->subCount; i < 20; i++) {
        actor = func_ov000_021e8180((u16)(i + 6));
        actor->unk_64 = (u16)(i + 6);
        actor->flags_A8.bit0 = 0;
        actor->flags_A8.bit1 = 0;
    }
}

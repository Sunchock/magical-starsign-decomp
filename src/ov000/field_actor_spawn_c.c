/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "game_state.h"
#include "script.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"

typedef struct FieldSpawnEntry {
    /* 0x00 */ struct {
        u32 active : 1;
        u32 dir : 3;
        u32 bits4_5 : 2;
        u32 halfX : 1;
        u32 halfY : 1;
        u32 bit8 : 1;
        u32 bit9 : 1;
        u32 bit10 : 1;
        u32 bit11 : 1;
        u32 infoIdx : 10;
        u32 chanceIdx : 3;
        u32 bits25_27 : 3;
        u32 bit28 : 1;
        u32 bit29 : 1;
        u32 rest : 2;
    } f0;
    /* 0x04 */ struct {
        u32 bits0_2 : 3;
        u32 bits3_5 : 3;
        u32 bits6_14 : 9;
        u32 bits15_23 : 9;
        u32 bit24 : 1;
        u32 bit25 : 1;
        u32 rest : 6;
    } f4;
    /* 0x08 */ struct {
        u32 bits0_2 : 3;
        u32 bits3_11 : 9;
        u32 rest : 20;
    } f8;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u8 x;
    /* 0x0F */ u8 y;
} FieldSpawnEntry;

typedef struct FieldActorInfo {
    /* 0x00 */ u16 bits0_4 : 5;
    /* 0x00 */ u16 rest : 11;
    /* 0x02 */ u16 unk_02;
} FieldActorInfo;

typedef struct FieldActorWorkEntry {
    u32 unk_00;
    u32 unk_04;
} FieldActorWorkEntry;

typedef struct FieldActorManager {
    /* 0x000 */ FieldActorWorkEntry entries[40];
    /* 0x140 */ u16 count;
    /* 0x142 */ u16 unk_142;
    /* 0x144 */ u16 unk_144;
    /* 0x146 */ u16 unk_146;
    /* 0x148 */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_148;
} FieldActorManager;

typedef struct FieldActorExt {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 subX;
    /* 0x06 */ s16 subY;
    /* 0x08 */ s16 prevX;
    /* 0x0A */ s16 prevY;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ u16 width;
    /* 0x1E */ u16 height;
    /* 0x20 */ u8 unk_20[0x04];
    /* 0x24 */ u32 unk_24;
    /* 0x28 */ u32 unk_28;
    /* 0x2C */ u8 unk_2C[0x04];
    /* 0x30 */ void *workPtr;
    /* 0x34 */ u32 unk_34;
    /* 0x38 */ u32 unk_38;
    /* 0x3C */ u8 unk_3C[0x0A];
    /* 0x46 */ u16 unk_46;
    /* 0x48 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bits3_7 : 5;
        u16 bits8_9 : 2;
        u16 rest : 6;
    } flags_48;
    /* 0x4A */ u8 unk_4A[0x04];
    /* 0x4E */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_4E;
    /* 0x50 */ u8 unk_50[0x04];
    /* 0x54 */ FieldActorSub *unk_54;
    /* 0x58 */ u8 unk_58[0x04];
    /* 0x5C */ s8 unk_5C[5];
    /* 0x61 */ u8 unk_61[0x03];
    /* 0x64 */ u16 unk_64;
    /* 0x66 */ u16 charId;
    /* 0x68 */ u8 unk_68[0x04];
    /* 0x6C */ u16 unk_6C;
    /* 0x6E */ u16 unk_6E;
    /* 0x70 */ u16 unk_70;
    /* 0x72 */ u16 unk_72;
    /* 0x74 */ s16 unk_74;
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u16 unk_78;
    /* 0x7A */ u16 unk_7A;
    /* 0x7C */ u16 unk_7C;
    /* 0x7E */ u16 unk_7E;
    /* 0x80 */ u16 unk_80;
    /* 0x82 */ u16 unk_82;
    /* 0x84 */ u16 unk_84;
    /* 0x86 */ u16 unk_86;
    /* 0x88 */ u16 unk_88;
    /* 0x8A */ u16 unk_8A;
    /* 0x8C */ u8 unk_8C[0x04];
    /* 0x90 */ s16 unk_90;
    /* 0x92 */ u16 unk_92;
    /* 0x94 */ u16 unk_94;
    /* 0x96 */ s16 unk_96;
    /* 0x98 */ s16 unk_98;
    /* 0x9A */ s16 unk_9A;
    /* 0x9C */ u8 unk_9C[0x04];
    /* 0xA0 */ u16 unk_A0;
    /* 0xA2 */ u16 unk_A2;
    /* 0xA4 */ u16 unk_A4;
    /* 0xA6 */ u16 unk_A6;
    /* 0xA8 */ struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bits2_4 : 3;
        u32 bit5 : 1;
        u32 bits6_9 : 4;
        u32 bit10 : 1;
        u32 bit11 : 1;
        u32 bit12 : 1;
        u32 bit13 : 1;
        u32 bits14_15 : 2;
        u32 bit16 : 1;
        u32 bit17 : 1;
        u32 bit18 : 1;
        u32 bit19 : 1;
        u32 bit20 : 1;
        u32 bit21 : 1;
        u32 bit22 : 1;
        u32 bit23 : 1;
        u32 bit24 : 1;
        u32 bit25 : 1;
        u32 bits26_27 : 2;
        u32 bits28_29 : 2;
        u32 bit30 : 1;
        u32 bit31 : 1;
    } flags_A8;
    /* 0xAC */ struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bit2 : 1;
        u32 bit3 : 1;
        u32 bit4 : 1;
        u32 bits5_12 : 8;
        u32 bits13_17 : 5;
        u32 bits18_23 : 6;
        u32 bit24 : 1;
        u32 bits25_29 : 5;
        u32 rest : 2;
    } flags_AC;
    /* 0xB0 */ struct {
        u32 bits0_4 : 5;
        u32 bits5_8 : 4;
        u32 bits9_12 : 4;
        u32 bits13_21 : 9;
        u32 bits22_30 : 9;
        u32 bit31 : 1;
    } flags_B0;
    /* 0xB4 */ struct {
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
    } flags_B4;
    /* 0xB8 */ u8 unk_B8[0x04];
} FieldActorExt;

extern u8 g_FieldActorListState[];
extern FieldSpawnEntry g_FieldMainSpawnEntries[];

void func_ov000_021b5e7c(s32 index, void *dst);
FieldActor *func_ov000_021e8194(u16 index);
u16 func_ov000_021e7f20(u16);
BOOL Field_RollPercentChance(s32 rateIdx);
void func_ov000_021e72b8(FieldActor *actor);

void FieldActor_CountActiveMainEvents(void);
void FieldActor_CleanupSubEvents(void *mgr);
void FieldActor_CleanupMainEvents(void *mgr);
void FieldActor_SpawnSubMapActors(void *mgr);
void FieldActor_SpawnMainMapActors(void *mgr);
void FieldActor_ResetActiveObjs(void *mgr);
void FieldActor_ResetSubMapActors(void *mgr);
void FieldActor_ResetMainMapActors(void *mgr);
void FieldActor_SpawnPartyMembers(void *mgr, s32 flag);
void FieldActor_SpawnMapObjects(void *mgr);
void FieldActor_SpawnMapEntries(FieldActorManager *mgr);
void FieldActor_DispatchSceneSubState(void);

/* 0x021dd954 */
void FieldActor_DispatchSceneSubState(void) {
    switch (g_SceneSubState) {
    case 0:
    case 4:
    case 6:
        FieldActor_SpawnMapEntries((FieldActorManager *)g_FieldActorListState);
        FieldActor_SpawnMapObjects(g_FieldActorListState);
        FieldActor_SpawnPartyMembers(g_FieldActorListState, 1);
        break;
    case 1:
        FieldActor_SpawnMainMapActors(g_FieldActorListState);
        FieldActor_SpawnSubMapActors(g_FieldActorListState);
        FieldActor_CountActiveMainEvents();
        break;
    case 2:
    case 3:
    case 5:
        FieldActor_ResetMainMapActors(g_FieldActorListState);
        FieldActor_ResetSubMapActors(g_FieldActorListState);
        FieldActor_ResetActiveObjs(g_FieldActorListState);
        break;
    }
}

/* 0x021dd940 */
void FieldActor_UpdateSpawnedThunk(void) {
    FieldActor_SpawnMapObjects(g_FieldActorListState);
}

/* 0x021dd900 */
void FieldActor_ReloadActors(void) {
    FieldActor_CleanupMainEvents(g_FieldActorListState);
    FieldActor_CleanupSubEvents(g_FieldActorListState);
    FieldActor_SpawnMapEntries((FieldActorManager *)g_FieldActorListState);
    FieldActor_SpawnMapObjects(g_FieldActorListState);
    FieldActor_SpawnPartyMembers(g_FieldActorListState, 0);
}

/* 0x021dd8d0 */
void FieldActor_ReloadActorsNoUpdate(void) {
    FieldActor_CleanupMainEvents(g_FieldActorListState);
    FieldActor_SpawnMapEntries((FieldActorManager *)g_FieldActorListState);
    FieldActor_SpawnPartyMembers(g_FieldActorListState, 0);
}

/* 0x021dd8c4 */
void FieldActor_DispatchSceneSubStateThunk(void) {
    FieldActor_DispatchSceneSubState();
}

/* 0x021dd118 */
void FieldActor_SpawnMapEntries(FieldActorManager *mgr) {
    FieldSpawnEntry *entry;
    u16 i;
    FieldActorExt *actor;
    const FieldActorInfo *info;
    u16 j;
    u16 k;

    func_ov000_021b5e7c(g_FieldMapState.mapId, g_FieldMainSpawnEntries);
    entry = g_FieldMainSpawnEntries;
    i = 0;
    mgr->count = 0;
    mgr->unk_144 = 0;
    mgr->flags_148.bit0 = 0;

    do {
        if (!entry->f0.active) {
            break;
        }
        actor = (FieldActorExt *)func_ov000_021e8194(i + 6);
        info = (const FieldActorInfo *)func_ov000_021cbf30((u16)entry->f0.infoIdx);
        mgr->count++;

        if (entry->f0.bit8) {
            actor->flags_A8.bit0 = 0;
            actor->flags_A8.bit1 = 1;
            if (entry->f0.chanceIdx != 0) {
                actor->flags_A8.bit0 = Field_RollPercentChance((u16)entry->f0.chanceIdx);
            }
        } else {
            if (entry->f0.chanceIdx != 0) {
                actor->flags_A8.bit1 = Field_RollPercentChance((u16)entry->f0.chanceIdx);
                actor->flags_A8.bit0 = actor->flags_A8.bit1;
            } else {
                actor->flags_A8.bit0 = 1;
                actor->flags_A8.bit1 = 1;
            }
        }

        if (actor->flags_A8.bit0) {
            if (entry->f4.bit24 && !entry->f4.bit25) {
                if (g_FieldMapState.unk_0C != 0) {
                    actor->flags_A8.bit0 = 0;
                }
            } else if (!entry->f4.bit24 && entry->f4.bit25) {
                if (g_FieldMapState.unk_0C != 1) {
                    actor->flags_A8.bit0 = 0;
                }
            }
        }

        actor->unk_64 = i + 6;
        actor->charId = 0;
        actor->unk_6E = entry->unk_0C;
        actor->unk_6C = 2;
        actor->unk_86 = 0;
        actor->unk_72 = entry->f0.dir;
        actor->unk_74 = -1;
        actor->unk_24 = 0;
        actor->unk_28 = 0;
        actor->unk_7C = 0;
        actor->unk_76 = 1;
        actor->unk_78 = 0;

        actor->flags_A8.bits2_4 = entry->f0.dir;
        actor->flags_A8.bit5 = 0;
        actor->flags_A8.bits6_9 = 8;
        actor->flags_B4.bit25 = 0;
        actor->flags_A8.bit10 = 0;
        actor->flags_A8.bit11 = 0;
        actor->flags_A8.bit12 = 0;
        actor->flags_A8.bit13 = 0;
        actor->flags_A8.bit16 = 0;
        actor->flags_A8.bit17 = 0;
        actor->flags_A8.bit18 = 0;
        actor->flags_A8.bit19 = entry->f0.bit9;
        actor->flags_A8.bit20 = entry->f0.bit10;
        actor->flags_A8.bit21 = entry->f0.bit11;
        actor->flags_A8.bit22 = entry->f0.bit28;
        actor->flags_A8.bit23 = entry->f0.bit29;
        actor->flags_A8.bit24 = 0;
        actor->flags_A8.bit25 = 0;
        actor->flags_A8.bits26_27 = entry->f0.bits4_5;
        actor->flags_A8.bits28_29 = func_ov000_021e7f20(actor->flags_A8.bits26_27);
        actor->flags_A8.bit30 = 0;
        actor->flags_A8.bit31 = 0;

        actor->flags_AC.bit0 = (actor->unk_6E == 0);
        actor->flags_AC.bit1 = 0;
        actor->flags_B4.bit23 = 0;
        actor->flags_B4.bit24 = 0;
        actor->flags_AC.bit2 = 0;
        actor->flags_AC.bit3 = 0;
        actor->flags_AC.bit4 = 0;
        actor->flags_AC.bits5_12 = entry->f0.infoIdx;
        actor->flags_AC.bits13_17 = 9;
        actor->flags_AC.bits18_23 = 0;
        actor->flags_AC.bit24 = 0;
        actor->flags_AC.bits25_29 = info->bits0_4;

        actor->unk_80 = info->unk_02;
        actor->unk_82 = 1;

        actor->flags_B0.bits5_8 = entry->f4.bits0_2;
        actor->flags_B0.bits13_21 = entry->f4.bits6_14;
        actor->flags_B0.bits9_12 = entry->f4.bits3_5;
        actor->flags_B0.bits22_30 = entry->f4.bits15_23;

        actor->flags_B4.bits5_7 = entry->f8.bits0_2;
        actor->flags_B4.bits8_16 = entry->f8.bits3_11;

        actor->flags_B0.bit31 = 0;
        actor->flags_B4.bit0 = 0;
        actor->flags_B4.bit1 = 0;
        actor->flags_B4.bit2 = 0;

        actor->workPtr = &mgr->entries[i];
        actor->unk_34 = 0;
        actor->unk_38 = 0;
        actor->unk_90 = actor->unk_92 = actor->unk_94 = actor->unk_96 = actor->unk_98 = actor->unk_9A = 0;
        actor->unk_A0 = actor->unk_A2 = actor->unk_A4 = 3;
        actor->unk_A6 = 0;
        actor->unk_54 = NULL;
        actor->flags_48.bit0 = 0;
        actor->flags_4E.bit0 = 0;

        Mem_Zero(actor->workPtr, sizeof(FieldActorWorkEntry));

        actor->x = (entry->x * 16 + 8) * 16;
        actor->y = (entry->y * 16 + 16) * 16;
        if (entry->f0.halfX) {
            actor->x += 0x80;
        }
        if (entry->f0.halfY) {
            actor->y += 0x80;
        }
        actor->subX = 0;
        actor->subY = 0;
        actor->prevX = actor->x;
        actor->prevY = actor->y;

        j = 0;
        do {
            actor->unk_5C[j] = -1;
        } while (++j < 5);

        func_ov000_021e72b8((FieldActor *)actor);
        i++;
        entry++;
    } while (i < 20);

    for (k = mgr->count; k < 20; k++) {
        actor = (FieldActorExt *)func_ov000_021e8194(k + 6);
        actor->unk_64 = k + 6;
        actor->flags_A8.bit0 = 0;
        actor->flags_A8.bit1 = 0;
    }
}

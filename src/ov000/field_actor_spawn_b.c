/* Reverse emission order for mwccarm 1.2/sp4 */

#include "arm9_common.h"
#include "field_actor.h"
#include "field_core.h"
#include "field_dialog.h"
#include "field_map.h"
#include "game_state.h"
#include "script.h"
#include "types.h"

extern FieldActor *func_ov000_021e8180(u16 index);
extern FieldActor *func_ov000_021e8194(u16 index);
extern u16 func_ov000_021e7f20(u16);
extern void func_ov000_021e81a8(FieldActor *actor);
extern void func_ov000_021e72b8(FieldActor *actor);
extern BOOL Field_RollPercentChance(s32 rateIdx);
extern void func_ov000_021b5dd4(s32 index, void *dst);
extern u16 func_ov000_021b859c(void);

typedef struct SubActorSpawnEntry {
    /* 0x00 */ u32 bit0 : 1;
    /* 0x00 */ u32 bits1_3 : 3;
    /* 0x00 */ u32 bits4_5 : 2;
    /* 0x00 */ u32 bit6 : 1;
    /* 0x00 */ u32 bit7 : 1;
    /* 0x00 */ u32 bit8 : 1;
    /* 0x00 */ u32 bit9 : 1;
    /* 0x00 */ u32 bit10 : 1;
    /* 0x00 */ u32 bit11 : 1;
    /* 0x00 */ u32 bits12_21 : 10;
    /* 0x00 */ u32 bits22_24 : 3;
    /* 0x00 */ u32 bits25_27 : 3;
    /* 0x00 */ u32 bit28 : 1;
    /* 0x00 */ u32 bit29 : 1;
    /* 0x00 */ u32 rest_00 : 2;
    /* 0x04 */ u32 w1_bits0_2 : 3;
    /* 0x04 */ u32 w1_bits3_5 : 3;
    /* 0x04 */ u32 w1_bits6_14 : 9;
    /* 0x04 */ u32 w1_bits15_23 : 9;
    /* 0x04 */ u32 w1_bit24 : 1;
    /* 0x04 */ u32 w1_bit25 : 1;
    /* 0x04 */ u32 rest_04 : 6;
    /* 0x08 */ u32 w2_bits0_2 : 3;
    /* 0x08 */ u32 w2_bits3_11 : 9;
    /* 0x08 */ u32 rest_08 : 20;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u8 x;
    /* 0x0F */ u8 y;
} SubActorSpawnEntry;

typedef struct SubActorModelInfo {
    /* 0x00 */ u16 bits0_4 : 5;
    /* 0x00 */ u16 rest : 11;
    /* 0x02 */ u16 unk_02;
} SubActorModelInfo;

typedef struct SubActorWorkSlot {
    /* 0x00 */ u8 unk_00[8];
} SubActorWorkSlot;

typedef struct SubActorSpawnWork {
    /* 0x000 */ SubActorWorkSlot slotsA[20];
    /* 0x0A0 */ SubActorWorkSlot slotsB[20];
    /* 0x140 */ u16 unk_140;
    /* 0x142 */ u16 count;
} SubActorSpawnWork;

typedef struct PartyMemberSpawnInfo {
    /* 0x00 */ u8 unk_00[0x16];
    /* 0x16 */ u16 unk_16;
    /* 0x18 */ u8 unk_18[0x0C];
} PartyMemberSpawnInfo;

typedef struct FieldActorFlags4E {
    u16 bit0 : 1;
    u16 rest : 15;
} FieldActorFlags4E;

typedef struct FieldActorFlagsACExt {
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
} FieldActorFlagsACExt;

typedef struct FieldActorFlagsB0 {
    u32 bits0_4 : 5;
    u32 bits5_8 : 4;
    u32 bits9_12 : 4;
    u32 bits13_21 : 9;
    u32 bits22_30 : 9;
    u32 bit31 : 1;
} FieldActorFlagsB0;

typedef struct FieldActorFlagsB4Ext {
    u32 bit0 : 1;
    u32 bit1 : 1;
    u32 bit2 : 1;
    u32 bits3_4 : 2;
    u32 bits5_7 : 3;
    u32 bits8_16 : 9;
    u32 bits17_22 : 6;
    u32 bit23 : 1;
    u32 bit24 : 1;
    u32 bit25 : 1;
    u32 rest : 6;
} FieldActorFlagsB4Ext;

typedef struct FieldActiveObjFlags218 {
    u32 bits0_1 : 2;
    u32 bits2_4 : 3;
    u32 bits5_7 : 3;
    u32 rest : 24;
} FieldActiveObjFlags218;

extern SubActorSpawnEntry g_FieldSubSpawnEntries[20];
extern PartyMemberSpawnInfo g_FieldActiveObjEntries[];

void FieldActor_SpawnMapObjects(SubActorSpawnWork *work) {
    u16 i;
    SubActorSpawnEntry *entry;
    FieldActor *actor;
    const SubActorModelInfo *modelInfo;
    u16 j;
    u16 idx;
    u32 chance;
    FieldActorFlagsACExt *flagsAC;
    FieldActorFlagsB0 *flagsB0;
    FieldActorFlagsB4Ext *flagsB4;

    if (!g_FieldCtrlState.flags_12C.bits.bit0) {
        return;
    }

    func_ov000_021b5dd4(g_FieldMapState.subMapId, g_FieldSubSpawnEntries);
    entry = g_FieldSubSpawnEntries;
    i = 0;
    work->count = 0;

    do {
        if (!entry->bit0) {
            break;
        }

        idx = (u16)(i + 6);
        actor = func_ov000_021e8180(idx);
        modelInfo = (const SubActorModelInfo *)func_ov000_021cbf30((u16)entry->bits12_21);
        work->count++;

        if (entry->bit8) {
            actor->flags_A8.bit0 = 0;
            actor->flags_A8.bit1 = 1;
            chance = entry->bits22_24;
            if (chance != 0) {
                actor->flags_A8.bit0 = Field_RollPercentChance((u16)chance);
            }
        } else {
            chance = entry->bits22_24;
            if (chance != 0) {
                actor->flags_A8.bit1 = Field_RollPercentChance((u16)chance);
                actor->flags_A8.bit0 = actor->flags_A8.bit1;
            } else {
                actor->flags_A8.bit0 = 1;
                actor->flags_A8.bit1 = 1;
            }
        }

        if (actor->flags_A8.bit0) {
            if (entry->w1_bit24 && !entry->w1_bit25) {
                if (g_FieldMapState.unk_0C != 0) {
                    actor->flags_A8.bit0 = 0;
                }
            } else if (!entry->w1_bit24 && entry->w1_bit25) {
                if (g_FieldMapState.unk_0C != 1) {
                    actor->flags_A8.bit0 = 0;
                }
            }
        }

        actor->unk_64 = idx;
        actor->charId = 0;
        actor->unk_6E = entry->unk_0C;
        actor->unk_6C = 2;
        *(u16 *)(actor->unk_7E + 8) = 0;
        actor->unk_72 = entry->bits1_3;
        *(s16 *)actor->unk_74 = -1;
        *(u32 *)(actor->unk_20 + 4) = 0;
        *(u32 *)(actor->unk_20 + 8) = 0;
        actor->unk_7C = 0;
        actor->unk_76 = 1;
        *(u16 *)actor->unk_78 = 0;

        actor->flags_A8.bits2_4 = entry->bits1_3;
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
        actor->flags_A8.bit19 = entry->bit9;
        actor->flags_A8.bit20 = entry->bit10;
        actor->flags_A8.bit21 = entry->bit11;
        actor->flags_A8.bit22 = entry->bit28;
        actor->flags_A8.bit23 = entry->bit29;
        actor->flags_A8.bit24 = 0;
        actor->flags_A8.bit25 = 0;
        actor->flags_A8.bits26_27 = entry->bits4_5;
        actor->flags_A8.bits28_29 = func_ov000_021e7f20(actor->flags_A8.bits26_27);
        actor->flags_A8.bit30 = 0;
        actor->flags_A8.bit31 = 0;

        flagsAC = (FieldActorFlagsACExt *)&actor->flags_AC;
        flagsB4 = (FieldActorFlagsB4Ext *)&actor->flags_B4;
        flagsB0 = (FieldActorFlagsB0 *)actor->unk_B0;

        actor->flags_AC.bit0 = (actor->unk_6E == 0);
        actor->flags_AC.bit1 = 0;
        actor->flags_B4.bit23 = 0;
        actor->flags_B4.bit24 = 0;
        flagsAC->bit2 = 0;
        flagsAC->bit3 = 0;
        actor->flags_AC.bit4 = 0;
        flagsAC->bits5_12 = entry->bits12_21;
        flagsAC->bits13_17 = 9;
        flagsAC->bits18_23 = 0;
        flagsAC->bit24 = 0;
        flagsAC->bits25_29 = modelInfo->bits0_4;
        *(u16 *)(actor->unk_7E + 2) = modelInfo->unk_02;
        *(u16 *)(actor->unk_7E + 4) = 1;

        flagsB0->bits5_8 = entry->w1_bits0_2;
        flagsB0->bits13_21 = entry->w1_bits6_14;
        flagsB0->bits9_12 = entry->w1_bits3_5;
        flagsB0->bits22_30 = entry->w1_bits15_23;
        flagsB4->bits5_7 = entry->w2_bits0_2;
        flagsB4->bits8_16 = entry->w2_bits3_11;
        flagsB0->bit31 = 0;
        actor->flags_B4.bit0 = 0;
        actor->flags_B4.bit1 = 0;
        actor->flags_B4.bit2 = 0;

        if (g_FieldGfxState.flags_00.bits.bits24_25 == 2) {
            *(void **)(actor->unk_20 + 0x10) = &work->slotsB[i];
        } else {
            *(void **)(actor->unk_20 + 0x10) = &work->slotsA[i];
        }

        *(u32 *)(actor->unk_20 + 0x14) = 0;
        actor->unk_38 = 0;
        actor->unk_90 = actor->unk_92 = actor->unk_94 = actor->unk_96 = actor->unk_98 = actor->unk_9A = 0;
        actor->unk_A0 = *(u16 *)(actor->unk_A2 + 0) = *(u16 *)(actor->unk_A2 + 2) = 3;
        *(u16 *)(actor->unk_A2 + 4) = 0;
        actor->unk_54 = NULL;
        actor->flags_48.bit0 = 0;
        ((FieldActorFlags4E *)&actor->unk_4A[4])->bit0 = 0;
        Mem_Zero(*(void **)(actor->unk_20 + 0x10), 8);

        actor->x = (entry->x * 16 + 8) * 16;
        actor->y = (entry->y * 16 + 16) * 16;
        if (entry->bit6) {
            actor->x += 0x80;
        }
        if (entry->bit7) {
            actor->y += 0x80;
        }
        actor->subX = 0;
        actor->subY = 0;
        *(s16 *)(actor->unk_08 + 0) = actor->x;
        *(s16 *)(actor->unk_08 + 2) = actor->y;

        for (j = 0; j < 5; j++) {
            actor->unk_5C[j] = -1;
        }

        func_ov000_021e72b8(actor);
        i++;
        entry++;
    } while (i < 20);

    for (j = work->count; j < 20; j++) {
        actor = func_ov000_021e8180((u16)(j + 6));
        actor->unk_64 = (u16)(j + 6);
        actor->flags_A8.bit0 = 0;
        actor->flags_A8.bit1 = 0;
    }
}

void FieldActor_SpawnPartyMembers(s32 param_1, s32 param_2) {
    FieldActor *actor;
    PartyMemberSpawnInfo *info;
    u16 i;
    u16 j;
    FieldActor *leader;
    u16 dir;
    FieldActorFlagsACExt *flagsAC;
    FieldActorFlagsB0 *flagsB0;
    FieldActorFlagsB4Ext *flagsB4;

    if (!g_FieldGfxState.flags_00.bits.bit29) {
        return;
    }

    i = 0;
    info = g_FieldActiveObjEntries;
    if (((FieldActiveObjFlags218 *)&g_FieldActiveObjState.flags_218)->bits5_7 == 0) {
        return;
    }

    do {
        actor = func_ov000_021e8194((u16)(i + 0x14));
        dir = g_GameState.partyDir[i];
        actor->flags_A8.bit0 = 1;
        actor->flags_A8.bit1 = 1;
        actor->unk_64 = (u16)(i + 0x14);
        actor->charId = 0;
        actor->unk_6E = info->unk_16;
        actor->unk_6C = 2;
        *(u16 *)(actor->unk_7E + 8) = 0;
        actor->unk_72 = dir;
        *(s16 *)actor->unk_74 = -1;
        *(u32 *)(actor->unk_20 + 4) = 0;
        *(u32 *)(actor->unk_20 + 8) = 0;
        actor->unk_7C = 0;
        actor->unk_76 = 1;
        *(u16 *)actor->unk_78 = 0;

        actor->flags_A8.bits2_4 = dir;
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
        actor->flags_A8.bit19 = 0;
        actor->flags_A8.bit20 = 0;
        actor->flags_A8.bit21 = 0;
        actor->flags_A8.bit22 = 0;
        actor->flags_A8.bit23 = 0;
        actor->flags_A8.bit24 = 0;
        actor->flags_A8.bit25 = 0;
        actor->flags_A8.bits26_27 = func_ov000_021b859c();
        actor->flags_A8.bits28_29 = func_ov000_021e7f20(actor->flags_A8.bits26_27);
        actor->flags_A8.bit30 = 0;
        actor->flags_A8.bit31 = 0;

        flagsAC = (FieldActorFlagsACExt *)&actor->flags_AC;
        flagsB4 = (FieldActorFlagsB4Ext *)&actor->flags_B4;
        flagsB0 = (FieldActorFlagsB0 *)actor->unk_B0;

        actor->flags_AC.bit0 = 0;
        actor->flags_AC.bit1 = 0;
        actor->flags_B4.bit23 = 0;
        actor->flags_B4.bit24 = 0;
        actor->flags_AC.bit4 = 0;
        flagsB0->bit31 = 0;
        actor->flags_B4.bit0 = 0;
        actor->flags_B4.bit1 = 0;
        actor->flags_B4.bit2 = 0;

        *(void **)(actor->unk_20 + 0x10) = NULL;
        *(u32 *)(actor->unk_20 + 0x14) = 0;
        actor->unk_38 = 0;
        actor->unk_90 = actor->unk_92 = actor->unk_94 = actor->unk_96 = actor->unk_98 = actor->unk_9A = 0;
        actor->unk_A0 = *(u16 *)(actor->unk_A2 + 0) = *(u16 *)(actor->unk_A2 + 2) = 3;
        *(u16 *)(actor->unk_A2 + 4) = 0;
        actor->unk_54 = NULL;
        actor->flags_48.bit0 = 0;
        ((FieldActorFlags4E *)&actor->unk_4A[4])->bit0 = 0;

        actor->x = g_GameState.partyPosX[i] << 4;
        actor->y = g_GameState.partyPosY[i] << 4;
        actor->subX = 0;
        actor->subY = 0;
        *(s16 *)(actor->unk_08 + 0) = actor->x;
        *(s16 *)(actor->unk_08 + 2) = actor->y;

        for (j = 0; j < 5; j++) {
            actor->unk_5C[j] = -1;
        }

        func_ov000_021e81a8(actor);

        if (param_2 != 0 && actor->unk_64 - 0x14 == ((FieldActiveObjFlags218 *)&g_FieldActiveObjState.flags_218)->bits2_4) {
            leader = func_ov000_021e8194(0);
            leader->unk_72 = actor->unk_72;
            leader->flags_A8.bits2_4 = actor->flags_A8.bits2_4;
            leader->x = actor->x;
            leader->y = actor->y;
        }

        i++;
        info++;
    } while (i < ((FieldActiveObjFlags218 *)&g_FieldActiveObjState.flags_218)->bits5_7);
}

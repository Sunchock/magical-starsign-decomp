/* Reverse emission order for mwccarm 1.2/sp4 */

#include "types.h"
#include "character.h"
#include "game_state.h"
#include "field_core.h"
#include "field_actor.h"

typedef struct FieldPartyCtrl {
    /* 0x000 */ u8 unk_000[0x32C];
    /* 0x32C */ u16 unk_32C;
    /* 0x32E */ u16 unk_32E;
    /* 0x330 */ u16 unk_330;
    /* 0x332 */ s16 unk_332;
    /* 0x334 */ u16 unk_334;
    /* 0x336 */ u16 unk_336;
    /* 0x338 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 bit4 : 1;
        u16 bit5 : 1;
        u16 bit6 : 1;
        u16 bit7 : 1;
        u16 bit8 : 1;
        u16 bit9 : 1;
        u16 bit10 : 1;
        u16 rest : 5;
    } flags_338;
} FieldPartyCtrl;

typedef struct FieldActorFlagsA8Ex {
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
} FieldActorFlagsA8Ex;

typedef struct FieldActorFlagsACEx {
    u32 bit0 : 1;
    u32 bit1 : 1;
    u32 bits2_3 : 2;
    u32 bit4 : 1;
    u32 rest : 27;
} FieldActorFlagsACEx;

typedef struct FieldActorFlagsB0Ex {
    u32 bits0_30 : 31;
    u32 bit31 : 1;
} FieldActorFlagsB0Ex;

typedef struct FieldActorFlagsB4Ex {
    u32 bit0 : 1;
    u32 bit1 : 1;
    u32 bit2 : 1;
    u32 bits3_17 : 15;
    u32 bits18_21 : 4;
    u32 bit22 : 1;
    u32 bit23 : 1;
    u32 bit24 : 1;
    u32 bit25 : 1;
    u32 rest : 6;
} FieldActorFlagsB4Ex;

typedef struct FieldActorFlags16Ex {
    u16 bit0 : 1;
    u16 rest : 15;
} FieldActorFlags16Ex;

#define ACTOR_FLAGS_A8(a) ((FieldActorFlagsA8Ex *)&(a)->flags_A8)
#define ACTOR_FLAGS_AC(a) ((FieldActorFlagsACEx *)&(a)->flags_AC)
#define ACTOR_FLAGS_B0(a) ((FieldActorFlagsB0Ex *)&(a)->unk_B0[0])
#define ACTOR_FLAGS_B4(a) ((FieldActorFlagsB4Ex *)&(a)->flags_B4)
#define ACTOR_FLAGS_4E(a) ((FieldActorFlags16Ex *)&(a)->unk_4A[4])
#define ACTOR_U16(a, off) (*(u16 *)((u8 *)(a) + (off)))
#define ACTOR_S16(a, off) (*(s16 *)((u8 *)(a) + (off)))
#define ACTOR_U32(a, off) (*(u32 *)((u8 *)(a) + (off)))

extern FieldActor *func_ov000_021e8194(u16 index);
extern void func_ov000_021e8d94(FieldActor *actor);
extern u16 func_ov000_021b859c(void);
extern u16 func_ov000_021e7f20(u16);
extern void func_ov000_021e81a8(FieldActor *actor);
extern u16 func_ov000_021e92c4(u16, u16, s32);

void FieldParty_InitFromGameState(FieldPartyCtrl *ctrl) {
    FieldActor *actor;
    u16 i;
    u8 charId;
    u8 spriteId;
    u16 dir;

    ctrl->flags_338.bit0 = 0;
    ctrl->flags_338.bit1 = 0;
    ctrl->flags_338.bit3 = 0;
    ctrl->flags_338.bit4 = 0;
    ctrl->flags_338.bit2 = 0;
    ctrl->flags_338.bit5 = 0;
    ctrl->flags_338.bit6 = 0;
    ctrl->flags_338.bit7 = 0;
    ctrl->flags_338.bit8 = 0;
    ctrl->flags_338.bit9 = 0;
    ctrl->flags_338.bit10 = 0;
    ctrl->unk_332 = -1;
    ctrl->unk_336 = 0;
    ctrl->unk_330 = 0;
    ctrl->unk_32E = ctrl->unk_330;
    ctrl->unk_32C = 1;

    charId = g_GameState.partyMemberIds[0];
    spriteId = g_Characters[charId].spriteId;
    actor = func_ov000_021e8194(0);
    dir = g_GameState.partyDir[0];

    actor->flags_A8.bit0 = 1;
    actor->flags_A8.bit1 = 1;
    actor->unk_64 = 0;
    actor->charId = charId;
    actor->unk_6E = spriteId;
    actor->unk_6C = 0;
    ACTOR_U16(actor, 0x86) = 0;
    actor->unk_72 = dir;
    ACTOR_S16(actor, 0x74) = -1;
    ACTOR_U32(actor, 0x24) = 0;
    ACTOR_U32(actor, 0x28) = 0;
    actor->unk_7C = 0;
    actor->unk_76 = 1;
    ACTOR_U16(actor, 0x78) = 0;

    ACTOR_FLAGS_A8(actor)->bits2_4 = dir;
    ACTOR_FLAGS_A8(actor)->bit5 = 0;
    ACTOR_FLAGS_A8(actor)->bits6_9 = 8;
    ACTOR_FLAGS_B4(actor)->bit25 = 0;
    ACTOR_FLAGS_A8(actor)->bit10 = 0;
    ACTOR_FLAGS_A8(actor)->bit11 = 0;
    ACTOR_FLAGS_A8(actor)->bit12 = 0;
    ACTOR_FLAGS_A8(actor)->bit13 = 0;
    ACTOR_FLAGS_A8(actor)->bit16 = 0;
    ACTOR_FLAGS_A8(actor)->bit17 = 0;
    ACTOR_FLAGS_A8(actor)->bit18 = 0;
    ACTOR_FLAGS_A8(actor)->bit19 = 0;
    ACTOR_FLAGS_A8(actor)->bit20 = 0;
    ACTOR_FLAGS_A8(actor)->bit21 = 0;
    ACTOR_FLAGS_A8(actor)->bit22 = 0;
    ACTOR_FLAGS_A8(actor)->bit23 = 0;
    ACTOR_FLAGS_A8(actor)->bit24 = 0;
    ACTOR_FLAGS_A8(actor)->bit25 = 0;
    ACTOR_FLAGS_A8(actor)->bits26_27 = func_ov000_021b859c();
    ACTOR_FLAGS_A8(actor)->bits28_29 = func_ov000_021e7f20(ACTOR_FLAGS_A8(actor)->bits26_27);
    ACTOR_FLAGS_A8(actor)->bit30 = 0;
    ACTOR_FLAGS_A8(actor)->bit31 = 0;
    ACTOR_FLAGS_AC(actor)->bit0 = 0;
    ACTOR_FLAGS_AC(actor)->bit1 = 0;
    ACTOR_FLAGS_B4(actor)->bit23 = 0;
    ACTOR_FLAGS_B4(actor)->bit24 = 0;
    ACTOR_FLAGS_AC(actor)->bit4 = 0;
    ACTOR_FLAGS_B0(actor)->bit31 = 0;
    ACTOR_FLAGS_B4(actor)->bit0 = 0;
    ACTOR_FLAGS_B4(actor)->bit1 = 0;
    ACTOR_FLAGS_B4(actor)->bit2 = 0;

    ACTOR_U32(actor, 0x30) = 0;
    ACTOR_U32(actor, 0x34) = 0;
    actor->unk_38 = 0;

    actor->unk_9A = 0;
    actor->unk_98 = actor->unk_9A;
    actor->unk_96 = actor->unk_98;
    actor->unk_94 = actor->unk_96;
    actor->unk_92 = actor->unk_94;
    actor->unk_90 = actor->unk_92;
    ACTOR_U16(actor, 0xA4) = 3;
    ACTOR_U16(actor, 0xA2) = ACTOR_U16(actor, 0xA4);
    actor->unk_A0 = ACTOR_U16(actor, 0xA2);
    ACTOR_U16(actor, 0xA6) = 0;
    actor->unk_54 = NULL;
    actor->flags_48.bit0 = 0;
    ACTOR_FLAGS_4E(actor)->bit0 = 0;
    actor->x = g_GameState.partyPosX[0] << 4;
    actor->y = g_GameState.partyPosY[0] << 4;
    actor->subX = 0;
    actor->subY = 0;
    ACTOR_S16(actor, 0x08) = actor->x;
    ACTOR_S16(actor, 0x0A) = actor->y;

    for (i = 0; i < 5; i++) {
        actor->unk_5C[i] = -1;
    }

    func_ov000_021e81a8(actor);

    for (i = ctrl->unk_32C; i < 6; i++) {
        FieldActor *other = func_ov000_021e8194(i);
        other->unk_64 = i;
        other->flags_A8.bit0 = 0;
        other->flags_A8.bit1 = 0;
    }
}

void FieldParty_ResetActorsOnWarp(FieldPartyCtrl *ctrl) {
    FieldActor *actor;
    u16 i;
    s32 x;
    s32 y;

    ctrl->flags_338.bit0 = 0;
    ctrl->flags_338.bit1 = 0;
    ctrl->flags_338.bit3 = 0;
    ctrl->flags_338.bit4 = 0;
    ctrl->flags_338.bit2 = 0;
    ctrl->flags_338.bit5 = 0;
    ctrl->flags_338.bit6 = 0;
    ctrl->flags_338.bit7 = 0;
    ctrl->flags_338.bit8 = 0;
    ctrl->flags_338.bit9 = 0;
    ctrl->flags_338.bit10 = 0;
    ctrl->unk_332 = -1;
    ctrl->unk_330 = ctrl->unk_32E;
    ctrl->unk_336 = 0;

    x = (s16)g_FieldFadeState.unk_0A << 4;
    y = (s16)g_FieldFadeState.unk_0C << 4;

    for (i = 0; i < 6; i++) {
        actor = func_ov000_021e8194(i);
        if (actor->flags_A8.bit0) {
            if ((s16)g_FieldTransitionState.unk_EE < 8) {
                actor->unk_72 = (s16)g_FieldTransitionState.unk_EE;
            } else if ((s16)g_FieldTransitionState.unk_EE == 8) {
                actor->unk_72 = func_ov000_021e92c4(actor->charId, actor->unk_6E, 0);
            } else {
                actor->unk_72 = func_ov000_021e92c4(actor->charId, actor->unk_6E, 4);
            }

            ACTOR_U16(actor, 0x86) = 0;
            ACTOR_S16(actor, 0x74) = -1;
            ACTOR_U32(actor, 0x24) = 0;
            ACTOR_U32(actor, 0x28) = 0;
            actor->unk_7C = 0;
            actor->unk_76 = 1;
            ACTOR_U16(actor, 0x78) = 0;

            ACTOR_FLAGS_A8(actor)->bits2_4 = (s16)g_FieldTransitionState.unk_EE;
            ACTOR_FLAGS_A8(actor)->bit5 = 0;
            ACTOR_FLAGS_A8(actor)->bit10 = 0;
            ACTOR_FLAGS_A8(actor)->bit11 = 0;
            ACTOR_FLAGS_A8(actor)->bit12 = 0;
            ACTOR_FLAGS_A8(actor)->bit13 = 0;
            ACTOR_FLAGS_A8(actor)->bit16 = 0;
            ACTOR_FLAGS_A8(actor)->bit17 = 0;
            ACTOR_FLAGS_A8(actor)->bit18 = 0;
            ACTOR_FLAGS_A8(actor)->bit19 = 0;
            ACTOR_FLAGS_A8(actor)->bit20 = 0;
            ACTOR_FLAGS_A8(actor)->bit21 = 0;
            ACTOR_FLAGS_A8(actor)->bit24 = 0;
            ACTOR_FLAGS_A8(actor)->bit25 = 0;
            ACTOR_FLAGS_A8(actor)->bits26_27 = g_FieldTransitionState.unk_EC;
            ACTOR_FLAGS_A8(actor)->bits28_29 = func_ov000_021e7f20(ACTOR_FLAGS_A8(actor)->bits26_27);
            ACTOR_FLAGS_A8(actor)->bit30 = 0;
            ACTOR_FLAGS_A8(actor)->bit31 = 0;
            ACTOR_FLAGS_AC(actor)->bit0 = 0;
            ACTOR_FLAGS_AC(actor)->bit1 = 0;
            ACTOR_FLAGS_B4(actor)->bit23 = 0;
            ACTOR_FLAGS_B4(actor)->bit24 = 0;
            ACTOR_FLAGS_AC(actor)->bit4 = 0;
            ACTOR_FLAGS_B0(actor)->bit31 = 0;
            ACTOR_FLAGS_B4(actor)->bit0 = 0;
            ACTOR_FLAGS_B4(actor)->bit1 = 0;
            ACTOR_FLAGS_B4(actor)->bit2 = 0;

            actor->unk_9A = 0;
            actor->unk_98 = actor->unk_9A;
            actor->unk_96 = actor->unk_98;
            actor->unk_94 = actor->unk_96;
            actor->unk_92 = actor->unk_94;
            actor->unk_90 = actor->unk_92;
            ACTOR_U16(actor, 0xA4) = 3;
            ACTOR_U16(actor, 0xA2) = ACTOR_U16(actor, 0xA4);
            actor->unk_A0 = ACTOR_U16(actor, 0xA2);
            ACTOR_U16(actor, 0xA6) = 0;
            actor->unk_54 = NULL;
            actor->flags_48.bit0 = 0;
            ACTOR_FLAGS_4E(actor)->bit0 = 0;
            actor->x = x;
            actor->y = y;
            actor->subX = 0;
            actor->subY = 0;
            ACTOR_S16(actor, 0x08) = actor->x;
            ACTOR_S16(actor, 0x0A) = actor->y;

            func_ov000_021e81a8(actor);
            func_ov000_021e8d94(actor);
        }
    }
}

/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "field_dialog.h"

typedef struct FieldPathEntity FieldPathEntity;

typedef struct FieldActorMoveState {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 speed;
    /* 0x04 */ u16 timer;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 bit1 : 1;
            u16 bit2 : 1;
            u16 bits3_4 : 2;
            u16 dir : 4;
            u16 rest : 7;
        } bits;
    } flags_08;
} FieldActorMoveState;

typedef struct FieldActiveObjEntry {
    /* 0x00 */ u8 unk_00[0x22];
    /* 0x22 */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_22;
} FieldActiveObjEntry;

typedef union FieldActiveObjFlags218 {
    u32 raw;
    struct {
        u32 bits0_1 : 2;
        u32 bits2_4 : 3;
        u32 bits5_7 : 3;
        u32 rest : 24;
    } bits;
} FieldActiveObjFlags218;

typedef struct FieldActorFlagsB0 {
    u32 bits0_30 : 31;
    u32 bit31 : 1;
} FieldActorFlagsB0;

extern FieldActiveObjEntry g_FieldActiveObjEntries[];

extern void Math_LerpVec2(const Vec2s *a, const Vec2s *b, Vec2s *out, s32 t, s32 tMax);
extern FieldActor *func_ov000_021e8194(u16 index);
extern void Field_DirGetDelta(s32 dir, s16 *outDx, s16 *outDy);
extern u16 Field_DirIsDiagonal(s32 dir);
extern void func_ov000_021eb278(FieldActor *actor, u16 arg1, u16 arg2);
extern BOOL FieldParticle_UpdateEntityPathB(FieldPathEntity *entity);
extern BOOL func_ov000_021a42fc(FieldActor *actor, s16 *delta);
extern void func_ov000_021a1654(FieldActor *actor, s32 dx, s32 dy, s16 *out0, s16 *out1, s16 *out2, s16 *out3);
extern void func_ov000_021e8b34(FieldActor *actor);
extern void func_ov000_021e8d94(FieldActor *actor);

void FieldActor_UpdateSimpleMove(FieldActor *actor);

void FieldActor_UpdateActiveMoves(void) {
    u32 savedBit0;
    FieldActiveObjEntry *entry;
    u16 i;
    FieldActor *actor;

    savedBit0 = g_FieldGfxState.flags_04.bits.bit0;
    g_FieldGfxState.flags_00.bits.bit7 = 1;
    g_FieldGfxState.flags_04.bits.bit0 = 1;

    entry = g_FieldActiveObjEntries;
    i = 0;
    if (((FieldActiveObjFlags218 *)&g_FieldActiveObjState.flags_218)->bits.bits5_7 != 0) {
        do {
            actor = func_ov000_021e8194((u16)(i + 0x14));
            if (actor->flags_A8.bit0 && entry->flags_22.bit0 &&
                (u32)(actor->unk_64 - 0x14) !=
                    ((FieldActiveObjFlags218 *)&g_FieldActiveObjState.flags_218)->bits.bits2_4) {
                ((FieldActorFlagsB0 *)actor->unk_B0)->bit31 = 0;
                actor->flags_B4.bit0 = 0;
                actor->flags_B4.bit1 = 0;
                switch (g_FieldGfxState.flags_00.bits.mode) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                default:
                    if (actor->unk_38 != 0) {
                        FieldActor_UpdateSimpleMove(actor);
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
            i++;
            entry++;
        } while (i < ((FieldActiveObjFlags218 *)&g_FieldActiveObjState.flags_218)->bits.bits5_7);
    }

    g_FieldGfxState.flags_00.bits.bit7 = 0;
    g_FieldGfxState.flags_04.bits.bit0 = (u16)savedBit0;
}

void FieldActor_UpdateSimpleMove(FieldActor *actor) {
    s16 dx;
    s16 dy;
    s16 moveX;
    s16 moveY;
    FieldActorMoveState *move = (FieldActorMoveState *)actor->unk_38;

    Field_DirGetDelta(move->flags_08.bits.dir, &dx, &dy);
    *(u16 *)actor->unk_78 = ((FieldActorMoveState *)actor->unk_38)->flags_08.bits.dir;
    if (!actor->flags_A8.bit5) {
        actor->flags_A8.bits2_4 = Field_DirIsDiagonal(*(u16 *)actor->unk_78);
    }
    if (!actor->flags_A8.bit10) {
        func_ov000_021eb278(actor, 1, actor->flags_A8.bits2_4);
    }
    move = (FieldActorMoveState *)actor->unk_38;
    moveX = move->speed * dx;
    moveY = move->speed * dy;
    actor->x += moveX;
    actor->y += moveY;
    func_ov000_021e8b34(actor);
}

void FieldActor_UpdateMove(FieldActor *actor) {
    s16 dx;
    s16 dy;
    s16 camDx;
    s16 camDy;
    s16 out2;
    s16 out3;
    s16 moveX;
    s16 moveY;
    FieldActorMoveState *move = (FieldActorMoveState *)actor->unk_38;

    if (move->flags_08.bits.bit1) {
        Math_LerpVec2((const Vec2s *)&actor->unk_08[8], (const Vec2s *)&actor->unk_08[16],
                      (Vec2s *)&actor->x, move->timer, move->unk_00);
        dx = 0;
        dy = 0;
    } else if (move->flags_08.bits.bit2) {
        if (!FieldParticle_UpdateEntityPathB((FieldPathEntity *)actor)) {
            ((FieldActorMoveState *)actor->unk_38)->unk_00 = 0;
        }
        dx = 0;
        dy = 0;
    } else {
        Field_DirGetDelta(move->flags_08.bits.dir, &dx, &dy);
        *(u16 *)actor->unk_78 = ((FieldActorMoveState *)actor->unk_38)->flags_08.bits.dir;
        if (!actor->flags_A8.bit5) {
            actor->flags_A8.bits2_4 = Field_DirIsDiagonal(*(u16 *)actor->unk_78);
        }
        if (!actor->flags_A8.bit10) {
            func_ov000_021eb278(actor, 1, actor->flags_A8.bits2_4);
        }
    }

    if (func_ov000_021a42fc(actor, &dx)) {
        if (g_FieldMapState.unk_26 == actor->unk_64) {
            u16 stepScale = (u16)(((FieldActorMoveState *)actor->unk_38)->speed >> 4);
            if (stepScale > 1) {
                dx *= stepScale;
                dy *= stepScale;
            }
            func_ov000_021a1654(actor, dx, dy, &camDx, &camDy, &out2, &out3);
            if (stepScale < 1) {
                g_FieldCtrlState.unk_F8 = camDx * ((FieldActorMoveState *)actor->unk_38)->speed;
                g_FieldCtrlState.unk_FA = camDy * ((FieldActorMoveState *)actor->unk_38)->speed;
                moveX = ((FieldActorMoveState *)actor->unk_38)->speed * out2;
                moveY = ((FieldActorMoveState *)actor->unk_38)->speed * out3;
            } else {
                g_FieldCtrlState.unk_F8 = camDx << 4;
                g_FieldCtrlState.unk_FA = camDy << 4;
                moveX = out2 << 4;
                moveY = out3 << 4;
            }
        } else {
            moveX = ((FieldActorMoveState *)actor->unk_38)->speed * dx;
            moveY = ((FieldActorMoveState *)actor->unk_38)->speed * dy;
        }
        actor->x += moveX;
        actor->y += moveY;
        func_ov000_021e8b34(actor);
    } else {
        func_ov000_021e8d94(actor);
    }
}

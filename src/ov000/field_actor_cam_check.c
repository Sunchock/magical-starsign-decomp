/* Reverse emission order for mwccarm 1.2/sp4 */

#include "field_actor.h"
#include "field_core.h"
#include "field_map.h"
#include "gfx.h"
#include "types.h"

typedef struct FieldMapAreaCtrl {
    /* 0x00 */ u8 unk_00[0x4C];
    /* 0x4C */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_4C;
} FieldMapAreaCtrl;

extern FieldPadExtState g_FieldPadState;
extern FieldMapAreaCtrl g_FieldMapAreaCtrl;

void FieldActor_ApplyMainCamOffset(FieldActor *actor, Vec2s *pos) {
    u32 mode;
    s16 unk74;

    if (g_FieldPadState.flags_C6.bit0) {
        return;
    }
    if (g_FieldMapAreaCtrl.flags_4C.bit0) {
        return;
    }
    mode = g_FieldState.flags_CB0.bits.bits16_17;
    if (mode == 3) {
        unk74 = (s16)g_FieldEventState.unk_74;
        if (unk74 != -3) {
            switch (unk74) {
            case -1:
                if (g_FieldEventState.speakerActorIdx != actor->unk_64) {
                    return;
                }
                break;
            case -2:
                if (actor->unk_64 >= 6) {
                    return;
                }
                break;
            default:
                if (unk74 != actor->unk_64) {
                    return;
                }
                break;
            }
            if (mode == 1) {
                pos->x -= g_FieldMapState.camOffset.x;
                pos->y -= g_FieldMapState.camOffset.y;
            } else {
                pos->x += g_FieldMapState.camOffset.x;
                pos->y += g_FieldMapState.camOffset.y;
            }
        }
    }
    if (g_FieldState.flags_CB0.bits.bits16_17 == 1) {
        pos->x -= g_FieldMapState.camOffset.x;
        pos->y -= g_FieldMapState.camOffset.y;
    } else {
        pos->x += g_FieldMapState.camOffset.x;
        pos->y += g_FieldMapState.camOffset.y;
    }
}

void FieldActor_ApplySubCamOffset(FieldActor *actor, Vec2s *pos) {
    u32 mode;
    s16 unk76;

    if (g_FieldPadState.flags_C6.bit0) {
        return;
    }
    if (g_FieldMapAreaCtrl.flags_4C.bit0) {
        return;
    }
    mode = g_FieldState.flags_CB0.bits.bits18_19;
    if (mode == 3) {
        unk76 = (s16)g_FieldEventState.unk_76;
        if (unk76 != -3) {
            switch (unk76) {
            case -1:
                if (g_FieldEventState.speakerActorIdx != actor->unk_64) {
                    return;
                }
                break;
            case -2:
                if (actor->unk_64 >= 6) {
                    return;
                }
                break;
            default:
                if (unk76 != actor->unk_64) {
                    return;
                }
                break;
            }
            if (mode == 1) {
                pos->x -= ((Vec2s *)&g_FieldMapState)[1].x;
                pos->y -= ((Vec2s *)&g_FieldMapState)[1].y;
            } else {
                pos->x += ((Vec2s *)&g_FieldMapState)[1].x;
                pos->y += ((Vec2s *)&g_FieldMapState)[1].y;
            }
        }
    }
    if (g_FieldState.flags_CB0.bits.bits18_19 == 1) {
        pos->x -= ((Vec2s *)&g_FieldMapState)[1].x;
        pos->y -= ((Vec2s *)&g_FieldMapState)[1].y;
    } else {
        pos->x += ((Vec2s *)&g_FieldMapState)[1].x;
        pos->y += ((Vec2s *)&g_FieldMapState)[1].y;
    }
}

void Field_ApplyMainCamOffset(Vec2s *pos) {
    u32 mode;

    if (g_FieldPadState.flags_C6.bit0) {
        return;
    }
    if (g_FieldMapAreaCtrl.flags_4C.bit0) {
        return;
    }
    mode = g_FieldState.flags_CB0.bits.bits16_17;
    if (mode == 3 && (s16)g_FieldEventState.unk_74 != -3) {
        return;
    }
    if (mode == 1) {
        pos->x -= g_FieldMapState.camOffset.x;
        pos->y -= g_FieldMapState.camOffset.y;
    } else {
        pos->x += g_FieldMapState.camOffset.x;
        pos->y += g_FieldMapState.camOffset.y;
    }
}

void Field_ApplySubCamOffset(Vec2s *pos) {
    u32 mode;

    if (g_FieldPadState.flags_C6.bit0) {
        return;
    }
    if (g_FieldMapAreaCtrl.flags_4C.bit0) {
        return;
    }
    mode = g_FieldState.flags_CB0.bits.bits18_19;
    if (mode == 3 && (s16)g_FieldEventState.unk_76 != -3) {
        return;
    }
    if (mode == 1) {
        pos->x -= ((Vec2s *)&g_FieldMapState)[1].x;
        pos->y -= ((Vec2s *)&g_FieldMapState)[1].y;
    } else {
        pos->x += ((Vec2s *)&g_FieldMapState)[1].x;
        pos->y += ((Vec2s *)&g_FieldMapState)[1].y;
    }
}

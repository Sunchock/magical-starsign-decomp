/* Reverse emission order for mwccarm 1.2/sp4 */

#include "arm9_common.h"
#include "field_actor.h"
#include "field_core.h"
#include "field_map.h"
#include "gfx.h"
#include "types.h"

u16 AnimSeq14_GetDuration(const void *seq);
void *AnimSeq14_GetEntry(void *bank, u16 idx);
u8 AnimSeq14_SampleFrame(void *bank, u16 idx, u16 time);
void *func_02004cb4(void *bank, u16 idx);
void Oam_GetDimensions(s32 shape, s32 size, u16 *width, u16 *height);
FieldActor *func_ov000_021e8194(u16 index);
void MapLayerBankA_GetActiveScrollPos(Vec2s *outPos);
void MapLayerBankA_GetScrollPos(u16 layer, Vec2s *outPos);
s16 func_ov000_021ea7c8(FieldActor *actor);
s16 func_ov000_021ea720(FieldActor *actor);

extern u8 data_ov000_0222f360[];

typedef struct ActorPosExtra {
    s16 offsetX;
    s16 offsetY;
} ActorPosExtra;

typedef union ActorFlagsA8View {
    u32 raw;
    struct {
        u32 bits0_17 : 18;
        u32 bit18 : 1;
        u32 bits19_27 : 9;
        u32 bits28_29 : 2;
        u32 bit30 : 1;
        u32 bit31 : 1;
    } bits;
} ActorFlagsA8View;

void *FieldEffAnim_GetFrameCell(u16 animId, u16 frame, s32 mode);

u16 FieldEffAnim_IsFinished(u16 animId, u16 frame, s32 mode) {
    return FieldEffAnim_GetFrameCell(animId, frame, mode) == NULL;
}

void *FieldEffAnim_GetFrameCell(u16 animId, u16 frame, s32 mode) {
    void *cellBank = func_020049e8(*(void **)(data_ov000_0222f360 + 0xC28));
    void *seqBank = func_020049dc(*(void **)(data_ov000_0222f360 + 0xC28));
    void *entry = AnimSeq14_GetEntry(seqBank, animId);
    u16 duration = AnimSeq14_GetDuration(entry);
    u8 cellIdx;

    switch (mode) {
    case 0:
        break;
    case 1:
        if (frame >= duration) {
            frame = duration - 1;
        }
        break;
    case 2:
        if (frame >= duration) {
            return NULL;
        }
        break;
    }

    cellIdx = AnimSeq14_SampleFrame(seqBank, animId, frame);
    return func_02004cb4(cellBank, cellIdx);
}

FieldSpriteAnimFrame *FieldEffAnim_GetFrame(u16 animId, u16 frame) {
    void *seqBank = func_020049dc(*(void **)(data_ov000_0222f360 + 0xC28));
    void *entry = AnimSeq14_GetEntry(seqBank, animId);
    u16 duration = AnimSeq14_GetDuration(entry);
    FieldSpriteAnimFrame *animFrame;
    u16 acc;

    if (frame >= duration) {
        frame = HW_DivMod(frame, duration);
    }

    animFrame = (FieldSpriteAnimFrame *)((u8 *)entry + 2);
    acc = 0;
    while (1) {
        acc += animFrame->duration;
        if (acc >= frame) {
            break;
        }
        animFrame++;
    }
    return animFrame;
}

typedef struct OamAttrPair {
    u16 bits0_13 : 14;
    u16 shape : 2;
    u16 bits16_29 : 14;
    u16 size : 2;
} OamAttrPair;

void FieldEffOam_GetDimensions(const OamAttrPair *oam, Vec2s *out) {
    ((void (*)(s32, s32, u16 *, u16 *))Oam_GetDimensions)(
        oam->shape, oam->size, (u16 *)&out->x, (u16 *)&out->y);
}

BOOL FieldEff_IsYOnScreen(s32 unused0, s32 y, s32 unused2, s32 height, s32 unused4, u16 scale) {
    if ((s16)(y + ((scale * height) >> 8)) < 0) {
        return FALSE;
    }
    return y < 192;
}

void FieldActor_GetScreenPos(u16 actorIdx, Vec2s *outPos) {
    FieldActor *actor = func_ov000_021e8194(actorIdx);
    const ActorFlagsA8View *flagsA8 = (const ActorFlagsA8View *)&actor->flags_A8;
    Vec2s scroll;
    Vec2s *mapOffset;

    if (flagsA8->bits.bit18) {
        scroll.x = 0;
        scroll.y = 0;
    } else if (flagsA8->bits.bit30) {
        MapLayerBankA_GetScrollPos(flagsA8->bits.bits28_29, &scroll);
    } else {
        MapLayerBankA_GetActiveScrollPos(&scroll);
    }

    mapOffset = (Vec2s *)&g_FieldMapState;
    outPos->x = ((actor->x + ((ActorPosExtra *)actor->unk_04)->offsetX) >> 4) - scroll.x;
    outPos->y = ((actor->y + ((ActorPosExtra *)actor->unk_04)->offsetY) >> 4) - scroll.y;
    outPos->x += mapOffset->x;
    outPos->y += mapOffset->y;
    outPos->y -= (u32)actor->height >> 1;

    if (actor->unk_90 > 0) {
        outPos->y += func_ov000_021ea7c8(actor);
    } else if (actor->unk_98 != 0) {
        u16 saved92;
        s16 saved96;
        s16 saved9A;
        saved96 = actor->unk_96;
        saved9A = *(s16 *)&actor->unk_9A;
        saved92 = actor->unk_92;
        outPos->y += func_ov000_021ea720(actor);
        actor->unk_96 = saved96;
        actor->unk_9A = saved9A;
        actor->unk_92 = saved92;
    }

    outPos->y += 4;
}

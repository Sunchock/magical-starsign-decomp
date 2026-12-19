/* Reverse emission order for mwccarm 1.2/sp4 */
#include "field_core.h"
#include "field_map.h"
#include "game_state.h"

extern u8 data_ov000_0222f360[];

void FieldParticle_FreeNode(FieldParticleSystem *sys, FieldParticleEmitter *emitter, FieldParticleNode *node);
s32 FieldEff_DrawAffineOamClipSub(u16 animId, u16 frame, s32 arg2, s32 arg3, s32 x, s32 y, u16 arg6, s32 arg7);
s32 FieldEff_DrawAffineOamClipMain(u16 animId, u16 frame, s32 arg2, s32 arg3, s32 x, s32 y, u16 arg6, s32 arg7);
s32 FieldEffAnim_IsFinished(u16 animId, u16 frame, u16 animMode);
s32 FieldEff_DrawSubOamSimple(u16 animId, u16 frame, s32 arg2, s32 arg3, s32 x, s32 y, u16 arg6, s32 arg7);
s32 FieldEff_DrawMainOamSimpleEx(u16 animId, u16 frame, s32 arg2, s32 arg3, s32 x, s32 y, u16 arg6, s32 arg7);
s32 FieldEff_DrawAnimSeq4Nested(s32 slot, u16 animId, u16 frame, s32 unk3, s32 unk4, s32 x, s32 y, u16 unk7);

void FieldParticle_DrawEmitterActor(FieldParticleSystem *sys, FieldParticleEmitter *emitter);

void FieldParticle_DrawEmitter(FieldParticleSystem *sys, FieldParticleEmitter *emitter) {
    FieldParticleNode *node = emitter->head;
    void *savedNceBank;
    FieldParticleNode *next;
    s32 ret;
    s32 x;
    s32 y;
    BOOL dualScreen;
    s32 arg3;

    if (node == NULL) {
        return;
    }

    if (emitter->tmpl->flags_00.bits.emitMode == 3) {
        FieldParticle_DrawEmitterActor(sys, emitter);
        return;
    }

    savedNceBank = *(void **)(data_ov000_0222f360 + 0xc28);
    *(void **)(data_ov000_0222f360 + 0xc28) = sys->vfxNceBank;

    if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
        dualScreen = TRUE;
    } else {
        dualScreen = FALSE;
    }

    arg3 = StoryFlag_Get(0x122) ? 2 : 0;

    while (node != NULL) {
        x = (node->posX << 4) >> 16;
        y = (node->posY << 4) >> 16;
        next = node->next;

        if (x < -0x40 || x > 0x140) {
            ret = FieldEffAnim_IsFinished(emitter->tmpl->flags_00.bits.animId, node->unk_40,
                                     emitter->tmpl->flags_00.bits.animMode);
        } else if (y > 0x100) {
            ret = FieldEffAnim_IsFinished(emitter->tmpl->flags_00.bits.animId, node->unk_40,
                                     emitter->tmpl->flags_00.bits.animMode);
        } else {
            if (y > -0x20) {
                FieldParticleTemplate *tmpl = emitter->tmpl;
                if (tmpl->flags_04.bits.bit14) {
                    ret = FieldEff_DrawAffineOamClipMain(tmpl->flags_00.bits.animId, node->unk_40, 0x7fff, arg3,
                                             x, y, tmpl->flags_00.bits.animMode, 0);
                } else {
                    ret = FieldEff_DrawMainOamSimpleEx(tmpl->flags_00.bits.animId, node->unk_40, 0x7fff, arg3,
                                             x, y, tmpl->flags_00.bits.animMode, 0);
                }
            } else {
                ret = FieldEffAnim_IsFinished(emitter->tmpl->flags_00.bits.animId, node->unk_40,
                                         emitter->tmpl->flags_00.bits.animMode);
            }

            if (dualScreen) {
                s32 subY = (s16)(y + 0xd0);
                if (subY > -0x40 && subY < 0x100) {
                    FieldParticleTemplate *tmpl = emitter->tmpl;
                    if (tmpl->flags_04.bits.bit14) {
                        FieldEff_DrawAffineOamClipSub(tmpl->flags_00.bits.animId, node->unk_40, 0x7fff, arg3,
                                            x, subY, tmpl->flags_00.bits.animMode, 0);
                    } else {
                        FieldEff_DrawSubOamSimple(tmpl->flags_00.bits.animId, node->unk_40, 0x7fff, arg3,
                                            x, subY, tmpl->flags_00.bits.animMode, 0);
                    }
                }
            }
        }

        node->unk_40++;
        sys->drawnCount++;
        if (ret == 1) {
            FieldParticle_FreeNode(sys, emitter, node);
        }
        node = next;
    }

    *(void **)(data_ov000_0222f360 + 0xc28) = savedNceBank;
}

void FieldParticle_DrawEmitterActor(FieldParticleSystem *sys, FieldParticleEmitter *emitter) {
    void *savedNmcBank;
    void *savedNceBank;
    FieldParticleNode *node = emitter->head;

    savedNceBank = *(void **)(data_ov000_0222f360 + 0xc28);
    savedNmcBank = *(void **)(data_ov000_0222f360 + 0xc2c);

    *(void **)(data_ov000_0222f360 + 0xc28) = sys->vfxNceBank;
    *(void **)(data_ov000_0222f360 + 0xc2c) = sys->vfxNmcBank;

    if (node != NULL) {
        do {
            FieldParticleTemplate *tmpl = emitter->tmpl;
            FieldEff_DrawAnimSeq4Nested(emitter->emitterIdx, tmpl->flags_00.bits.animId,
                                node->unk_40, 0x7fff, 0,
                                (node->posX << 4) >> 16, (node->posY << 4) >> 16,
                                tmpl->flags_00.bits.animMode);
            node->unk_40++;
            sys->drawnCount++;
            node = node->next;
        } while (node != NULL);
    }

    *(void **)(data_ov000_0222f360 + 0xc28) = savedNceBank;
    *(void **)(data_ov000_0222f360 + 0xc2c) = savedNmcBank;
}

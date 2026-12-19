/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "gfx.h"
#include "field_core.h"
#include "field_map.h"

typedef struct FieldHdmaTailEntry {
    s16 unk_00;
    u16 unk_02[16];
} FieldHdmaTailEntry;

typedef struct FieldHdmaWorkLocal {
    u8 unk_00[0x2FBA0];
    FieldHdmaTailEntry unk_2FBA0[4];
} FieldHdmaWorkLocal;

extern FieldHdmaWorkLocal g_FieldHdmaWork;
extern u8 data_ov000_0222a360[];
extern u8 data_ov000_0222a834[];

void FieldEff_UpdateAll(FieldEffectWork *arg0);
void FieldParticle_DrawEmitter(FieldParticleSystem *sys, FieldParticleEmitter *emitter);
void FieldParticle_UpdateEmitterSpawn(FieldParticleSystem *sys, FieldParticleEmitter *emitter, s32 arg2);
void FieldParticle_StepPathNode(FieldParticleSystem *sys, FieldParticleEmitter *emitter, FieldParticleNode *node);
void func_ov000_021d31cc(FieldParticleSystem *sys, FieldParticleEmitter *emitter, FieldParticleNode *node);
void FieldParticle_FreeNode(FieldParticleSystem *sys, FieldParticleEmitter *emitter, FieldParticleNode *node);
void FieldParticle_FreeAllNodes(FieldParticleSystem *sys, FieldParticleEmitter *emitter);

void FieldParticle_InitFreeList(FieldParticleSystem *sys);
void FieldParticle_UpdateAll(FieldParticleSystem *sys);
void FieldParticle_UpdateEmitterNodes(FieldParticleSystem *sys, FieldParticleEmitter *emitter);
void FieldParticle_StepNode(FieldParticleSystem *sys, FieldParticleEmitter *emitter, FieldParticleNode *node);
void FieldParticle_IntegratePhysics(FieldParticleNode *node);

/* 0x021d409c */
void FieldParticle_ResetSystem(void) {
    FieldParticleTemplate *tmpl;
    FieldParticleEmitter *emitter;
    u16 i;

    g_FieldOverlayFlagA.unk_7C = 0;
    g_FieldOverlayFlagA.templateCount = 0;
    g_FieldOverlayFlagA.pathACount = 0;
    g_FieldOverlayFlagA.pathBCount = 0;
    g_FieldOverlayFlagA.frameCounter = 0;
    g_FieldOverlayFlagA.drawCounter = 0;
    g_FieldOverlayFlagA.activeParticleCount = 0;
    g_FieldOverlayFlagA.maxParticleCount = 200;
    g_FieldOverlayFlagA.flags_8C.bit0 = 0;

    i = 0;
    tmpl = g_FieldParticleSys.templates;
    do {
        tmpl->flags_68.bits.active = 0;
        tmpl++;
        i++;
    } while (i < 20);

    i = 0;
    emitter = g_FieldParticleEmitters;
    do {
        emitter->flags_16.bits.active = 0;
        emitter->flags_16.bits.bit1 = 0;
        emitter->flags_16.bits.bit2 = 0;
        emitter->head = NULL;
        emitter->emitterIdx = i;
        emitter->unk_10 = 0;
        emitter->unk_12 = 0;
        emitter->unk_14 = 0;
        emitter++;
        i++;
    } while (i < 20);

    *(void **)(data_ov000_0222a360 + 0x4D0) = data_ov000_0222a834;
    *(void **)(data_ov000_0222a360 + 0x4CC) = data_ov000_0222a834;
    FieldParticle_InitFreeList(&g_FieldParticleSys);
}

/* 0x021d4048 */
void FieldParticle_InitFreeList(FieldParticleSystem *sys) {
    u16 i = 0;

    sys->freeNodeHead = sys->nodePool;
    do {
        sys->freeNodeHead[i].next = &sys->freeNodeHead[i + 1];
        i++;
    } while (i < 199);
    sys->freeNodeHead[199].next = NULL;
}

/* 0x021d3f7c */
void FieldEff_ResetAll(void) {
    FieldEffectWork *work;
    u16 i;
    u16 j;

    g_FieldOverlayFlagB.flags_30.raw = 0;
    g_FieldOverlayFlagB.flags_32.bit0 = 0;

    i = 0;
    work = g_FieldEffectWork;
    do {
        work->flags.bits.active = 0;
        work->unk_1000 = i;
        work->state = 0;
        work->timer = 0;
        i++;
        work++;
    } while (i < 2);

    i = 0;
    do {
        g_FieldHdmaWork.unk_2FBA0[i].unk_00 = -1;
        j = 0;
        do {
            g_FieldHdmaWork.unk_2FBA0[i].unk_02[j] = 0;
            j++;
        } while (j < 16);
        i++;
    } while (i < 4);
}

/* 0x021d3f04 */
void FieldEff_UpdateAllSystems(void) {
    if (!g_FieldState.flags_CB0.bits.bit0) {
        return;
    }
    if (g_FieldOverlayFlagB.flags_32.bit0) {
        FieldEff_UpdateAll(g_FieldEffectWork);
    }
    if (g_FieldOverlayFlagA.flags_8C.bit0) {
        FieldParticle_UpdateAll(&g_FieldParticleSys);
    }
}

/* 0x021d3e20 */
void FieldParticle_UpdateAll(FieldParticleSystem *sys) {
    FieldParticleEmitter *emitter;
    s32 i;

    sys->drawnCount = 0;
    emitter = sys->emitters;
    for (i = 0; i < 20; i++, emitter++) {
        if (emitter->flags_16.bits.active) {
            FieldParticle_UpdateEmitterNodes(sys, emitter);
            FieldParticle_DrawEmitter(sys, emitter);
            if (emitter->flags_16.bits.bit1) {
                FieldParticle_UpdateEmitterSpawn(sys, emitter, 0);
            }
            emitter->unk_10++;
            if (emitter->unk_10 == emitter->tmpl->flags_00.bits.bits1_12) {
                emitter->flags_16.bits.bit1 = 0;
            }
            if (!emitter->flags_16.bits.bit1 && emitter->head == NULL) {
                FieldParticle_FreeAllNodes(sys, emitter);
            }
        }
    }
    sys->frameCounter++;
}

/* 0x021d3d94 */
void FieldParticle_UpdateEmitterNodes(FieldParticleSystem *sys, FieldParticleEmitter *emitter) {
    FieldParticleNode *node = emitter->head;
    FieldParticleTemplate *tmpl;
    FieldParticleNode *next;

    if (node == NULL) {
        return;
    }
    tmpl = emitter->tmpl;
    while (node != NULL) {
        next = node->next;
        switch (tmpl->flags_00.bits.emitMode) {
            case 0:
                FieldParticle_StepNode(sys, emitter, node);
                break;
            case 1:
                FieldParticle_StepPathNode(sys, emitter, node);
                break;
            case 2:
            case 3:
                break;
        }
        node = next;
    }
}

/* 0x021d3d3c */
void FieldParticle_StepNode(FieldParticleSystem *sys, FieldParticleEmitter *emitter, FieldParticleNode *node) {
    if (node->life != 0) {
        FieldParticle_IntegratePhysics(node);
        node->life--;
        node->unk_3E++;
        func_ov000_021d31cc(sys, emitter, node);
    } else {
        FieldParticle_FreeNode(sys, emitter, node);
    }
}

/* 0x021d3c5c */
void FieldParticle_IntegratePhysics(FieldParticleNode *node) {
    s32 netMass;
    s32 velYNum;
    s32 velXNum;
    s64 gravDelta;

    netMass = node->mass - node->drag;
    velYNum = ((node->velY * netMass) >> 12) + node->accY;
    velXNum = ((node->velX * netMass) >> 12) + node->accX;
    if (node->gravity != 0) {
        gravDelta = (node->gravity * 0x62000) / 14745600;
    } else {
        gravDelta = 0;
    }

    if (node->mass == 0x1000) {
        node->velX = velXNum;
        node->velY = velYNum + gravDelta;
    } else {
        node->velX = HW_Div(velXNum, node->mass);
        node->velY = gravDelta + HW_Div(velYNum, node->mass);
    }
    node->posX += node->velX;
    node->posY += node->velY;
    node->accX += node->jerkX;
    node->accY += node->jerkY;
}

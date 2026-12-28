/* Reverse emission order for mwccarm 1.2/sp4 */

#include "field_core.h"
#include "field_map.h"
#include "types.h"

extern u8 data_ov000_0222a360[];

void FieldParticle_OnNodeFreedNoop(FieldParticleSystem *sys, FieldParticleEmitter *emitter,
                         FieldParticleNode *node);

void FieldParticle_InitNodePos(FieldParticleSystem *sys, FieldParticleEmitter *emitter,
                         FieldParticleNode *node) {
    FieldParticleTemplate *tmpl = emitter->tmpl;

    (void)sys;
    node->unk_3E = 0;
    node->unk_40 = 0;
    if (emitter->flags_16.bits.mode != 0) {
        node->posX = (s32)emitter->x << 12;
        node->posY = (s32)emitter->y << 12;
        return;
    }
    node->posX = tmpl->posX;
    node->posY = tmpl->posY;
}

void FieldParticle_FreeAllNodes(FieldParticleSystem *sys, FieldParticleEmitter *emitter) {
    FieldParticleNode *node = emitter->head;

    while (node != NULL) {
        while (node->next != NULL) {
            node = node->next;
        }
        while (node != NULL) {
            FieldParticleNode *cur = node;

            node = node->prev;
            cur->next = sys->freeNodeHead;
            sys->freeNodeHead = cur;
        }
    }
    emitter->flags_16.bits.active = 0;
    emitter->flags_16.bits.bit1 = 0;
    emitter->flags_16.bits.bit2 = 0;
    emitter->head = NULL;
}

void FieldParticle_FreeNode(FieldParticleSystem *sys, FieldParticleEmitter *emitter,
                         FieldParticleNode *node) {
    if (node->prev != NULL) {
        node->prev->next = node->next;
    } else {
        emitter->head = node->next;
    }
    if (node->next != NULL) {
        node->next->prev = node->prev;
    }
    node->next = sys->freeNodeHead;
    sys->freeNodeHead = node;
    sys->activeNodeCount--;
    FieldParticle_OnNodeFreedNoop(sys, emitter, node);
}

void func_ov000_021d31cc(void) {
}

void FieldParticle_OnNodeFreedNoop(FieldParticleSystem *sys, FieldParticleEmitter *emitter,
                         FieldParticleNode *node) {
    (void)sys;
    (void)emitter;
    (void)node;
}

FieldParticleNode *FieldParticle_AllocNode(FieldParticleEmitter *emitter) {
    FieldParticleNode *node = *(FieldParticleNode **)(data_ov000_0222a360 + 0x4D0);

    if (node != NULL) {
        *(FieldParticleNode **)(data_ov000_0222a360 + 0x4D0) = node->next;
        if (emitter->head != NULL) {
            emitter->head->prev = node;
        }
        node->next = emitter->head;
        node->prev = NULL;
        emitter->head = node;
        g_FieldOverlayFlagA.activeParticleCount++;
        return node;
    }
    return NULL;
}

BOOL FieldParticle_GetPathAPoint(FieldParticleSystem *sys, FieldParticlePoint *outPoint, s32 pathIdx,
                         s32 pointIdx) {
    outPoint->x = 0;
    outPoint->y = 0;
    if (pathIdx >= sys->pathACount) {
        return FALSE;
    }
    if (pointIdx < sys->pathAInfo[pathIdx].pointCount) {
        FieldParticlePoint *pt = &sys->pathAPoints[pathIdx][pointIdx];

        outPoint->x = pt->x;
        outPoint->y = pt->y;
        return TRUE;
    }
    return FALSE;
}

u16 FieldParticle_GetPathAPointCount(FieldParticleSystem *sys, s32 pathIdx) {
    if (pathIdx >= sys->pathACount) {
        return 0;
    }
    return sys->pathAInfo[pathIdx].pointCount;
}

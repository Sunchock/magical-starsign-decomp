/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "gfx.h"
#include "field_core.h"
#include "field_map.h"

extern FieldParticleNode *FieldParticle_AllocNode(FieldParticleEmitter *emitter);
extern void FieldParticle_FreeNode(FieldParticleSystem *sys, FieldParticleEmitter *emitter, FieldParticleNode *node);
extern BOOL FieldParticle_GetPathAPoint(FieldParticleSystem *sys, FieldParticlePoint *outPoint, s32 pathIdx, s32 pointIdx);
extern u16 FieldParticle_GetPathAPointCount(FieldParticleSystem *sys, s32 pathIdx);
extern void FieldParticle_InitNodePos(FieldParticleSystem *sys, FieldParticleEmitter *emitter, FieldParticleNode *node, FieldParticleNode *parentNode);
extern void func_ov000_021d31cc(FieldParticleSystem *sys, FieldParticleEmitter *emitter, FieldParticleNode *node);
extern u16 func_ov000_021d7fd4(const u16 *range);
extern s32 func_ov000_021d80ac(s32 a, s32 b, s32 t, s32 tMax);
extern s32 func_ov000_021d8138(s32 range);
extern s32 func_ov000_021d8110(void);
extern s32 func_ov000_021d8164(s32 range);
extern void func_ov000_021d803c(s32 *vec);

void FieldParticle_InitSpawnedNode(FieldParticleSystem *sys, FieldParticleEmitter *emitter, FieldParticleNode *node, FieldParticleNode *parentNode);
void FieldParticle_InitSimpleNode(FieldParticleSystem *sys, FieldParticleEmitter *emitter, FieldParticleNode *node, FieldParticleNode *parentNode);

void FieldParticle_StepPathNode(FieldParticleSystem *sys, FieldParticleEmitter *emitter, FieldParticleNode *node) {
    FieldParticlePoint pt;
    FieldParticlePoint origin;

    if (node->life != 0) {
        if (!FieldParticle_GetPathAPoint(sys, &pt, emitter->tmpl->flags_04.bits.pathIdx, node->unk_3E)) {
            FieldParticle_FreeNode(sys, emitter, node);
            return;
        }
        pt.y -= 0xD0;
        if (emitter->flags_16.bits.mode == 0) {
            node->posX = pt.x << 12;
            node->posY = pt.y << 12;
        } else {
            FieldParticle_GetPathAPoint(sys, &origin, emitter->tmpl->flags_04.bits.pathIdx, 0);
            origin.y -= 0xD0;
            pt.x -= origin.x;
            pt.y -= origin.y;
            pt.x += emitter->x;
            pt.y += emitter->y;
            node->posX = pt.x << 12;
            node->posY = pt.y << 12;
        }
        node->life--;
        node->unk_3E++;
        func_ov000_021d31cc(sys, emitter, node);
    } else {
        FieldParticle_FreeNode(sys, emitter, node);
    }
}

void FieldParticle_UpdateEmitterSpawn(FieldParticleSystem *sys, FieldParticleEmitter *emitter, FieldParticleNode *parentNode) {
    FieldParticleTemplate *tmpl = emitter->tmpl;
    s32 count;
    s32 i;
    FieldParticleNode *node;

    switch (tmpl->flags_00.bits.emitMode) {
    case 2:
    case 3:
        if (emitter->unk_12 != 0) {
            return;
        }
        emitter->unk_12++;
        node = FieldParticle_AllocNode(emitter);
        if (node != NULL) {
            FieldParticle_InitNodePos(sys, emitter, node, parentNode);
        }
        return;
    }
    if (tmpl->maxNodes != 0 && emitter->unk_14 >= tmpl->maxNodes) {
        return;
    }
    if (tmpl->spawnInterval != 0 && HW_DivMod(emitter->unk_10, tmpl->spawnInterval) != 0) {
        return;
    }
    count = tmpl->spawnPerTick;
    if (count + sys->activeNodeCount >= sys->maxNodeCount) {
        count = sys->maxNodeCount - sys->activeNodeCount;
    }
    if (count > 0) {
        for (i = 0; i < count; i++) {
            node = FieldParticle_AllocNode(emitter);
            if (node == NULL) {
                return;
            }
            emitter->unk_14++;
            switch (tmpl->flags_00.bits.emitMode) {
            case 0:
                FieldParticle_InitSpawnedNode(sys, emitter, node, parentNode);
                break;
            case 1:
                FieldParticle_InitSimpleNode(sys, emitter, node, parentNode);
                break;
            case 2:
            case 3:
                break;
            }
            if (tmpl->maxNodes != 0 && emitter->unk_14 >= tmpl->maxNodes) {
                return;
            }
        }
    }
}

void FieldParticle_InitSpawnedNode(FieldParticleSystem *sys, FieldParticleEmitter *emitter, FieldParticleNode *node, FieldParticleNode *parentNode) {
    FieldParticleTemplate *tmpl = emitter->tmpl;
    u16 angle;
    u16 spread;
    s32 accX;
    s32 accY;
    s32 accRandX;
    s32 accRandY;
    s32 jerkX;
    s32 jerkY;
    s32 jerkRandX;
    s32 jerkRandY;
    s32 speedBase;
    s32 speedRand;
    s32 pathCount;
    s32 randAngle;
    s16 sinVal;
    s16 cosVal;
    s32 originX;
    s32 originY;
    s32 radiusX;
    s32 radiusY;
    FieldParticlePoint pt;
    FieldParticlePoint origin;
    s32 vec[3];

    node->life = func_ov000_021d7fd4(&tmpl->lifeBase);
    node->unk_3E = 0;
    node->unk_40 = 0;

    if (tmpl->flags_04.bits.usePath) {
        pathCount = FieldParticle_GetPathAPointCount(sys, tmpl->flags_04.bits.pathIdx);
        if (pathCount == 0) {
            originX = 0;
            originY = 0;
        } else {
            if (!FieldParticle_GetPathAPoint(sys, &pt, emitter->tmpl->flags_04.bits.pathIdx, HW_DivMod(sys->frameCounter, pathCount))) {
                FieldParticle_FreeNode(sys, emitter, node);
                return;
            }
            pt.y -= 0xD0;
            if (emitter->flags_16.bits.mode == 0) {
                originX = pt.x << 12;
                originY = pt.y << 12;
            } else {
                FieldParticle_GetPathAPoint(sys, &origin, emitter->tmpl->flags_04.bits.pathIdx, 0);
                origin.y -= 0xD0;
                pt.x -= origin.x;
                pt.y -= origin.y;
                pt.x += emitter->x;
                pt.y += emitter->y;
                originX = pt.x << 12;
                originY = pt.y << 12;
            }
        }
        radiusX = 0;
        radiusY = 0;
    } else {
        if (emitter->flags_16.bits.mode != 0) {
            originX = emitter->x << 12;
            originY = emitter->y << 12;
        } else {
            originX = tmpl->posX;
            originY = tmpl->posY;
        }
        radiusX = tmpl->radiusX;
        radiusY = tmpl->radiusY;
    }

    accX = tmpl->accX;
    accY = tmpl->accY;
    accRandX = tmpl->accRandX;
    accRandY = tmpl->accRandY;
    jerkX = tmpl->jerkX;
    jerkY = tmpl->jerkY;
    jerkRandX = tmpl->jerkRandX;
    jerkRandY = tmpl->jerkRandY;

    if (tmpl->angleLerpDur == 0) {
        angle = tmpl->angleStart;
        spread = tmpl->angleSpreadStart;
    } else {
        angle = (u16)func_ov000_021d80ac(tmpl->angleStart, tmpl->angleEnd, sys->frameCounter, tmpl->angleLerpDur);
        spread = (u16)func_ov000_021d80ac(tmpl->angleSpreadStart, tmpl->angleSpreadEnd, sys->frameCounter, tmpl->angleLerpDur);
    }

    speedBase = tmpl->speedBase;
    speedRand = tmpl->speedRand;

    node->accX = accX + func_ov000_021d8138(accRandX);
    node->accY = accY + func_ov000_021d8138(accRandY);
    node->jerkX = jerkX + func_ov000_021d8138(jerkRandX);
    node->jerkY = jerkY + func_ov000_021d8138(jerkRandY);

    switch (tmpl->flags_04.bits.posMode) {
    case 0:
        node->relativePos = 0;
        break;
    case 1:
        if (parentNode == NULL) {
            node->relativePos = 0;
        } else {
            s32 px = parentNode->posX;
            s32 py = parentNode->posY;
            node->relativePos = 1;
            originX += px;
            originY += py;
        }
        break;
    }

    switch (tmpl->flags_04.bits.spawnShape) {
    case 0:
        randAngle = func_ov000_021d8110();
        sinVal = Math_Sin256((u16)randAngle);
        cosVal = Math_Cos256((u16)randAngle);
        switch (tmpl->flags_04.bits.spreadMode) {
        case 0: {
            s64 rx = radiusX * func_ov000_021d8164(0x1000);
            s64 ry = radiusY * func_ov000_021d8164(0x1000);
            node->posX = originX + (((rx >> 12) * sinVal) >> 8);
            node->posY = originY + (((ry >> 12) * cosVal) >> 8);
            break;
        }
        case 1:
            node->posX = originX + ((s64)(radiusX * sinVal) >> 8);
            node->posY = originY + ((s64)(radiusY * cosVal) >> 8);
            break;
        }
        break;
    case 1:
        switch (tmpl->flags_04.bits.spreadMode) {
        case 0: {
            s32 rx = radiusX * func_ov000_021d8164(0x1000);
            s32 ry = radiusY * func_ov000_021d8164(0x1000);
            node->posX = originX + ((s64)rx >> 12);
            node->posY = originY + ((s64)ry >> 12);
            break;
        }
        case 1:
            node->posX = originX + radiusX;
            node->posY = originY + radiusY;
            break;
        }
        break;
    }

    switch (tmpl->flags_04.bits.velMode) {
    case 0: {
        s16 s = Math_Sin256((u16)(angle + func_ov000_021d8138(spread)));
        s16 c = Math_Cos256((u16)(angle + func_ov000_021d8138(spread)));
        s64 sx = speedRand * func_ov000_021d8164(0x1000);
        s64 sy = speedRand * func_ov000_021d8164(0x1000);
        node->velX = (((sx >> 12) + speedBase) * s) >> 8;
        node->velY = (((sy >> 12) + speedBase) * c) >> 8;
        break;
    }
    case 1:
        vec[0] = node->posX - originX;
        vec[1] = node->posY - originY;
        vec[2] = 0;
        if ((float)vec[0] == 0.0f && (float)vec[1] == 0.0f) {
            node->velX = 0;
            node->velY = 0;
        } else {
            s32 sx;
            s32 sy;
            func_ov000_021d803c(vec);
            sx = speedRand * func_ov000_021d8164(0x1000);
            sy = speedRand * func_ov000_021d8164(0x1000);
            node->velX = speedBase + ((((s64)sx >> 12) * vec[0]) >> 12);
            node->velY = speedBase + ((((s64)sy >> 12) * vec[1]) >> 12);
        }
        break;
    }

    node->mass = tmpl->mass;
    node->gravity = tmpl->gravity;
    node->drag = tmpl->drag;
    if (node->mass == 0) {
        node->mass = 1;
    }
}

void FieldParticle_InitSimpleNode(FieldParticleSystem *sys, FieldParticleEmitter *emitter, FieldParticleNode *node, FieldParticleNode *parentNode) {
    node->life = func_ov000_021d7fd4(&emitter->tmpl->lifeBase);
    node->unk_3E = 0;
    node->unk_40 = 0;
}

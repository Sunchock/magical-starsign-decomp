/* Reverse emission order for mwccarm 1.2/sp4 */

#include "arm9_common.h"
#include "field_core.h"
#include "field_map.h"
#include "types.h"

typedef struct FieldPathRunner {
    /* 0x00 */ u16 pointCount;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u16 pointIdx;
    /* 0x06 */ u16 pathIdx;
    /* 0x08 */ union {
        u16 raw;
        struct {
            u16 bits0_2 : 3;
            u16 mode : 2;
            u16 rest : 11;
        } bits;
    } flags_08;
} FieldPathRunner;

typedef struct FieldPathEntity {
    /* 0x00 */ s16 posX;
    /* 0x02 */ s16 posY;
    /* 0x04 */ u8 unk_04[0x0C];
    /* 0x10 */ s16 originX;
    /* 0x12 */ s16 originY;
    /* 0x14 */ u8 unk_14[0x24];
    /* 0x38 */ FieldPathRunner *path;
} FieldPathEntity;

FieldParticleEmitter *FieldParticle_AllocEmitter(void);
void FieldParticle_SpawnEmitter(s32 tmplIdx, u16 mode, const FieldParticlePoint *pos);
u16 FieldParticle_GetPathBPointCount(FieldParticleSystem *sys, s32 pathIdx);
BOOL FieldParticle_GetPathBPoint(FieldParticleSystem *sys, FieldParticlePoint *outPoint, s32 pathIdx, s32 pointIdx);
BOOL FieldParticle_UpdateEntityPathB(FieldPathEntity *entity);

BOOL FieldParticle_UpdateEntityPathB(FieldPathEntity *entity) {
    FieldParticlePoint pt;
    FieldParticlePoint startPt;

    if (entity->path->pointCount == 0) {
        entity->path->pointCount = FieldParticle_GetPathBPointCount(&g_FieldParticleSys, entity->path->pathIdx);
    }

    if (!FieldParticle_GetPathBPoint(&g_FieldParticleSys, &pt, entity->path->pathIdx, entity->path->pointIdx)) {
        return FALSE;
    }

    pt.y -= 0xD0;
    if (entity->path->flags_08.bits.mode == 0) {
        entity->posX = pt.x << 4;
        entity->posY = pt.y << 4;
    } else {
        FieldParticle_GetPathBPoint(&g_FieldParticleSys, &startPt, entity->path->pathIdx, 0);
        startPt.y -= 0xD0;
        pt.x -= startPt.x;
        pt.y -= startPt.y;
        pt.x += entity->originX + 8;
        pt.y += entity->originY + 0x10;
        entity->posX = pt.x << 4;
        entity->posY = pt.y << 4;
    }

    return TRUE;
}

BOOL FieldParticle_GetPathBPoint(FieldParticleSystem *sys, FieldParticlePoint *outPoint, s32 pathIdx, s32 pointIdx) {
    FieldParticlePoint *pts;

    outPoint->x = 0;
    outPoint->y = 0;

    if (pathIdx >= sys->pathBCount) {
        return FALSE;
    }

    if (pointIdx >= sys->pathBInfo[pathIdx].pointCount) {
        return FALSE;
    }

    pts = &sys->pathBPoints[pathIdx][pointIdx];
    outPoint->x = pts->x;
    outPoint->y = pts->y;
    return TRUE;
}

u16 FieldParticle_GetPathBPointCount(FieldParticleSystem *sys, s32 pathIdx) {
    if (pathIdx >= sys->pathBCount) {
        return 0;
    }
    return sys->pathBInfo[pathIdx].pointCount;
}

void FieldParticle_SpawnEmitter(s32 tmplIdx, u16 mode, const FieldParticlePoint *pos) {
    FieldParticleTemplate *tmpl = &g_FieldParticleSys.templates[tmplIdx];
    FieldParticleEmitter *emitter;

    if (!tmpl->flags_68.bits.active) {
        return;
    }

    emitter = FieldParticle_AllocEmitter();
    if (emitter == NULL) {
        return;
    }

    emitter->flags_16.bits.active = 1;
    emitter->flags_16.bits.bit1 = 1;
    emitter->flags_16.bits.bit2 = 0;
    emitter->tmpl = tmpl;
    emitter->tmplIdx = tmplIdx;
    emitter->head = NULL;
    emitter->flags_16.bits.mode = mode;
    emitter->unk_10 = 0;
    emitter->unk_12 = 0;
    emitter->unk_14 = 0;
    emitter->x = pos->x;
    emitter->y = pos->y;
}

FieldParticleEmitter *FieldParticle_AllocEmitter(void) {
    FieldParticleEmitter *emitter = g_FieldParticleEmitters;
    u16 i = 0;

    do {
        if (!emitter->flags_16.bits.active) {
            return emitter;
        }
        emitter++;
    } while (++i < 20);

    return NULL;
}

/* Reverse emission order for mwccarm 1.2/sp4 */
#pragma optimization_level 0
#pragma opt_common_subexpressions on
#pragma opt_propagation on
#pragma opt_lifetimes on

#include "types.h"
#include "gfx.h"
#include "field_core.h"
#include "field_map.h"

extern u8 data_ov000_02282b60[];
extern FieldOamSlot data_ov000_0222ff9c[];
extern u8 data_ov000_022d5760[];
extern FieldOamSlot data_ov000_02282bcc[];

FieldSpriteAnimFrame *FieldEffAnim_GetFrame(u16 animId, u16 frame);
void FieldEffOam_GetDimensions(const FieldCellOam *attr, u16 *outSize);
void func_ov000_021e55f8(s32 sortKey, u16 priority);
void func_ov000_021e5514(s32 scaleX, s32 scaleY, s32 rotation, s32 doubleSize, u16 count);
void func_ov000_021e55a4(s32 sortKey, u16 priority);
void func_ov000_021e5484(s32 scaleX, s32 scaleY, s32 rotation, s32 doubleSize, u16 count);

s32 FieldEff_DrawAffineOamCellSub(const FieldCellData *cell, u16 animId, u16 frame, s16 sortKey, u16 priority, s16 x, s16 y);

s32 FieldEff_DrawAffineOamCellMain(const FieldCellData *cell, u16 animId, u16 frame, s16 sortKey, u16 priority, s16 x, s16 y) {
    FieldSpriteAnimFrame *frameData;
    const FieldCellOam *entry;
    s32 objX;
    s32 objY;
    FieldOamSlot *oam;
    s32 rx;
    s32 ry;
    s32 scaledH;
    s32 rotY;
    s32 rotX;
    s32 isAffine;
    u16 size[2];
    u16 drawnCount;
    u16 i;
    s16 baseY;
    s16 baseX;
    s32 centerY;
    s32 centerX;
    s32 screenY;

    frameData = FieldEffAnim_GetFrame(animId, frame);
    if (frameData->scaleX != 0x100 || frameData->scaleY != 0x100 || frameData->rotation != 0) {
        isAffine = 1;
    } else {
        isAffine = 0;
    }

    entry = cell->entries;
    drawnCount = 0;
    i = 0;
    if (cell->count > 0) {
        s32 x32 = x;
        s32 y32 = y;
        u32 prioShift = priority << 10;
        do {
            if (*(u16 *)(data_ov000_02282b60 + 0x64) >= 0x80) {
                break;
            }
            oam = &data_ov000_0222ff9c[*(u16 *)(data_ov000_02282b60 + 0x64)];
            FieldEffOam_GetDimensions(entry, size);

            if (isAffine) {
                baseX = x32 - (size[0] >> 1);
                baseY = y32 - (size[1] >> 1);
            } else {
                baseX = x;
                baseY = y;
            }

            objX = (s8)entry->x;
            objY = (s8)entry->y;
            centerX = objX + (size[0] >> 1);
            rx = centerX;
            centerY = objY + (size[1] >> 1);
            ry = centerY;
            rx *= frameData->scaleX;
            ry *= frameData->scaleY;
            rx >>= 8;
            ry >>= 8;

            if (frameData->rotation != 0) {
                rotX = rx * Math_Cos256((u16)frameData->rotation) - ry * Math_Sin256((u16)frameData->rotation);
                rotY = rx * Math_Sin256((u16)frameData->rotation) + ry * Math_Cos256((u16)frameData->rotation);
                rx = rotX >> 8;
                ry = rotY >> 8;
            }

            objX -= centerX - rx;
            objY -= centerY - ry;
            objX += frameData->offsetX;
            objY += frameData->offsetY;

            scaledH = size[1];
            scaledH *= frameData->scaleY;
            screenY = objY + baseY;
            if (screenY + (scaledH >> 8) >= 0 && screenY < 0xC0) {
                oam->attr0 = (entry->attr0Hi << 8) | (screenY & 0xFF);
                oam->attr1 = (entry->attr1Hi << 9) | ((objX + baseX) & 0x1FF);
                oam->attr2 = (entry->tile + 0x200) | prioShift | ((entry->pal + 0xC) << 12);
                func_ov000_021e55f8(sortKey, priority);
                drawnCount++;
            }
            i++;
            entry++;
        } while (i < cell->count);
    }

    if (isAffine && drawnCount != 0) {
        func_ov000_021e5514(frameData->scaleX, frameData->scaleY, frameData->rotation, 1, drawnCount);
    }

    if (g_FieldOverlayFlagB.flags_32.bit1) {
        FieldEff_DrawAffineOamCellSub(cell, animId, frame, sortKey, priority, x, y + 0xD0);
    }

    return 0;
}

s32 FieldEff_DrawAffineOamCellSub(const FieldCellData *cell, u16 animId, u16 frame, s16 sortKey, u16 priority, s16 x, s16 y) {
    FieldSpriteAnimFrame *frameData;
    const FieldCellOam *entry;
    s32 objX;
    s32 objY;
    FieldOamSlot *oam;
    s32 rx;
    s32 ry;
    s32 scaledH;
    s32 rotY;
    s32 rotX;
    s32 isAffine;
    u16 size[2];
    u16 drawnCount;
    u16 i;
    s16 baseY;
    s16 baseX;
    s32 centerY;
    s32 centerX;
    s32 screenY;

    frameData = FieldEffAnim_GetFrame(animId, frame);
    if (frameData->scaleX != 0x100 || frameData->scaleY != 0x100 || frameData->rotation != 0) {
        isAffine = 1;
    } else {
        isAffine = 0;
    }

    entry = cell->entries;
    drawnCount = 0;
    i = 0;
    if (cell->count > 0) {
        s32 x32 = x;
        s32 y32 = y;
        u32 prioShift = priority << 10;
        do {
            if (*(u16 *)(data_ov000_022d5760 + 0x94) >= 0x80) {
                break;
            }
            oam = &data_ov000_02282bcc[*(u16 *)(data_ov000_022d5760 + 0x94)];
            FieldEffOam_GetDimensions(entry, size);

            if (isAffine) {
                baseX = x32 - (size[0] >> 1);
                baseY = y32 - (size[1] >> 1);
            } else {
                baseX = x;
                baseY = y;
            }

            objX = (s8)entry->x;
            objY = (s8)entry->y;
            centerX = objX + (size[0] >> 1);
            rx = centerX;
            centerY = objY + (size[1] >> 1);
            ry = centerY;
            rx *= frameData->scaleX;
            ry *= frameData->scaleY;
            rx >>= 8;
            ry >>= 8;

            if (frameData->rotation != 0) {
                rotX = rx * Math_Cos256((u16)frameData->rotation) - ry * Math_Sin256((u16)frameData->rotation);
                rotY = rx * Math_Sin256((u16)frameData->rotation) + ry * Math_Cos256((u16)frameData->rotation);
                rx = rotX >> 8;
                ry = rotY >> 8;
            }

            objX -= centerX - rx;
            objY -= centerY - ry;
            objX += frameData->offsetX;
            objY += frameData->offsetY;

            scaledH = size[1];
            scaledH *= frameData->scaleY;
            screenY = objY + baseY;
            if (screenY + (scaledH >> 8) >= 0 && screenY < 0xC0 && (y <= 0xC0 || (screenY & 0xFF) <= 0xA0)) {
                oam->attr0 = (entry->attr0Hi << 8) | (screenY & 0xFF);
                oam->attr1 = (entry->attr1Hi << 9) | ((objX + baseX) & 0x1FF);
                oam->attr2 = (entry->tile + 0x200) | prioShift | ((entry->pal + 0xC) << 12);
                func_ov000_021e55a4(sortKey, priority);
                drawnCount++;
            }
            i++;
            entry++;
        } while (i < cell->count);
    }

    if (isAffine && drawnCount != 0) {
        func_ov000_021e5484(frameData->scaleX, frameData->scaleY, frameData->rotation, 1, drawnCount);
    }

    return 0;
}

/* Reverse emission order for mwccarm 1.2/sp4 */
#pragma optimization_level 0
#pragma opt_common_subs on
#pragma opt_loop_invariants on

#include "types.h"
#include "gfx.h"
#include "field_core.h"
#include "field_map.h"

extern u8 data_ov000_02282b60[];
extern FieldOamSlot data_ov000_0222ff9c[];
extern u8 data_ov000_022d5760[];
extern FieldOamSlot data_ov000_02282bcc[];

FieldCellData *FieldEffAnim_GetFrameCell(u16 animId, u16 frame, u16 unk2);
FieldSpriteAnimFrame *FieldEffAnim_GetFrame(u16 animId, u16 frame);
void FieldEffOam_GetDimensions(const FieldCellOam *oam, FieldOamSize *sizeOut);
void func_ov000_021e55f8(s16 unk0, u16 unk1);
void func_ov000_021e5514(s32 scaleX, s32 scaleY, s32 rot, s32 unk3, u16 count);
void func_ov000_021e55a4(s16 unk0, u16 unk1);
void func_ov000_021e5484(s32 scaleX, s32 scaleY, s32 rot, s32 unk3, u16 count);

s32 FieldEff_DrawAffineOamAnimSub(u16 animId, u16 frame, s16 unk2, u16 unk3, s16 x, s16 y, u16 unk6);

s32 FieldEff_DrawAffineOamAnimMain(u16 animId, u16 frame, s16 unk2, u16 unk3, s16 x, s16 y, u16 unk6) {
    FieldCellData *cell;
    FieldSpriteAnimFrame *animFrame;
    FieldCellOam *oam;
    u16 drawnCount;
    u16 i;

    cell = FieldEffAnim_GetFrameCell(animId, frame, unk6);
    if (!cell) {
        return 1;
    }

    animFrame = FieldEffAnim_GetFrame(animId, frame);
    oam = cell->entries;
    drawnCount = 0;
    i = 0;

    if (cell->count > 0) {
        s32 x32 = x;
        s32 y32 = y;
        u32 palBits = unk3 << 10;

        do {
            FieldOamSlot *dst;
            FieldOamSize size;
            s16 baseX;
            s16 baseY;
            s32 oamX;
            s32 oamY;
            s32 cx;
            s32 cy;
            s32 sx;
            s32 sy;
            s32 scaledH;
            s32 screenY;

            if (*(u16 *)(data_ov000_02282b60 + 0x64) >= 0x80) {
                break;
            }
            dst = &data_ov000_0222ff9c[*(u16 *)(data_ov000_02282b60 + 0x64)];
            FieldEffOam_GetDimensions(oam, &size);

            baseX = x32 - (size.w >> 1);
            baseY = y32 - (size.h >> 1);

            oamX = (s8)oam->x;
            oamY = (s8)oam->y;

            cx = oamX + (size.w >> 1);
            cy = oamY + (size.h >> 1);

            sx = cx * animFrame->scaleX;
            sy = cy * animFrame->scaleY;
            sx >>= 8;
            sy >>= 8;

            if (animFrame->rotation != 0) {
                s32 rx = sx * Math_Cos256((u16)animFrame->rotation) - sy * Math_Sin256((u16)animFrame->rotation);
                s32 ry = sx * Math_Sin256((u16)animFrame->rotation) + sy * Math_Cos256((u16)animFrame->rotation);
                sx = rx >> 8;
                sy = ry >> 8;
            }

            oamX -= cx - sx;
            oamY -= cy - sy;
            oamX += animFrame->offsetX;
            oamY += animFrame->offsetY;

            scaledH = size.h * animFrame->scaleY;
            screenY = oamY + baseY;
            if ((scaledH >> 8) + screenY >= 0 && screenY < 0xC0) {
                dst->attr0 = ((u16)oam->attr0Hi << 8) | (screenY & 0xFF);
                dst->attr1 = ((u16)oam->attr1Hi << 9) | ((oamX + baseX) & 0x1FF);
                dst->attr2 = ((oam->tile + 0x200) | palBits) | ((oam->pal + 0xC) << 12);
                func_ov000_021e55f8(unk2, unk3);
                drawnCount++;
            }
            i++;
            oam++;
        } while (i < cell->count);
    }

    if (drawnCount != 0) {
        func_ov000_021e5514(animFrame->scaleX, animFrame->scaleY, animFrame->rotation, 1, drawnCount);
    }

    if (g_FieldOverlayFlagB.flags_32.bit1) {
        FieldEff_DrawAffineOamAnimSub(animId, frame, unk2, unk3, x, y + 0xD0, unk6);
    }

    return 0;
}

s32 FieldEff_DrawAffineOamAnimSub(u16 animId, u16 frame, s16 unk2, u16 unk3, s16 x, s16 y, u16 unk6) {
    FieldCellData *cell;
    FieldSpriteAnimFrame *animFrame;
    FieldCellOam *oam;
    u16 drawnCount;
    u16 i;

    cell = FieldEffAnim_GetFrameCell(animId, frame, unk6);
    if (!cell) {
        return 1;
    }

    animFrame = FieldEffAnim_GetFrame(animId, frame);
    oam = cell->entries;
    drawnCount = 0;
    i = 0;

    if (cell->count > 0) {
        s32 x32 = x;
        s32 y32 = y;
        u32 palBits = unk3 << 10;

        do {
            FieldOamSlot *dst;
            FieldOamSize size;
            s16 baseX;
            s16 baseY;
            s32 oamX;
            s32 oamY;
            s32 cx;
            s32 cy;
            s32 sx;
            s32 sy;
            s32 scaledH;
            s32 screenY;

            if (*(u16 *)(data_ov000_022d5760 + 0x94) >= 0x80) {
                break;
            }
            dst = &data_ov000_02282bcc[*(u16 *)(data_ov000_022d5760 + 0x94)];
            FieldEffOam_GetDimensions(oam, &size);

            baseX = x32 - (size.w >> 1);
            baseY = y32 - (size.h >> 1);

            oamX = (s8)oam->x;
            oamY = (s8)oam->y;

            cx = oamX + (size.w >> 1);
            cy = oamY + (size.h >> 1);

            sx = cx * animFrame->scaleX;
            sy = cy * animFrame->scaleY;
            sx >>= 8;
            sy >>= 8;

            if (animFrame->rotation != 0) {
                s32 rx = sx * Math_Cos256((u16)animFrame->rotation) - sy * Math_Sin256((u16)animFrame->rotation);
                s32 ry = sx * Math_Sin256((u16)animFrame->rotation) + sy * Math_Cos256((u16)animFrame->rotation);
                sx = rx >> 8;
                sy = ry >> 8;
            }

            oamX -= cx - sx;
            oamY -= cy - sy;
            oamX += animFrame->offsetX;
            oamY += animFrame->offsetY;

            scaledH = size.h * animFrame->scaleY;
            screenY = oamY + baseY;
            if ((scaledH >> 8) + screenY >= 0 && screenY < 0xC0 && (y <= 0xC0 || (screenY & 0xFF) <= 0xA0)) {
                dst->attr0 = ((u16)oam->attr0Hi << 8) | (screenY & 0xFF);
                dst->attr1 = ((u16)oam->attr1Hi << 9) | ((oamX + baseX) & 0x1FF);
                dst->attr2 = ((oam->tile + 0x200) | palBits) | ((oam->pal + 0xC) << 12);
                func_ov000_021e55a4(unk2, unk3);
                drawnCount++;
            }
            i++;
            oam++;
        } while (i < cell->count);
    }

    if (drawnCount != 0) {
        func_ov000_021e5484(animFrame->scaleX, animFrame->scaleY, animFrame->rotation, 1, drawnCount);
    }

    return 0;
}

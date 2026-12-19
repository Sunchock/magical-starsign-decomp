/* Reverse emission order for mwccarm 1.2/sp4 */
#pragma optimization_level 0
#pragma opt_common_subs on
#pragma opt_loop_invariants on

#include "types.h"
#include "arm9_common.h"
#include "gfx.h"
#include "field_core.h"
#include "field_map.h"

extern u8 data_ov000_02282b60[];
extern FieldOamSlot data_ov000_0222ff9c[];
extern u8 data_ov000_022d5760[];
extern FieldOamSlot data_ov000_02282bcc[];

FieldCellData *FieldEffAnim_GetFrameCell(u16 animId, u16 frame, u16 loopMode);
FieldSpriteAnimFrame *FieldEffAnim_GetFrame(u16 animId, u16 frame);
void FieldEffOam_GetDimensions(const FieldCellOam *entry, FieldOamSize *size);
BOOL FieldEff_IsYOnScreen(s32 x, s32 y, s32 scaleX, s32 scaleY, u16 w, u16 h);
void func_ov000_021e55f8(s16 sortKey, u16 prio);
void func_ov000_021e5514(s32 scaleX, s32 scaleY, s32 rotation, s32 affineFlag, u16 count);
void func_ov000_021e55a4(s16 sortKey, u16 prio);
void func_ov000_021e5484(s32 scaleX, s32 scaleY, s32 rotation, s32 affineFlag, u16 count);

s32 FieldEff_DrawAffineOamClipSub(u16 animId, u16 frame, s16 sortKey, u16 prio, s16 x, s16 y, u16 loopMode, s32 unsignedX);

/* 0x021d5b48 */
s32 FieldEff_DrawAffineOamClipMain(u16 animId, u16 frame, s16 sortKey, u16 prio, s16 x, s16 y, u16 loopMode, s32 unsignedX)
{
    FieldCellData *cell;
    FieldSpriteAnimFrame *animFrame;
    FieldCellOam *entry;
    u16 drawn;
    u16 i;

    cell = FieldEffAnim_GetFrameCell(animId, frame, loopMode);
    if (!cell) {
        return 1;
    }

    animFrame = FieldEffAnim_GetFrame(animId, frame);
    entry = cell->entries;
    drawn = 0;
    i = 0;

    if (cell->count > 0) {
        s32 baseX = x;
        s32 baseY = y;
        s32 attr2Prio = prio << 10;

        do {
            s32 entryX;
            s32 entryY;
            s32 cx;
            s32 cy;
            s32 scaledX;
            s32 scaledY;
            FieldOamSlot *oamDst;
            FieldOamSize size;
            s16 drawX;
            s16 drawY;
            s32 outX;
            s32 rotX;
            s32 rotY;
            s32 outY;

            if (*(u16 *)(data_ov000_02282b60 + 0x64) >= 0x80) {
                break;
            }
            oamDst = &data_ov000_0222ff9c[*(u16 *)(data_ov000_02282b60 + 0x64)];
            FieldEffOam_GetDimensions(entry, &size);

            drawX = baseX - (size.w >> 1);
            drawY = baseY - (size.h >> 1);

            if (unsignedX != 0) {
                entryX = (u8)entry->x;
            } else {
                entryX = (s8)entry->x;
            }
            entryY = (s8)entry->y;

            cx = entryX + (size.w >> 1);
            scaledX = cx;
            cy = entryY + (size.h >> 1);
            scaledY = cy;
            scaledX *= animFrame->scaleX;
            scaledY *= animFrame->scaleY;
            scaledX >>= 8;
            scaledY >>= 8;

            if (animFrame->rotation != 0) {
                rotX = scaledX * Math_Cos256((u16)animFrame->rotation) - scaledY * Math_Sin256((u16)animFrame->rotation);
                rotY = scaledX * Math_Sin256((u16)animFrame->rotation) + scaledY * Math_Cos256((u16)animFrame->rotation);
                scaledX = rotX >> 8;
                scaledY = rotY >> 8;
            }

            entryX -= cx - scaledX;
            entryY -= cy - scaledY;
            entryX += animFrame->offsetX;
            entryY += animFrame->offsetY;

            outY = entryY + drawY;
            outX = entryX + drawX;

            if (FieldEff_IsYOnScreen((s16)outX, (s16)outY, animFrame->scaleX, animFrame->scaleY, size.w, size.h)) {
                oamDst->attr0 = (entry->attr0Hi << 8) | (outY & 0xff);
                oamDst->attr1 = (entry->attr1Hi << 9) | (outX & 0x1ff);
                oamDst->attr2 = (entry->tile + 0x200) | attr2Prio | ((entry->pal + 0xc) << 12);
                func_ov000_021e55f8(sortKey, prio);
                drawn++;
            }

            entry++;
            i++;
        } while (i < cell->count);
    }

    func_ov000_021e5514(animFrame->scaleX, animFrame->scaleY, animFrame->rotation, 1, drawn);

    if (g_FieldOverlayFlagB.flags_32.bit1 && (s16)(y + 0xd0) > -0x40 && (s16)(y + 0xd0) < 0x100) {
        FieldEff_DrawAffineOamClipSub(animId, frame, sortKey, prio, x, y + 0xd0, loopMode, unsignedX);
    }

    return 0;
}

/* 0x021d5808 */
s32 FieldEff_DrawAffineOamClipMainOnly(u16 animId, u16 frame, s16 sortKey, u16 prio, s16 x, s16 y, u16 loopMode)
{
    FieldCellData *cell;
    FieldSpriteAnimFrame *animFrame;
    FieldCellOam *entry;
    u16 drawn;
    u16 i;

    cell = FieldEffAnim_GetFrameCell(animId, frame, loopMode);
    if (!cell) {
        return 1;
    }

    animFrame = FieldEffAnim_GetFrame(animId, frame);
    entry = cell->entries;
    drawn = 0;
    i = 0;

    if (cell->count > 0) {
        s32 baseX = x;
        s32 baseY = y;
        s32 attr2Prio = prio << 10;

        do {
            s32 entryX;
            s32 entryY;
            s32 cx;
            s32 cy;
            s32 scaledX;
            s32 scaledY;
            FieldOamSlot *oamDst;
            FieldOamSize size;
            s16 drawX;
            s16 drawY;
            s32 outX;
            s32 rotX;
            s32 rotY;
            s32 outY;

            if (*(u16 *)(data_ov000_02282b60 + 0x64) >= 0x80) {
                break;
            }
            oamDst = &data_ov000_0222ff9c[*(u16 *)(data_ov000_02282b60 + 0x64)];
            FieldEffOam_GetDimensions(entry, &size);

            drawX = baseX - (size.w >> 1);
            drawY = baseY - (size.h >> 1);

            entryX = (s16)entry->x;
            entryY = (s8)entry->y;

            cx = entryX + (size.w >> 1);
            scaledX = cx;
            cy = entryY + (size.h >> 1);
            scaledY = cy;
            scaledX *= animFrame->scaleX;
            scaledY *= animFrame->scaleY;
            scaledX >>= 8;
            scaledY >>= 8;

            if (animFrame->rotation != 0) {
                rotX = scaledX * Math_Cos256((u16)animFrame->rotation) - scaledY * Math_Sin256((u16)animFrame->rotation);
                rotY = scaledX * Math_Sin256((u16)animFrame->rotation) + scaledY * Math_Cos256((u16)animFrame->rotation);
                scaledX = rotX >> 8;
                scaledY = rotY >> 8;
            }

            entryX -= cx - scaledX;
            entryY -= cy - scaledY;
            entryX += animFrame->offsetX;
            entryY += animFrame->offsetY;

            outY = entryY + drawY;
            outX = entryX + drawX;

            if (FieldEff_IsYOnScreen((s16)outX, (s16)outY, animFrame->scaleX, animFrame->scaleY, size.w, size.h)) {
                oamDst->attr0 = (entry->attr0Hi << 8) | (outY & 0xff);
                oamDst->attr1 = (entry->attr1Hi << 9) | (outX & 0x1ff);
                oamDst->attr2 = (entry->tile + 0x200) | attr2Prio | ((entry->pal + 0xc) << 12);
                func_ov000_021e55f8(sortKey, prio);
                drawn++;
            }

            entry++;
            i++;
        } while (i < cell->count);
    }

    func_ov000_021e5514(animFrame->scaleX, animFrame->scaleY, animFrame->rotation, 1, drawn);

    return 0;
}

/* 0x021d54a8 */
s32 FieldEff_DrawAffineOamClipSub(u16 animId, u16 frame, s16 sortKey, u16 prio, s16 x, s16 y, u16 loopMode, s32 unsignedX)
{
    FieldCellData *cell;
    FieldSpriteAnimFrame *animFrame;
    FieldCellOam *entry;
    u16 drawn;
    u16 i;

    cell = FieldEffAnim_GetFrameCell(animId, frame, loopMode);
    if (!cell) {
        return 1;
    }

    animFrame = FieldEffAnim_GetFrame(animId, frame);
    entry = cell->entries;
    drawn = 0;
    i = 0;

    if (cell->count > 0) {
        s32 baseX = x;
        s32 baseY = y;
        s32 attr2Prio = prio << 10;

        do {
            s32 entryX;
            s32 entryY;
            s32 cx;
            s32 cy;
            s32 scaledX;
            s32 scaledY;
            FieldOamSlot *oamDst;
            FieldOamSize size;
            s16 drawX;
            s16 drawY;
            s32 outX;
            s32 rotX;
            s32 rotY;
            s32 outY;

            if (*(u16 *)(data_ov000_022d5760 + 0x94) >= 0x80) {
                break;
            }
            oamDst = &data_ov000_02282bcc[*(u16 *)(data_ov000_022d5760 + 0x94)];
            FieldEffOam_GetDimensions(entry, &size);

            drawX = baseX - (size.w >> 1);
            drawY = baseY - (size.h >> 1);

            if (unsignedX != 0) {
                entryX = (u8)entry->x;
            } else {
                entryX = (s8)entry->x;
            }
            entryY = (s8)entry->y;

            cx = entryX + (size.w >> 1);
            scaledX = cx;
            cy = entryY + (size.h >> 1);
            scaledY = cy;
            scaledX *= animFrame->scaleX;
            scaledY *= animFrame->scaleY;
            scaledX >>= 8;
            scaledY >>= 8;

            if (animFrame->rotation != 0) {
                rotX = scaledX * Math_Cos256((u16)animFrame->rotation) - scaledY * Math_Sin256((u16)animFrame->rotation);
                rotY = scaledX * Math_Sin256((u16)animFrame->rotation) + scaledY * Math_Cos256((u16)animFrame->rotation);
                scaledX = rotX >> 8;
                scaledY = rotY >> 8;
            }

            entryX -= cx - scaledX;
            entryY -= cy - scaledY;
            entryX += animFrame->offsetX;
            entryY += animFrame->offsetY;

            outY = entryY + drawY;
            outX = entryX + drawX;

            if (FieldEff_IsYOnScreen((s16)outX, (s16)outY, animFrame->scaleX, animFrame->scaleY, size.w, size.h)) {
                oamDst->attr0 = (entry->attr0Hi << 8) | (outY & 0xff);
                oamDst->attr1 = (entry->attr1Hi << 9) | (outX & 0x1ff);
                oamDst->attr2 = (entry->tile + 0x200) | attr2Prio | ((entry->pal + 0xc) << 12);
                func_ov000_021e55a4(sortKey, prio);
                drawn++;
            }

            entry++;
            i++;
        } while (i < cell->count);
    }

    func_ov000_021e5484(animFrame->scaleX, animFrame->scaleY, animFrame->rotation, 1, drawn);

    return 0;
}

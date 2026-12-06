#include "types.h"

typedef struct MenuTextPos {
    s16 x;
    s16 y;
} MenuTextPos;

typedef struct GlyphRenderState {
    u8 unk_00[0x98];
    u16 unk_98;     /* +0x98 */
    u16 lineHeight; /* +0x9A */
    u8 unk_9C[0x0C];
    u16 flags;      /* +0xA8 */
} GlyphRenderState;

extern GlyphRenderState data_ov001_02209758;

extern u16 GlyphCtrl_GetArgCount(u16 opcode);
extern u16 MenuText_GetSubGlyphWidth(u16 ch);

/* Reverse emission order for mwccarm 1.2/sp4 */

u16 GlyphStr_CountChars(const u16 *start, const u16 *end) {
    u16 maxLen = (u16)(((u32)end - (u32)start) >> 1);
    u16 count = 0;
    u16 i = 0;

    if (maxLen != 0) {
        do {
            u16 ch = *start;
            if (ch == 0xFFFF) {
                break;
            }
            if (ch >= 0xFF00) {
                start += GlyphCtrl_GetArgCount(ch) + 1;
            }
            i++;
            count++;
            start++;
        } while (i < maxLen);
    }
    return count;
}

u16 GlyphStr_MeasureLineWidth(const u16 *start, const u16 *end) {
    u16 totalWidth = 0;
    u16 i = 0;
    u16 maxLen = (u16)(((u32)end - (u32)start) >> 1);

    if (maxLen != 0) {
        do {
            u16 ch = *start;
            if (ch == 0xFFFF) {
                break;
            }
            if (ch == 0xFF01) {
                break;
            }
            if (ch < 0xFF00) {
                totalWidth += MenuText_GetSubGlyphWidth(ch);
                start++;
            } else {
                start += GlyphCtrl_GetArgCount(ch) + 1;
            }
            i++;
        } while (i < maxLen);
    }
    return totalWidth;
}

s16 GlyphStr_FindNewlineIndex(u16 *start, const u16 *end) {
    u16 maxLen = (u16)(((u32)end - (u32)start) >> 1);
    u16 i = 0;

    if (maxLen != 0) {
        do {
            u16 ch = *start;
            if (ch == 0xFFFF) {
                return -1;
            }
            if (ch == 0xFF01) {
                return i;
            }
            if (ch >= 0xFF00) {
                *start += GlyphCtrl_GetArgCount(ch);
            }
            i++;
            start++;
        } while (i < maxLen);
    }
    return -1;
}

void GlyphStr_MeasureEndPos(u16 *start, const u16 *end, const MenuTextPos *startPos,
                         MenuTextPos *endPos) {
    s16 startX = startPos->x;
    u16 maxLen;
    u16 i;

    endPos->x = startX;
    endPos->y = startPos->y;
    maxLen = (u16)(((u32)end - (u32)start) >> 1);
    i = 0;
    if (maxLen == 0) {
        return;
    }
    do {
        u16 ch = *start;
        if (ch == 0xFFFF) {
            return;
        }
        if (ch == 0xFF01) {
            endPos->x = startX;
            endPos->y += data_ov001_02209758.lineHeight;
            start++;
        } else {
            if (ch >= 0xFF00) {
                *start += GlyphCtrl_GetArgCount(ch);
            }
            endPos->x += MenuText_GetSubGlyphWidth(*start);
            start++;
        }
        i++;
    } while (i < maxLen);
}

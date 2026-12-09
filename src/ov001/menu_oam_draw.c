#include "gfx.h"
#include "menu.h"

typedef struct MenuMainAnimResState {
    u8 unk_00[0x628];
    const void *unk_628;
    const void *unk_62C;
    const void *unk_630;
    const void *unk_634;
    const void *unk_638;
    const void *unk_63C;
} MenuMainAnimResState;

typedef struct MenuMainOamLayoutState {
    u8 unk_00[0x20];
    s16 slideOffset;        /* +0x20 */
    u16 unk_22;             /* +0x22 */
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 rest : 14;
    } flags24;              /* +0x24 */
} MenuMainOamLayoutState;

extern ScreenBuf data_ov001_021dc220;
extern MenuMainAnimResState data_ov001_02225158;
extern MenuMainOamLayoutState data_ov001_02233258;
extern const u8 data_ov001_021c57a0[];

extern void *Gx2d_AllocOam(void *gx, u16 count);
extern const void *func_020049e8(const void *resHandle);
extern const void *func_020049dc(const void *resHandle);
extern u32 AnimSeq6_SampleFrame(const void *bank, s32 seqIdx, s32 frame);
extern const void *func_02004d24(const void *a, u32 b);
extern void MenuAnim_EmitMainCellOam(const void *cell, s32 baseTile, s32 palOverride, s32 basePal,
                                u16 prio, s32 x, s32 y);
extern void Menu_DrawNumber(s32 val, u16 x, u16 y, u32 digits, u16 zeroPad, u16 zeroChar, u16 pal);
extern void Menu_DrawLabel16(const void *src, u16 x, u16 y);
extern void Menu_DrawIconSprite(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags);
extern u16 *Menu_GetMainBg1TilePtr(u16 tileX, u16 tileY);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_DrawPackSprite62C(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags) {
    const void *a = func_020049e8(data_ov001_02225158.unk_62C);
    const void *b = func_020049dc(data_ov001_02225158.unk_62C);
    u32 sampled = AnimSeq6_SampleFrame(b, spriteId, frame);
    const void *cell = func_02004d24(a, sampled);

    MenuAnim_EmitMainCellOam(cell, 0x200, -1, 0, flags, x, y);
}

void Menu_DrawPackSprite630(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags) {
    const void *a = func_020049e8(data_ov001_02225158.unk_630);
    const void *b = func_020049dc(data_ov001_02225158.unk_630);
    u32 sampled = AnimSeq6_SampleFrame(b, spriteId, frame);
    const void *cell = func_02004d24(a, sampled);

    MenuAnim_EmitMainCellOam(cell, 0x200, -1, 0, flags, x, y);
}

void Menu_DrawPackSprite634(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags) {
    const void *a = func_020049e8(data_ov001_02225158.unk_634);
    const void *b = func_020049dc(data_ov001_02225158.unk_634);
    u32 sampled = AnimSeq6_SampleFrame(b, spriteId, frame);
    const void *cell = func_02004d24(a, sampled);

    MenuAnim_EmitMainCellOam(cell, 0x200, -1, 0, flags, x, y);
}

void Menu_DrawPackSprite638(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags) {
    const void *a = func_020049e8(data_ov001_02225158.unk_638);
    const void *b = func_020049dc(data_ov001_02225158.unk_638);
    u32 sampled = AnimSeq6_SampleFrame(b, spriteId, frame);
    const void *cell = func_02004d24(a, sampled);

    MenuAnim_EmitMainCellOam(cell, 0x200, -1, 0, flags, x, y);
}

void Menu_DrawIconSpritePrio2(s32 spriteId, s32 x, s32 y) {
    const void *a = func_020049e8(data_ov001_02225158.unk_628);
    const void *b = func_020049dc(data_ov001_02225158.unk_628);
    u32 sampled = AnimSeq6_SampleFrame(b, spriteId, 0);
    const void *cell = func_02004d24(a, sampled);

    MenuAnim_EmitMainCellOam(cell, 0, -1, 0, 2, x, y);
}

void Menu_DrawPackSprite63CPalE(s32 spriteId, s32 frame, s32 x, s32 y, u16 flags) {
    const void *a = func_020049e8(data_ov001_02225158.unk_63C);
    const void *b = func_020049dc(data_ov001_02225158.unk_63C);
    u32 sampled = AnimSeq6_SampleFrame(b, spriteId, frame);
    const void *cell = func_02004d24(a, sampled);

    MenuAnim_EmitMainCellOam(cell, 0x200, -1, 0xE, flags, x, y);
}

void Menu_DrawPortraitOam(s16 x, s16 y, s32 idx, u16 flip) {
    u16 *oam = (u16 *)Gx2d_AllocOam(&data_ov001_021dc220, 1);
    u16 tile = (u16)((idx * 16 + 0x660) / 2);
    u16 pal = (u16)(idx + 9);

    if (data_ov001_02233258.flags24.bit0 != 0) {
        s32 ny = (s16)(y + (0xC0 - data_ov001_02233258.slideOffset));

        if (ny >= 0xC0) {
            ny = 0xC0;
        }
        y = (s16)ny;
    } else if (data_ov001_02233258.flags24.bit1 != 0) {
        y = (s16)(y - (data_ov001_02233258.slideOffset + 0xC0));
        if (y < -0x40) {
            return;
        }
    }

    oam[0] = (u16)(y & 0xFF);
    oam[1] = (u16)((x & 0x1FF) | (flip << 12) | 0x8000);
    oam[2] = (u16)(tile | (pal << 12));
}

void Menu_DrawMainBg1TileBlock4x4(s32 x, s32 y, s32 idx) {
    u16 row;
    u16 tile = (u16)((idx + 1) * 16);
    u16 pal = (u16)(idx + 8);

    for (row = 0; row < 4; row++) {
        u16 *dst = Menu_GetMainBg1TilePtr((u16)(s16)(x / 8), (u16)((s16)(y / 8) + row));
        u16 col;

        for (col = 0; col < 4; col++, tile++, dst++) {
            *dst = (u16)(tile | (pal << 12));
        }
    }
}

void Menu_DrawPageIndicator(s32 total, s32 index, u16 x, u16 y) {
    u16 curPage = (u16)(HW_Div(index, 6) + 1);
    u16 maxPage = (u16)HW_Div(total, 6);

    if (HW_DivMod(total, 6) > 0) {
        maxPage++;
    }
    if (maxPage < curPage) {
        maxPage = curPage;
    }

    Menu_DrawNumber(curPage, (u16)(x + 0x98), y + 0x68, 2, 1, 0xC0, 0);
    Menu_DrawLabel16(data_ov001_021c57a0, (u16)(x + 0xA8), y + 0x68);
    Menu_DrawNumber(maxPage, (u16)(x + 0xB0), y + 0x68, 2, 0, 0xC0, 0);

    if (maxPage == 1) {
        return;
    }
    if (curPage > 1) {
        Menu_DrawIconSprite(4, 0, (s16)(x + 0x6C), (s16)(y + 0x68), 0);
    }
    if (curPage < maxPage) {
        Menu_DrawIconSprite(6, 0, (s16)(x + 0xE8), (s16)(y + 0x68), 0);
    }
}

void Menu_DrawListPageIndicator(s32 total, s32 index, u16 x, u16 y, s32 fivePerPage) {
    s32 perPage = fivePerPage ? 5 : 4;
    u16 curPage = (u16)(HW_Div(index, perPage) + 1);
    u16 maxPage = (u16)HW_Div(total, perPage);

    if (HW_DivMod(total, perPage) > 0) {
        maxPage++;
    }
    if (maxPage < curPage) {
        maxPage = curPage;
    }

    Menu_DrawNumber(curPage, (u16)(x + 0x70), y + 0x80, 2, 1, 0xC0, 0);
    Menu_DrawLabel16(data_ov001_021c57a0, (u16)(x + 0x80), y + 0x80);
    Menu_DrawNumber(maxPage, (u16)(x + 0x88), y + 0x80, 2, 0, 0xC0, 0);

    if (maxPage == 1) {
        return;
    }
    if (curPage > 1) {
        Menu_DrawIconSprite(0x25, 0, (s16)(x + 0x58), (s16)(y + 0x80), 0);
    }
    if (curPage < maxPage) {
        Menu_DrawIconSprite(0x27, 0, (s16)(x + 0xA0), (s16)(y + 0x80), 0);
    }
}

#include "file.h"
#include "gfx.h"
#include "menu.h"

typedef struct MenuAnimChunk {
    u16 srcOffset;
    u16 tileCount;
} MenuAnimChunk;

typedef struct MenuAnimSprite {
    s16 unk_00;             /* +0x00 */
    s16 unk_02;             /* +0x02 */
    s16 unk_04;             /* +0x04 */
    s16 unk_06;             /* +0x06 */
    s16 unk_08;             /* +0x08 */
    s16 unk_0A;             /* +0x0A */
    const void *cellData;   /* +0x0C */
    u32 vramOffset;         /* +0x10 */
    MenuAnimChunk *chunks;  /* +0x14 */
    u8 unk_18[2];           /* +0x18 */
    u16 unk_1A;             /* +0x1A */
    u16 unk_1C;             /* +0x1C */
    u16 resSlot;            /* +0x1E */
    u16 animId;             /* +0x20 */
    u16 unk_22;             /* +0x22 */
    s16 animSeqIdx;         /* +0x24 */
    s16 prevFrame;          /* +0x26 */
    s16 animSpeed;          /* +0x28 */
    u16 chunkCount;         /* +0x2A */
    u16 animTimer;          /* +0x2C */
    u16 tileBase;           /* +0x2E */
    u16 unk_30;             /* +0x30 */
    u16 unk_32;             /* +0x32 */
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bank : 2;
        u32 bit4 : 1;
        u32 rest : 27;
    } flags34;              /* +0x34 */
} MenuAnimSprite;

typedef struct MenuCellOamPart {
    s8 dy;
    s8 dx;
    union {
        u16 raw;
        struct {
            u16 tile : 10;
            u16 flip : 2;
            u16 size : 2;
            u16 shape : 2;
        } bits;
    } attr;
    union {
        u16 raw;
        struct {
            u16 pal : 4;
            u16 rest : 12;
        } bits;
    } palAttr;
} MenuCellOamPart;

typedef struct MenuAnimLaunchCtx {
    u8 unk_00[0x14];
    u32 frameCounter;       /* +0x14 */
} MenuAnimLaunchCtx;

typedef struct MenuAnimBssBlock {
    u8 unk_00[0x5E704];
    void *resA[6];          /* +0x5E704 */
    void *resB[6];          /* +0x5E71C */
} MenuAnimBssBlock;

typedef struct MenuAnimMainOamTail {
    u8 unk_00[0xD8];
    u16 unk_D8;             /* +0xD8 */
    u16 unk_DA;             /* +0xDA */
} MenuAnimMainOamTail;

typedef struct MenuAnimSubOamTail {
    u8 unk_00[0xF4];
    u16 unk_F4;             /* +0xF4 */
    u16 unk_F6;             /* +0xF6 */
} MenuAnimSubOamTail;

typedef struct MenuAnimUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00 : 11;
        u32 bit11  : 1;
        u32 rest   : 20;
    } flags_A24;            /* +0xA24 */
} MenuAnimUiFlags;

typedef struct MenuAnimNavState {
    u8 unk_00[0xDA];
    u16 unk_DA;             /* +0xDA */
} MenuAnimNavState;

typedef struct MenuAnimResBanks {
    u8 unk_00[0x63C];
    const void *unk_63C;    /* +0x63C */
} MenuAnimResBanks;

typedef struct MenuAnimSubRes {
    u8 unk_00[0x754];
    void *unk_754;          /* +0x754 */
} MenuAnimSubRes;

typedef struct MenuAnimLayoutState {
    u8 unk_00[0x20];
    s16 slideOffset;        /* +0x20 */
    u16 unk_22;
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 rest : 14;
    } flags24;              /* +0x24 */
} MenuAnimLayoutState;

typedef struct MenuAnimPackHolder {
    u8 unk_00[0x2B4];
    const u32 *pack_2B4;    /* +0x2B4 */
} MenuAnimPackHolder;

extern MenuAnimLaunchCtx data_0218e0c8;

extern u16 data_ov001_021d314c;
extern u16 data_ov001_021d3150;
extern u32 data_ov001_021d3154;
extern MenuAnimBssBlock data_ov001_021d3158;
extern ScreenBuf data_ov001_021dc220;
extern u32 data_ov001_021e0220[];
extern MenuAnimMainOamTail data_ov001_021e0c58;
extern ScreenBuf data_ov001_021e0d3c;
extern u32 data_ov001_021e4d3c[];
extern MenuAnimSubOamTail data_ov001_021e5758;
extern MenuAnimUiFlags data_ov001_021ed158;
extern MenuAnimNavState data_ov001_021eda58;
extern MenuAnimResBanks data_ov001_02225158;
extern MenuAnimSubRes data_ov001_02232158;
extern MenuAnimLayoutState data_ov001_02233258;
extern MenuAnimPackHolder data_ov001_02242158;

extern void *Gx2d_AllocOam(void *gx, u16 count);
extern u16 Oam_GetAttrBitSize(s32 shape, s32 size);
extern void *func_020049dc(void *resHandle);
extern void *func_020049e8(void *resHandle);
extern u16 AnimSeq2_GetDuration(const void *seq);
extern void *AnimSeq2_GetEntry(void *bank, u16 idx);
extern void *func_02004cec(void *bank, u16 idx);

extern MenuAnimSprite *MenuGfxSprite_GetPtr(s32 idx);
extern MenuAnimSprite *MenuPartySprite_GetPtr(s32 idx);
extern u32 MenuSprite_FindThresholdIndex(MenuAnimSprite *spr, s32 animSeqIdx);
extern BOOL MenuOam_IsCellOnScreen(const MenuCellOamPart *part, s32 x, s32 y);

void MenuAnim_LoadBankEntry(s16 idx);
void MenuAnim_ResetOamCounters(void);
void MenuAnim_HideUnusedMainOam(void);
void MenuAnim_HideUnusedSubOam(void);
void MenuAnim_UpdatePartySprites(void);
void MenuAnim_UpdateMainGfxSprites(void);
void MenuAnim_UpdateSubGfxSprites(void);
void MenuAnim_UpdateGfxSprites(void);
void MenuAnim_DrawPartySprite(MenuAnimSprite *spr);
void MenuAnim_DrawGfxSprite(MenuAnimSprite *spr);
s32 MenuAnim_SampleSeqFrame(void *seqBank, MenuAnimSprite *spr);
void MenuAnim_EmitDynamicCellOam(const void *cellData, u16 tileBase, u16 prioFlags, u16 pal, u16 unk30,
                         s32 x, s32 y);
void MenuAnim_EmitCellOam(const void *cellData, u16 tileBase, u16 prioFlags, u16 pal, u16 unk30,
                         s32 x, s32 y);
void MenuAnim_BuildSpriteChunks(const void *cellData, MenuAnimSprite *spr);
void MenuAnim_StepTimer(MenuAnimSprite *spr);
void MenuAnim_StepPosition(MenuAnimSprite *spr);

/* Reverse emission order for mwccarm 1.2/sp4 */

void MenuAnim_LoadBankEntry(s16 idx) {
    data_ov001_02225158.unk_63C =
        Pack_GetEntryPtr(data_ov001_02242158.pack_2B4, (u16)(idx + 6));
}

void MenuAnim_ResetOamCounters(void) {
    data_ov001_021e0c58.unk_D8 = 0;
    data_ov001_021e0c58.unk_DA = 0;
    data_ov001_021e5758.unk_F4 = 0;
    data_ov001_021e5758.unk_F6 = 0;
}

void MenuAnim_HideUnusedMainOam(void) {
    u16 i = data_ov001_021e0c58.unk_D8;
    u32 *oam = &data_ov001_021e0220[data_ov001_021e0c58.unk_D8 * 2];

    if (i < 0x80) {
        do {
            i++;
            *oam = 0x200;
            oam += 2;
        } while (i < 0x80);
    }
}

void MenuAnim_HideUnusedSubOam(void) {
    u16 i = data_ov001_021e5758.unk_F4;
    u32 *oam = &data_ov001_021e4d3c[data_ov001_021e5758.unk_F4 * 2];

    if (i < 0x80) {
        do {
            i++;
            *oam = 0x200;
            oam += 2;
        } while (i < 0x80);
    }
}

void MenuAnim_UpdatePartySprites(void) {
    u16 i = 0;

    do {
        MenuAnimSprite *spr = MenuPartySprite_GetPtr(i);
        if (spr->flags34.bit0 != 0 && spr->flags34.bit1 != 0) {
            MenuAnim_StepPosition(spr);
            MenuAnim_DrawPartySprite(spr);
            spr->unk_30 = 1;
        }
        i++;
    } while (i < 6);
}

void MenuAnim_UpdateMainGfxSprites(void) {
    data_ov001_021d3154 = 0;
    MenuAnim_UpdateGfxSprites();
}

void MenuAnim_UpdateSubGfxSprites(void) {
    data_ov001_021d3154 = 1;
    MenuAnim_UpdateGfxSprites();
}

void MenuAnim_UpdateGfxSprites(void) {
    u16 i = 0;

    do {
        MenuAnimSprite *spr = MenuGfxSprite_GetPtr(i);
        if (spr->flags34.bit0 != 0 && spr->flags34.bit1 != 0) {
            MenuAnim_DrawGfxSprite(spr);
        }
        i++;
    } while (i < 7);
}

void MenuAnim_DrawPartySprite(MenuAnimSprite *spr) {
    s32 x = spr->unk_00 >> 4;
    s32 y = spr->unk_02 >> 4;
    void *cellBank;
    void *seqBank;
    void *res;
    u16 pal;

    if (data_ov001_02233258.flags24.bit0 != 0) {
        y = (s16)(y + (0xC0 - data_ov001_02233258.slideOffset));
    } else if (data_ov001_02233258.flags24.bit1 != 0) {
        y = (s16)(y - (data_ov001_02233258.slideOffset + 0xC0));
    }

    do {
        spr->flags34.bank = MenuSprite_FindThresholdIndex(spr, spr->animSeqIdx);
        if (spr->flags34.bank == 0) {
            res = data_ov001_021d3158.resA[spr->resSlot];
        } else {
            res = data_ov001_021d3158.resB[spr->resSlot];
        }
        cellBank = func_020049e8(res);
        seqBank = func_020049dc(res);
    } while (MenuAnim_SampleSeqFrame(seqBank, spr) == -1);

    if (spr->prevFrame != data_ov001_021d3150) {
        spr->prevFrame = data_ov001_021d3150;
        spr->cellData = func_02004cec(cellBank, data_ov001_021d3150);
        MenuAnim_BuildSpriteChunks(spr->cellData, spr);
    }

    if (data_ov001_021ed158.flags_A24.bit11 != 0 &&
        spr->unk_1A == data_ov001_021eda58.unk_DA) {
        pal = 2;
    } else {
        pal = spr->unk_22;
    }

    MenuAnim_EmitDynamicCellOam(spr->cellData, spr->tileBase, (u16)spr->flags34.bit4, pal,
                        spr->unk_30, x, y);
    MenuAnim_StepTimer(spr);
}

void MenuAnim_DrawGfxSprite(MenuAnimSprite *spr) {
    s32 x = spr->unk_00 >> 4;
    s32 y = spr->unk_02 >> 4;
    void *res;
    void *cellBank;
    void *seqBank;

    if (data_ov001_02233258.flags24.bit0 != 0) {
        y = (s16)(y + (0xC0 - data_ov001_02233258.slideOffset));
    } else if (data_ov001_02233258.flags24.bit1 != 0) {
        y = (s16)(y - (data_ov001_02233258.slideOffset + 0xC0));
    }

    spr->flags34.bank = 0;
    res = data_ov001_02232158.unk_754;
    cellBank = func_020049e8(res);
    seqBank = func_020049dc(res);
    MenuAnim_SampleSeqFrame(seqBank, spr);

    if (spr->prevFrame != data_ov001_021d3150) {
        spr->prevFrame = data_ov001_021d3150;
        spr->cellData = func_02004cec(cellBank, data_ov001_021d3150);
    }

    MenuAnim_EmitCellOam(spr->cellData, spr->tileBase, (u16)spr->flags34.bit4, spr->unk_22,
                        spr->unk_30, x, y);
    MenuAnim_StepTimer(spr);
}

s32 MenuAnim_SampleSeqFrame(void *seqBank, MenuAnimSprite *spr) {
    s16 animIdx = spr->animSeqIdx;
    u8 *seq = (u8 *)AnimSeq2_GetEntry(seqBank, (u16)animIdx);
    u16 duration = AnimSeq2_GetDuration(seq);
    u8 *frame;
    u16 sum;

    data_ov001_021d314c = duration;
    if (spr->animTimer >= duration) {
        spr->animTimer = 0;
    }
    if (*(u16 *)seq == 0) {
        data_ov001_021d3150 = 0;
        return 0;
    }

    frame = seq + 2;
    sum = 0;
    while (1) {
        sum += frame[1];
        if (sum >= spr->animTimer) {
            break;
        }
        frame += 2;
    }
    data_ov001_021d3150 = *frame;
    return animIdx;
}

void MenuAnim_EmitDynamicCellOam(const void *cellData, u16 tileBase, u16 prioFlags, u16 pal, u16 unk30,
                         s32 x, s32 y) {
    u16 count = *(const u16 *)cellData;
    const MenuCellOamPart *part = (const MenuCellOamPart *)((const u16 *)cellData + 1);
    u16 i;

    if (count > 0x10) {
        count = 0x10;
    }
    i = 0;
    if (count != 0) {
        do {
            u16 size;

            if (MenuOam_IsCellOnScreen(part, x, y)) {
                u32 *oam = (u32 *)Gx2d_AllocOam(&data_ov001_021dc220, 1);

                *oam = ((prioFlags & 0x3F) << 10) | ((part->dy + y) & 0xFF) |
                       ((u32)part->attr.bits.shape << 14) |
                       ((u32)((part->dx + x) & 0x1FF) << 16) |
                       ((part->attr.raw & 0x3C00) << 18);
                *(u16 *)(oam + 1) = (u16)(tileBase | (unk30 << 10) |
                                          ((pal + part->palAttr.bits.pal) << 12));
            }
            size = Oam_GetAttrBitSize(part->attr.bits.shape, part->attr.bits.size);
            if (size == 1) {
                size = 2;
            }
            i++;
            tileBase += size >> 1;
            part++;
        } while (i < count);
    }
}

void MenuAnim_EmitCellOam(const void *cellData, u16 tileBase, u16 prioFlags, u16 pal, u16 unk30,
                         s32 x, s32 y) {
    u16 count = *(const u16 *)cellData;
    const MenuCellOamPart *part = (const MenuCellOamPart *)((const u16 *)cellData + 1);
    u16 i = 0;

    if (count != 0) {
        do {
            if (MenuOam_IsCellOnScreen(part, x, y)) {
                u32 *oam;

                if (data_ov001_021d3154 == 0) {
                    oam = (u32 *)Gx2d_AllocOam(&data_ov001_021dc220, 1);
                } else {
                    oam = (u32 *)Gx2d_AllocOam(&data_ov001_021e0d3c, 1);
                }
                *oam = ((prioFlags & 0x3F) << 10) | ((part->dy + y) & 0xFF) |
                       ((u32)part->attr.bits.shape << 14) |
                       ((u32)((part->dx + x) & 0x1FF) << 16) |
                       ((part->attr.raw & 0x3C00) << 18);
                *(u16 *)(oam + 1) = (u16)((unk30 << 10) | (tileBase + part->attr.bits.tile) |
                                          ((pal + part->palAttr.bits.pal) << 12));
            }
            part++;
            i++;
        } while (i < count);
    }
}

void MenuAnim_BuildSpriteChunks(const void *cellData, MenuAnimSprite *spr) {
    u16 count = *(const u16 *)cellData;
    const MenuCellOamPart *part = (const MenuCellOamPart *)((const u16 *)cellData + 1);
    u16 i = 0;
    MenuAnimChunk *chunk;

    if (count > 0x10) {
        count = 0x10;
    }
    spr->chunkCount = 0;
    chunk = spr->chunks;
    if (count != 0) {
        do {
            chunk->srcOffset = (u16)(part->attr.bits.tile << 6);
            chunk->tileCount = Oam_GetAttrBitSize(part->attr.bits.shape, part->attr.bits.size);
            part++;
            if (chunk->tileCount == 1) {
                chunk->tileCount = 2;
            }
            i++;
            spr->chunkCount++;
            chunk++;
        } while (i < count);
    }
}

void MenuAnim_StepTimer(MenuAnimSprite *spr) {
    s32 speed = spr->animSpeed;

    if (speed > 0) {
        if (speed >= 5) {
            if ((s32)spr->animTimer < 6 - speed) {
                spr->animTimer = (u16)(data_ov001_021d314c - 1);
            } else {
                spr->animTimer -= (u16)(6 - speed);
            }
        } else {
            spr->animTimer += spr->animSpeed;
        }
        return;
    }

    switch (speed) {
    case -1:
        if ((data_0218e0c8.frameCounter & 1) == 0) {
            spr->animTimer++;
        }
        break;
    case -2:
        if ((data_0218e0c8.frameCounter & 3) == 0) {
            spr->animTimer++;
        }
        break;
    case -3:
        if ((data_0218e0c8.frameCounter & 1) == 0) {
            if (spr->animTimer == 0) {
                spr->animTimer = (u16)(data_ov001_021d314c - 1);
            } else {
                spr->animTimer--;
            }
        }
        break;
    case -4:
        if ((data_0218e0c8.frameCounter & 3) == 0) {
            if (spr->animTimer == 0) {
                spr->animTimer = (u16)(data_ov001_021d314c - 1);
            } else {
                spr->animTimer--;
            }
        }
        break;
    }
}

void MenuAnim_StepPosition(MenuAnimSprite *spr) {
    if (spr->unk_00 == spr->unk_04 && spr->unk_02 == spr->unk_06) {
        return;
    }
    if (spr->unk_00 > spr->unk_04) {
        if (spr->unk_00 - spr->unk_04 >= 0x20) {
            spr->unk_00 -= 0x20;
        } else {
            spr->unk_00 -= 0x10;
        }
    } else if (spr->unk_00 < spr->unk_04) {
        if (spr->unk_04 - spr->unk_00 >= 0x20) {
            spr->unk_00 += 0x20;
        } else {
            spr->unk_00 += 0x10;
        }
    }
    if (spr->unk_02 > spr->unk_06) {
        if (spr->unk_02 - spr->unk_06 >= 0x20) {
            spr->unk_02 -= 0x20;
        } else {
            spr->unk_02 -= 0x10;
        }
    } else if (spr->unk_02 < spr->unk_06) {
        if (spr->unk_06 - spr->unk_02 >= 0x20) {
            spr->unk_02 += 0x20;
        } else {
            spr->unk_02 += 0x10;
        }
    }
}

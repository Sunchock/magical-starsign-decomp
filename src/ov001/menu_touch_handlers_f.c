#include "gfx.h"
#include "menu.h"

typedef struct Rect16 {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
} Rect16;

typedef struct Point16 {
    s16 x;
    s16 y;
} Point16;

typedef struct MenuTouchState {
    u16 rawX;           /* +0x00 */
    u16 rawY;           /* +0x02 */
    u16 touch;          /* +0x04 */
    u16 validity;       /* +0x06 */
    Point16 pos;        /* +0x08 */
    u8 unk_0C[0x0A];
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 rest : 13;
    } flags;            /* +0x16 */
} MenuTouchState;

typedef struct MenuTouchNavState {
    u8 unk_00[0xC8];
    u16 state;          /* +0xC8 */
    u8 unk_CA[0x08];
    u16 unk_D2;         /* +0xD2 */
} MenuTouchNavState;

typedef struct MenuTouchUiFlags {
    u8 unk_00[0x2A4];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags_2A4;        /* +0x2A4 */
    u8 unk_2A8[0x77C];
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 rest : 30;
    } flags_A24;        /* +0xA24 */
} MenuTouchUiFlags;

typedef struct MenuTouchSelectedState {
    u8 unk_00[0x8C];
    u16 unk_8C;         /* +0x8C */
    u8 unk_8E[0x04];
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags92;          /* +0x92 */
} MenuTouchSelectedState;

typedef struct MenuTouchWorkspace {
    u8 unk_00[0xA2];
    u16 count;                      /* +0xA2 */
    MenuStateDesc stateDescs[0x26]; /* +0xA4 */
} MenuTouchWorkspace;

typedef struct MenuSpriteChunk {
    u16 srcOffset;
    u16 tileCount;
} MenuSpriteChunk;

typedef struct MenuSpriteSlot {
    u8 unk_00[0x0C];
    u32 unk_0C;              /* +0x0C */
    u32 vramOffset;          /* +0x10 */
    MenuSpriteChunk *chunks; /* +0x14 */
    u8 unk_18;               /* +0x18 */
    u8 unk_19;               /* +0x19 */
    u8 unk_1A[0x04];
    u16 unk_1E;              /* +0x1E */
    u16 animId;              /* +0x20 */
    u16 unk_22;              /* +0x22 */
    u8 unk_24[0x02];
    s16 unk_26;              /* +0x26 */
    u8 unk_28[0x02];
    u16 chunkCount;          /* +0x2A */
    u8 unk_2C[0x02];
    u16 unk_2E;              /* +0x2E */
    u8 unk_30[0x04];
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 rest : 30;
    } flags34;               /* +0x34 */
} MenuSpriteSlot;

typedef struct MenuSpritePackHdr {
    u32 unk_00    : 14;
    u32 tileCount : 10;
    u32 rest      : 8;
    u16 unk_04;
    u8 unk_06;
    u8 unk_07;
} MenuSpritePackHdr;

typedef struct MenuGfxSprite {
    u8 unk_00[0x34];
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 rest : 30;
    } flags34;               /* +0x34 */
} MenuGfxSprite;

typedef struct MenuObjVramState {
    u8 unk_00[0x2AC];
    u32 unk_2AC;             /* +0x2AC */
} MenuObjVramState;

typedef struct MenuObjTileState {
    u8 unk_00[0xB0];
    u16 unk_B0;              /* +0xB0 */
} MenuObjTileState;

typedef struct MenuMainSpriteBuf {
    u8 unk_00[0x5E704];
    u8 *unk_5E704[6];        /* +0x5E704 */
    u8 *unk_5E71C[6];        /* +0x5E71C */
} MenuMainSpriteBuf;

typedef struct MenuSubSpriteCtx {
    u8 unk_00[0x754];
    u8 *unk_754;             /* +0x754 */
} MenuSubSpriteCtx;

typedef void (*MenuTouchDispatchFunc)(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc);

extern Point16 data_ov001_021c5374[];
extern Point16 data_ov001_021c53f8[];
extern Point16 data_ov001_021c5414[];
extern Point16 data_ov001_021c5598[];
extern MenuTouchDispatchFunc data_ov001_021c7afc[];
extern MenuTouchDispatchFunc data_ov001_021c7b34[];

extern u8 *data_ov001_021d3144;
extern u8 *data_ov001_021d3148;
extern MenuMainSpriteBuf data_ov001_021d3158;
extern ScreenBuf data_ov001_021dc220;
extern ScreenBuf data_ov001_021e0d3c;
extern MenuTouchWorkspace data_ov001_021e5958;
extern MenuStateDesc data_ov001_021e59fc[];
extern MenuStateDesc data_ov001_021e5c5c;
extern MenuTouchUiFlags data_ov001_021ed158;
extern MenuTouchSelectedState data_ov001_021ed358;
extern MenuTouchNavState data_ov001_021eda58;
extern u8 data_ov001_0222579c[];
extern u8 data_ov001_0222585c[];
extern u8 data_ov001_0222b85c[];
extern u8 data_ov001_0223188c[];
extern u8 data_ov001_022318ac[];
extern MenuSubSpriteCtx data_ov001_02232158;
extern MenuSpriteChunk data_ov001_022328b0[];
extern MenuObjVramState data_ov001_02242158;
extern MenuObjTileState data_ov001_02242358;

extern void func_020028ac(const void *src, void *dst, u32 size);
extern void func_02002f34(ScreenBuf *scr, const void *src, u32 palIdx, u32 size);
extern BOOL Rect16_ContainsPoint(const Rect16 *r, const Point16 *pt);
extern void Heap_Free(void *ptr);
extern void *Heap_Alloc(u32 size);
extern void func_020060fc(s32 ch, s16 seId);

extern void Menu_UpdateMainAltText(void);
extern s32 Menu_CheckInputOverride(PadState *pad);
extern void Menu_HandleQuickSave(void);
extern void Menu_CheckSoftReset(PadState *pad);
extern void Menu_HandleInvTabAction(MenuStateDesc *desc);
extern void Menu_HandleBackToRootAction(MenuStateDesc *desc);
extern void Menu_HandleEquipSlotSelect(MenuStateDesc *desc);
extern void Menu_HandleRootBasicAction(MenuStateDesc *desc);
extern void Menu_HandleRootFullAction(MenuStateDesc *desc);
extern void Menu_DispatchPopupTouch(PadState *pad, MenuTouchState *touch);
extern MenuSpritePackHdr *MenuObj_GetSpritePackEntry(u16 animId);
extern u32 MenuObj_GetAnmEntrySize(u16 animId, s32 bank);
extern void MenuObj_LoadAnmEntry(u16 animId, s32 bank, void *dst);
extern void MenuObj_LoadNclEntry(u16 animId, s32 bank, void *dst);
extern void MenuObj_LoadNcgEntry(u16 animId, s32 bank, void *dst);
extern MenuGfxSprite *MenuGfxSprite_GetPtr(s32 idx);
extern MenuSpriteSlot *MenuPartySprite_GetPtr(s32 idx);
extern void Menu_LoadCommonEntry(s32 entryIdx, void *dst, s32 size);

void MenuObj_ResetMainPartySpritesVram(void);
void MenuObj_LoadMainPartySprites(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void MenuObj_InitMainPartySpritesEntry(void) {
    MenuObj_ResetMainPartySpritesVram();
}

void MenuObj_ResetMainPartySpritesVram(void) {
    data_ov001_02242158.unk_2AC = 0x0640BC00;
    data_ov001_02242358.unk_B0 = 0x2F0;
    MenuObj_LoadMainPartySprites();
}

void MenuObj_LoadMainPartySprites(void) {
    void *buf;
    u16 i;
    u16 tileIdx;
    u32 vramAddr;
    MenuSpriteSlot *slot;
    MenuSpritePackHdr *hdr;
    u32 tileCount;

    buf = Heap_Alloc(0x8000);
    i = 0;
    tileIdx = data_ov001_02242358.unk_B0;
    data_ov001_021d3148 = data_ov001_0222585c;
    vramAddr = data_ov001_02242158.unk_2AC;
    data_ov001_021d3144 = data_ov001_0222b85c;

    do {
        slot = MenuPartySprite_GetPtr(i);
        if (slot->flags34.bit0) {
            hdr = MenuObj_GetSpritePackEntry(slot->animId);
            slot->unk_26 = -1;
            slot->unk_0C = 0;
            slot->chunkCount = 0;
            slot->vramOffset = vramAddr;
            slot->unk_2E = tileIdx;
            slot->chunks = &data_ov001_022328b0[i * 0x10];
            slot->unk_1E = i;
            slot->unk_22 = (u16)(i + 3);
            slot->unk_18 = hdr->unk_06;
            slot->unk_19 = (u8)(slot->unk_18 + hdr->unk_07);
            MenuObj_LoadNclEntry(slot->animId, 0, data_ov001_0222579c + i * 0x20);
            data_ov001_021d3158.unk_5E704[i] = data_ov001_021d3148;
            data_ov001_021d3158.unk_5E71C[i] = data_ov001_021d3144;
            MenuObj_LoadAnmEntry(slot->animId, 0, data_ov001_021d3148);
            MenuObj_LoadAnmEntry(slot->animId, 1, data_ov001_021d3144);
            data_ov001_021d3148 += MenuObj_GetAnmEntrySize(slot->animId, 0);
            data_ov001_021d3144 += MenuObj_GetAnmEntrySize(slot->animId, 1);
            tileCount = hdr->tileCount;
            tileIdx = (u16)(tileIdx + ((tileCount + 1) >> 1));
            vramAddr += tileCount << 5;
            if ((tileCount & 1) != 0) {
                vramAddr += 0x20;
            }
        }
        i++;
    } while (i < 6);

    data_ov001_02242158.unk_2AC = vramAddr;
    data_ov001_02242358.unk_B0 = tileIdx;
    Heap_Free(buf);
}

void MenuObj_ResetPartySpriteAnims(void) {
    u16 i = 0;

    do {
        MenuSpriteSlot *slot = MenuPartySprite_GetPtr(i);
        if (slot->flags34.bit0) {
            slot->unk_26 = -1;
            slot->unk_0C = 0;
        }
        i++;
    } while (i < 6);
}

void MenuObj_ReloadMainPartyPalettes(void) {
    u16 i = 0;

    do {
        MenuSpriteSlot *slot = MenuPartySprite_GetPtr(i);
        if (slot->flags34.bit0) {
            slot->flags34.bit1 = 1;
            func_02002f34(&data_ov001_021dc220, data_ov001_0222579c + i * 0x20,
                          (u16)(i + 0x13), 0x20);
        }
        i++;
    } while (i < 6);
}

void MenuObj_LoadMainThemePalette12(u16 idx) {
    void *buf = Heap_Alloc(0x20);

    Menu_LoadCommonEntry((u16)(idx + 0x3C), buf, 0x20);
    func_02002f34(&data_ov001_021dc220, buf, 0x12, 0x20);
    Heap_Free(buf);
}

void MenuObj_LoadMainMagicOrbs(void) {
    void *buf;
    u16 i;

    buf = Heap_Alloc(0x8000);
    MenuObj_LoadNcgEntry(0x11C, 0, buf);
    func_020178b8(buf, 0x1C00);
    func_020028ac(buf, (void *)0x0640BC00, 0x1C00);
    MenuObj_LoadNclEntry(0x11C, 0, data_ov001_0223188c);
    func_02002f34(&data_ov001_021dc220, data_ov001_0223188c, 0x1E, 0x20);
    data_ov001_02232158.unk_754 = data_ov001_022318ac;
    MenuObj_LoadAnmEntry(0x11C, 0, data_ov001_022318ac);
    Heap_Free(buf);

    i = 0;
    do {
        MenuGfxSprite *spr = MenuGfxSprite_GetPtr(i);
        if (spr->flags34.bit0) {
            spr->flags34.bit1 = 1;
        }
        i++;
    } while (i < 7);
}

void MenuObj_LoadSubMagicOrbs(void) {
    void *buf = Heap_Alloc(0x8000);

    MenuObj_LoadNcgEntry(0x11C, 0, buf);
    func_020178b8(buf, 0x1C00);
    func_020028ac(buf, (void *)0x0660BC00, 0x1C00);
    func_02002f34(&data_ov001_021e0d3c, data_ov001_0223188c, 0x1E, 0x20);
    Heap_Free(buf);
}

void Menu_DispatchTouchInput(PadState *pad, MenuTouchState *touch) {
    Menu_CheckSoftReset(pad);
    if (Menu_CheckInputOverride(pad) != 0) {
        return;
    }
    Menu_HandleQuickSave();
    if (data_ov001_021ed158.flags_A24.bit1) {
        data_ov001_021ed158.flags_A24.bit0 = 1;
    } else {
        data_ov001_021ed158.flags_A24.bit0 = pad->flags.bits.repeatFired;
    }
    if (data_ov001_021ed158.flags_2A4.bit0) {
        Menu_DispatchPopupTouch(pad, touch);
        return;
    }
    if (data_ov001_021ed358.flags92.bit0) {
        if (data_ov001_021ed358.unk_8C < 7) {
            data_ov001_021c7afc[data_ov001_021ed358.unk_8C](
                pad, touch, &data_ov001_021e5c5c);
        }
        return;
    }
    if (data_ov001_021eda58.state < 0x26) {
        data_ov001_021c7b34[data_ov001_021eda58.state](
            pad, touch, &data_ov001_021e59fc[data_ov001_021eda58.state]);
    }
}

void RootFull_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    u16 i;
    Point16 *pos;

    (void)pad;
    desc->unk_04 = -1;
    pos = data_ov001_021c5598;
    i = 0;
    do {
        rect.x = pos->x;
        rect.y = pos->y;
        rect.w = 0x20;
        rect.h = 0x20;
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = i;
                Menu_HandleRootFullAction(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = i;
            }
            return;
        }
        i++;
        pos++;
    } while (i < 7);

    for (i = 0; i < data_ov001_021e5958.count; i++, pos++) {
        rect.x = (s16)(pos->x + 4);
        rect.y = (s16)(pos->y + 4);
        rect.w = 0x50;
        rect.h = 0x40;
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = (s16)(i + 7);
                Menu_HandleRootFullAction(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = (s16)(i + 7);
            }
            return;
        }
    }
}

void RootBasic_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    u16 i;
    Point16 *pos;

    (void)pad;
    desc->unk_04 = -1;
    pos = data_ov001_021c5374;
    i = 0;
    do {
        rect.x = pos->x;
        rect.y = pos->y;
        rect.w = 0x20;
        rect.h = 0x20;
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = i;
                Menu_HandleRootBasicAction(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = i;
            }
            return;
        }
        i++;
        pos++;
    } while (i < 3);

    for (i = 0; i < data_ov001_021e5958.count; i++, pos++) {
        rect.x = (s16)(pos->x + 4);
        rect.y = (s16)(pos->y + 4);
        rect.w = 0x50;
        rect.h = 0x40;
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = (s16)(i + 3);
                Menu_HandleRootBasicAction(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = (s16)(i + 3);
            }
            return;
        }
    }
}

void EquipSlot_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    u16 i;
    Point16 *pos;

    desc->unk_04 = -1;
    if (data_ov001_021e5958.count > 1) {
        if (pad->trig & 0x200) {
            func_020060fc(4, 0x65);
            if (desc->unk_0A == 0) {
                desc->unk_0A = (u16)(data_ov001_021e5958.count - 1);
            } else {
                desc->unk_0A--;
            }
            data_ov001_021eda58.unk_D2 = desc->unk_0A;
            data_ov001_021e5958.stateDescs[0].unk_04 = (s16)(desc->unk_0A + 7);
            Menu_UpdateMainAltText();
        } else if (pad->trig & 0x100) {
            func_020060fc(4, 0x65);
            if (desc->unk_0A == data_ov001_021e5958.count - 1) {
                desc->unk_0A = 0;
            } else {
                desc->unk_0A++;
            }
            data_ov001_021eda58.unk_D2 = desc->unk_0A;
            data_ov001_021e5958.stateDescs[0].unk_04 = (s16)(desc->unk_0A + 7);
            Menu_UpdateMainAltText();
        }
    }

    pos = data_ov001_021c53f8;
    rect.x = pos->x;
    rect.y = pos->y;
    rect.w = 0x18;
    rect.h = 0x18;
    if (Rect16_ContainsPoint(&rect, &touch->pos)) {
        if (touch->flags.bit2) {
            desc->unk_04 = 0;
            Menu_HandleBackToRootAction(desc);
            return;
        }
        if (touch->touch != 0) {
            desc->unk_04 = 0;
        }
        return;
    }

    pos++;
    i = 0;
    do {
        rect.x = pos->x;
        rect.y = pos->y;
        rect.w = 0x64;
        rect.h = 0x10;
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = (s16)(i + 1);
                Menu_HandleEquipSlotSelect(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = (s16)(i + 1);
            }
            return;
        }
        i++;
        pos++;
    } while (i < 5);
}

void InvTab_HandleTouch(PadState *pad, MenuTouchState *touch, MenuStateDesc *desc) {
    Rect16 rect;
    u16 i;
    Point16 *pos;

    (void)pad;
    desc->unk_04 = -1;
    pos = data_ov001_021c5414;
    i = 0;
    do {
        if (i == 6) {
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x18;
            rect.h = 0x18;
        } else {
            rect.x = pos->x;
            rect.y = pos->y;
            rect.w = 0x50;
            rect.h = 0x10;
        }
        if (Rect16_ContainsPoint(&rect, &touch->pos)) {
            if (touch->flags.bit2) {
                desc->unk_04 = i;
                Menu_HandleInvTabAction(desc);
                return;
            }
            if (touch->touch != 0) {
                desc->unk_04 = i;
            }
            return;
        }
        i++;
        pos++;
    } while (i < 7);
}

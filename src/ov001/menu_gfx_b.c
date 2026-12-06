#include "game_state.h"
#include "gfx.h"
#include "menu.h"

typedef struct MenuGfxLaunchCtx {
    u16 unk_00;         /* +0x00 */
    u16 pad_02;
    u32 unk_04;
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags8;           /* +0x08 */
    u16 pad_0A;
    u8 unk_0C[0x08];
    u32 unk_14;         /* +0x14 */
} MenuGfxLaunchCtx;

typedef struct MenuSubGfxDirtyReq {
    union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 bit1 : 1;
            u32 bit2 : 1;
            u32 bit3 : 1;
            u32 bit4 : 1;
            u32 bit5 : 1;
            u32 bit6 : 1;
            u32 bit7 : 1;
            u32 bit8 : 1;
            u32 bit9 : 1;
            u32 bit10 : 1;
            u32 bit11 : 1;
            u32 bit12 : 1;
            u32 rest : 19;
        } bits;
    } flags;            /* +0x00 */
    u16 unk_04;         /* +0x04 */
    u16 unk_06;         /* +0x06 */
} MenuSubGfxDirtyReq;

typedef struct MenuMainGfxDirtyReq {
    union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 bit1 : 1;
            u32 bit2 : 1;
            u32 bit3 : 1;
            u32 bit4 : 1;
            u32 bit5 : 1;
            u32 bit6 : 1;
            u32 bit7 : 1;
            u32 bit8 : 1;
            u32 bit9 : 1;
            u32 bit10 : 1;
            u32 bit11 : 1;
            u32 bit12 : 1;
            u32 bit13 : 1;
            u32 bit14 : 1;
            u32 bit15 : 1;
            u32 bit16 : 1;
            u32 bit17 : 1;
            u32 bit18 : 1;
            u32 bit19 : 1;
            u32 bit20 : 1;
            u32 bit21 : 1;
            u32 bit22 : 1;
            u32 unk_17 : 2;
            u32 bit25 : 1;
            u32 bit26 : 1;
            u32 rest : 5;
        } bits;
    } flags;            /* +0x00 */
    u32 unk_04;         /* +0x04 */
    u16 unk_08;         /* +0x08 */
    u16 unk_0A;         /* +0x0A */
    u16 unk_0C;         /* +0x0C */
    u16 unk_0E;         /* +0x0E */
    u16 unk_10;         /* +0x10 */
    u16 unk_12;         /* +0x12 */
} MenuMainGfxDirtyReq;

extern u16 data_02072f00;
extern MenuGfxLaunchCtx data_0218e0c8;
extern Gx2dState data_ov001_021dc158;
extern Gx2dState data_ov001_021dc1bc;
extern ScreenBuf data_ov001_021dc220;
extern ScreenBuf data_ov001_021e0d3c;
extern u8 data_ov001_021edb98[];
extern u8 data_ov001_02209804[];
extern u8 data_ov001_02225470[];
extern MenuMainGfxDirtyReq data_ov001_02233280;
extern MenuSubGfxDirtyReq data_ov001_02233294;

extern void func_020028f0(ScreenBuf *screen);
extern void func_02002928(ScreenBuf *screen);
extern void func_0200295c(ScreenBuf *screen);
extern void func_02002994(ScreenBuf *screen);
extern void func_02003fc8(void);
extern u32 LCG_Next(void);
extern void func_02006004(s32 id);
extern void func_0200639c(s32 sfxId);
extern void func_020063c4(void);
extern void Wm_QueueSendPacket(s32 a, s32 b);
extern s16 Wm_PollAmigoState(void);
extern s32 Wm_StepMpTransfer(void);
extern void func_02014210(vu16 *reg, s32 brightness);
extern void func_02015224(vu16 *reg, u16 mask, s32 value);

extern void MenuGfx_FlushSubBgBuffers(Gx2dState *gx, ScreenBuf *screen);
extern void MenuGfx_FlushMainBgBuffers(Gx2dState *gx, ScreenBuf *screen);
extern void MenuText_FlushOamTilesSub(void *textEngine);
extern void MenuText_FlushOamTilesMain(void *textEngine);
extern void MenuText_FlushBgTilesSub(void *textEngine);
extern void MenuText_FlushBgTilesMain(void *textEngine);
extern void MenuGfx_FlushSpriteSlots(void *spriteCtx);
extern void Menu_LoadSubObjLang1ETiles(void);
extern void Menu_LoadSubObjLang1BTiles(void);
extern void Menu_InitSubScreenGfx(void);
extern void Menu_LoadSubObjCommon4AGfx(void);
extern void Menu_LoadSubObjAltGfxAndPal(void);
extern void Menu_LoadMainScreenGfx(void);
extern void Menu_LoadSubWindowTheme(u16 arg);
extern void Menu_LoadMainWindowTheme(u16 arg);
extern void Bestiary_UploadSubEnemySpriteGfx(void);
extern void Menu_LoadSubObjCommonTileset(u16 arg);
extern void Menu_LoadMainBgSlotPortraitGfx(s32 arg);
extern void Menu_LoadSubBgSlotPortraitGfx(s32 arg);
extern void AreaMap_LoadSubBgTileset(u16 arg);
extern void Menu_LoadMainBgCommonTileset(u16 arg);
extern void Menu_LoadSubBgCommonTileset(u16 arg);
extern void Menu_LoadSubSinglePortraitGfx(u16 arg);
extern void Menu_UploadMainPartyPortraitPalettes(void);
extern void Menu_UploadMainPartyPortraitGfx(void);
extern void Menu_UploadSubPartyPortraitPalettes(void);
extern void Menu_UploadSubPartyPortraitGfx(void);
extern void Menu_LoadPartyObjSprites(void);
extern void Menu_LoadSinglePartyObjSprite(u16 arg);
extern void Menu_LoadMainObjCommonTiles4C(void);
extern void Menu_LoadMainObjLangTiles1E(void);
extern void Menu_LoadMainObjLangTiles1D(void);
extern void Menu_LoadMainObjLangTiles1B(void);
extern void Menu_LoadMainObjLangPal1F(void);
extern void Menu_LoadAllMainGfx(void);
extern void Menu_RequestExit(s32 exitCode);
extern void MenuObj_LoadSubMagicOrbs(void);
extern void MenuObj_LoadMainMagicOrbs(void);
extern void MenuObj_LoadMainThemePalette12(u16 arg);
extern void MenuObj_ReloadMainPartyPalettes(void);
extern void MenuObj_ResetPartySpriteAnims(void);
extern void MenuObj_InitMainPartySpritesEntry(void);

void Menu_FlushMainDisplayRegs(Gx2dState *gx, ScreenBuf *screen);
void Menu_FlushSubDisplayRegs(Gx2dState *gx, ScreenBuf *screen);
void Menu_VBlankDmaCommit(Gx2dState *mainGx, Gx2dState *subGx, ScreenBuf *mainScreen, ScreenBuf *subScreen);
void Menu_ProcessMainGfxDirtyReqs(MenuMainGfxDirtyReq *req);
void Menu_ProcessSubGfxDirtyReqs(MenuSubGfxDirtyReq *req);
void Menu_FlushSpriteWork(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_UpdateExitAudio(void) {
    switch (data_0218e0c8.unk_00) {
    case 0:
    case 1:
        func_02006004(0);
        func_0200639c(0x2C);
        func_02006004(2);
        func_02006004(3);
        break;
    case 2:
        func_02006004(0);
        func_0200639c(0xE);
        func_02006004(2);
        func_02006004(3);
        break;
    case 3:
        if (data_02072f00 == 0xB) {
            func_02006004(0);
            func_02006004(1);
        } else {
            func_02006004(0);
            func_0200639c(0x2C);
        }
        break;
    }
}

void Menu_StepFrameAndFlushDisplay(void) {
    data_0218e0c8.unk_14++;

    if (Wm_StepMpTransfer() == 2) {
        Menu_RequestExit(0);
    }
    if (Wm_PollAmigoState() == 2) {
        Menu_RequestExit(0);
    }
    Wm_QueueSendPacket(1, 0);

    if (!data_0218e0c8.flags8.bit0) {
        func_02003fc8();
    }

    LCG_Next();
    RNG_Next();
    Menu_FlushMainDisplayRegs(&data_ov001_021dc158, &data_ov001_021dc220);
    Menu_FlushSubDisplayRegs(&data_ov001_021dc1bc, &data_ov001_021e0d3c);
    Menu_VBlankDmaCommit(&data_ov001_021dc158, &data_ov001_021dc1bc, &data_ov001_021dc220, &data_ov001_021e0d3c);
    func_020063c4();
}

void Menu_FlushMainDisplayRegs(Gx2dState *gx, ScreenBuf *screen) {
    u16 mode;
    u16 i;

    *(vu32 *)0x04000000 = gx->dispCnt;
    *(vu16 *)0x04000008 = (u16)gx->bgCnt[0];
    *(vu16 *)0x0400000A = (u16)gx->bgCnt[1];
    *(vu16 *)0x0400000C = (u16)gx->bgCnt[2];
    *(vu16 *)0x0400000E = (u16)gx->bgCnt[3];
    *(vu16 *)0x04000010 = gx->bgHofs[0];
    *(vu16 *)0x04000012 = gx->bgVofs[0];
    *(vu16 *)0x04000014 = gx->bgHofs[1];
    *(vu16 *)0x04000016 = gx->bgVofs[1];
    *(vu16 *)0x04000018 = gx->bgHofs[2];
    *(vu16 *)0x0400001A = gx->bgVofs[2];
    *(vu16 *)0x0400001C = gx->bgHofs[3];
    *(vu16 *)0x0400001E = gx->bgVofs[3];
    *(vu16 *)0x04000050 = gx->unk_00;
    *(vu16 *)0x04000052 = gx->unk_02;
    *(vu16 *)0x04000054 = gx->unk_04;
    *(vu16 *)0x04000048 = gx->unk_2c;
    *(vu16 *)0x0400004A = gx->unk_2e;
    *(vu16 *)0x04000040 = gx->unk_30;
    *(vu16 *)0x04000044 = gx->unk_34;
    *(vu16 *)0x04000042 = gx->unk_32;
    *(vu16 *)0x04000046 = gx->unk_36;

    func_02014210((vu16 *)0x0400006C, (s16)gx->unk_38);
    if (gx->unk_3c != 0) {
        func_02015224((vu16 *)0x04000050, gx->unk_3c, (s16)gx->unk_3a);
    }
    *(vu8 *)0x0400004C = (u8)(gx->unk_3e | (gx->unk_40 << 4));

    mode = (u16)((gx->dispCnt & 0x30000) >> 16);
    if (mode == 2 || (mode >= 4 && mode <= 5)) {
        *(vs16 *)0x04000020 = (s16)gx->bg2pa;
        *(vs16 *)0x04000022 = (s16)gx->bg2pb;
        *(vs16 *)0x04000024 = (s16)gx->bg2pc;
        *(vs16 *)0x04000026 = (s16)gx->bg2pd;
        *(vu32 *)0x04000028 = gx->bg2x;
        *(vu32 *)0x0400002C = gx->bg2y;
    }
    if (mode >= 1 && mode <= 5) {
        *(vs16 *)0x04000030 = (s16)gx->bg3pa;
        *(vs16 *)0x04000032 = (s16)gx->bg3pb;
        *(vs16 *)0x04000034 = (s16)gx->bg3pc;
        *(vs16 *)0x04000036 = (s16)gx->bg3pd;
        *(vu32 *)0x04000038 = gx->bg3x;
        *(vu32 *)0x0400003C = gx->bg3y;
    }

    screen->pal[0] = (u16)(screen->r | (screen->g << 5) | (screen->b << 10));
    gx->dispCnt &= ~0x7F00;

    i = 0;
    do {
        gx->bgHofs[i] = 0;
        gx->bgVofs[i] = 0;
        i++;
    } while (i < 4);

    gx->unk_3e = gx->unk_40 = 0;
}

void Menu_FlushSubDisplayRegs(Gx2dState *gx, ScreenBuf *screen) {
    u16 mode;
    u16 i;

    *(vu32 *)0x04001000 = gx->dispCnt;
    *(vu16 *)0x04001008 = (u16)gx->bgCnt[0];
    *(vu16 *)0x0400100A = (u16)gx->bgCnt[1];
    *(vu16 *)0x0400100C = (u16)gx->bgCnt[2];
    *(vu16 *)0x0400100E = (u16)gx->bgCnt[3];
    *(vu16 *)0x04001010 = gx->bgHofs[0];
    *(vu16 *)0x04001012 = gx->bgVofs[0];
    *(vu16 *)0x04001014 = gx->bgHofs[1];
    *(vu16 *)0x04001016 = gx->bgVofs[1];
    *(vu16 *)0x04001018 = gx->bgHofs[2];
    *(vu16 *)0x0400101A = gx->bgVofs[2];
    *(vu16 *)0x0400101C = gx->bgHofs[3];
    *(vu16 *)0x0400101E = gx->bgVofs[3];
    *(vu16 *)0x04001050 = gx->unk_00;
    *(vu16 *)0x04001052 = gx->unk_02;
    *(vu16 *)0x04001054 = gx->unk_04;
    *(vu16 *)0x04001048 = gx->unk_2c;
    *(vu16 *)0x0400104A = gx->unk_2e;
    *(vu16 *)0x04001040 = gx->unk_30;
    *(vu16 *)0x04001044 = gx->unk_34;
    *(vu16 *)0x04001042 = gx->unk_32;
    *(vu16 *)0x04001046 = gx->unk_36;

    func_02014210((vu16 *)0x0400106C, (s16)gx->unk_38);
    if (gx->unk_3c != 0) {
        func_02015224((vu16 *)0x04001050, gx->unk_3c, (s16)gx->unk_3a);
    }
    *(vu8 *)0x0400104C = (u8)(gx->unk_3e | (gx->unk_40 << 4));

    mode = (u16)(gx->dispCnt & 7);
    if (mode == 2 || (mode >= 4 && mode <= 5)) {
        *(vs16 *)0x04001020 = (s16)gx->bg2pa;
        *(vs16 *)0x04001022 = (s16)gx->bg2pb;
        *(vs16 *)0x04001024 = (s16)gx->bg2pc;
        *(vs16 *)0x04001026 = (s16)gx->bg2pd;
        *(vu32 *)0x04001028 = gx->bg2x;
        *(vu32 *)0x0400102C = gx->bg2y;
    }
    if (mode >= 1 && mode <= 5) {
        *(vs16 *)0x04001030 = (s16)gx->bg3pa;
        *(vs16 *)0x04001032 = (s16)gx->bg3pb;
        *(vs16 *)0x04001034 = (s16)gx->bg3pc;
        *(vs16 *)0x04001036 = (s16)gx->bg3pd;
        *(vu32 *)0x04001038 = gx->bg3x;
        *(vu32 *)0x0400103C = gx->bg3y;
    }

    screen->pal[0] = (u16)(screen->r | (screen->g << 5) | (screen->b << 10));
    gx->dispCnt &= ~0x7F00;

    i = 0;
    do {
        gx->bgHofs[i] = 0;
        gx->bgVofs[i] = 0;
        i++;
    } while (i < 4);

    gx->unk_3e = gx->unk_40 = 0;
}

void Menu_VBlankDmaCommit(Gx2dState *mainGx, Gx2dState *subGx, ScreenBuf *mainScreen, ScreenBuf *subScreen) {
    func_02002994(mainScreen);
    func_0200295c(subScreen);
    Menu_ProcessMainGfxDirtyReqs(&data_ov001_02233280);
    Menu_ProcessSubGfxDirtyReqs(&data_ov001_02233294);
    MenuGfx_FlushMainBgBuffers(mainGx, mainScreen);
    MenuGfx_FlushSubBgBuffers(subGx, subScreen);
    Menu_FlushSpriteWork();
    MenuText_FlushBgTilesMain(data_ov001_021edb98);
    MenuText_FlushOamTilesMain(data_ov001_021edb98);
    MenuText_FlushBgTilesSub(data_ov001_02209804);
    MenuText_FlushOamTilesSub(data_ov001_02209804);
    func_02002928(mainScreen);
    func_020028f0(subScreen);
}

void Menu_FlushBothTextOam(void) {
    MenuText_FlushOamTilesMain(data_ov001_021edb98);
    MenuText_FlushOamTilesSub(data_ov001_02209804);
}

void Menu_ProcessMainGfxDirtyReqs(MenuMainGfxDirtyReq *req) {
    if (req->flags.raw == 0) {
        return;
    }
    if (req->flags.bits.bit0) {
        Menu_LoadAllMainGfx();
    }
    if (req->flags.bits.bit1) {
        Menu_LoadMainObjLangTiles1B();
    }
    if (req->flags.bits.bit2) {
        Menu_LoadMainObjLangTiles1D();
    }
    if (req->flags.bits.bit3) {
        Menu_LoadMainObjLangTiles1E();
    }
    if (req->flags.bits.bit4) {
        Menu_LoadSinglePartyObjSprite(req->unk_08);
    }
    if (req->flags.bits.bit5) {
        Menu_LoadPartyObjSprites();
    }
    if (req->flags.bits.bit6) {
        Menu_LoadSubSinglePortraitGfx(req->unk_08);
    }
    if (req->flags.bits.bit7) {
        Menu_LoadSubBgCommonTileset(req->unk_0A);
    }
    if (req->flags.bits.bit8) {
        AreaMap_LoadSubBgTileset(req->unk_0C);
    }
    if (req->flags.bits.bit9) {
        Menu_LoadSubBgSlotPortraitGfx(0);
    } else if (req->flags.bits.bit10) {
        Menu_LoadSubBgSlotPortraitGfx(1);
    }
    if (req->flags.bits.bit11) {
        MenuObj_InitMainPartySpritesEntry();
    }
    if (req->flags.bits.bit12) {
        MenuObj_ReloadMainPartyPalettes();
    }
    if (req->flags.bits.bit13) {
        MenuObj_LoadMainThemePalette12(req->unk_0E);
    }
    if (req->flags.bits.bit14) {
        Menu_LoadMainObjLangPal1F();
    }
    if (req->flags.bits.bit15) {
        MenuObj_LoadMainMagicOrbs();
    }
    if (req->flags.bits.bit16) {
        MenuObj_ResetPartySpriteAnims();
        Menu_UploadSubPartyPortraitGfx();
    }
    if (req->flags.bits.bit17) {
        Menu_LoadSubObjCommonTileset(req->unk_10);
    }
    if (req->flags.bits.bit18) {
        Menu_LoadMainObjLangTiles1B();
    }
    if (req->flags.bits.bit19) {
        Bestiary_UploadSubEnemySpriteGfx();
    }
    if (req->flags.bits.bit20) {
        MenuObj_ResetPartySpriteAnims();
        Menu_UploadSubPartyPortraitPalettes();
        Menu_LoadMainObjCommonTiles4C();
    }
    if (req->flags.bits.bit21) {
        Menu_LoadMainWindowTheme(req->unk_12);
    }
    if (req->flags.bits.bit22) {
        Menu_LoadMainScreenGfx();
    }
    if (req->flags.bits.bit25) {
        Menu_UploadSubPartyPortraitGfx();
    }
    if (req->flags.bits.bit26) {
        MenuObj_ResetPartySpriteAnims();
        Menu_UploadSubPartyPortraitGfx();
    }
    req->flags.raw = 0;
}

void Menu_ProcessSubGfxDirtyReqs(MenuSubGfxDirtyReq *req) {
    if (req->flags.raw == 0) {
        return;
    }
    if (req->flags.bits.bit0) {
        Menu_InitSubScreenGfx();
    }
    if (req->flags.bits.bit1) {
        Menu_LoadSubObjLang1BTiles();
    }
    if (req->flags.bits.bit2) {
        Menu_LoadSubObjLang1ETiles();
    }
    if (req->flags.bits.bit3) {
        Menu_UploadMainPartyPortraitGfx();
    }
    if (req->flags.bits.bit4) {
        Menu_LoadMainBgCommonTileset(req->unk_04);
    }
    if (req->flags.bits.bit5) {
        Menu_LoadMainBgSlotPortraitGfx(0);
    } else if (req->flags.bits.bit6) {
        Menu_LoadMainBgSlotPortraitGfx(1);
    }
    if (req->flags.bits.bit7) {
        MenuObj_LoadSubMagicOrbs();
    }
    if (req->flags.bits.bit8) {
        Menu_UploadMainPartyPortraitGfx();
    }
    if (req->flags.bits.bit9) {
        Menu_LoadSubWindowTheme(req->unk_06);
    }
    if (req->flags.bits.bit10) {
        Menu_LoadSubObjAltGfxAndPal();
    }
    if (req->flags.bits.bit11) {
        Menu_UploadMainPartyPortraitPalettes();
    }
    if (req->flags.bits.bit12) {
        Menu_LoadSubObjCommon4AGfx();
    }
    req->flags.raw = 0;
}

void Menu_FlushSpriteWork(void) {
    MenuGfx_FlushSpriteSlots(data_ov001_02225470);
}

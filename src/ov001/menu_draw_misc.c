#include "character.h"
#include "game_state.h"
#include "gfx.h"
#include "menu.h"

typedef struct EnemyOamEntry {
    u32 y : 8;
    u32 unk_08 : 6;
    u32 shape : 2;
    u32 x : 9;
    u32 unk_19 : 3;
    u32 hflip : 1;
    u32 vflip : 1;
    u32 size : 2;
    u16 tile : 10;
    u16 prio : 2;
    u16 pal : 4;
    u16 pad_06;
} EnemyOamEntry;

typedef struct EnemySpriteOamState {
    u8 unk_00[0x0E];
    u16 oamCount;
    u8 unk_10[0x08];
    const EnemyOamEntry *oamEntries;
} EnemySpriteOamState;

typedef struct MenuLaunchState {
    u8 unk_00[4];
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 rest : 30;
    } flags4;           /* +0x04 */
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags8;           /* +0x08 */
    u16 pad_0A;
    u8 unk_0C[0x08];
    u32 unk_14;         /* +0x14 */
    u8 unk_18[0x08];
    u16 mainBgPreset;   /* +0x20 */
    u16 subBgPreset;    /* +0x22 */
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bit2 : 1;
        u32 bit3 : 1;
        u32 bit4 : 1;
        u32 bit5 : 1;
        u32 bit6 : 1;
        u32 rest : 25;
    } flags24;          /* +0x24 */
} MenuLaunchState;

typedef struct MenuFlag16 {
    u16 bit0 : 1;
    u16 rest : 15;
} MenuFlag16;

typedef struct AmigoSyncFlags {
    u8 unk_00[0x26];
    struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_26;
} AmigoSyncFlags;

typedef struct MenuDirtyFlags {
    u8 unk_00[0x128];
    union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 bit1 : 1;
            u32 bit2 : 1;
            u32 bit3 : 1;
            u32 bit4 : 1;
            u32 bit5 : 1;
            u32 unk_06 : 5;
            u32 bit11 : 1;
            u32 unk_0C : 20;
        } bits;
    } flags_128;        /* +0x128 */
    u8 unk_12C[0x10];
    union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 unk_01 : 2;
            u32 bit3 : 1;
            u32 unk_04 : 8;
            u32 bit12 : 1;
            u32 unk_0D : 19;
        } bits;
    } flags_13C;        /* +0x13C */
} MenuDirtyFlags;

typedef struct MenuPartyCtx {
    Character *ptrs[PARTY_MAX_MEMBERS];
    u8 unk_18[0x11C];
    u32 money;          /* +0x134 */
    u16 mapId;          /* +0x138 */
    u16 count;          /* +0x13A */
} MenuPartyCtx;

extern u16 data_02072f00;
extern EnemySpriteOamState data_02072f20;
extern AmigoSyncFlags data_021531ac;
extern MenuLaunchState data_0218e0c8;
extern MenuFlag16 data_0218e0d8;

extern const u32 data_ov001_021c5344[][4];
extern const u32 data_ov001_021c552c[][4];
extern Gx2dState data_ov001_021dc158;
extern Gx2dState data_ov001_021dc1bc;
extern ScreenBuf data_ov001_021dc220;
extern ScreenBuf data_ov001_021e0d3c;
extern PadState data_ov001_021e5898;
extern TouchState data_ov001_021e58a8;
extern MenuPartyCtx data_ov001_021e58c0;
extern MenuStateDesc data_ov001_021e59fc[];
extern u16 data_ov001_021edb80[];
extern u8 data_ov001_021edb98[];
extern u8 data_ov001_02209804[];
extern u8 data_ov001_02232a30[];
extern MenuDirtyFlags data_ov001_02233158;
extern MenuLayoutState data_ov001_02233258;
extern u8 data_ov001_02233280[];
extern u8 data_ov001_02233294[];

extern void func_02002d04(TouchState *tp);
extern void func_02002f04(PadState *pad, u16 val);
extern void Gx2d_ClearBuffers(void *gx);
extern void Gx2d_ResetState(Gx2dState *gx);
extern void *Gx2d_GetBgTilePtr(void *gx, s32 bg, u32 tx, u32 ty);
extern void *Gx2d_AllocOam(void *gx, u16 count);

extern void Menu_ProcessSubGfxDirtyReqs(void *flags);
extern void Menu_ProcessMainGfxDirtyReqs(void *flags);
extern void PartyOrder_InitFormationSprites(void);
extern void Party_RefreshAllEquipStats(void);
extern void Menu_InitPartyList(MenuPartyCtx *list);
extern void GlyphVars_Reset(void *p);
extern void MenuText_InitEngine(void *p);
extern void MenuLayout_ResetFlags(void *p);
extern void Menu_InitWorkspace(void *p);
extern void MenuAnim_BindResourceTable(void);

void Menu_InitMainDisplay(Gx2dState *gx);
void Menu_InitSubDisplay(Gx2dState *gx);
void Menu_ApplyMainBgCntPreset(Gx2dState *gx, s32 preset);
void Menu_ApplySubBgCntPreset(Gx2dState *gx, s32 preset);
void ScreenBuf_ResetFadeRgb(ScreenBuf *screen);
void Menu_ClearFlagBit0(MenuFlag16 *flags);
void Menu_SetupInitialDirtyFlags(void);
void Menu_SyncPartyState(MenuPartyCtx *list);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Bestiary_FlushEnemyOam(void) {
    u16 i = 0;
    const EnemyOamEntry *src = data_02072f20.oamEntries;

    if (data_02072f20.oamCount == 0) {
        return;
    }
    do {
        u16 *oam = (u16 *)Gx2d_AllocOam(&data_ov001_021dc220, 1);

        oam[0] = (u16)(src->y | (src->shape << 14));
        oam[1] = (u16)(src->x | (src->hflip << 12) | (src->vflip << 13) | (src->size << 14));
        oam[2] = (u16)(src->tile | (src->prio << 10) | (src->pal << 12));
        i++;
        src++;
    } while (i < data_02072f20.oamCount);
}

u16 *Menu_GetMainBg0TilePtr(u16 tileX, u16 tileY) {
    if (data_ov001_02233258.flags24.bit0) {
        tileY += 0x18;
    } else if (data_ov001_02233258.flags24.bit1) {
        tileY += 0x28;
    }
    return (u16 *)Gx2d_GetBgTilePtr(&data_ov001_021dc220, 0, tileX, tileY);
}

u16 *Menu_GetMainBg1TilePtr(u16 tileX, u16 tileY) {
    if (data_ov001_02233258.flags24.bit0) {
        tileY += 0x18;
    } else if (data_ov001_02233258.flags24.bit1) {
        tileY += 0x28;
    }
    return (u16 *)Gx2d_GetBgTilePtr(&data_ov001_021dc220, 1, tileX, tileY);
}

void Menu_InitAllSubsystems(void) {
    data_0218e0c8.flags24.bit0 = 0;
    data_0218e0c8.flags24.bit1 = 0;
    data_0218e0c8.flags24.bit2 = 0;
    data_0218e0c8.flags24.bit3 = 0;
    data_0218e0c8.flags24.bit4 = 0;
    data_0218e0c8.flags24.bit5 = 0;
    data_0218e0c8.flags24.bit6 = 0;
    data_0218e0c8.flags4.bit0 = data_021531ac.flags_26.bit0;
    data_0218e0c8.flags4.bit1 = 0;
    data_0218e0c8.unk_14 = 0;

    if (data_02072f00 == 4 || data_02072f00 == 5 || data_02072f00 == 7) {
        data_0218e0c8.flags8.bit0 = 1;
    } else {
        data_0218e0c8.flags8.bit0 = 0;
    }

    data_ov001_02233158.flags_128.raw = 0;
    data_ov001_02233158.flags_13C.raw = 0;

    Gx2d_ResetState(&data_ov001_021dc158);
    Gx2d_ResetState(&data_ov001_021dc1bc);
    Gx2d_ClearBuffers(&data_ov001_021dc220);
    Gx2d_ClearBuffers(&data_ov001_021e0d3c);
    func_02002f04(&data_ov001_021e5898, 2);
    func_02002d04(&data_ov001_021e58a8);
    Menu_InitMainDisplay(&data_ov001_021dc158);
    Menu_InitSubDisplay(&data_ov001_021dc1bc);
    ScreenBuf_ResetFadeRgb(&data_ov001_021dc220);
    ScreenBuf_ResetFadeRgb(&data_ov001_021e0d3c);
    Menu_ClearFlagBit0(&data_0218e0d8);
    Menu_SyncPartyState(&data_ov001_021e58c0);
    Menu_InitWorkspace(data_ov001_021e59fc);
    GlyphVars_Reset(data_ov001_021edb80);
    MenuText_InitEngine(data_ov001_021edb98);
    MenuText_InitEngine(data_ov001_02209804);
    MenuAnim_BindResourceTable();
    MenuLayout_ResetFlags(data_ov001_02232a30);
    Menu_SetupInitialDirtyFlags();
}

void Menu_InitMainDisplay(Gx2dState *gx) {
    *(vu16 *)0x04000304 &= ~0x8000;
    *(vu8 *)0x04000240 = 0x81;
    *(vu8 *)0x04000241 = 0x82;
    gx->dispCnt = 0x08110010;
    Menu_ApplyMainBgCntPreset(gx, 0);
}

void Menu_InitSubDisplay(Gx2dState *gx) {
    *(vu8 *)0x04000242 = 0x84;
    *(vu8 *)0x04000243 = 0x84;
    gx->dispCnt = 0x00110010;
    Menu_ApplySubBgCntPreset(gx, 0);
}

void Menu_ApplyMainBgCntPreset(Gx2dState *gx, s32 preset) {
    const u32 *src;
    u16 i;

    data_0218e0c8.mainBgPreset = (u16)preset;
    src = data_ov001_021c552c[preset];
    for (i = 0; i < 4; i++) {
        gx->bgCnt[i] = *src++;
    }
}

void Menu_ApplySubBgCntPreset(Gx2dState *gx, s32 preset) {
    const u32 *src;
    u16 i;

    data_0218e0c8.subBgPreset = (u16)preset;
    src = data_ov001_021c5344[preset];
    for (i = 0; i < 4; i++) {
        gx->bgCnt[i] = *src++;
    }
}

void ScreenBuf_ResetFadeRgb(ScreenBuf *screen) {
    screen->r = 0;
    screen->g = 0;
    screen->b = 0;
}

void Menu_ClearFlagBit0(MenuFlag16 *flags) {
    flags->bit0 = 0;
}

void Menu_SetupInitialDirtyFlags(void) {
    data_ov001_02233158.flags_128.bits.bit0 = 1;
    data_ov001_02233158.flags_13C.bits.bit0 = 1;

    switch (data_02072f00) {
    case 0:
        data_ov001_02233158.flags_13C.bits.bit3 = 1;
        data_ov001_02233158.flags_128.bits.bit5 = data_ov001_02233158.flags_13C.bits.bit3;
        data_ov001_02233158.flags_128.bits.bit11 = 1;
        if (data_0218e0c8.flags4.bit0) {
            data_ov001_02233158.flags_13C.bits.bit12 = 1;
        }
        break;
    case 1:
        break;
    case 2:
        data_ov001_02233158.flags_13C.bits.bit3 = 1;
        data_ov001_02233158.flags_128.bits.bit5 = data_ov001_02233158.flags_13C.bits.bit3;
        break;
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        data_ov001_02233158.flags_128.bits.bit2 = 1;
        break;
    case 6:
        break;
    }

    Menu_ProcessMainGfxDirtyReqs(data_ov001_02233280);
    Menu_ProcessSubGfxDirtyReqs(data_ov001_02233294);
}

void Menu_SyncPartyState(MenuPartyCtx *list) {
    Menu_InitPartyList(list);
    list->money = g_GameState.money;
    list->mapId = g_GameState.currentMapId;
    Party_RefreshAllEquipStats();
    PartyOrder_InitFormationSprites();
}

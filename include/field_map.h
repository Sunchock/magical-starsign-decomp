#ifndef MAGICAL_STARSIGN_FIELD_MAP_H
#define MAGICAL_STARSIGN_FIELD_MAP_H

#include "gfx.h"
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct FieldMapState {
    /* 0x00 */ Vec2s camOffset;
    /* 0x04 */ u8 unk_04[0x04];
    /* 0x08 */ u16 mapId;
    /* 0x0A */ u16 subMapId;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ u8 unk_10[0x0A];
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ u16 unk_22;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ s16 unk_28;
} FieldMapState;

typedef struct MapSlotInfo {
    /* 0x00 */ union {
        u16 raw;
        struct {
            u16 pagesXMinus1 : 3;
            u16 pagesYMinus1 : 3;
            u16 scrollModeX : 3;
            u16 scrollModeY : 3;
            u16 bit12 : 1;
            u16 bit13 : 1;
            u16 rest : 2;
        } bits;
    } dims;
    /* 0x02 */ s8 speedX;
    /* 0x03 */ s8 speedY;
} MapSlotInfo;

typedef union FieldGfxBankFlags {
    u32 raw;
    struct {
        u32 mode : 2;
        u32 eva : 5;
        u32 evb : 5;
        u32 evy : 4;
        u32 b16 : 1;
        u32 b17 : 1;
        u32 b18 : 1;
        u32 b19 : 1;
        u32 b20 : 1;
        u32 b21 : 1;
        u32 b22 : 1;
        u32 b23 : 1;
        u32 activeSlot : 2;
        u32 bit26 : 1;
        u32 rest : 5;
    } bits;
} FieldGfxBankFlags;

typedef union FieldGfxScrollFlags {
    u32 raw;
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 rest : 30;
    } bits;
} FieldGfxScrollFlags;

typedef struct FieldGfxState {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 mode : 4;
            u32 bit4 : 1;
            u32 bit5 : 1;
            u32 bit6 : 1;
            u32 bit7 : 1;
            u32 bits8_11 : 4;
            u32 bits12_15 : 4;
            u32 bits16_19 : 4;
            u32 bits20_23 : 4;
            u32 bits24_25 : 2;
            u32 bits26_27 : 2;
            u32 bit28 : 1;
            u32 bit29 : 1;
            u32 rest : 2;
        } bits;
    } flags_00;
    /* 0x04 */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 bit1 : 1;
            u16 bit2 : 1;
            u16 bit3 : 1;
            u16 bits4_5 : 2;
            u16 bits6_7 : 2;
            u16 rest : 8;
        } bits;
    } flags_04;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ FieldGfxBankFlags flags_08;
    /* 0x0C */ FieldGfxScrollFlags flags_0C;
    /* 0x10 */ MapSlotInfo mainSlots[3];
    /* 0x1C */ FieldGfxBankFlags flags_1C;
    /* 0x20 */ FieldGfxScrollFlags flags_20;
    /* 0x24 */ MapSlotInfo subSlots[3];
    /* 0x30 */ void *unk_30;
    /* 0x34 */ void *unk_34;
} FieldGfxState;

STATIC_ASSERT(sizeof(FieldGfxState) == 0x38, FieldGfxState_size);

typedef struct FieldMapRenderState {
    /* 0x000 */ u8 unk_00[0x1E4];
    /* 0x1E4 */ union {
        u32 raw;
        struct {
            u32 bits0_3 : 4;
            u32 bit4 : 1;
            u32 bit5 : 1;
            u32 bits6_7 : 2;
            u32 bit8 : 1;
            u32 bit9 : 1;
            u32 bit10 : 1;
            u32 bit11 : 1;
            u32 rest : 20;
        } bits;
    } flags_1E4;
    /* 0x1E8 */ u8 unk_1E8[0x0C];
    /* 0x1F4 */ u32 flags_1F4;
} FieldMapRenderState;

typedef struct FieldMapEntry {
    /* 0x00 */ u32 unk_0_23 : 24;
    /* 0x00 */ u32 unk_24_25 : 2;
    /* 0x00 */ u32 unk_26_31 : 6;
} FieldMapEntry;

typedef struct FieldMapTileAttr {
    u16 encounterTier : 2;
    u16 areaIdx : 2;
    u16 bits4_9 : 6;
    u16 bit10 : 1;
    u16 bit11 : 1;
    u16 rest : 4;
} FieldMapTileAttr;

typedef struct FieldMapSubState {
    /* 0x00 */ u8 unk_00[0xEC];
    /* 0xEC */ s16 unk_EC;
    /* 0xEE */ u8 unk_EE[0x04];
    /* 0xF2 */ u16 unk_F2;
    /* 0xF4 */ u8 unk_F4[0x0A];
    /* 0xFE */ u16 unk_FE;
} FieldMapSubState;

typedef struct FieldLcdScreenRegs {
    /* 0x00 */ vu16 bldCnt;
    /* 0x02 */ vu16 bldAlpha;
    /* 0x04 */ vu16 bldY;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ vu32 flags_08;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ vu16 bg3Hofs;
    /* 0x1E */ u8 unk_1E[0x06];
    /* 0x24 */ vu16 bg3Vofs;
    /* 0x26 */ u8 unk_26[0x06];
    /* 0x2C */ vu16 winIn;
    /* 0x2E */ vu16 winOut;
    /* 0x30 */ vu16 win0H;
    /* 0x32 */ vu16 win1H;
    /* 0x34 */ vu16 win0V;
    /* 0x36 */ vu16 win1V;
    /* 0x38 */ u8 unk_38[0x2C];
} FieldLcdScreenRegs;

STATIC_ASSERT(sizeof(FieldLcdScreenRegs) == 0x64, FieldLcdScreenRegs_size);

typedef struct FieldLcdShadow {
    /* 0x00 */ FieldLcdScreenRegs main;
    /* 0x64 */ FieldLcdScreenRegs sub;
} FieldLcdShadow;

STATIC_ASSERT(sizeof(FieldLcdShadow) == 0xC8, FieldLcdShadow_size);

typedef struct FieldEffectWork {
    /* 0x0000 */ union {
        u8 raw[0x1000];
        s16 s16Buf[0x800];
        u16 u16Buf[0x800];
        struct {
            s16 x;
            s16 y;
            u8 animId;
            u8 pad_05;
            u16 w;
            u16 h;
            u16 frame;
        } sprite;
        struct {
            s16 x;
            s16 y;
            u8 animId;
            u8 pad_05;
            u16 unk_06;
            s16 targetX;
            s16 targetY;
            u32 dualScreen;
            u8 unk_10;
        } actor;
        struct {
            u8 tileBuf[0x800];
            u16 tileIdx;
            u16 savedBldCnt;
            u16 savedBldAlpha;
            u16 savedBldY;
            u16 scrollX;
            u16 scrollY;
            u16 eva;
            u16 evb;
            u32 dualScreen;
        } weather;
        struct {
            u16 savedBldCnt;
            u16 savedBldAlpha;
            u16 savedBldY;
            u8 unk_06[0x42];
            u16 scrollX;
            u16 scrollY;
            u16 eva;
            u16 evb;
            u32 dualScreen;
        } fog;
        struct {
            s16 cx;
            s16 cy;
            u16 radius;
            u16 bldY;
        } iris;
    } u;
    /* 0x1000 */ u16 unk_1000;
    /* 0x1002 */ u16 state;
    /* 0x1004 */ u16 timer;
    /* 0x1006 */ union {
        u16 raw;
        struct {
            u16 active : 1;
            u16 rest : 15;
        } bits;
    } flags;
} FieldEffectWork;

STATIC_ASSERT(sizeof(FieldEffectWork) == 0x1008, FieldEffectWork_size);

typedef void (*FieldEffectHandler)(s32 param0, FieldEffectWork *work);

typedef struct FieldParticleTemplate {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 bits1_12 : 12;
            u32 emitMode : 2;
            u32 animId : 8;
            u32 animMode : 2;
            u32 rest : 7;
        } bits;
    } flags_00;
    /* 0x04 */ union {
        u32 raw;
        struct {
            u32 pathIdx : 5;
            u32 usePath : 1;
            u32 posMode : 2;
            u32 spawnShape : 2;
            u32 velMode : 2;
            u32 spreadMode : 2;
            u32 bit14 : 1;
            u32 rest : 17;
        } bits;
    } flags_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ s32 posX;
    /* 0x10 */ s32 posY;
    /* 0x14 */ s32 radiusX;
    /* 0x18 */ s32 radiusY;
    /* 0x1C */ s32 accX;
    /* 0x20 */ s32 accY;
    /* 0x24 */ s32 accRandX;
    /* 0x28 */ s32 accRandY;
    /* 0x2C */ s32 jerkX;
    /* 0x30 */ s32 jerkY;
    /* 0x34 */ s32 jerkRandX;
    /* 0x38 */ s32 jerkRandY;
    /* 0x3C */ s32 speedBase;
    /* 0x40 */ s32 speedRand;
    /* 0x44 */ s32 mass;
    /* 0x48 */ s32 gravity;
    /* 0x4C */ s32 drag;
    /* 0x50 */ u16 angleStart;
    /* 0x52 */ u16 angleEnd;
    /* 0x54 */ u16 angleSpreadStart;
    /* 0x56 */ u16 angleSpreadEnd;
    /* 0x58 */ u16 angleLerpDur;
    /* 0x5A */ u16 lifeBase;
    /* 0x5C */ u16 lifeRand;
    /* 0x5E */ u16 spawnPerTick;
    /* 0x60 */ u16 spawnInterval;
    /* 0x62 */ u16 maxNodes;
    /* 0x64 */ u32 unk_64;
    /* 0x68 */ union {
        u16 raw;
        struct {
            u16 active : 1;
            u16 rest : 15;
        } bits;
    } flags_68;
    /* 0x6A */ u8 unk_6A[0x02];
} FieldParticleTemplate;

STATIC_ASSERT(sizeof(FieldParticleTemplate) == 0x6C, FieldParticleTemplate_size);

typedef struct FieldParticleNode {
    /* 0x00 */ struct FieldParticleNode *prev;
    /* 0x04 */ struct FieldParticleNode *next;
    /* 0x08 */ s32 posX;
    /* 0x0C */ s32 posY;
    /* 0x10 */ s32 velX;
    /* 0x14 */ s32 velY;
    /* 0x18 */ s32 accX;
    /* 0x1C */ s32 accY;
    /* 0x20 */ s32 jerkX;
    /* 0x24 */ s32 jerkY;
    /* 0x28 */ s32 mass;
    /* 0x2C */ s32 gravity;
    /* 0x30 */ s32 drag;
    /* 0x34 */ u32 unk_34;
    /* 0x38 */ u32 relativePos;
    /* 0x3C */ u16 life;
    /* 0x3E */ u16 unk_3E;
    /* 0x40 */ u16 unk_40;
} FieldParticleNode;

typedef struct FieldParticleEmitter {
    /* 0x00 */ FieldParticleTemplate *tmpl;
    /* 0x04 */ FieldParticleNode *head;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ u16 emitterIdx;
    /* 0x0E */ s16 tmplIdx;
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ union {
        u16 raw;
        struct {
            u16 active : 1;
            u16 bit1 : 1;
            u16 bit2 : 1;
            u16 mode : 2;
            u16 rest : 11;
        } bits;
    } flags_16;
} FieldParticleEmitter;

STATIC_ASSERT(sizeof(FieldParticleEmitter) == 0x18, FieldParticleEmitter_size);

typedef struct FieldParticlePoint {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} FieldParticlePoint;

STATIC_ASSERT(sizeof(FieldParticlePoint) == 0x04, FieldParticlePoint_size);

typedef struct FieldParticlePathEntry {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 pointCount;
} FieldParticlePathEntry;

STATIC_ASSERT(sizeof(FieldParticlePathEntry) == 0x04, FieldParticlePathEntry_size);

typedef struct FieldParticleSystem {
    /* 0x0000 */ FieldParticleTemplate templates[20];
    /* 0x0870 */ FieldParticleEmitter emitters[20];
    /* 0x0A50 */ FieldParticlePathEntry pathAInfo[30];
    /* 0x0AC8 */ FieldParticlePoint *pathAPoints[30];
    /* 0x0B40 */ u8 unk_0B40[0x2000];
    /* 0x2B40 */ FieldParticlePathEntry pathBInfo[30];
    /* 0x2BB8 */ FieldParticlePoint *pathBPoints[30];
    /* 0x2C30 */ u8 unk_2C30[0x2000];
    /* 0x4C30 */ FieldParticleNode *nodePool;
    /* 0x4C34 */ FieldParticleNode *freeNodeHead;
    /* 0x4C38 */ u8 unk_4C38[0x36A0];
    /* 0x82D8 */ void *vfxNceBank;
    /* 0x82DC */ void *vfxNmcBank;
    /* 0x82E0 */ u16 vfxId;
    /* 0x82E2 */ u16 templateCount;
    /* 0x82E4 */ u16 pathACount;
    /* 0x82E6 */ u16 pathBCount;
    /* 0x82E8 */ u16 frameCounter;
    /* 0x82EA */ u16 drawnCount;
    /* 0x82EC */ u16 activeNodeCount;
    /* 0x82EE */ u16 maxNodeCount;
} FieldParticleSystem;

STATIC_ASSERT(sizeof(FieldParticleSystem) == 0x82F0, FieldParticleSystem_size);

typedef struct FieldSpriteAnimFrame {
    /* 0x00 */ u16 cellIdx;
    /* 0x02 */ u16 duration;
    /* 0x04 */ s16 offsetX;
    /* 0x06 */ s16 offsetY;
    /* 0x08 */ s16 rotation;
    /* 0x0A */ s16 scaleX;
    /* 0x0C */ s16 scaleY;
} FieldSpriteAnimFrame;

STATIC_ASSERT(sizeof(FieldSpriteAnimFrame) == 0x0E, FieldSpriteAnimFrame_size);

extern FieldGfxState g_FieldGfxState;
extern MapSlotInfo g_MapSlotBankA[];
extern MapSlotInfo g_MapSlotBankB[];
extern FieldMapState g_FieldMapState;
extern FieldMapRenderState g_FieldMapRenderState;
extern FieldMapSubState g_FieldMapSubState;
extern u8 g_FieldMainPalWork[];
extern u8 g_FieldSubPalWork[];
extern u8 g_FieldMainPalBackup[];
extern u8 g_FieldSubPalBackup[];
extern FieldEffectWork g_FieldEffectWork[2];
extern FieldParticleSystem g_FieldParticleSys;
extern FieldParticleEmitter g_FieldParticleEmitters[20];

typedef struct FieldCellOam {
    /* 0x00 */ u8 y;
    /* 0x01 */ u8 attr0Hi;
    /* 0x02 */ u16 x : 9;
    /* 0x02 */ u16 attr1Hi : 7;
    /* 0x04 */ u16 tile : 10;
    /* 0x04 */ u16 prio : 2;
    /* 0x04 */ u16 pal : 4;
} FieldCellOam;

typedef struct FieldCellData {
    /* 0x00 */ u16 count;
    /* 0x02 */ FieldCellOam entries[1];
} FieldCellData;

typedef struct FieldOamSlot {
    /* 0x00 */ u16 attr0;
    /* 0x02 */ u16 attr1;
    /* 0x04 */ u16 attr2;
    /* 0x06 */ s16 scaleX;
    /* 0x08 */ s16 scaleY;
    /* 0x0A */ s16 rotation;
} FieldOamSlot;

typedef struct FieldOamSize {
    /* 0x00 */ u16 w;
    /* 0x02 */ u16 h;
} FieldOamSize;

extern u8 g_FieldMainBgWork[];
extern u8 g_FieldSubBgWork[];
extern u8 g_FieldEffPalBuf[];
extern u8 g_FieldVfxBankWork[];
extern FieldOamSlot g_FieldMainOamSlots[];
extern u8 g_FieldMainOamWork[];
extern FieldOamSlot g_FieldSubOamSlots[];
extern u8 g_FieldSubOamWork[];

FieldSpriteAnimFrame *FieldEffAnim_GetFrame(u16 animId, u16 frame);
s32 FieldEff_DrawAffineOamAnimMain(u16 animId, u16 frame, s16 unk2, u16 unk3, s16 x, s16 y, u16 unk6);

void Map_LoadEventData(u32 mapId, s32 type, void *dst);
void Map_OpenArchives(void);

#ifdef __cplusplus
}
#endif

#endif /* MAGICAL_STARSIGN_FIELD_MAP_H */

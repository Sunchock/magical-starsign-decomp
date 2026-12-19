/* Reverse emission order for mwccarm 1.2/sp4 */
#include "arm9_common.h"
#include "field_core.h"
#include "field_map.h"
#include "types.h"

typedef union BgTileEntry {
    u16 raw;
    struct {
        u16 rest : 12;
        u16 pal : 4;
    } bits;
} BgTileEntry;

typedef struct FieldPathHeader {
    union {
        u16 raw;
        struct {
            u16 active : 1;
            u16 rest : 15;
        } bits;
    } flags;
    u16 pointCount;
} FieldPathHeader;

typedef struct FieldHdmaWorkLayout {
    u8 unk_00000[0x26364];
    FieldParticlePoint *pathAPoints[30];
    u8 unk_263DC[0x28454 - 0x263DC];
    FieldParticlePoint *pathBPoints[30];
} FieldHdmaWorkLayout;

/* External functions */
void LZ_Decompress16(const void *src, void *dst);
void FieldEff_ReadFldPath(u32 id, void *dst);
void FieldEff_ReadFldVfxPath(u32 id, void *dst);
void FieldEff_ReadFldVfxEff(u32 id, void *dst);
void FieldEff_ReadFldVfxNmc(u32 id, void *dst);
void FieldEff_ReadFldVfxNce(u32 id, void *dst);
void FieldEff_ReadFldVfxNsc(u16 tileIdx, FieldEffectWork *work);
void FieldEff_ReadFldVfxNclSub(u32 id, s32 sub, void *dst);
void FieldEff_ReadFldVfxNcl(u32 id, void *dst);
void FieldEff_ReadFldVfxNcgSub(u32 id, s32 sub, void *dst);
void FieldEff_ReadFldVfxNcg(u32 id, void *dst);

/* External data */
extern u8 g_FieldHdmaWork[];
extern u8 data_ov000_02200428[];
extern u8 data_ov000_02204360[];
extern u8 data_ov000_02204f44[];
extern u8 data_ov000_02209360[];
extern FieldParticlePathEntry data_ov000_0222664c[];
extern FieldParticlePoint data_ov000_0222673c[];
extern FieldParticlePathEntry data_ov000_0222873c[];
extern FieldParticlePoint data_ov000_0222882c[];
extern u8 data_ov000_0222dd54[];
extern u8 data_ov000_0222de54[];
extern u8 data_ov000_0222f360[];
extern u8 data_ov000_0231e664[];
extern u8 data_ov000_0232e664[];

void FieldEff_LoadPack(u32 id, s32 loadObj, s32 loadBg, s32 loadSubBg, s32 loadTemplates, s32 loadPathA);
void FieldEff_LoadObjPalette(u32 id);
void FieldEff_LoadPathB(u32 id);
void FieldEff_UploadObjPalette(void);
void FieldEff_UploadMainBgTilemap32(const u16 *src);
void FieldEff_UploadMainBgTilemap24(const u16 *src);
void FieldEff_UploadSubBgTilemap32(const u16 *src);
void FieldEff_UploadSubBgTilemap24(const u16 *src);

void FieldEff_LoadPack(u32 id, s32 loadObj, s32 loadBg, s32 loadSubBg, s32 loadTemplates, s32 loadPathA) {
    void *buf;
    BOOL dualScreen;

    buf = Heap_Alloc(0x8800);
    if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
        dualScreen = TRUE;
    } else {
        dualScreen = FALSE;
    }

    g_FieldOverlayFlagA.unk_7C = (s16)id;
    g_FieldOverlayFlagB.flags_32.bit0 = 1;
    g_FieldOverlayFlagA.flags_8C.bit0 = 1;
    g_FieldOverlayFlagB.flags_32.bit1 = 0;
    g_FieldOverlayFlagA.flags_8C.bit1 = 0;
    g_FieldOverlayFlagB.flags_30.raw = (u16)id;
    if (dualScreen) {
        g_FieldOverlayFlagB.flags_32.bit1 = 1;
    }

    if (loadObj != 0) {
        void *pal;
        void *nce;
        void *nmc;

        FieldEff_ReadFldVfxNcg(id, buf);
        LZ_Decompress16(buf, (void *)0x06408000);
        if (dualScreen) {
            LZ_Decompress16(buf, (void *)0x06608000);
        }
        pal = data_ov000_0222dd54;
        FieldEff_ReadFldVfxNcl(id, pal);
        func_02002f34(data_ov000_02200428, pal, 0x1c, 0x80);
        if (dualScreen) {
            func_02002f34(data_ov000_02204f44, pal, 0x1c, 0x80);
        }
        nce = data_ov000_0231e664;
        FieldEff_ReadFldVfxNce(id, nce);
        nmc = data_ov000_0232e664;
        *(void **)(data_ov000_0222f360 + 0xc28) = nce;
        FieldEff_ReadFldVfxNmc(id, nmc);
        *(void **)(data_ov000_0222f360 + 0xc2c) = nmc;
    }

    if (loadBg != 0) {
        void *pal;

        FieldEff_ReadFldVfxNcgSub(id, 0, buf);
        LZ_Decompress16(buf, (void *)0x06000000);
        if (dualScreen) {
            if (loadSubBg != 0) {
                FieldEff_ReadFldVfxNcgSub(id, 1, buf);
            }
            LZ_Decompress16(buf, (void *)0x06200000);
        }
        pal = data_ov000_0222de54;
        FieldEff_ReadFldVfxNclSub(id, 0, pal);
        func_02002f34(data_ov000_02200428, pal, 0xc, 0x80);
        if (dualScreen) {
            if (loadSubBg != 0) {
                FieldEff_ReadFldVfxNclSub(id, 1, pal);
            }
            func_02002f34(data_ov000_02204f44, pal, 0xc, 0x80);
        }
        FieldEff_ReadFldVfxNsc((u16)(id << 3), (FieldEffectWork *)buf);
        FieldEff_UploadMainBgTilemap32((const u16 *)buf);
        if (dualScreen) {
            FieldEff_UploadSubBgTilemap32((const u16 *)buf);
        }
    }

    if (loadTemplates != 0) {
        FieldParticleTemplate *dst;
        const u8 *src;
        u16 i;

        FieldEff_ReadFldVfxEff(id, buf);
        dst = g_FieldParticleSys.templates;
        src = (const u8 *)buf;
        i = 0;
        do {
            if (!((const FieldParticleTemplate *)src)->flags_00.bits.bit0) {
                break;
            }
            Mem_Copy(src, dst, 0x6a);
            i++;
            g_FieldOverlayFlagA.templateCount++;
            dst->flags_68.bits.active = 1;
            dst++;
            src += 0x6a;
        } while (i < 20);
    }

    if (loadPathA != 0) {
        FieldParticlePoint *dstPoints;
        const FieldPathHeader *cur;
        u16 i;

        FieldEff_ReadFldVfxPath(id, buf);
        dstPoints = data_ov000_0222673c;
        cur = (const FieldPathHeader *)buf;
        i = 0;
        do {
            const FieldParticlePoint *pts;
            if (!cur->flags.bits.active) {
                break;
            }
            Mem_Copy(cur, &data_ov000_0222664c[i], sizeof(FieldParticlePathEntry));
            ((FieldHdmaWorkLayout *)g_FieldHdmaWork)->pathAPoints[i] = dstPoints;
            pts = (const FieldParticlePoint *)(cur + 1);
            Mem_Copy(pts, dstPoints, cur->pointCount * sizeof(FieldParticlePoint));
            i++;
            dstPoints += cur->pointCount;
            cur = (const FieldPathHeader *)(pts + cur->pointCount);
            g_FieldOverlayFlagA.pathACount++;
        } while (i < 30);
    }

    Heap_Free(buf);
}

void FieldEff_LoadObjPalette(u32 id) {
    void *pal = data_ov000_0222dd54;
    FieldEff_ReadFldVfxNcl(id, pal);
    func_02002f34(data_ov000_02200428, pal, 0x1c, 0x80);
}

void FieldEff_LoadPathB(u32 id) {
    FieldPathHeader *buf;
    const FieldPathHeader *cur;
    u16 i;
    FieldParticlePoint *dstPoints;

    cur = buf = (FieldPathHeader *)Heap_Alloc(0x2000);
    buf->flags.bits.active = 0;
    FieldEff_ReadFldPath(id, buf);
    g_FieldOverlayFlagA.pathBCount = 0;
    i = 0;
    dstPoints = data_ov000_0222882c;
    do {
        const FieldParticlePoint *pts;
        if (!cur->flags.bits.active) {
            break;
        }
        Mem_Copy(cur, &data_ov000_0222873c[i], sizeof(FieldParticlePathEntry));
        ((FieldHdmaWorkLayout *)g_FieldHdmaWork)->pathBPoints[i] = dstPoints;
        pts = (const FieldParticlePoint *)(cur + 1);
        Mem_Copy(pts, dstPoints, cur->pointCount * sizeof(FieldParticlePoint));
        dstPoints += cur->pointCount;
        cur = (const FieldPathHeader *)(pts + cur->pointCount);
        g_FieldOverlayFlagA.pathBCount++;
        i++;
    } while (i < 30);
    Heap_Free(buf);
}

void FieldEff_UploadObjPalette(void) {
    BOOL dualScreen;
    void *pal;

    if (!g_FieldOverlayFlagA.flags_8C.bit0) {
        return;
    }
    if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
        dualScreen = TRUE;
    } else {
        dualScreen = FALSE;
    }
    pal = data_ov000_0222dd54;
    func_02002f34(data_ov000_02200428, pal, 0x1c, 0x80);
    if (dualScreen) {
        func_02002f34(data_ov000_02204f44, pal, 0x1c, 0x80);
    }
}

void FieldEff_UploadMainBgTilemap32(const u16 *src) {
    BgTileEntry *dst;
    u16 y;
    u16 x;

    dst = (BgTileEntry *)Gx2d_GetBgTilePtr(data_ov000_02200428, 0, 0, 0);
    y = 0;
    do {
        x = 0;
        do {
            dst[x].raw = src[x];
            dst[x].bits.pal += 12;
            x++;
        } while (x < 32);
        src += 32;
        dst += 32;
        y++;
    } while (y < 32);
    dst = (BgTileEntry *)Gx2d_GetBgTilePtr(data_ov000_02200428, 0, 0, 0);
    Mem_Copy(dst, (u8 *)dst + 0x800, 0x800);
    *(u32 *)(data_ov000_02204360 + 0xbc8) = 1;
}

void FieldEff_UploadMainBgTilemap24(const u16 *src) {
    const u16 *base;
    BgTileEntry *dst;
    u16 y;
    u16 x;

    base = src;
    dst = (BgTileEntry *)Gx2d_GetBgTilePtr(data_ov000_02200428, 0, 0, 0);
    y = 0;
    do {
        x = 0;
        do {
            dst[x].raw = src[x];
            dst[x].bits.pal += 12;
            x++;
        } while (x < 32);
        src += 32;
        dst += 32;
        y++;
    } while (y < 24);
    src = base;
    y = 0;
    do {
        x = 0;
        do {
            dst[x].raw = src[x];
            dst[x].bits.pal += 12;
            x++;
        } while (x < 32);
        src += 32;
        dst += 32;
        y++;
    } while (y < 8);
    *(u32 *)(data_ov000_02204360 + 0xbc8) = 1;
}

void FieldEff_UploadSubBgTilemap32(const u16 *src) {
    BgTileEntry *dst;
    u16 y;
    u16 x;

    dst = (BgTileEntry *)Gx2d_GetBgTilePtr(data_ov000_02204f44, 0, 0, 0);
    y = 0;
    do {
        x = 0;
        do {
            dst[x].raw = src[x];
            dst[x].bits.pal += 12;
            x++;
        } while (x < 32);
        src += 32;
        dst += 32;
        y++;
    } while (y < 32);
    dst = (BgTileEntry *)Gx2d_GetBgTilePtr(data_ov000_02204f44, 0, 0, 0);
    Mem_Copy(dst, (u8 *)dst + 0x800, 0x800);
    *(u32 *)(data_ov000_02209360 + 0x6e4) = 1;
}

void FieldEff_UploadSubBgTilemap24(const u16 *src) {
    const u16 *base;
    BgTileEntry *dst;
    u16 y;
    u16 x;

    base = src;
    dst = (BgTileEntry *)Gx2d_GetBgTilePtr(data_ov000_02204f44, 0, 0, 0);
    y = 0;
    do {
        x = 0;
        do {
            dst[x].raw = src[x];
            dst[x].bits.pal += 12;
            x++;
        } while (x < 32);
        src += 32;
        dst += 32;
        y++;
    } while (y < 24);
    src = base;
    y = 0;
    do {
        x = 0;
        do {
            dst[x].raw = src[x];
            dst[x].bits.pal += 12;
            x++;
        } while (x < 32);
        src += 32;
        dst += 32;
        y++;
    } while (y < 8);
    *(u32 *)(data_ov000_02209360 + 0x6e4) = 1;
}

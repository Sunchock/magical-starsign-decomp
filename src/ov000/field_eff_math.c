/* Reverse emission order for mwccarm 1.2/sp4 */
#include "arm9_common.h"
#include "field_core.h"
#include "field_map.h"
#include "game_state.h"
#include "gfx.h"
#include "types.h"

extern void LZ_Decompress16(const void *src, void *dst);
extern u32 HW_Sqrt(u32 val);
extern void FieldEff_ReadFldEffEff(s32 index, void *dst);
extern void FieldEff_ReadFldEffNce(s32 index, void *dst);
extern void FieldEff_ReadFldEffNcg(s32 index, void *dst);
extern void FieldEff_ReadFldEffNcl(s32 index, void *dst);
extern void FieldEff_ReadFldEffNmc(s32 index, void *dst);
extern void FieldEff_ReadFldEffPath(s32 index, void *dst);

extern u8 data_ov000_0231e664[];
extern u8 data_ov000_0232e664[];
extern u8 data_ov000_0222d360[];
extern FieldParticlePoint data_ov000_0222673c[];
extern FieldParticlePathEntry data_ov000_0222664c[];
extern u8 g_FieldHdmaWork[];

u32 FieldEff_RandMod(s32 max) {
    return (u32)HW_DivMod(Anim_RandU16(), max) & 0x7FFFFFFF;
}

s32 FieldEff_RandSignedMod(s32 max) {
    s32 val = HW_DivMod(Anim_RandU16(), max);
    if ((LCG_Next() & 1) == 0) {
        val = -val;
    }
    return val;
}

s32 FieldEff_RandSignedByte(void) {
    s32 val = HW_DivMod(RNG_Next(), 0x100);
    if ((LCG_Next() & 1) == 0) {
        val = -val;
    }
    return val;
}

s32 Math_PingPongLerp(s32 a, s32 b, s32 t, s32 tMax) {
    s32 rem;
    if (tMax == 0) {
        return a;
    }
    if ((HW_Div(t, tMax) & 1) != 0) {
        s32 tmp = a;
        a = b;
        b = tmp;
    }
    rem = HW_DivMod(t, tMax);
    return HW_Div(a * (tMax - rem) + b * rem, tMax);
}

u32 Vec3l_Length(const s32 *v) {
    return HW_Sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void Vec3l_Normalize(s32 *v) {
    s32 len = Vec3l_Length(v);
    v[0] = HW_Div(v[0], len);
    v[1] = HW_Div(v[1], len);
    v[2] = HW_Div(v[2], len);
}

u16 FieldEff_RandRangeU16(const u16 *range) {
    u16 min = range[0];
    u16 max = range[1];
    if (min == max) {
        return min;
    }
    if (min > max) {
        return max + HW_DivMod(RNG_Next(), min - max);
    }
    return min + HW_DivMod(RNG_Next(), max - min);
}

typedef struct FieldEffPathHeader {
    u16 active : 1;
    u16 rest : 15;
    u16 pointCount;
} FieldEffPathHeader;

void FieldEff_LoadEffectPack(s32 id) {
    void *buf;
    BOOL dualScreen;
    u8 *palBuf;
    u8 *nceBuf;
    u8 *nmcBuf;

    buf = Heap_Alloc(0x8000);
    if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
        dualScreen = TRUE;
    } else {
        dualScreen = FALSE;
    }

    g_FieldOverlayFlagA.flags_8C.bit0 = 1;
    g_FieldOverlayFlagB.flags_30.raw = id;
    g_FieldOverlayFlagB.flags_32.bit0 = 1;
    g_FieldOverlayFlagA.flags_8C.bit1 = 0;
    g_FieldOverlayFlagB.flags_32.bit1 = 0;
    g_FieldOverlayFlagA.unk_7C = id;
    if (dualScreen) {
        g_FieldOverlayFlagA.flags_8C.bit1 = 1;
    }

    FieldEff_ReadFldEffNcg(id, buf);
    LZ_Decompress16(buf, (void *)0x06408000);
    if (dualScreen) {
        LZ_Decompress16(buf, (void *)0x06608000);
    }

    palBuf = g_FieldEffPalBuf;
    FieldEff_ReadFldEffNcl(id, palBuf);
    func_02002f34(g_FieldMainBgWork, palBuf, 0x1C, 0x80);
    if (dualScreen) {
        func_02002f34(g_FieldSubBgWork, palBuf, 0x1C, 0x80);
    }

    nceBuf = data_ov000_0231e664;
    FieldEff_ReadFldEffNce(id, nceBuf);
    *(void **)(data_ov000_0222d360 + 0xB74) = nceBuf;
    nmcBuf = data_ov000_0232e664;
    FieldEff_ReadFldEffNmc(id, nmcBuf);
    *(void **)(data_ov000_0222d360 + 0xB78) = nmcBuf;

    FieldEff_ReadFldEffEff(id, buf);
    {
        u8 *src = (u8 *)buf;
        FieldParticleTemplate *tmpl = g_FieldParticleSys.templates;
        u16 i = 0;
        do {
            if (!((FieldParticleTemplate *)src)->flags_00.bits.bit0) {
                break;
            }
            Mem_Copy(src, tmpl, 0x6A);
            g_FieldOverlayFlagA.templateCount++;
            tmpl->flags_68.bits.active = 1;
            tmpl++;
            src += 0x6A;
        } while (++i < 20);
    }

    ((FieldEffPathHeader *)buf)->active = 0;
    FieldEff_ReadFldEffPath(id, buf);
    {
        FieldParticlePoint *dstPoints = data_ov000_0222673c;
        u16 i = 0;
        FieldEffPathHeader *entry = (FieldEffPathHeader *)buf;
        do {
            FieldParticlePoint *points;
            if (!entry->active) {
                break;
            }
            Mem_Copy(entry, &data_ov000_0222664c[i], sizeof(FieldEffPathHeader));
            *(FieldParticlePoint **)(g_FieldHdmaWork + i * 4 + 0x26364) = dstPoints;
            points = (FieldParticlePoint *)(entry + 1);
            Mem_Copy(points, dstPoints, entry->pointCount * sizeof(FieldParticlePoint));
            {
                u16 count = entry->pointCount;
                dstPoints += count;
                entry = (FieldEffPathHeader *)(points + count);
            }
            g_FieldOverlayFlagA.pathACount++;
        } while (++i < 30);
    }

    Heap_Free(buf);
}

void FieldEff_LoadSubBgGraphics(s32 id) {
    void *buf = Heap_Alloc(0x8000);
    u8 *palBuf;
    g_FieldOverlayFlagA.flags_8C.bit1 = 1;
    FieldEff_ReadFldEffNcg(id, buf);
    LZ_Decompress16(buf, (void *)0x06608000);
    palBuf = g_FieldEffPalBuf;
    FieldEff_ReadFldEffNcl(id, palBuf);
    func_02002f34(g_FieldSubBgWork, palBuf, 0x1C, 0x80);
    Heap_Free(buf);
}

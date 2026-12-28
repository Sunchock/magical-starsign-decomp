#include "ov010_snapshot.h"

typedef struct Ov010BgReg {
    u16 b0_2 : 3;
    u16 b3_5 : 3;
    u16 b6_8 : 3;
    u16 b9_11 : 3;
    u16 b12_15 : 4;
    u16 pad;
} Ov010BgReg;

typedef struct Ov010BgFlags {
    u16 b0 : 1;
    u16 b1 : 1;
    u16 b2 : 1;
    u16 rest : 13;
    u8 unk_02[0x36];
} Ov010BgFlags;

typedef struct Ov010BgScroll {
    u16 h0;
    u16 h1;
    u16 h2;
    u16 h3;
    u16 h4;
    u16 h5;
    u8 unk_0C[0x2C];
} Ov010BgScroll;

typedef struct Ov010ObjFlags20 {
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4_8 : 5;
    u32 b9_12 : 4;
    u32 rest : 19;
    u8 unk_04[0x14];
} Ov010ObjFlags20;

typedef struct Ov010ObjFlags40 {
    u16 b0 : 1;
    u16 b1 : 1;
    u16 b2 : 1;
    u16 b3 : 1;
    u16 b4_8 : 5;
    u16 b9_12 : 4;
    u16 rest : 3;
    u16 pad;
} Ov010ObjFlags40;

typedef struct Ov010ObjFlags14 {
    u16 b0 : 1;
    u16 b1 : 1;
    u16 pad0 : 1;
    u16 b3_7 : 5;
    u16 rest : 8;
    u8 unk_02[0x0E];
} Ov010ObjFlags14;

typedef struct Ov010ObjEntry14 {
    u8 data[0x20];
    u16 b0 : 1;
    u16 b1 : 1;
    u16 b2_5 : 4;
    u16 rest : 10;
    u8 unk_22[6];
} Ov010ObjEntry14;

typedef struct Ov010ObjSmallFlags {
    u16 b0 : 1;
    u16 b1_5 : 5;
    u16 b6_10 : 5;
    u16 b11_13 : 3;
    u16 rest : 2;
    u16 unk_02;
    u16 unk_04;
} Ov010ObjSmallFlags;

typedef struct Ov010ObjSmallData {
    u16 val;
    u8 b2;
    u8 b3;
    u16 pad;
} Ov010ObjSmallData;

typedef struct Ov010PackedBg {
    u16 h[6];
    u16 b0 : 1;
    u16 b1 : 1;
    u16 b2 : 1;
    u16 rest : 13;
} Ov010PackedBg;

typedef struct Ov010PackedObj20 {
    u16 val;
    u16 b0 : 1;
    u16 b1 : 1;
    u16 b2 : 1;
    u16 b3 : 1;
    u16 b4_8 : 5;
    u16 b9_12 : 4;
    u16 rest : 3;
} Ov010PackedObj20;

typedef struct Ov010PackedObj14 {
    u16 val;
    u16 b0 : 1;
    u16 b1_5 : 5;
    u16 b6 : 1;
    u16 rest : 9;
} Ov010PackedObj14;

typedef struct Ov010PackedEntry14 {
    u8 data[0x20];
    u16 b0 : 1;
    u16 b1 : 1;
    u16 b2_5 : 4;
    u16 rest : 10;
    u16 pad;
} Ov010PackedEntry14;

typedef struct Ov010PackedSmall {
    u16 val;
    u8 b2;
    u8 b3;
    u16 b0 : 1;
    u16 b1_5 : 5;
    u16 b6_10 : 5;
    u16 b11_13 : 3;
    u16 rest : 2;
} Ov010PackedSmall;

typedef struct Ov010PackedFieldObjects {
    Ov010PackedBg bgA[3];
    Ov010PackedBg bgB[3];
    Ov010PackedObj20 listA[0x14];
    Ov010PackedObj20 listB[0x14];
    Ov010PackedObj20 listC[0x28];
    Ov010PackedObj20 listD[0x28];
    Ov010PackedObj14 listE[0x14];
    Ov010PackedObj14 listF[0x14];
    Ov010PackedEntry14 listG[0x0E];
    Ov010PackedEntry14 listH[0x0E];
    Ov010PackedSmall listI[10];
    Ov010PackedSmall listJ[10];
    u16 tailA[6];
    u8 bitsA[4];
    u16 bitsB[4];
    s16 tailB[5];
    u16 tailB9 : 1;
    u16 tailB10 : 1;
    u16 tailRest : 14;
} Ov010PackedFieldObjects;

typedef struct Ov010BitFlagEntry {
    u32 pad0;
    struct {
        u32 unk_0_22 : 23;
        u32 b23 : 1;
        u32 unk_24_30 : 7;
        u32 b31 : 1;
    } flags;
    u32 pad8;
} Ov010BitFlagEntry;

extern Ov010BgFlags g_BgLayerBankAFlags[];
extern Ov010BgFlags g_BgLayerBankBFlags[];
extern Ov010ObjFlags20 data_0217e8b0[];
extern Ov010ObjFlags20 data_0217ea90[];
extern Ov010ObjFlags40 data_0217ec5e[];
extern Ov010ObjFlags40 data_0217ecfe[];
extern Ov010ObjFlags14 data_0217f000[];
extern Ov010ObjFlags14 data_0217f140[];
extern Ov010ObjEntry14 data_0217f274[];
extern Ov010ObjFlags14 data_0217f298[];
extern Ov010ObjEntry14 data_0217f4a4[];
extern Ov010ObjFlags14 data_0217f4c8[];
extern u8 g_FieldCtrlState[];
extern Ov010ObjSmallFlags data_0217f6d8[];
extern Ov010ObjSmallFlags data_0217f714[];
extern u8 g_FieldMapState[];
extern Ov010BitFlagEntry data_0233b7c4[];
extern Ov010BitFlagEntry data_0233b8f0[];

void Ov010_PackFieldObjects(Ov010PackedFieldObjects *dst) {
    u16 i;
    u16 j;
    Ov010BgFlags *bgFlagsA = g_BgLayerBankAFlags;
    Ov010BgFlags *bgFlagsB = g_BgLayerBankBFlags;
    Ov010BgReg *regA = (Ov010BgReg *)((u8 *)&g_FieldGfxState + 0x10);
    Ov010BgReg *regB = (Ov010BgReg *)((u8 *)&g_FieldGfxState + 0x24);
    Ov010BgScroll *scrollA = (Ov010BgScroll *)((u8 *)&g_FieldGfxState + 0x2A09C);
    Ov010BgScroll *scrollB = (Ov010BgScroll *)((u8 *)&g_FieldGfxState + 0x2A144);
    u8 *fb = (u8 *)&g_FieldGfxState;

    for (i = 0; i < 3; i++) {
        if (regA[i].b6_8 == 3 && ((regA[i].b0_2 + 1) * 0x100) == 0x100) {
            scrollA[i].h0 = 0;
            scrollA[i].h2 = 0;
            scrollA[i].h4 = 0;
        }
        if (regA[i].b9_11 == 3 && ((regA[i].b3_5 + 1) * 0xC0) == 0x100) {
            scrollA[i].h1 = 0;
            scrollA[i].h3 = 0;
            scrollA[i].h5 = 0;
        }
        if (regB[i].b6_8 == 3 && ((regB[i].b0_2 + 1) * 0x100) == 0x100) {
            scrollB[i].h0 = 0;
            scrollB[i].h2 = 0;
            scrollB[i].h4 = 0;
        }
        if (regB[i].b9_11 == 3 && ((regB[i].b3_5 + 1) * 0xC0) == 0x100) {
            scrollB[i].h1 = 0;
            scrollB[i].h3 = 0;
            scrollB[i].h5 = 0;
        }

        dst->bgA[i].b0 = bgFlagsA[i].b0;
        dst->bgA[i].b1 = bgFlagsA[i].b1;
        dst->bgA[i].b2 = bgFlagsA[i].b2;
        dst->bgB[i].b0 = bgFlagsB[i].b0;
        dst->bgB[i].b1 = bgFlagsB[i].b1;
        dst->bgB[i].b2 = bgFlagsB[i].b2;

        dst->bgA[i].h[0] = scrollA[i].h0;
        dst->bgA[i].h[1] = scrollA[i].h1;
        dst->bgA[i].h[2] = scrollA[i].h2;
        dst->bgA[i].h[3] = scrollA[i].h3;
        dst->bgA[i].h[4] = scrollA[i].h4;
        dst->bgA[i].h[5] = scrollA[i].h5;

        dst->bgB[i].h[0] = scrollB[i].h0;
        dst->bgB[i].h[1] = scrollB[i].h1;
        dst->bgB[i].h[2] = scrollB[i].h2;
        dst->bgB[i].h[3] = scrollB[i].h3;
        dst->bgB[i].h[4] = scrollB[i].h4;
        dst->bgB[i].h[5] = scrollB[i].h5;
    }

    for (i = 0; i < 0x14; i++) {
        Ov010ObjFlags20 *fA = data_0217e8b0;
        Ov010ObjFlags20 *fB = data_0217ea90;
        dst->listA[i].b0 = fA[i].b0;
        dst->listA[i].b1 = fA[i].b1;
        dst->listA[i].b2 = fA[i].b2;
        dst->listA[i].b3 = fA[i].b3;
        dst->listA[i].b4_8 = fA[i].b4_8;
        dst->listA[i].b9_12 = fA[i].b9_12;
        dst->listA[i].val = *(u16 *)(fb + 0x2B24C + i * 0x18);

        dst->listB[i].b0 = fB[i].b0;
        dst->listB[i].b1 = fB[i].b1;
        dst->listB[i].b2 = fB[i].b2;
        dst->listB[i].b3 = fB[i].b3;
        dst->listB[i].b4_8 = fB[i].b4_8;
        dst->listB[i].b9_12 = fB[i].b9_12;
        dst->listB[i].val = *(u16 *)(fb + 0x2B42C + i * 0x18);
    }

    for (i = 0; i < 0x28; i++) {
        Ov010ObjFlags40 *fC = data_0217ec5e;
        Ov010ObjFlags40 *fD = data_0217ecfe;
        dst->listC[i].b0 = fC[i].b0;
        dst->listC[i].b1 = fC[i].b1;
        dst->listC[i].b2 = fC[i].b2;
        dst->listC[i].b3 = fC[i].b3;
        dst->listC[i].b4_8 = fC[i].b4_8;
        dst->listC[i].b9_12 = fC[i].b9_12;
        dst->listC[i].val = *(u16 *)(fb + 0x2B5FC + i * 4);

        dst->listD[i].b0 = fD[i].b0;
        dst->listD[i].b1 = fD[i].b1;
        dst->listD[i].b2 = fD[i].b2;
        dst->listD[i].b3 = fD[i].b3;
        dst->listD[i].b4_8 = fD[i].b4_8;
        dst->listD[i].b9_12 = fD[i].b9_12;
        dst->listD[i].val = *(u16 *)(fb + 0x2B69C + i * 4);
    }

    for (i = 0; i < 0x14; i++) {
        Ov010ObjFlags14 *fE = data_0217f000;
        Ov010ObjFlags14 *fF = data_0217f140;
        dst->listE[i].b0 = fE[i].b0;
        dst->listE[i].b6 = fE[i].b1;
        dst->listE[i].b1_5 = fE[i].b3_7;
        dst->listE[i].val = *(u16 *)(fb + 0x2B99C + i * 0x10);

        dst->listF[i].b0 = fF[i].b0;
        dst->listF[i].b6 = fF[i].b1;
        dst->listF[i].b1_5 = fF[i].b3_7;
        dst->listF[i].val = *(u16 *)(fb + 0x2BADC + i * 0x10);
    }

    for (i = 0; i < 0x0E; i++) {
        Ov010ObjEntry14 *eG = data_0217f274;
        Ov010ObjEntry14 *eH = data_0217f4a4;
        Ov010ObjEntry14 *fG = (Ov010ObjEntry14 *)((u8 *)data_0217f298 - 0x20);
        Ov010ObjEntry14 *fH = (Ov010ObjEntry14 *)((u8 *)data_0217f4c8 - 0x20);
        dst->listG[i].b0 = fG[i].b0;
        dst->listG[i].b1 = fG[i].b1;
        dst->listG[i].b2_5 = fG[i].b2_5;

        dst->listH[i].b0 = fH[i].b0;
        dst->listH[i].b1 = fH[i].b1;
        dst->listH[i].b2_5 = fH[i].b2_5;

        Mem_Copy(eG[i].data, dst->listG[i].data, 0x20);
        Mem_Copy(eH[i].data, dst->listH[i].data, 0x20);
    }

    for (i = 0; i < 10; i++) {
        Ov010ObjSmallFlags *sI = data_0217f6d8;
        Ov010ObjSmallFlags *sJ = data_0217f714;
        Ov010ObjSmallData *dI = (Ov010ObjSmallData *)(fb + 0x2C074);
        Ov010ObjSmallData *dJ = (Ov010ObjSmallData *)(fb + 0x2C0B0);

        dst->listI[i].b0 = sI[i].b0;
        dst->listI[i].val = dI[i].val;
        dst->listI[i].b2 = dI[i].b2;
        dst->listI[i].b3 = dI[i].b3;
        dst->listI[i].b1_5 = sI[i].b1_5;
        dst->listI[i].b6_10 = sI[i].b6_10;
        dst->listI[i].val = dI[i].val;
        dst->listI[i].b11_13 = sI[i].b11_13;

        dst->listJ[i].b0 = sJ[i].b0;
        dst->listJ[i].val = dJ[i].val;
        dst->listJ[i].b2 = dJ[i].b2;
        dst->listJ[i].b3 = dJ[i].b3;
        dst->listJ[i].b1_5 = sJ[i].b1_5;
        dst->listJ[i].b6_10 = sJ[i].b6_10;
        dst->listJ[i].val = dJ[i].val;
        dst->listJ[i].b11_13 = sJ[i].b11_13;
    }

    dst->tailA[0] = *(u16 *)(g_FieldCtrlState + 0xEC);
    dst->tailA[1] = *(u16 *)(g_FieldCtrlState + 0xEE);
    dst->tailA[2] = *(u16 *)(g_FieldCtrlState + 0xF0);
    dst->tailA[3] = *(u16 *)(g_FieldCtrlState + 0xF2);
    dst->tailA[4] = *(u16 *)(g_FieldCtrlState + 0xF4);
    dst->tailA[5] = *(u16 *)(g_FieldCtrlState + 0xF6);

    for (i = 0; i < 4; i++) {
        dst->bitsA[i] = 0;
        dst->bitsB[i] = 0;
        for (j = 0; j < 8; j++) {
            dst->bitsA[i] |= data_0233b7c4[i * 8 + j].flags.b23 << j;
            dst->bitsB[i] |= data_0233b8f0[i * 8 + j].flags.b31 << j;
        }
    }

    dst->tailB[0] = *(u16 *)(g_FieldMapState + 8);
    dst->tailB[1] = *(u16 *)(g_FieldMapState + 10);
    dst->tailB[2] = *(u16 *)(g_FieldMapState + 0x10);
    dst->tailB[3] = *(s16 *)(g_FieldMapState + 0x26);
    dst->tailB[4] = *(s16 *)(g_FieldMapState + 0x28);
    dst->tailB9 = (*(u32 *)(g_FieldCtrlState + 0x12C) >> 9) & 1;
    dst->tailB10 = (*(u32 *)(g_FieldCtrlState + 0x12C) >> 10) & 1;
}

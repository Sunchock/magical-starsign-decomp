#include "ov010_snapshot.h"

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
    u8 bitsB[4];
    s16 tailB[5];
    u16 tailB9 : 1;
    u16 tailB10 : 1;
    u16 tailRest : 14;
} Ov010PackedFieldObjects;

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
extern u8 data_02185560[];
extern u8 data_02185580[];

typedef struct Ov010TailFlags {
    u32 unk_0_8 : 9;
    u32 b9 : 1;
    u32 b10 : 1;
    u32 unk_11_31 : 21;
} Ov010TailFlags;

void Ov010_UnpackFieldObjects(Ov010PackedFieldObjects *src) {
    u16 i;
    u16 j;
    Ov010BgFlags *bgFlagsA = g_BgLayerBankAFlags;
    Ov010BgFlags *bgFlagsB = g_BgLayerBankBFlags;
    Ov010BgScroll *scrollA = (Ov010BgScroll *)((u8 *)&g_FieldGfxState + 0x2A09C);
    Ov010BgScroll *scrollB = (Ov010BgScroll *)((u8 *)&g_FieldGfxState + 0x2A144);
    u8 *fb = (u8 *)&g_FieldGfxState;
    u8 *pA;
    u8 *pB;

    for (i = 0; i < 3; i++) {
        bgFlagsA[i].b0 = src->bgA[i].b0;
        bgFlagsA[i].b1 = src->bgA[i].b1;
        bgFlagsA[i].b2 = src->bgA[i].b2;
        bgFlagsB[i].b0 = src->bgB[i].b0;
        bgFlagsB[i].b1 = src->bgB[i].b1;
        bgFlagsB[i].b2 = src->bgB[i].b2;

        scrollA[i].h0 = src->bgA[i].h[0];
        scrollA[i].h1 = src->bgA[i].h[1];
        scrollA[i].h2 = src->bgA[i].h[2];
        scrollA[i].h3 = src->bgA[i].h[3];
        scrollA[i].h4 = src->bgA[i].h[4];
        scrollA[i].h5 = src->bgA[i].h[5];

        scrollB[i].h0 = src->bgB[i].h[0];
        scrollB[i].h1 = src->bgB[i].h[1];
        scrollB[i].h2 = src->bgB[i].h[2];
        scrollB[i].h3 = src->bgB[i].h[3];
        scrollB[i].h4 = src->bgB[i].h[4];
        scrollB[i].h5 = src->bgB[i].h[5];
    }

    for (i = 0; i < 0x14; i++) {
        Ov010ObjFlags20 *fA = data_0217e8b0;
        Ov010ObjFlags20 *fB = data_0217ea90;
        fA[i].b0 = src->listA[i].b0;
        fA[i].b1 = src->listA[i].b1;
        fA[i].b2 = src->listA[i].b2;
        fA[i].b3 = src->listA[i].b3;
        fA[i].b4_8 = src->listA[i].b4_8;
        fA[i].b9_12 = src->listA[i].b9_12;
        *(u16 *)(fb + 0x2B24C + i * 0x18) = src->listA[i].val;

        fB[i].b0 = src->listB[i].b0;
        fB[i].b1 = src->listB[i].b1;
        fB[i].b2 = src->listB[i].b2;
        fB[i].b3 = src->listB[i].b3;
        fB[i].b4_8 = src->listB[i].b4_8;
        fB[i].b9_12 = src->listB[i].b9_12;
        *(u16 *)(fb + 0x2B42C + i * 0x18) = src->listB[i].val;
    }

    for (i = 0; i < 0x28; i++) {
        Ov010ObjFlags40 *fC = data_0217ec5e;
        Ov010ObjFlags40 *fD = data_0217ecfe;
        fC[i].b0 = src->listC[i].b0;
        fC[i].b1 = src->listC[i].b1;
        fC[i].b2 = src->listC[i].b2;
        fC[i].b3 = src->listC[i].b3;
        fC[i].b4_8 = src->listC[i].b4_8;
        fC[i].b9_12 = src->listC[i].b9_12;
        *(u16 *)(fb + 0x2B5FC + i * 4) = src->listC[i].val;

        fD[i].b0 = src->listD[i].b0;
        fD[i].b1 = src->listD[i].b1;
        fD[i].b2 = src->listD[i].b2;
        fD[i].b3 = src->listD[i].b3;
        fD[i].b4_8 = src->listD[i].b4_8;
        fD[i].b9_12 = src->listD[i].b9_12;
        *(u16 *)(fb + 0x2B69C + i * 4) = src->listD[i].val;
    }

    for (i = 0; i < 0x14; i++) {
        Ov010ObjFlags14 *fE = data_0217f000;
        Ov010ObjFlags14 *fF = data_0217f140;
        fE[i].b0 = src->listE[i].b0;
        fE[i].b1 = src->listE[i].b6;
        fE[i].b3_7 = src->listE[i].b1_5;
        *(u16 *)(fb + 0x2B99C + i * 0x10) = src->listE[i].val;

        fF[i].b0 = src->listF[i].b0;
        fF[i].b1 = src->listF[i].b6;
        fF[i].b3_7 = src->listF[i].b1_5;
        *(u16 *)(fb + 0x2BADC + i * 0x10) = src->listF[i].val;
    }

    for (i = 0; i < 0x0E; i++) {
        Ov010ObjEntry14 *eG = data_0217f274;
        Ov010ObjEntry14 *eH = data_0217f4a4;
        Ov010ObjEntry14 *fG = (Ov010ObjEntry14 *)((u8 *)data_0217f298 - 0x20);
        Ov010ObjEntry14 *fH = (Ov010ObjEntry14 *)((u8 *)data_0217f4c8 - 0x20);
        fG[i].b0 = src->listG[i].b0;
        fG[i].b1 = src->listG[i].b1;
        fG[i].b2_5 = src->listG[i].b2_5;

        fH[i].b0 = src->listH[i].b0;
        fH[i].b1 = src->listH[i].b1;
        fH[i].b2_5 = src->listH[i].b2_5;

        Mem_Copy(src->listG[i].data, eG[i].data, 0x20);
        Mem_Copy(src->listH[i].data, eH[i].data, 0x20);
    }

    for (i = 0; i < 10; i++) {
        Ov010ObjSmallFlags *sI = data_0217f6d8;
        Ov010ObjSmallFlags *sJ = data_0217f714;
        Ov010ObjSmallData *dI = (Ov010ObjSmallData *)(fb + 0x2C074);
        Ov010ObjSmallData *dJ = (Ov010ObjSmallData *)(fb + 0x2C0B0);

        sI[i].b0 = src->listI[i].b0;
        dI[i].val = src->listI[i].val;
        dI[i].b2 = src->listI[i].b2;
        dI[i].b3 = src->listI[i].b3;
        sI[i].b1_5 = src->listI[i].b1_5;
        sI[i].b6_10 = src->listI[i].b6_10;
        dI[i].val = src->listI[i].val;
        sI[i].b11_13 = src->listI[i].b11_13;

        sJ[i].b0 = src->listJ[i].b0;
        dJ[i].val = src->listJ[i].val;
        dJ[i].b2 = src->listJ[i].b2;
        dJ[i].b3 = src->listJ[i].b3;
        sJ[i].b1_5 = src->listJ[i].b1_5;
        sJ[i].b6_10 = src->listJ[i].b6_10;
        dJ[i].val = src->listJ[i].val;
        sJ[i].b11_13 = src->listJ[i].b11_13;
    }

    *(u16 *)(g_FieldCtrlState + 0xEC) = src->tailA[0];
    *(u16 *)(g_FieldCtrlState + 0xEE) = src->tailA[1];
    *(u16 *)(g_FieldCtrlState + 0xF0) = src->tailA[2];
    *(u16 *)(g_FieldCtrlState + 0xF2) = src->tailA[3];
    *(u16 *)(g_FieldCtrlState + 0xF4) = src->tailA[4];
    *(u16 *)(g_FieldCtrlState + 0xF6) = src->tailA[5];

    pA = data_02185560;
    pB = data_02185580;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            *pA++ = (src->bitsA[i] >> j) & 1;
            *pB++ = (src->bitsB[i] >> j) & 1;
        }
    }

    *(u16 *)(g_FieldMapState + 8) = src->tailB[0];
    *(u16 *)(g_FieldMapState + 10) = src->tailB[1];
    *(u16 *)(g_FieldMapState + 0x10) = src->tailB[2];
    *(s16 *)(g_FieldMapState + 0x26) = src->tailB[3];
    *(s16 *)(g_FieldMapState + 0x28) = src->tailB[4];
    ((Ov010TailFlags *)(g_FieldCtrlState + 0x12C))->b9 = src->tailB9;
    ((Ov010TailFlags *)(g_FieldCtrlState + 0x12C))->b10 = src->tailB10;
}

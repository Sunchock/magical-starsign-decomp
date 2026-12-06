#include "types.h"

typedef struct Ov010FieldBlock {
    u8 unk_00[0x2EA7E];
    u8 arrA[6];
    u8 arrB[8];
} Ov010FieldBlock;

typedef struct Ov010Src2060 {
    u8 unk_00[0x8C];
    u16 unk_8C;
    u16 unk_8E;
    u8 unk_90[4];
    s16 unk_94;
    u16 unk_96;
    struct {
        u16 b0 : 1;
        u16 b1_2 : 2;
        u16 b3 : 1;
        u16 b4 : 1;
        u16 b5 : 1;
        u16 rest : 10;
    } flags;
} Ov010Src2060;

typedef struct Ov010Entry3 {
    u16 a;
    u16 b;
    u16 c;
} Ov010Entry3;

typedef struct Ov010Entry4 {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
} Ov010Entry4;

typedef struct Ov010Dst58ac {
    Ov010Entry3 entries[0x60];
    u8 arrA[6];
    u8 arrB[8];
    u16 unk_24E;
    u16 unk_250;
    s16 unk_252;
    u16 unk_254;
    struct {
        u16 b0 : 1;
        u16 b1 : 1;
        u16 b2 : 1;
        u16 b3 : 1;
        u16 rest : 12;
    } flags;
} Ov010Dst58ac;

extern void Mem_Copy(const void *src, void *dst, s32 size);

extern Ov010Entry4 data_02181e98[];
extern Ov010FieldBlock data_02153660;
extern Ov010Src2060 data_02182060;
extern u8 data_02182160[];
extern u8 data_021820fc[];
extern u8 data_0218219c[];

/* Reverse emission order for mwccarm 1.2/sp4 */

void Ov010_UnpackFieldMiscState(Ov010Dst58ac *src) {
    Ov010Entry3 *pSrc = src->entries;
    Ov010Entry4 *pDst = data_02181e98;
    u16 i = 0;

    do {
        i++;
        pDst->a = pSrc->a;
        pDst->b = pSrc->b;
        pDst->c = pSrc->c;
        pSrc++;
        pDst++;
    } while (i < 0x60);

    for (i = 0; i < 6; i++) {
        data_02153660.arrA[i] = src->arrA[i];
    }

    for (i = 0; i < 8; i++) {
        data_02153660.arrB[i] = src->arrB[i];
    }

    data_02182060.unk_8C = src->unk_24E;
    data_02182060.unk_8E = src->unk_250;
    data_02182060.unk_94 = (s16)src->unk_252;
    data_02182060.flags.b0 = src->flags.b0;
    data_02182060.flags.b3 = src->flags.b1;
    data_02182060.flags.b4 = src->flags.b2;
    data_02182060.flags.b5 = src->flags.b3;
    data_02182060.unk_96 = src->unk_254;
}

void Ov010_UnpackWindowState(u8 *src) {
    *(u16 *)(data_02182160 + 0xDC) = *(u16 *)(src + 0x140);
    *(u16 *)(data_02182160 + 0xDE) = *(u16 *)(src + 0x142);
    *(u16 *)(data_02182160 + 0xE0) = *(u16 *)(src + 0x144);
    *(u16 *)(data_02182160 + 0xE2) = *(u16 *)(src + 0x146);
    Mem_Copy(src, data_021820fc, 0xA0);
    Mem_Copy(src + 0xA0, data_0218219c, 0xA0);
}

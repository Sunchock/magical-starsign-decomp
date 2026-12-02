#include "types.h"

typedef struct Gx2dState {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 pad_06;
    u32 dispCnt;
    u32 bgCnt[4];
    u16 bgHofs[4];
    u16 bgVofs[4];
    u16 unk_2c;
    u16 unk_2e;
    u16 unk_30;
    u16 unk_32;
    u16 unk_34;
    u16 unk_36;
    u16 unk_38;
    u16 unk_3a;
    u16 unk_3c;
    u16 unk_3e;
    u16 unk_40;
    u16 bg2pa;
    u16 bg2pb;
    u16 bg2pc;
    u16 bg2pd;
    u16 bg3pa;
    u16 bg3pb;
    u16 bg3pc;
    u16 bg3pd;
    u16 pad_52;
    u32 bg2x;
    u32 bg2y;
    u32 bg3x;
    u32 bg3y;
} Gx2dState;

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_02002ff8(Gx2dState *gx) {
    u16 i;

    gx->dispCnt = 0;
    gx->unk_2c = 0;
    gx->unk_2e = 0;
    gx->unk_30 = 0;
    gx->unk_32 = 0;
    gx->unk_34 = 0;
    gx->unk_36 = 0;
    gx->unk_38 = 0;
    gx->unk_3a = 0;
    gx->unk_3c = 0;
    gx->unk_3e = 0;
    gx->unk_40 = 0;
    gx->bg2pa = 0x100;
    gx->bg3pa = 0x100;
    gx->bg2pb = 0;
    gx->bg3pb = 0;
    gx->bg2pc = 0;
    gx->bg3pc = 0;
    gx->bg2pd = 0x100;
    gx->bg3pd = 0x100;
    gx->bg2x = 0;
    gx->bg2y = 0;
    gx->bg3x = 0;
    gx->bg3y = 0;
    for (i = 0; i < 4; i++) {
        gx->bgCnt[i] = 0;
        gx->bgHofs[i] = 0;
        gx->bgVofs[i] = 0;
    }
    gx->unk_00 = 0;
    gx->unk_02 = 0;
    gx->unk_04 = 0;
}

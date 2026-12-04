#include "gfx.h"
#include "types.h"

/* Reverse emission order for mwccarm 1.2/sp4 */

void Gx2d_ResetState(Gx2dState *gx) {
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

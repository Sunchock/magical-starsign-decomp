#include "equip_stats.h"

extern ItemFieldStride data_0204a320[];
extern ItemFieldStride data_0204a324[];
extern ItemFieldStride data_0204a328[];
extern ItemFieldStride data_0204a32c[];
extern ItemFieldStride data_0204a330[];

void Item_GetTopTwoStatBonuses(s32 itemId, u16 *outStat1, u16 *outVal1, u16 *outStat2, u16 *outVal2) {
    s32 powVal;
    s32 val;

    powVal = data_0204a320[itemId].val >> 4;
    if (powVal > 0) {
        *outStat1 = 0;
        *outVal1 = powVal;
    } else if ((val = data_0204a324[itemId].val >> 4) > 0) {
        *outStat1 = 1;
        *outVal1 = val;
    } else if ((val = data_0204a328[itemId].val >> 4) > 0) {
        *outStat1 = 2;
        *outVal1 = val;
    } else if ((val = data_0204a32c[itemId].val >> 4) > 0) {
        *outStat1 = 3;
        *outVal1 = val;
    } else if ((val = data_0204a330[itemId].val >> 4) > 0) {
        *outStat1 = 4;
        *outVal1 = val;
    } else {
        *outStat1 = *outStat2 = 7;
        *outVal1 = *outVal2 = 0;
        return;
    }

    if ((val = data_0204a330[itemId].val >> 4) > 0) {
        *outStat2 = 4;
        *outVal2 = val;
    } else if ((val = data_0204a32c[itemId].val >> 4) > 0) {
        *outStat2 = 3;
        *outVal2 = val;
    } else if ((val = data_0204a328[itemId].val >> 4) > 0) {
        *outStat2 = 2;
        *outVal2 = val;
    } else if ((val = data_0204a324[itemId].val >> 4) > 0) {
        *outStat2 = 1;
        *outVal2 = val;
    } else if (powVal > 0) {
        *outStat2 = 0;
        *outVal2 = powVal;
    }

    if (*outStat1 == *outStat2) {
        *outStat2 = 7;
        *outVal2 = 0;
    }
}

#include "equip_stats.h"

typedef struct StatDiffPair {
    s16 statIdx;
    s16 diff;
} StatDiffPair;

extern s32 Char_GetCoreStat(const EquipTargetStats *stats, s32 statIdx);
extern s32 func_02024b2c(s32 x);

void Char_GetTopThreeStatDiffs(const EquipTargetStats *a, const EquipTargetStats *b, s16 *outStats) {
    StatDiffPair pairs[6];
    u16 i;
    u16 j;
    u16 count;
    StatDiffPair *p;

    for (i = 0; i < 6; i++) {
        pairs[i].statIdx = -1;
    }

    count = 0;
    for (i = 0; i < 6; i++) {
        s32 valA = Char_GetCoreStat(a, i);
        s32 valB = Char_GetCoreStat(b, i);
        if (valA != valB) {
            pairs[count].statIdx = i;
            pairs[count].diff = func_02024b2c(valA - valB);
            count++;
        }
    }

    if (count == 0) {
        outStats[0] = outStats[1] = outStats[2] = -1;
        return;
    }

    p = pairs;
    i = 1;
    if (count > 1) {
        do {
            StatDiffPair tmp;
            j = i;
            while (j >= 1 && p[j - 1].diff < p[j].diff) {
                tmp = p[j];
                p[j] = p[j - 1];
                p[j - 1] = tmp;
                j--;
            }
            i++;
        } while (i < count);
    }

    outStats[0] = pairs[0].statIdx;
    outStats[1] = pairs[1].statIdx;
    outStats[2] = pairs[2].statIdx;
}

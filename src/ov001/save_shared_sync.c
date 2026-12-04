#include "save.h"

extern s32 SaveCard_CheckAndProbe(void);
extern u16 Save_GetSharedSector(u16 copy);
extern void Save_WriteSharedBlock(u16 sector0, u16 sector1);

s32 Save_BackupSharedBlock(void) {
    u16 s0;
    u16 s1;

    if (SaveCard_CheckAndProbe() != 0) {
        s0 = Save_GetSharedSector(0);
        s1 = Save_GetSharedSector(1);
        Save_WriteSharedBlock(s0, s1);
        return 1;
    }
    return 0;
}

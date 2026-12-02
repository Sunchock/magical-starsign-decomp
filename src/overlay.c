#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif
extern u32 data_020604b0[];
extern u32 data_020b30a0;
extern u32 data_020b30a4;
extern BOOL data_020b30a8;
extern BOOL data_020b30ac;
extern BOOL data_020b30b0;
extern u32 data_020b30b4;

extern void OS_Terminate(void);
extern void FS_SetDefaultDMA(u32 dmaNo);
extern BOOL FS_UnloadOverlay(s32 target, u32 overlayId);
extern BOOL FS_LoadOverlay(s32 target, u32 overlayId);
#ifdef __cplusplus
}
#endif

void Overlay_LoadItcmSlot(s32 overlayIndex);
void Overlay_LoadSubSlot(s32 overlayIndex);
void Overlay_LoadMainSlot(s32 overlayIndex);

void Overlay_LoadMainSlot(s32 overlayIndex) {
    switch (overlayIndex) {
    case 10:
    case 12:
        Overlay_LoadSubSlot(overlayIndex);
        return;
    case 11:
        Overlay_LoadItcmSlot(overlayIndex);
        return;
    }

    if (data_020b30b0 != FALSE) {
        if (FS_UnloadOverlay(0, data_020b30a4)) {
            data_020b30b0 = FALSE;
        } else {
            OS_Terminate();
        }
    }

    FS_SetDefaultDMA(3);
    if (FS_LoadOverlay(0, data_020604b0[overlayIndex])) {
        data_020b30b0 = TRUE;
        data_020b30a4 = data_020604b0[overlayIndex];
    } else {
        OS_Terminate();
    }
}

void Overlay_LoadSubSlot(s32 overlayIndex) {
    if (data_020b30ac != FALSE) {
        if (FS_UnloadOverlay(0, data_020b30a0)) {
            data_020b30ac = FALSE;
        } else {
            OS_Terminate();
        }
    }

    FS_SetDefaultDMA(3);
    if (FS_LoadOverlay(0, data_020604b0[overlayIndex])) {
        data_020b30ac = TRUE;
        data_020b30a0 = data_020604b0[overlayIndex];
    } else {
        OS_Terminate();
    }
}

void Overlay_LoadItcmSlot(s32 overlayIndex) {
    if (data_020b30a8 != FALSE) {
        if (FS_UnloadOverlay(0, data_020b30b4)) {
            data_020b30a8 = FALSE;
        } else {
            OS_Terminate();
        }
    }

    FS_SetDefaultDMA(3);
    if (FS_LoadOverlay(0, data_020604b0[overlayIndex])) {
        data_020b30a8 = TRUE;
        data_020b30b4 = data_020604b0[overlayIndex];
    } else {
        OS_Terminate();
    }
}

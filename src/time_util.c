#include "game_state.h"
#include "types.h"

typedef struct TimeCommCtrl {
    u8 pad_00[0x26];
    union {
        u16 raw;
        struct {
            u16 paused : 1;
            u16 rest : 15;
        } bits;
    } flags;
} TimeCommCtrl;

extern TimeCommCtrl data_021531ac;

/* Reverse emission order for mwccarm 1.2/sp4 */

u16 func_02004064(u16 ch) {
    if (ch >= 0x1F && ch <= 0x38) {
        ch -= 0x1E;
    }
    return ch;
}

u16 func_02004048(u16 ch) {
    if (ch >= 0x01 && ch <= 0x1A) {
        ch += 0x1E;
    }
    return ch;
}

BOOL func_0200402c(u16 ch) {
    if (ch >= 0x01 && ch <= 0x1A) {
        return TRUE;
    }
    return FALSE;
}

BOOL func_02004010(u16 ch) {
    if (ch >= 0x1F && ch <= 0x38) {
        return TRUE;
    }
    return FALSE;
}

void func_02003fc8(void) {
    if (data_021531ac.flags.bits.paused) {
        return;
    }
    if (g_GameState.playTimeFrames < 0x14996C4U) {
        g_GameState.playTimeFrames++;
    } else {
        g_GameState.playTimeFrames = 0x1499688U;
    }
}

void func_02003f58(void) {
    if (data_021531ac.flags.bits.paused) {
        return;
    }
    g_GameState.planetOrbitAngles[0] -= 0x2A;
    g_GameState.planetOrbitAngles[1] -= 0x33;
    g_GameState.planetOrbitAngles[2] -= 0x42;
    g_GameState.planetOrbitAngles[3] -= 0x5D;
    g_GameState.planetOrbitAngles[4] -= 0x9B;
}

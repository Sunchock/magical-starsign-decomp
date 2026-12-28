/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "gfx.h"
#include "field_core.h"
#include "field_map.h"

typedef void (*FieldEffectStateFn)(void *arg, FieldEffectWork *work);

extern FieldLcdShadow g_FieldHdmaWork;

extern FieldEffectStateFn data_ov000_021f8eb4[];
extern FieldEffectStateFn data_ov000_021f8eb0[];
extern FieldEffectStateFn data_ov000_021f8ec8[];

void FieldEff_ReadFldVfxNsc(u16 tileIdx, FieldEffectWork *work);
void FieldEff_UploadSubBgTilemap24(FieldEffectWork *work);
void FieldEff_UploadSubBgTilemap32(FieldEffectWork *work);
void FieldEff_UploadMainBgTilemap24(FieldEffectWork *work);
void FieldEff_UploadMainBgTilemap32(FieldEffectWork *work);

void func_ov000_021d1054(void *arg, FieldEffectWork *work) {
    data_ov000_021f8eb4[work->state](arg, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

void func_ov000_021d0db4(void *arg, FieldEffectWork *work) {
    if (work->timer == 0) {
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            work->u.weather.dualScreen = 1;
        } else {
            work->u.weather.dualScreen = 0;
        }
        work->u.weather.scrollX = 0;
        work->u.weather.scrollY = 0;
        work->u.weather.eva = 0;
        work->u.weather.evb = 16;
        work->u.weather.savedBldCnt = g_FieldHdmaWork.main.bldCnt;
        work->u.weather.savedBldAlpha = g_FieldHdmaWork.main.bldAlpha;
        work->u.weather.savedBldY = g_FieldHdmaWork.main.bldY;
        g_FieldHdmaWork.main.bldCnt = 0x3E41;
        g_FieldHdmaWork.main.bldAlpha = work->u.weather.eva | (work->u.weather.evb << 8);
        if (work->u.weather.dualScreen != 0) {
            g_FieldHdmaWork.sub.bldCnt = g_FieldHdmaWork.main.bldCnt;
            g_FieldHdmaWork.sub.bldAlpha = g_FieldHdmaWork.main.bldAlpha;
        }
        work->u.weather.tileIdx = 0;
    }

    if (HW_DivMod(work->timer, 8) == 0) {
        FieldEff_ReadFldVfxNsc(
            work->u.weather.tileIdx + (s16)g_FieldOverlayFlagB.flags_30.raw * 8,
            work
        );
        FieldEff_UploadMainBgTilemap32(work);
        if (work->u.weather.dualScreen != 0) {
            FieldEff_ReadFldVfxNsc(
                work->u.weather.tileIdx + 4 + (s16)g_FieldOverlayFlagB.flags_30.raw * 8,
                work
            );
            FieldEff_UploadSubBgTilemap32(work);
        }
        work->u.weather.tileIdx++;
        work->u.weather.tileIdx &= 3;
    }

    g_FieldHdmaWork.main.bg3Hofs = (u16)work->u.weather.scrollX;
    g_FieldHdmaWork.main.bg3Vofs = (u16)work->u.weather.scrollY;
    g_FieldHdmaWork.main.flags_08 |= 0x100;

    if (work->timer < 30) {
        work->u.weather.eva = Math_LerpAlt(0, 10, work->timer, 30);
        work->u.weather.evb = Math_LerpAlt(16, 14, work->timer, 30);
    } else {
        work->u.weather.eva = 10;
        work->u.weather.evb = 14;
    }

    g_FieldHdmaWork.main.bldAlpha = work->u.weather.eva | (work->u.weather.evb << 8);
    if (work->u.weather.dualScreen != 0) {
        g_FieldHdmaWork.sub.bg3Hofs = (u16)work->u.weather.scrollX;
        g_FieldHdmaWork.sub.bg3Vofs = (u16)work->u.weather.scrollY;
        g_FieldHdmaWork.sub.flags_08 = g_FieldHdmaWork.main.flags_08;
        g_FieldHdmaWork.sub.bldAlpha = g_FieldHdmaWork.main.bldAlpha;
    }

    if (work->timer == 249) {
        g_FieldHdmaWork.main.bldCnt = work->u.weather.savedBldCnt;
        g_FieldHdmaWork.main.bldAlpha = work->u.weather.savedBldAlpha;
        g_FieldHdmaWork.main.bldY = work->u.weather.savedBldY;
        if (work->u.weather.dualScreen != 0) {
            g_FieldHdmaWork.sub.bldCnt = g_FieldHdmaWork.main.bldCnt;
            g_FieldHdmaWork.sub.bldAlpha = g_FieldHdmaWork.main.bldAlpha;
            g_FieldHdmaWork.sub.bldY = g_FieldHdmaWork.main.bldY;
        }
        work->flags.bits.active = 0;
    }
}

void func_ov000_021d0d74(void *arg, FieldEffectWork *work) {
    data_ov000_021f8eb0[work->state](arg, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

void func_ov000_021d0af0(void *arg, FieldEffectWork *work) {
    if (work->timer == 0) {
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            work->u.weather.dualScreen = 1;
        } else {
            work->u.weather.dualScreen = 0;
        }
        work->u.weather.scrollX = 0;
        work->u.weather.scrollY = 0;
        work->u.weather.eva = 0;
        work->u.weather.evb = 16;
        work->u.weather.savedBldCnt = g_FieldHdmaWork.main.bldCnt;
        work->u.weather.savedBldAlpha = g_FieldHdmaWork.main.bldAlpha;
        work->u.weather.savedBldY = g_FieldHdmaWork.main.bldY;
        g_FieldHdmaWork.main.bldCnt = 0x3E41;
        g_FieldHdmaWork.main.bldAlpha = work->u.weather.eva | (work->u.weather.evb << 8);
        if (work->u.weather.dualScreen != 0) {
            g_FieldHdmaWork.sub.bldCnt = g_FieldHdmaWork.main.bldCnt;
            g_FieldHdmaWork.sub.bldAlpha = g_FieldHdmaWork.main.bldAlpha;
        }
        work->u.weather.tileIdx = 0;
    }

    if (HW_DivMod(work->timer, 8) == 0) {
        FieldEff_ReadFldVfxNsc(
            work->u.weather.tileIdx + (s16)g_FieldOverlayFlagB.flags_30.raw * 8,
            work
        );
        FieldEff_UploadMainBgTilemap24(work);
        if (work->u.weather.dualScreen != 0) {
            FieldEff_UploadSubBgTilemap24(work);
        }
        work->u.weather.tileIdx++;
        work->u.weather.tileIdx &= 3;
    }

    g_FieldHdmaWork.main.bg3Hofs = (u16)work->u.weather.scrollX;
    g_FieldHdmaWork.main.bg3Vofs = (u16)work->u.weather.scrollY;
    work->u.weather.scrollY -= 2;
    g_FieldHdmaWork.main.flags_08 |= 0x100;

    if (work->timer < 30) {
        work->u.weather.eva = Math_LerpAlt(0, 12, work->timer, 30);
        work->u.weather.evb = Math_LerpAlt(16, 10, work->timer, 30);
    } else {
        work->u.weather.eva = 12;
        work->u.weather.evb = 10;
    }

    g_FieldHdmaWork.main.bldAlpha = work->u.weather.eva | (work->u.weather.evb << 8);
    if (work->u.weather.dualScreen != 0) {
        g_FieldHdmaWork.sub.bg3Hofs = (u16)work->u.weather.scrollX;
        g_FieldHdmaWork.sub.bg3Vofs = (u16)work->u.weather.scrollY;
        g_FieldHdmaWork.sub.flags_08 = g_FieldHdmaWork.main.flags_08;
        g_FieldHdmaWork.sub.bldAlpha = g_FieldHdmaWork.main.bldAlpha;
    }

    if (work->timer == 249) {
        g_FieldHdmaWork.main.bldCnt = work->u.weather.savedBldCnt;
        g_FieldHdmaWork.main.bldAlpha = work->u.weather.savedBldAlpha;
        g_FieldHdmaWork.main.bldY = work->u.weather.savedBldY;
        if (work->u.weather.dualScreen != 0) {
            g_FieldHdmaWork.sub.bldCnt = g_FieldHdmaWork.main.bldCnt;
            g_FieldHdmaWork.sub.bldAlpha = g_FieldHdmaWork.main.bldAlpha;
            g_FieldHdmaWork.sub.bldY = g_FieldHdmaWork.main.bldY;
        }
        work->flags.bits.active = 0;
    }
}

void func_ov000_021d0ab0(void *arg, FieldEffectWork *work) {
    data_ov000_021f8ec8[work->state](arg, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

void func_ov000_021d0814(void *arg, FieldEffectWork *work) {
    if (work->timer == 0) {
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            work->u.weather.dualScreen = 1;
        } else {
            work->u.weather.dualScreen = 0;
        }
        work->u.weather.scrollX = 0;
        work->u.weather.scrollY = 0;
        work->u.weather.eva = 0;
        work->u.weather.evb = 16;
        work->u.weather.savedBldCnt = g_FieldHdmaWork.main.bldCnt;
        work->u.weather.savedBldAlpha = g_FieldHdmaWork.main.bldAlpha;
        work->u.weather.savedBldY = g_FieldHdmaWork.main.bldY;
        g_FieldHdmaWork.main.bldCnt = 0x3E41;
        g_FieldHdmaWork.main.bldAlpha = work->u.weather.eva | (work->u.weather.evb << 8);
        if (work->u.weather.dualScreen != 0) {
            g_FieldHdmaWork.sub.bldCnt = g_FieldHdmaWork.main.bldCnt;
            g_FieldHdmaWork.sub.bldAlpha = g_FieldHdmaWork.main.bldAlpha;
        }
        work->u.weather.tileIdx = 0;
    }

    if (HW_DivMod(work->timer, 4) == 0) {
        FieldEff_ReadFldVfxNsc(
            work->u.weather.tileIdx + (s16)g_FieldOverlayFlagB.flags_30.raw * 8,
            work
        );
        FieldEff_UploadMainBgTilemap32(work);
        if (work->u.weather.dualScreen != 0) {
            FieldEff_ReadFldVfxNsc(
                work->u.weather.tileIdx + (s16)g_FieldOverlayFlagB.flags_30.raw * 8,
                work
            );
            FieldEff_UploadSubBgTilemap32(work);
        }
        work->u.weather.tileIdx++;
        work->u.weather.tileIdx &= 3;
    }

    g_FieldHdmaWork.main.bg3Hofs = (u16)work->u.weather.scrollX;
    g_FieldHdmaWork.main.bg3Vofs = (u16)work->u.weather.scrollY;
    g_FieldHdmaWork.main.flags_08 |= 0x100;

    if (work->timer < 30) {
        work->u.weather.eva = Math_LerpAlt(0, 10, work->timer, 30);
        work->u.weather.evb = Math_LerpAlt(16, 6, work->timer, 30);
    } else {
        work->u.weather.eva = 10;
        work->u.weather.evb = 6;
    }

    g_FieldHdmaWork.main.bldAlpha = work->u.weather.eva | (work->u.weather.evb << 8);
    if (work->u.weather.dualScreen != 0) {
        g_FieldHdmaWork.sub.bg3Hofs = (u16)work->u.weather.scrollX;
        g_FieldHdmaWork.sub.bg3Vofs = (u16)work->u.weather.scrollY;
        g_FieldHdmaWork.sub.flags_08 = g_FieldHdmaWork.main.flags_08;
        g_FieldHdmaWork.sub.bldAlpha = g_FieldHdmaWork.main.bldAlpha;
    }

    if (work->timer == 249) {
        g_FieldHdmaWork.main.bldCnt = work->u.weather.savedBldCnt;
        g_FieldHdmaWork.main.bldAlpha = work->u.weather.savedBldAlpha;
        g_FieldHdmaWork.main.bldY = work->u.weather.savedBldY;
        if (work->u.weather.dualScreen != 0) {
            g_FieldHdmaWork.sub.bldCnt = g_FieldHdmaWork.main.bldCnt;
            g_FieldHdmaWork.sub.bldAlpha = g_FieldHdmaWork.main.bldAlpha;
            g_FieldHdmaWork.sub.bldY = g_FieldHdmaWork.main.bldY;
        }
        work->flags.bits.active = 0;
    }
}

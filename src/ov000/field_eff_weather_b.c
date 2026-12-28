/* Reverse emission order for mwccarm 1.2/sp4 */

#include "types.h"
#include "arm9_common.h"
#include "gfx.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"

extern FieldLcdShadow g_FieldHdmaWork;

extern FieldEffectHandler data_ov000_021f8ec0[];
extern FieldEffectHandler data_ov000_021f8ebc[];
extern FieldEffectHandler data_ov000_021f8eb8[];

FieldActor *func_ov000_021e8194(u16 index);
void FieldActor_GetScreenPos(s32, Vec2s *);
void FieldEff_DrawAnimSeq4Nested(s32, u8, u16, s32, s32, s32, s32, s32);
void FieldEff_ReadFldVfxNsc(u16, FieldEffectWork *);
void FieldEff_UploadMainBgTilemap32(FieldEffectWork *);
void FieldEff_UploadSubBgTilemap32(FieldEffectWork *);

void FieldEff_ActorC_Draw(FieldEffectWork *work);

void FieldEff_ActorC_Update(s32 arg0, FieldEffectWork *work) {
    FieldActor *actor = func_ov000_021e8194(0);

    FieldActor_GetScreenPos(0, (Vec2s *)&work->u.actor.targetX);
    work->u.actor.targetY += 4;
    if (work->timer == 0) {
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            work->u.actor.dualScreen = 1;
        } else {
            work->u.actor.dualScreen = 0;
        }
        work->u.actor.unk_10 = actor->unk_A0;
        work->u.actor.animId = 0;
        work->u.actor.unk_06 = 0;
        work->u.actor.x = work->u.actor.targetX;
        work->u.actor.y = work->u.actor.targetY;
    }
    FieldEff_ActorC_Draw(work);
    if (work->timer == 0x77) {
        work->flags.bits.active = 0;
    }
}

void FieldEff_ActorC_Draw(FieldEffectWork *work) {
    FieldEff_DrawAnimSeq4Nested(0, work->u.actor.animId, work->u.actor.unk_06, 0x7FFF, 0, work->u.actor.x,
                        work->u.actor.y, 2);
    work->u.actor.unk_06++;
}

void FieldEff_ActorC_Dispatch(s32 arg0, FieldEffectWork *work) {
    data_ov000_021f8ec0[work->state](arg0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

void FieldEff_BgFog_Update(s32 arg0, FieldEffectWork *work) {
    u16 step;

    if (work->timer == 0) {
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            work->u.fog.dualScreen = 1;
        } else {
            work->u.fog.dualScreen = 0;
        }
        work->u.fog.scrollX = 0;
        work->u.fog.scrollY = 0;
        work->u.fog.eva = 0;
        work->u.fog.evb = 0x10;
        work->u.fog.savedBldCnt = g_FieldHdmaWork.main.bldCnt;
        work->u.fog.savedBldAlpha = g_FieldHdmaWork.main.bldAlpha;
        work->u.fog.savedBldY = g_FieldHdmaWork.main.bldY;
        g_FieldHdmaWork.main.bldCnt = 0x3E41;
        g_FieldHdmaWork.main.bldAlpha = work->u.fog.eva | (work->u.fog.evb << 8);
        if (work->u.fog.dualScreen != 0) {
            g_FieldHdmaWork.sub.bldCnt = g_FieldHdmaWork.main.bldCnt;
            g_FieldHdmaWork.sub.bldAlpha = g_FieldHdmaWork.main.bldAlpha;
        }
    }

    g_FieldHdmaWork.main.bg3Hofs = work->u.fog.scrollX;
    g_FieldHdmaWork.main.bg3Vofs = work->u.fog.scrollY;
    g_FieldHdmaWork.main.flags_08 |= 0x100;

    if (work->timer < 0x3C) {
        work->u.fog.eva = Math_LerpAlt(0, 0xC, work->timer, 0x3C);
        work->u.fog.evb = Math_LerpAlt(0x10, 8, work->timer, 0x3C);
    } else {
        work->u.fog.eva = 0xC;
        work->u.fog.evb = 8;
    }

    g_FieldHdmaWork.main.bldAlpha = work->u.fog.eva | (work->u.fog.evb << 8);
    if (work->u.fog.dualScreen != 0) {
        g_FieldHdmaWork.sub.bg3Hofs = work->u.fog.scrollX;
        g_FieldHdmaWork.sub.bg3Vofs = work->u.fog.scrollY;
        g_FieldHdmaWork.sub.flags_08 = g_FieldHdmaWork.main.flags_08;
        g_FieldHdmaWork.sub.bldAlpha = g_FieldHdmaWork.main.bldAlpha;
    }

    step = (u16)(HW_Div(work->timer, 0x3C) + 4) >> 2;
    work->u.fog.scrollX += step * 2;
    work->u.fog.scrollY -= step;

    if (work->timer == 0xF9) {
        g_FieldHdmaWork.main.bldCnt = work->u.fog.savedBldCnt;
        g_FieldHdmaWork.main.bldAlpha = work->u.fog.savedBldAlpha;
        g_FieldHdmaWork.main.bldY = work->u.fog.savedBldY;
        if (work->u.fog.dualScreen != 0) {
            g_FieldHdmaWork.sub.bldCnt = g_FieldHdmaWork.main.bldCnt;
            g_FieldHdmaWork.sub.bldAlpha = g_FieldHdmaWork.main.bldAlpha;
            g_FieldHdmaWork.sub.bldY = g_FieldHdmaWork.main.bldY;
        }
        work->flags.bits.active = 0;
    }
}

void FieldEff_BgFog_Dispatch(s32 arg0, FieldEffectWork *work) {
    data_ov000_021f8ebc[work->state](arg0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

void FieldEff_BgWeatherB_Update(s32 arg0, FieldEffectWork *work) {
    if (work->timer == 0) {
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            work->u.weather.dualScreen = 1;
        } else {
            work->u.weather.dualScreen = 0;
        }
        work->u.weather.scrollX = 0;
        work->u.weather.scrollY = 0;
        work->u.weather.eva = 0;
        work->u.weather.evb = 0x10;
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

    if (HW_DivMod(work->timer, 6) == 0) {
        FieldEff_ReadFldVfxNsc(work->u.weather.tileIdx + (s16)g_FieldOverlayFlagB.flags_30.raw * 8, work);
        FieldEff_UploadMainBgTilemap32(work);
        if (work->u.weather.dualScreen != 0) {
            FieldEff_ReadFldVfxNsc(work->u.weather.tileIdx + 4 + (s16)g_FieldOverlayFlagB.flags_30.raw * 8,
                                work);
            FieldEff_UploadSubBgTilemap32(work);
        }
        work->u.weather.tileIdx++;
        work->u.weather.tileIdx &= 3;
    }

    g_FieldHdmaWork.main.bg3Hofs = work->u.weather.scrollX;
    g_FieldHdmaWork.main.bg3Vofs = work->u.weather.scrollY;
    g_FieldHdmaWork.main.flags_08 |= 0x100;

    if (work->timer < 0x1E) {
        work->u.weather.eva = Math_LerpAlt(0, 10, work->timer, 0x1E);
        work->u.weather.evb = Math_LerpAlt(0x10, 0xC, work->timer, 0x1E);
    } else {
        work->u.weather.eva = 10;
        work->u.weather.evb = 0xC;
    }

    g_FieldHdmaWork.main.bldAlpha = work->u.weather.eva | (work->u.weather.evb << 8);
    if (work->u.weather.dualScreen != 0) {
        g_FieldHdmaWork.sub.bg3Hofs = work->u.weather.scrollX;
        g_FieldHdmaWork.sub.bg3Vofs = work->u.weather.scrollY;
        g_FieldHdmaWork.sub.flags_08 = g_FieldHdmaWork.main.flags_08;
        g_FieldHdmaWork.sub.bldAlpha = g_FieldHdmaWork.main.bldAlpha;
    }

    if (work->timer == 0xF9) {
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

void FieldEff_BgWeatherB_Dispatch(s32 arg0, FieldEffectWork *work) {
    data_ov000_021f8eb8[work->state](arg0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

void FieldEff_BgWeatherA_Update(s32 arg0, FieldEffectWork *work) {
    if (work->timer == 0) {
        if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
            work->u.weather.dualScreen = 1;
        } else {
            work->u.weather.dualScreen = 0;
        }
        work->u.weather.scrollX = 0;
        work->u.weather.scrollY = 0;
        work->u.weather.eva = 0;
        work->u.weather.evb = 0x10;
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
        FieldEff_ReadFldVfxNsc(work->u.weather.tileIdx + (s16)g_FieldOverlayFlagB.flags_30.raw * 8, work);
        FieldEff_UploadMainBgTilemap32(work);
        if (work->u.weather.dualScreen != 0) {
            FieldEff_UploadSubBgTilemap32(work);
        }
        work->u.weather.tileIdx++;
        work->u.weather.tileIdx &= 3;
    }

    g_FieldHdmaWork.main.bg3Hofs = work->u.weather.scrollX;
    g_FieldHdmaWork.main.bg3Vofs = work->u.weather.scrollY;
    g_FieldHdmaWork.main.flags_08 |= 0x100;

    if (work->timer < 0x1E) {
        work->u.weather.eva = Math_LerpAlt(0, 0xE, work->timer, 0x1E);
        work->u.weather.evb = Math_LerpAlt(0x10, 6, work->timer, 0x1E);
    } else {
        work->u.weather.eva = 0xE;
        work->u.weather.evb = 6;
    }

    g_FieldHdmaWork.main.bldAlpha = work->u.weather.eva | (work->u.weather.evb << 8);
    if (work->u.weather.dualScreen != 0) {
        g_FieldHdmaWork.sub.bg3Hofs = work->u.weather.scrollX;
        g_FieldHdmaWork.sub.bg3Vofs = work->u.weather.scrollY;
        g_FieldHdmaWork.sub.flags_08 = g_FieldHdmaWork.main.flags_08;
        g_FieldHdmaWork.sub.bldAlpha = g_FieldHdmaWork.main.bldAlpha;
    }

    if (work->timer == 0xF9) {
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

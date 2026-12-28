/* Reverse emission order for mwccarm 1.2/sp4 */

#include "arm9_common.h"
#include "field_actor.h"
#include "field_core.h"
#include "field_map.h"
#include "gfx.h"
#include "types.h"

typedef void (*FieldEffectStateFunc)(void *, FieldEffectWork *);

extern FieldLcdShadow g_FieldHdmaWork;

extern FieldEffectStateFunc data_ov000_021f8ea4[];
extern FieldEffectStateFunc data_ov000_021f8ea8[];

extern u16 data_ov000_0232f8e4[];
extern u16 data_ov000_0232fa64[];
extern u16 data_ov000_0232fbe4[];
extern u16 data_ov000_0232fd64[];

extern u8 data_ov000_023865b8[];
extern u8 data_ov000_02387338[];
extern u8 data_ov000_02386a38[];
extern u8 data_ov000_02386438[];

extern u8 data_ov000_0227b978[];
extern u8 data_ov000_0227b9d8[];
extern u8 data_ov000_0227ba38[];
extern u8 data_ov000_022ce5a8[];
extern u8 data_ov000_022ce608[];
extern u8 data_ov000_022ce668[];

u32 HW_Sqrt(u32 val);
void func_ov000_0219736c(s32 arg0);
void FieldPalAnim_AllocMain(s32 arg0, u16 arg1, s32 arg2, u8 arg3, u8 arg4, s32 arg5, void *arg6);
void FieldPalAnim_AllocSub(s32 arg0, u16 arg1, s32 arg2, u8 arg3, u8 arg4, s32 arg5, void *arg6);
FieldActor *func_ov000_021e7fe8(u16 idx);
FieldActor *func_ov000_021e80b4(u16 idx);

void FieldEff_Iris_Dispatch(void *arg0, FieldEffectWork *work);
void FieldEff_Iris_SetOuterWinRow(s16 x0, s16 x1, s16 y);
void FieldEff_Iris_SetInnerWinRow(s16 x0, s16 x1, s16 y);
void FieldEff_Iris_DrawEllipse(FieldEffectWork *work, u32 radius, s32 scale);
void FieldEff_Iris_DrawCircleMidpoint(FieldEffectWork *work, s32 radius);
void FieldEff_Iris_Update(void *arg0, FieldEffectWork *work);
void FieldEff_PalFlash_Dispatch(void *arg0, FieldEffectWork *work);
void FieldEff_PalFlash_Actors(void *arg0, FieldEffectWork *work);

void FieldEff_PalFlash_Actors(void *arg0, FieldEffectWork *work) {
    FieldActor *actorA;
    FieldActor *actorB;

    (void)arg0;
    actorA = func_ov000_021e80b4(6);
    if (actorA == NULL) {
        return;
    }
    actorB = func_ov000_021e7fe8(6);
    if (actorB == NULL) {
        return;
    }

    FieldPalAnim_AllocMain(2, actorA->unk_70 + 1, 8, 1, 0xF, 3, data_ov000_0227b978);
    FieldPalAnim_AllocMain(2, actorA->unk_70 + 2, 8, 1, 0xF, 3, data_ov000_0227b9d8);
    FieldPalAnim_AllocMain(2, actorA->unk_70 + 3, 8, 1, 0xF, 3, data_ov000_0227ba38);
    FieldPalAnim_AllocSub(2, actorB->unk_70 + 1, 8, 1, 0xF, 3, data_ov000_022ce5a8);
    FieldPalAnim_AllocSub(2, actorB->unk_70 + 2, 8, 1, 0xF, 3, data_ov000_022ce608);
    FieldPalAnim_AllocSub(2, actorB->unk_70 + 3, 8, 1, 0xF, 3, data_ov000_022ce668);
    work->flags.bits.active = 0;
}

void FieldEff_PalFlash_Dispatch(void *arg0, FieldEffectWork *work) {
    data_ov000_021f8ea8[work->state](arg0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

void FieldEff_Iris_Update(void *arg0, FieldEffectWork *work) {
    (void)arg0;
    if (work->timer == 0) {
        work->u.iris.radius = 0;
        switch (g_FieldMapState.mapId) {
        case 0x232:
            work->u.iris.cx = 0x80;
            work->u.iris.cy = -0x68;
            break;
        case 0x249:
            work->u.iris.cx = 0x68;
            work->u.iris.cy = 0x48;
            break;
        default:
            work->u.iris.cx = 0x80;
            work->u.iris.cy = -0x68;
            break;
        }

        g_FieldHdmaWork.main.winIn = g_FieldHdmaWork.sub.winIn = 0x3F3F;
        g_FieldHdmaWork.main.winOut = g_FieldHdmaWork.sub.winOut = 0x1F1F;
        g_FieldHdmaWork.main.win0H = g_FieldHdmaWork.sub.win0H = 0;
        g_FieldHdmaWork.main.win0V = g_FieldHdmaWork.sub.win0V = 0xC0;
        g_FieldHdmaWork.main.win1H = g_FieldHdmaWork.sub.win1H = 0;
        g_FieldHdmaWork.main.win1V = g_FieldHdmaWork.sub.win1V = 0xC0;

        g_FieldWorkState.flags_90C.bits.bit23 = 1;
        g_FieldWorkState.flags_90C.bits.bit15 = g_FieldWorkState.flags_90C.bits.bit23;

        Mem_Zero(data_ov000_023865b8, 0x180);
        Mem_Zero(data_ov000_0232f8e4, 0x180);
        Mem_Zero(data_ov000_02387338, 0x180);
        Mem_Zero(data_ov000_0232fbe4, 0x180);
        Mem_Zero(data_ov000_02386a38, 0x180);
        Mem_Zero(data_ov000_0232fa64, 0x180);
        Mem_Zero(data_ov000_02386438, 0x180);
        Mem_Zero(data_ov000_0232fd64, 0x180);

        *(vu16 *)0x04000048 = g_FieldHdmaWork.main.winIn;
        *(vu16 *)0x0400004A = g_FieldHdmaWork.main.winOut;
        *(vu16 *)0x04000040 = g_FieldHdmaWork.main.win0H;
        *(vu16 *)0x04000044 = g_FieldHdmaWork.main.win0V;
        *(vu16 *)0x04000042 = g_FieldHdmaWork.main.win1H;
        *(vu16 *)0x04000046 = g_FieldHdmaWork.main.win1V;

        *(vu16 *)0x04001048 = g_FieldHdmaWork.sub.winIn;
        *(vu16 *)0x0400104A = g_FieldHdmaWork.sub.winOut;
        *(vu16 *)0x04001040 = g_FieldHdmaWork.sub.win0H;
        *(vu16 *)0x04001044 = g_FieldHdmaWork.sub.win0V;
        *(vu16 *)0x04001042 = g_FieldHdmaWork.sub.win1H;
        *(vu16 *)0x04001046 = g_FieldHdmaWork.sub.win1V;

        func_ov000_0219736c(0);
        work->u.iris.bldY = 0;
        g_FieldHdmaWork.main.bldCnt = 0xBF;
        g_FieldHdmaWork.main.bldY = 0;
        g_FieldHdmaWork.sub.bldCnt = g_FieldHdmaWork.main.bldCnt;
        g_FieldHdmaWork.sub.bldY = g_FieldHdmaWork.main.bldAlpha;
    }

    g_FieldHdmaWork.main.flags_08 |= 0x2000;
    g_FieldHdmaWork.sub.flags_08 |= 0x2000;
    FieldEff_Iris_DrawEllipse(work, work->u.iris.radius, 0x40);
    g_FieldWorkState.flags_90C.bits.bit15 = 1;
    g_FieldWorkState.flags_90C.bits.bit23 = 1;

    if (work->timer & 1) {
        g_FieldHdmaWork.main.flags_08 |= 0x4000;
        g_FieldHdmaWork.sub.flags_08 |= 0x4000;
        FieldEff_Iris_DrawCircleMidpoint(work, work->u.iris.radius);
        g_FieldWorkState.flags_90C.bits.bit16 = 1;
        g_FieldWorkState.flags_90C.bits.bit24 = 1;
    }

    if (work->u.iris.radius < 0x140) {
        work->u.iris.radius += 4;
    }

    if (work->timer < 0x1E) {
        work->u.iris.bldY = Math_LerpAlt(0, 8, work->timer, 0x1E);
    } else {
        work->u.iris.bldY = 8;
    }

    g_FieldHdmaWork.main.bldY = g_FieldHdmaWork.sub.bldY = work->u.iris.bldY;
    if (work->timer == 0x12B) {
        work->flags.bits.active = 0;
    }
}

void FieldEff_Iris_DrawCircleMidpoint(FieldEffectWork *work, s32 radius) {
    s16 y;
    s16 x;
    s16 d;
    s16 cx;
    s16 cy;

    if (radius == 0) {
        return;
    }

    d = -(radius * 2) + 3;
    y = radius;
    cx = work->u.iris.cx;
    cy = work->u.iris.cy;
    x = 0;

    if (y >= 0) {
        do {
            FieldEff_Iris_SetOuterWinRow(cx - y, cx + y, cy - x);
            FieldEff_Iris_SetOuterWinRow(cx - x, cx + x, cy - y);
            if (d >= 0) {
                y--;
                d = d - y * 4;
            }
            x++;
            d = d + x * 4 + 2;
        } while (y >= x);
    }
}

void FieldEff_Iris_DrawEllipse(FieldEffectWork *work, u32 radius, s32 scale) {
    u16 y;
    s16 dx;
    s16 x0;
    s16 x1;

    y = 0;
    if (radius == 0) {
        return;
    }

    do {
        dx = HW_Sqrt(radius * radius - ((scale * (y * y)) >> 4));
        x0 = work->u.iris.cx - dx;
        x1 = work->u.iris.cx + dx;
        FieldEff_Iris_SetInnerWinRow(x0, x1, work->u.iris.cy - y);
        FieldEff_Iris_SetInnerWinRow(x0, x1, work->u.iris.cy + y);
        y++;
    } while (y < radius);
}

void FieldEff_Iris_SetInnerWinRow(s16 x0, s16 x1, s16 y) {
    if (y >= 0 && y < 0xC0) {
        if (x0 < 0) {
            x0 = 0;
        }
        if (x1 > 0x100) {
            x1 = 0x100;
        }
        if (x0 > x1) {
            return;
        }
        data_ov000_0232f8e4[y] = (u16)(x1 | (x0 << 8));
    }

    if ((s16)(y + 0xD0) < 0) {
        return;
    }
    if ((s16)(y + 0xD0) >= 0xC0) {
        return;
    }
    if (x0 < 0) {
        x0 = 0;
    }
    if (x1 > 0x100) {
        x1 = 0x100;
    }
    if (x0 > x1) {
        return;
    }
    y += 0xD0;
    data_ov000_0232fa64[y] = (u16)(x1 | (x0 << 8));
}

void FieldEff_Iris_SetOuterWinRow(s16 x0, s16 x1, s16 y) {
    if (y >= 0 && y < 0xC0) {
        if (x0 < 0) {
            x0 = 0;
        }
        if (x1 > 0x100) {
            x1 = 0x100;
        }
        if (x0 > x1) {
            return;
        }
        data_ov000_0232fbe4[y] = (u16)(x1 | (x0 << 8));
    }

    if ((s16)(y + 0xD0) < 0) {
        return;
    }
    if ((s16)(y + 0xD0) >= 0xC0) {
        return;
    }
    if (x0 < 0) {
        x0 = 0;
    }
    if (x1 > 0x100) {
        x1 = 0x100;
    }
    if (x0 > x1) {
        return;
    }
    y += 0xD0;
    data_ov000_0232fd64[y] = (u16)(x1 | (x0 << 8));
}

void FieldEff_Iris_Dispatch(void *arg0, FieldEffectWork *work) {
    data_ov000_021f8ea4[work->state](arg0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

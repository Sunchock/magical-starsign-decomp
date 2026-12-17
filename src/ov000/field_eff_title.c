/* Reverse emission order for mwccarm 1.2/sp4 */

#include "arm9_common.h"
#include "field_core.h"
#include "field_map.h"
#include "game_state.h"
#include "types.h"

typedef void (*FieldEffectHandler)(s32 arg0, FieldEffectWork *work);

extern FieldEffectHandler data_ov000_021f8f14[];
extern u8 data_ov000_02200428[];
extern u8 data_ov000_0222dd54[];

s32 func_ov000_021b44b4(s32 a0, s32 a1, s32 a2);
FieldSpriteAnimFrame *func_ov000_021d60c0(u8 animId, u16 frame);
void func_ov000_021d5b48(u8 animId, u16 frame, u32 a2, u32 a3, s32 x, s32 y, s32 a6, s32 a7);
void func_ov000_021d6490(u8 animId, u16 frame, u32 a2, u32 a3, s32 x, s32 y, s32 a6, s32 a7);

void FieldEff_DrawTitleSprite(FieldEffectWork *work);
void FieldEff_DrawScaledSpriteAlt(FieldEffectWork *work);

/* 0x021cf5f8 */
void FieldEff_TitleBanner(s32 arg0, FieldEffectWork *work) {
    (void)arg0;

    if (work->timer == 0) {
        work->u.sprite.animId = 0;
        work->u.sprite.frame = 0;
        work->u.sprite.w = 0xB8;
        work->u.sprite.h = 0x30;
        switch (g_GameState.flags.bits.language) {
        case 1:
            work->u.sprite.x = 0x10;
            work->u.sprite.y = -0x48;
            break;
        case 2:
            work->u.sprite.x = 0x3A;
            work->u.sprite.y = -0x48;
            break;
        case 3:
            work->u.sprite.x = 0x42;
            work->u.sprite.y = -0x48;
            break;
        case 4:
            work->u.sprite.x = 0x26;
            work->u.sprite.y = -0x48;
            break;
        default:
            work->u.sprite.x = 0x22;
            work->u.sprite.y = -0x48;
            break;
        }
    }
    if (work->timer < 0x28) {
        work->u.sprite.y = Math_LerpAlt(-0x48, 0x48, work->timer, 0x28);
    }
    switch (work->timer) {
    case 0x28:
        work->u.sprite.y = 0x48;
        g_FieldState.flags_CB0.bits.bit14 = 1;
        *(s16 *)&g_FieldEventState.unk_74 = -3;
        g_FieldState.flags_CB0.bits.bits16_17 = 1;
        g_FieldEventState.unk_70 = 4;
        g_FieldEventState.unk_68 = 0;
        g_FieldEventState.unk_6A = 4;
        break;
    case 0x50:
        g_FieldEventState.unk_6A = 2;
        break;
    case 100:
        g_FieldEventState.unk_6A = 1;
        break;
    }
    FieldEff_DrawTitleSprite(work);
    if (func_ov000_021b44b4(0, 4, 0) == 0) {
        func_02002f34(data_ov000_02200428, data_ov000_0222dd54, 0x1C, 0x80);
    }
    if (work->timer == 0x77) {
        g_FieldState.flags_CB0.bits.bit14 = 0;
        work->flags.bits.active = 0;
    }
}

/* 0x021cf508 */
void FieldEff_DrawTitleSprite(FieldEffectWork *work) {
    FieldSpriteAnimFrame *frameData = func_ov000_021d60c0(work->u.sprite.animId, work->u.sprite.frame);
    s16 x = work->u.sprite.x;
    s16 y = work->u.sprite.y;
    s32 scaleX = frameData->scaleX;
    s32 scaleY;
    if (scaleX > 0x100) {
        x -= ((scaleX - 0x100) * (work->u.sprite.w >> 1)) >> 8;
    }
    scaleY = frameData->scaleY;
    if (scaleY > 0x100) {
        y -= ((scaleY - 0x100) * (work->u.sprite.h >> 1)) >> 8;
    }
    if (scaleX != 0x100 || scaleY != 0x100) {
        func_ov000_021d5b48(work->u.sprite.animId, work->u.sprite.frame, 0x7FFF, 0, x, y, 2, 1);
    } else {
        func_ov000_021d6490(work->u.sprite.animId, work->u.sprite.frame, 0x7FFF, 0, x, y, 0, 1);
    }
    work->u.sprite.frame++;
}

/* 0x021cf4c8 */
void FieldEff_Title_Dispatch(s32 arg0, FieldEffectWork *work) {
    data_ov000_021f8f14[work->state](arg0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

/* 0x021cf45c */
void func_ov000_021cf45c(s32 arg0, FieldEffectWork *work) {
    (void)arg0;

    if (work->timer == 0) {
        work->u.sprite.animId = 1;
        work->u.sprite.frame = 0;
        work->u.sprite.w = 0x40;
        work->u.sprite.h = 0x50;
        work->u.sprite.x = 0x60;
        work->u.sprite.y = 0x38;
    }
    FieldEff_DrawScaledSpriteAlt(work);
    if (work->timer == 0x13) {
        work->flags.bits.active = 0;
    }
}

/* 0x021cf3f0 */
void func_ov000_021cf3f0(s32 arg0, FieldEffectWork *work) {
    (void)arg0;

    if (work->timer == 0) {
        work->u.sprite.animId = 3;
        work->u.sprite.frame = 0;
        work->u.sprite.w = 0x40;
        work->u.sprite.h = 0x50;
        work->u.sprite.x = 0x60;
        work->u.sprite.y = 0x38;
    }
    FieldEff_DrawScaledSpriteAlt(work);
    if (work->timer == 0x13) {
        work->flags.bits.active = 0;
    }
}

/* 0x021cf384 */
void func_ov000_021cf384(s32 arg0, FieldEffectWork *work) {
    (void)arg0;

    if (work->timer == 0) {
        work->u.sprite.animId = 5;
        work->u.sprite.frame = 0;
        work->u.sprite.w = 0x40;
        work->u.sprite.h = 0x50;
        work->u.sprite.x = 0x60;
        work->u.sprite.y = 0x38;
    }
    FieldEff_DrawScaledSpriteAlt(work);
    if (work->timer == 0x13) {
        work->flags.bits.active = 0;
    }
}

/* 0x021cf290 */
void FieldEff_DrawScaledSpriteAlt(FieldEffectWork *work) {
    FieldSpriteAnimFrame *frameData = func_ov000_021d60c0(work->u.sprite.animId, work->u.sprite.frame);
    s16 x = work->u.sprite.x;
    s16 y = work->u.sprite.y;
    s32 scaleX = frameData->scaleX;
    s32 scaleY;
    if (scaleX > 0x100) {
        x -= ((scaleX - 0x100) * (work->u.sprite.w >> 1)) >> 8;
    }
    scaleY = frameData->scaleY;
    if (scaleY > 0x100) {
        y -= ((scaleY - 0x100) * (work->u.sprite.h >> 1)) >> 8;
    }
    if (scaleX != 0x100 || scaleY != 0x100) {
        func_ov000_021d5b48(work->u.sprite.animId, work->u.sprite.frame, 0x7FFF, 0, x, y, 2, 1);
    } else {
        func_ov000_021d6490(work->u.sprite.animId, work->u.sprite.frame, 0x7FFF, 0, x, y, 2, 1);
    }
    work->u.sprite.frame++;
}

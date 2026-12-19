/* Reverse emission order for mwccarm 1.2/sp4 */

#include "types.h"
#include "arm9_common.h"
#include "game_state.h"
#include "field_map.h"

typedef struct Ov000CamPos {
    s16 x;
    s16 y;
} Ov000CamPos;

typedef void (*FieldBannerStateFunc)(void *, FieldEffectWork *);

extern u8 data_021531ac[];
extern u8 data_ov000_0222f360[];
extern u8 data_ov000_0222d360[];
extern u8 data_ov000_02200428[];
extern u8 data_ov000_0222dd54[];
extern FieldBannerStateFunc data_ov000_021f8e98[];

void FieldParticle_SpawnEmitter(u16 arg0, u16 arg1, Ov000CamPos *pos);
s32 func_ov000_021b44b4(s32 arg0, s32 arg1, s32 arg2);
FieldSpriteAnimFrame *FieldEffAnim_GetFrame(u8 animId, u16 frame);
void FieldEff_DrawAffineOamClipMain(u8 animId, u16 frame, s32 arg2, s32 arg3, s32 x, s32 y, s32 arg6, s32 arg7);
void FieldEff_DrawMainOamSimpleEx(u8 animId, u16 frame, s32 arg2, s32 arg3, s32 x, s32 y, s32 arg6, s32 arg7);
void FieldEff_DrawAffineOamClipMainOnly(u8 animId, u16 frame, s32 arg2, s32 arg3, s32 x, s32 y, s32 arg6);
void FieldEff_DrawMainOamSimple(u8 animId, u16 frame, s32 arg2, s32 arg3, s32 x, s32 y, s32 arg6);

void FieldEff_Banner_DrawSpriteScaled(FieldEffectWork *work, s32 arg1);
void FieldEff_Banner_DrawSpriteScaledAlt(FieldEffectWork *work, s32 arg1);
void FieldEff_Banner_DrawSprite(FieldEffectWork *work, s32 arg1);

void func_ov000_021cfbd8(void *arg0, FieldEffectWork *work) {
    (void)arg0;
    if (work->timer == 0) {
        work->u.sprite.animId = 1;
        work->u.sprite.frame = 0;
        work->u.sprite.w = 0xd8;
        work->u.sprite.h = 0x30;
        switch (g_GameState.flags.bits.language) {
        case 3:
            work->u.sprite.x = 0x34;
            work->u.sprite.y = 0x48;
            break;
        default:
            work->u.sprite.x = 0x14;
            work->u.sprite.y = 0x48;
            break;
        }
    }
    FieldEff_Banner_DrawSpriteScaled(work, 2);
    if (work->timer == 0x1d) {
        *(u32 *)(data_021531ac + 0x14) = 0;
        work->flags.bits.active = 0;
    }
}

void func_ov000_021cfb1c(void *arg0, FieldEffectWork *work) {
    (void)arg0;
    if (work->timer == 0) {
        Ov000CamPos pos;

        work->u.sprite.animId = 3;
        work->u.sprite.frame = 0;
        work->u.sprite.w = 0xa0;
        work->u.sprite.h = 0x40;
        work->u.sprite.x = 0x4a;
        work->u.sprite.y = 0x60;
        pos.x = 0x80;
        pos.y = -8;
        FieldParticle_SpawnEmitter(0, 2, &pos);
        *(u32 *)(data_ov000_0222d360 + 0xb74) = *(u32 *)(data_ov000_0222f360 + 0xc28);
    }
    if (work->timer >= 0x1e) {
        FieldEff_Banner_DrawSpriteScaledAlt(work, 2);
    }
    if (work->timer == 0xef) {
        work->flags.bits.active = 0;
    }
}

void func_ov000_021cfa0c(void *arg0, FieldEffectWork *work) {
    (void)arg0;
    if (work->timer == 0) {
        work->u.sprite.animId = 5;
        work->u.sprite.frame = 0;
        work->u.sprite.w = 0xe0;
        work->u.sprite.h = 0x30;
        switch (g_GameState.flags.bits.language) {
        case 1:
            work->u.sprite.x = 0x2c;
            work->u.sprite.y = 0x28;
            break;
        case 2:
            work->u.sprite.x = 0x18;
            work->u.sprite.y = 0x48;
            break;
        case 3:
            work->u.sprite.x = 0x28;
            work->u.sprite.y = 0x48;
            break;
        default:
            work->u.sprite.x = 0x10;
            work->u.sprite.y = 0x48;
            break;
        }
    }
    FieldEff_Banner_DrawSprite(work, 0);
    if (func_ov000_021b44b4(0, 4, 0) == 0) {
        func_02002f34(data_ov000_02200428, data_ov000_0222dd54, 0x1c, 0x80);
    }
    if (work->timer == 0x4f) {
        work->flags.bits.active = 0;
    }
}

void FieldEff_Banner_DrawSpriteScaled(FieldEffectWork *work, s32 arg1) {
    FieldSpriteAnimFrame *frame = FieldEffAnim_GetFrame(work->u.sprite.animId, work->u.sprite.frame);
    s32 x;
    s32 y;
    s32 scaleX;
    s32 scaleY;

    scaleX = frame->scaleX;
    x = work->u.sprite.x;
    y = work->u.sprite.y;

    if (scaleX > 0x100) {
        x = (s16)(x - (((scaleX - 0x100) * (work->u.sprite.w >> 1)) >> 8));
    }
    scaleY = frame->scaleY;
    if (scaleY > 0x100) {
        y = (s16)(y - (((scaleY - 0x100) * (work->u.sprite.h >> 1)) >> 8));
    }
    if (scaleX != 0x100 || scaleY != 0x100) {
        FieldEff_DrawAffineOamClipMain(work->u.sprite.animId, work->u.sprite.frame, 0x7fff, 0, x, y, arg1, 1);
    } else {
        FieldEff_DrawMainOamSimpleEx(work->u.sprite.animId, work->u.sprite.frame, 0x7fff, 0, x, y, arg1, 1);
    }
    work->u.sprite.frame++;
}

void FieldEff_Banner_DrawSpriteScaledAlt(FieldEffectWork *work, s32 arg1) {
    FieldSpriteAnimFrame *frame = FieldEffAnim_GetFrame(work->u.sprite.animId, work->u.sprite.frame);
    s32 scaleX = frame->scaleX;
    s32 x = work->u.sprite.x;
    s32 y = work->u.sprite.y;
    s32 scaleY;

    if (scaleX > 0x100) {
        x = (s16)(x - (((scaleX - 0x100) * (work->u.sprite.w >> 1)) >> 8));
    }
    scaleY = frame->scaleY;
    if (scaleY > 0x100) {
        y = (s16)(y - (((scaleY - 0x100) * (work->u.sprite.h >> 1)) >> 8));
    }
    FieldEff_DrawAffineOamClipMainOnly(work->u.sprite.animId, work->u.sprite.frame, 0x7fff, 0, x, y, arg1);
    work->u.sprite.frame++;
}

void FieldEff_Banner_DrawSprite(FieldEffectWork *work, s32 arg1) {
    FieldEff_DrawMainOamSimple(work->u.sprite.animId, work->u.sprite.frame, 0x7fff, 0, work->u.sprite.x, work->u.sprite.y, arg1);
    work->u.sprite.frame++;
}

void FieldEff_Banner_Dispatch(void *arg0, FieldEffectWork *work) {
    data_ov000_021f8e98[work->state](arg0, work);
    if (work->flags.bits.active) {
        work->timer++;
    }
}

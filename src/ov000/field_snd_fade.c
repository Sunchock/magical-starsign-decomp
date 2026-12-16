/* Reverse emission order for mwccarm 1.2/sp4 */
#include "field.h"
#include "types.h"

typedef struct FieldHdmaFadeState {
    /* 0x00 */ u16 duration;
    /* 0x02 */ u16 step;
    /* 0x04 */ u16 startA;
    /* 0x06 */ u16 startB;
    /* 0x08 */ u16 endA;
    /* 0x0A */ u16 endB;
    /* 0x0C */ struct {
        u16 active : 1;
        u16 rest : 15;
    } flags;
} FieldHdmaFadeState;

typedef struct FieldSndFadeChannel {
    /* 0x00 */ u16 duration;
    /* 0x02 */ u16 step;
    /* 0x04 */ s16 start;
    /* 0x06 */ s16 end;
    /* 0x08 */ struct {
        u16 active : 1;
        u16 ch : 3;
        u16 rest : 12;
    } flags;
    /* 0x0A */ u16 pad_0A;
} FieldSndFadeChannel;

typedef struct FieldSndFadeWork {
    /* 0x00 */ FieldSndFadeChannel vol[5];
    /* 0x3C */ FieldSndFadeChannel pan[5];
} FieldSndFadeWork;

extern u16 g_FieldHdmaWork[];
extern FieldSndFadeChannel data_ov000_0220b9d4[5];
extern FieldSndFadeChannel data_ov000_0220ba10[5];
extern u16 data_ov000_022e1560;

extern s32 Math_LerpAlt(s32 start, s32 end, s32 step, s32 total);
extern s32 Math_Lerp(s32 start, s32 end, s32 step, s32 total);
extern void func_02005f5c(s32 ch, s32 pan);
extern void func_02005fac(s32 ch, u16 vol);

void func_ov000_021cca04(FieldHdmaFadeState *state);
void func_ov000_021cc948(FieldHdmaFadeState *state);
void Field_StartSndVolFade(u32 ch, u16 start, u16 end, u32 duration);
void Field_StartSndPanFade(u32 ch, s16 start, s16 end, u32 duration);
void Field_UpdateSndFades(FieldSndFadeWork *work);
void Field_StepSndVolFade(FieldSndFadeChannel *ch);
void Field_StepSndPanFade(FieldSndFadeChannel *ch);
void func_ov000_021cc69c(s32 mode);

void func_ov000_021cca04(FieldHdmaFadeState *state) {
    u16 valA;
    u16 valB;

    if (!state->flags.active) {
        return;
    }

    valA = Math_LerpAlt(state->startA, state->endA, state->step, state->duration);
    valB = Math_LerpAlt(state->startB, state->endB, state->step, state->duration);
    g_FieldCtrlState.unk_EE = valA | (valB << 8);
    g_FieldHdmaWork[1] = g_FieldCtrlState.unk_EE;

    state->step++;
    if (state->step > state->duration) {
        state->flags.active = 0;
        state->startA = 0;
        state->startB = 0;
        state->endA = 0;
        state->endB = 0;
    }
}

void func_ov000_021cc948(FieldHdmaFadeState *state) {
    u16 valA;
    u16 valB;

    if (!state->flags.active) {
        return;
    }

    valA = Math_LerpAlt(state->startA, state->endA, state->step, state->duration);
    valB = Math_LerpAlt(state->startB, state->endB, state->step, state->duration);
    g_FieldCtrlState.unk_F4 = valA | (valB << 8);
    g_FieldHdmaWork[0x33] = g_FieldCtrlState.unk_F4;

    state->step++;
    if (state->step > state->duration) {
        state->flags.active = 0;
        state->startA = 0;
        state->startB = 0;
        state->endA = 0;
        state->endB = 0;
    }
}

void Field_StartSndVolFade(u32 ch, u16 start, u16 end, u32 duration) {
    FieldSndFadeChannel *entry;

    if (ch >= 5) {
        return;
    }
    if (duration <= 1) {
        func_02005fac(ch, end);
        return;
    }

    entry = &data_ov000_0220b9d4[ch];
    entry->flags.active = 1;
    entry->start = start;
    entry->end = end;
    entry->step = 0;
    data_ov000_0220b9d4[ch].duration = duration;
}

void Field_StartSndPanFade(u32 ch, s16 start, s16 end, u32 duration) {
    FieldSndFadeChannel *entry;

    if (ch >= 5) {
        return;
    }
    if (duration <= 1) {
        func_02005f5c(ch, end);
        return;
    }

    entry = &data_ov000_0220ba10[ch];
    entry->flags.active = 1;
    entry->start = start;
    entry->end = end;
    entry->step = 0;
    data_ov000_0220ba10[ch].duration = duration;
}

void Field_UpdateSndFades(FieldSndFadeWork *work) {
    u16 i;

    for (i = 0; i < 5; i++) {
        if (work->vol[i].flags.active) {
            Field_StepSndVolFade(&work->vol[i]);
        }
        if (work->pan[i].flags.active) {
            Field_StepSndPanFade(&work->pan[i]);
        }
    }
}

void Field_StepSndVolFade(FieldSndFadeChannel *ch) {
    u16 vol;

    vol = Math_LerpAlt((u16)ch->start, (u16)ch->end, ch->step, ch->duration);
    func_02005fac(ch->flags.ch, vol);
    ch->step++;
    if (ch->step > ch->duration) {
        ch->flags.active = 0;
    }
}

void Field_StepSndPanFade(FieldSndFadeChannel *ch) {
    s16 pan;

    pan = Math_Lerp(ch->start, ch->end, ch->step, ch->duration);
    func_02005f5c(ch->flags.ch, pan);
    ch->step++;
    if (ch->step > ch->duration) {
        ch->flags.active = 0;
    }
}

void func_ov000_021cc69c(s32 mode) {
    u16 val;

    switch (mode) {
    case 1:
        val = 0;
        break;
    case 2:
        val = 1;
        break;
    case 3:
        val = 2;
        break;
    case 4:
        val = 3;
        break;
    case 5:
        val = 4;
        break;
    case 6:
        val = 5;
        break;
    case 7:
        val = 6;
        break;
    case 0:
    default:
        return;
    }

    g_FieldOverlayFlagB.flags_3A.bit0 = 1;
    g_FieldOverlayFlagB.unk_34 = val;
    g_FieldOverlayFlagB.unk_36 = 0;
    g_FieldOverlayFlagB.unk_38 = 0;
    g_FieldMapRenderState.flags_1F4 |= 0x80;
    data_ov000_022e1560 = val;
}

/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "field_dialog.h"
#include "gfx.h"

typedef union Ov000BgFlags16 {
    u16 raw;
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 rest : 13;
    } bits;
} Ov000BgFlags16;

typedef struct Ov000BgSlotEntry {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x36];
} Ov000BgSlotEntry;

typedef struct Ov000BgCtrlA {
    /* 0x00 */ u8 unk_00[0xA4];
    /* 0xA4 */ u16 unk_A4;
    /* 0xA6 */ u16 unk_A6;
    /* 0xA8 */ u8 unk_A8[0x2A];
    /* 0xD2 */ Ov000BgFlags16 flags_D2;
    /* 0xD4 */ u8 unk_D4[0x08];
    /* 0xDC */ u16 unk_DC;
    /* 0xDE */ u16 unk_DE;
} Ov000BgCtrlA;

typedef struct Ov000BgCtrlB {
    /* 0x00 */ u8 unk_00[0x0A];
    /* 0x0A */ Ov000BgFlags16 flags_0A;
    /* 0x0C */ u8 unk_0C[0x08];
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u16 unk_16;
    /* 0x18 */ u8 unk_18[0x2A];
    /* 0x42 */ Ov000BgFlags16 flags_42;
    /* 0x44 */ u8 unk_44[0x08];
    /* 0x4C */ u16 unk_4C;
    /* 0x4E */ u16 unk_4E;
    /* 0x50 */ u8 unk_50[0x2A];
    /* 0x7A */ Ov000BgFlags16 flags_7A;
    /* 0x7C */ u8 unk_7C[0x08];
    /* 0x84 */ u16 unk_84;
    /* 0x86 */ u16 unk_86;
    /* 0x88 */ u8 unk_88[0x2A];
    /* 0xB2 */ Ov000BgFlags16 flags_B2;
    /* 0xB4 */ u8 unk_B4[0x08];
    /* 0xBC */ u16 unk_BC;
    /* 0xBE */ u16 unk_BE;
    /* 0xC0 */ u8 unk_C0[0x2A];
    /* 0xEA */ Ov000BgFlags16 flags_EA;
} Ov000BgCtrlB;

typedef union Ov000HdmaFlags {
    u32 raw;
    struct {
        u32 unk_0_16 : 17;
        u32 bit17 : 1;
        u32 bit18 : 1;
        u32 bit19 : 1;
        u32 bit20 : 1;
        u32 bit21 : 1;
        u32 bit22 : 1;
        u32 unk_23_24 : 2;
        u32 bit25 : 1;
        u32 bit26 : 1;
        u32 bit27 : 1;
        u32 bit28 : 1;
        u32 bit29 : 1;
        u32 bit30 : 1;
        u32 bit31 : 1;
    } bits;
} Ov000HdmaFlags;

typedef struct Ov000HdmaBgTables {
    /* 0x000 */ u16 hofs[0xC0];
    /* 0x180 */ u16 vofs[0xC0];
} Ov000HdmaBgTables;

typedef struct Ov000HdmaTables {
    /* 0x000000 */ u8 unk_000000[0x12F584];
    /* 0x12F584 */ vu16 win0[0xC0];
    /* 0x12F704 */ vu16 win1[0xC0];
    /* 0x12F884 */ u8 unk_12F884[0x300];
    /* 0x12FB84 */ Ov000HdmaBgTables bg[6];
} Ov000HdmaTables;

extern Ov000BgCtrlA data_0217d660;
extern Ov000BgSlotEntry data_0217d730[];
extern Ov000BgSlotEntry data_0217d7d8[];
extern Ov000HdmaTables g_FieldHdmaWork;
extern Ov000HdmaFlags data_ov000_02385c6c;

/* 0x021ba86c */
void MapHdma_UpdateBankAWave(void) {
    u16 i;
    u16 phase;
    u16 amp;
    u16 base1;
    u16 base2;
    u16 base3;

    data_ov000_02385c6c.bits.bit17 |= data_0217d660.flags_D2.bits.bit1;
    data_ov000_02385c6c.bits.bit18 |= ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_0A.bits.bit1;
    data_ov000_02385c6c.bits.bit19 |= ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_42.bits.bit1;
    data_ov000_02385c6c.bits.bit20 |= data_0217d660.flags_D2.bits.bit2;
    data_ov000_02385c6c.bits.bit21 |= ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_0A.bits.bit2;
    data_ov000_02385c6c.bits.bit22 |= ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_42.bits.bit2;

    if (data_0217d660.flags_D2.bits.bit1 || ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_0A.bits.bit1 || ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_42.bits.bit1) {
        phase = g_FieldMapState.unk_1A;
        amp = g_FieldMapState.unk_1E;
        base1 = data_0217d660.unk_A4;
        base2 = data_0217d660.unk_DC;
        base3 = ((Ov000BgCtrlB *)&g_FieldTransitionState)->unk_14;
        if (g_FieldCtrlState.flags_12C.bits.bit7) {
            i = 0;
            do {
                u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
                phase += g_FieldMapState.unk_22;
                g_FieldHdmaWork.bg[0].hofs[i] = base1 + delta;
                g_FieldHdmaWork.bg[1].hofs[i] = base2 - delta;
                g_FieldHdmaWork.bg[2].hofs[i] = base3 + delta;
            } while (++i < 0xC0);
        } else {
            i = 0;
            do {
                u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
                phase += g_FieldMapState.unk_22;
                g_FieldHdmaWork.bg[0].hofs[i] = base1 + delta;
                g_FieldHdmaWork.bg[1].hofs[i] = base2 + delta;
                g_FieldHdmaWork.bg[2].hofs[i] = base3 + delta;
            } while (++i < 0xC0);
        }
    }

    if (data_0217d660.flags_D2.bits.bit2 || ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_0A.bits.bit2 || ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_42.bits.bit2) {
        phase = g_FieldMapState.unk_1A;
        amp = g_FieldMapState.unk_1E;
        base1 = data_0217d660.unk_A6;
        base2 = data_0217d660.unk_DE;
        base3 = ((Ov000BgCtrlB *)&g_FieldTransitionState)->unk_16;
        if (g_FieldCtrlState.flags_12C.bits.bit8) {
            i = 0;
            do {
                u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
                g_FieldHdmaWork.bg[0].vofs[i] = base1 + delta;
                phase += g_FieldMapState.unk_22;
                g_FieldHdmaWork.bg[1].vofs[i] = base2 - delta;
                g_FieldHdmaWork.bg[2].vofs[i] = base3 + delta;
            } while (++i < 0xC0);
        } else {
            i = 0;
            do {
                u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
                g_FieldHdmaWork.bg[0].vofs[i] = base1 + delta;
                phase += g_FieldMapState.unk_22;
                g_FieldHdmaWork.bg[1].vofs[i] = base2 + delta;
                g_FieldHdmaWork.bg[2].vofs[i] = base3 + delta;
            } while (++i < 0xC0);
        }
    }

    g_FieldMapState.unk_1A += g_FieldMapState.unk_22 * (data_0217d730[g_FieldGfxState.flags_08.bits.activeSlot].unk_00 + 1);
}

/* 0x021ba4b4 */
void MapHdma_UpdateBankBWave(void) {
    u16 i;
    u16 phase;
    u16 amp;
    u16 base1;
    u16 base2;
    u16 base3;

    data_ov000_02385c6c.bits.bit25 |= ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_7A.bits.bit1;
    data_ov000_02385c6c.bits.bit27 |= ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_B2.bits.bit1;
    data_ov000_02385c6c.bits.bit28 |= ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_EA.bits.bit1;
    data_ov000_02385c6c.bits.bit26 |= ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_7A.bits.bit2;
    data_ov000_02385c6c.bits.bit29 |= ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_B2.bits.bit2;
    data_ov000_02385c6c.bits.bit30 |= ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_EA.bits.bit2;

    if (((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_7A.bits.bit1 || ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_EA.bits.bit1 || ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_EA.bits.bit1) {
        phase = g_FieldMapState.unk_1C;
        amp = g_FieldMapState.unk_20;
        base1 = ((Ov000BgCtrlB *)&g_FieldTransitionState)->unk_4C;
        base2 = ((Ov000BgCtrlB *)&g_FieldTransitionState)->unk_84;
        base3 = ((Ov000BgCtrlB *)&g_FieldTransitionState)->unk_BC;
        if (g_FieldCtrlState.flags_12C.bits.bit7) {
            i = 0;
            do {
                u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
                phase += g_FieldMapState.unk_24;
                g_FieldHdmaWork.bg[3].hofs[i] = base1 + delta;
                g_FieldHdmaWork.bg[4].hofs[i] = base2 - delta;
                g_FieldHdmaWork.bg[5].hofs[i] = base3 + delta;
            } while (++i < 0xC0);
        } else {
            i = 0;
            do {
                u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
                phase += g_FieldMapState.unk_24;
                g_FieldHdmaWork.bg[3].hofs[i] = base1 + delta;
                g_FieldHdmaWork.bg[4].hofs[i] = base2 + delta;
                g_FieldHdmaWork.bg[5].hofs[i] = base3 + delta;
            } while (++i < 0xC0);
        }
    }

    if (((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_7A.bits.bit2 || ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_EA.bits.bit2 || ((Ov000BgCtrlB *)&g_FieldTransitionState)->flags_EA.bits.bit2) {
        phase = g_FieldMapState.unk_1C;
        amp = g_FieldMapState.unk_20;
        base1 = ((Ov000BgCtrlB *)&g_FieldTransitionState)->unk_4E;
        base2 = ((Ov000BgCtrlB *)&g_FieldTransitionState)->unk_86;
        base3 = ((Ov000BgCtrlB *)&g_FieldTransitionState)->unk_BE;
        if (g_FieldCtrlState.flags_12C.bits.bit8) {
            i = 0;
            do {
                u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
                g_FieldHdmaWork.bg[3].vofs[i] = base1 + delta;
                phase += g_FieldMapState.unk_24;
                g_FieldHdmaWork.bg[4].vofs[i] = base2 - delta;
                g_FieldHdmaWork.bg[5].vofs[i] = base3 + delta;
            } while (++i < 0xC0);
        } else {
            i = 0;
            do {
                u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
                g_FieldHdmaWork.bg[3].vofs[i] = base1 + delta;
                phase += g_FieldMapState.unk_24;
                g_FieldHdmaWork.bg[4].vofs[i] = base2 + delta;
                g_FieldHdmaWork.bg[5].vofs[i] = base3 + delta;
            } while (++i < 0xC0);
        }
    }

    g_FieldMapState.unk_1C += g_FieldMapState.unk_24 * (data_0217d7d8[g_FieldGfxState.flags_1C.bits.activeSlot].unk_00 + 1);
}

/* 0x021ba3c8 */
void MapHdma_UpdateBankAWaveHofs(s32 amp, u16 step, u16 *phasePtr) {
    u16 base1 = data_0217d660.unk_A4;
    u16 base2 = data_0217d660.unk_DC;
    u16 base3 = ((Ov000BgCtrlB *)&g_FieldTransitionState)->unk_14;
    u16 phase = *phasePtr;
    u16 i = 0;

    do {
        u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
        g_FieldHdmaWork.bg[0].hofs[i] = base1 + delta;
        g_FieldHdmaWork.bg[1].hofs[i] = base2 + delta;
        g_FieldHdmaWork.bg[2].hofs[i] = base3 + delta;
        phase += step;
    } while (++i < 0xC0);

    *phasePtr += step * (data_0217d730[g_FieldGfxState.flags_08.bits.activeSlot].unk_00 + 1);
}

/* 0x021ba290 */
void MapHdma_UpdateAllWaveHofs(s32 amp, u16 step, u16 *phasePtr) {
    u16 base6 = ((Ov000BgCtrlB *)&g_FieldTransitionState)->unk_BC;
    u16 base1 = data_0217d660.unk_A4;
    u16 base2 = data_0217d660.unk_DC;
    u16 base3 = ((Ov000BgCtrlB *)&g_FieldTransitionState)->unk_14;
    u16 base4 = ((Ov000BgCtrlB *)&g_FieldTransitionState)->unk_4C;
    u16 base5 = ((Ov000BgCtrlB *)&g_FieldTransitionState)->unk_84;
    u16 phase = *phasePtr;
    u16 i = 0;

    do {
        u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
        g_FieldHdmaWork.bg[0].hofs[i] = base1 + delta;
        g_FieldHdmaWork.bg[1].hofs[i] = base2 + delta;
        g_FieldHdmaWork.bg[2].hofs[i] = base3 + delta;
        g_FieldHdmaWork.bg[3].hofs[i] = base4 + delta;
        g_FieldHdmaWork.bg[4].hofs[i] = base5 + delta;
        g_FieldHdmaWork.bg[5].hofs[i] = base6 + delta;
        phase += step;
    } while (++i < 0xC0);

    *phasePtr += step * (data_0217d730[g_FieldGfxState.flags_08.bits.activeSlot].unk_00 + 1);
}

/* 0x021ba1ac */
void MapHdma_UpdateBankBWaveHofs(s32 amp, u16 step, u16 *phasePtr) {
    u16 base1 = ((Ov000BgCtrlB *)&g_FieldTransitionState)->unk_4C;
    u16 base2 = ((Ov000BgCtrlB *)&g_FieldTransitionState)->unk_84;
    u16 base3 = ((Ov000BgCtrlB *)&g_FieldTransitionState)->unk_BC;
    u16 phase = *phasePtr;
    u16 i = 0;

    do {
        u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
        g_FieldHdmaWork.bg[3].hofs[i] = base1 + delta;
        g_FieldHdmaWork.bg[4].hofs[i] = base2 + delta;
        g_FieldHdmaWork.bg[5].hofs[i] = base3 + delta;
        phase += step;
    } while (++i < 0xC0);

    *phasePtr += step * (data_0217d730[g_FieldGfxState.flags_1C.bits.activeSlot].unk_00 + 1);
}

/* 0x021b9fe4 */
void MapHdma_FillSplitWipeA(u32 param_1, s32 param_2) {
    if (param_2 == 0) {
        u16 fill;
        s16 i;
        u16 bot;
        u16 top;
        s16 cur = (s16)param_1;

        bot = 0x60;
        if (cur < 0x100) {
            fill = cur;
        } else {
            fill = 0xFF;
        }

        i = 0;
        top = 0x60;
        do {
            if (i & 1) {
                g_FieldHdmaWork.win0[bot] = g_FieldHdmaWork.win0[top] = fill;
            } else {
                g_FieldHdmaWork.win0[bot] = g_FieldHdmaWork.win0[top] = 0;
            }
            if (cur > 0) {
                cur--;
                if (cur < 0x100) {
                    fill = (u16)cur;
                }
            }
            bot--;
            top++;
        } while (++i < 0x60);
    } else {
        u16 fill;
        u16 delay;
        u16 bot;
        u16 top;
        s16 cur;
        s16 i;

        delay = 0;
        if (param_1 < 0x80) {
            fill = 0;
        } else if (param_1 < 0x180) {
            cur = 0x100 - (param_1 - 0x80);
            fill = (cur << 8) | 0xFF;
        } else {
            cur = 0;
            delay = param_1 - 0x180;
            fill = 0xFF;
        }

        bot = 0x60;
        top = 0x60;
        i = 0;
        do {
            if (i & 1) {
                g_FieldHdmaWork.win0[bot] = g_FieldHdmaWork.win0[top] = 0xFF;
            } else {
                g_FieldHdmaWork.win0[bot] = g_FieldHdmaWork.win0[top] = fill;
            }
            if (param_1 >= 0x80) {
                if (delay == 0) {
                    cur++;
                } else {
                    delay--;
                }
                if (cur < 0x100) {
                    fill = (cur << 8) | 0xFF;
                }
            }
            bot--;
            top++;
        } while (++i < 0x60);
    }
}

/* 0x021b9e28 */
void MapHdma_FillSplitWipeB(u32 param_1, s32 param_2) {
    if (param_2 == 0) {
        s16 i;
        u16 fill;
        u16 delay;
        u16 bot;
        u16 top;
        s16 cur;

        delay = 0;
        if (param_1 < 0x80) {
            fill = 0;
        } else if (param_1 < 0x180) {
            cur = 0x100 - (param_1 - 0x80);
            fill = (cur << 8) | 0xFF;
        } else {
            cur = 0;
            delay = param_1 - 0x180;
            fill = 0xFF;
        }

        bot = 0x60;
        top = 0x60;
        i = 0;
        do {
            if (i & 1) {
                g_FieldHdmaWork.win1[bot] = g_FieldHdmaWork.win1[top] = 0;
            } else {
                g_FieldHdmaWork.win1[bot] = g_FieldHdmaWork.win1[top] = fill;
            }
            if (param_1 >= 0x80) {
                if (delay == 0) {
                    cur++;
                } else {
                    delay--;
                }
                if (cur < 0x100) {
                    fill = (cur << 8) | 0xFF;
                }
            }
            bot--;
            top++;
        } while (++i < 0x60);
    } else {
        u16 fill;
        s16 i;
        u16 bot;
        u16 top;
        s16 cur = (s16)param_1;

        bot = 0x60;
        top = 0x60;
        fill = 0xFF;
        i = 0;
        do {
            if (i & 1) {
                g_FieldHdmaWork.win1[bot] = g_FieldHdmaWork.win1[top] = fill;
            } else {
                g_FieldHdmaWork.win1[bot] = g_FieldHdmaWork.win1[top] = 0xFF;
            }
            if (cur > 0) {
                cur--;
                if (cur < 0x100) {
                    fill = (u16)cur;
                }
            }
            bot--;
            top++;
        } while (++i < 0x60);
    }
}

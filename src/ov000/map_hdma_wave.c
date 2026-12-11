/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "gfx.h"

typedef struct Ov000GfxBlendBits {
    union {
        u32 raw;
        struct {
            u32 bits0_23 : 24;
            u32 bits24_25 : 2;
            u32 bit26 : 1;
            u32 rest : 5;
        } bits;
    };
} Ov000GfxBlendBits;

typedef struct Ov000GfxState {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ Ov000GfxBlendBits flags_08;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ Ov000GfxBlendBits flags_1C;
} Ov000GfxState;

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

typedef struct Ov000FieldWaveCtrl {
    /* 0x000 */ u8 unk_00[0x12C];
    /* 0x12C */ union {
        u32 raw;
        struct {
            u32 unk_0_6 : 7;
            u32 bit7 : 1;
            u32 bit8 : 1;
            u32 rest : 23;
        } bits;
    } flags_12C;
} Ov000FieldWaveCtrl;

typedef struct Ov000WaveState {
    /* 0x00 */ u8 unk_00[0x1A];
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ u16 unk_22;
    /* 0x24 */ u16 unk_24;
} Ov000WaveState;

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

extern Ov000GfxState data_02153660;
extern Ov000BgCtrlA data_0217d660;
extern Ov000BgSlotEntry data_0217d730[];
extern Ov000BgCtrlB data_0217d760;
extern Ov000BgSlotEntry data_0217d7d8[];
extern Ov000FieldWaveCtrl data_0217f660;
extern Ov000WaveState data_0217f760;
extern Ov000HdmaTables data_ov000_02200360;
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
    data_ov000_02385c6c.bits.bit18 |= data_0217d760.flags_0A.bits.bit1;
    data_ov000_02385c6c.bits.bit19 |= data_0217d760.flags_42.bits.bit1;
    data_ov000_02385c6c.bits.bit20 |= data_0217d660.flags_D2.bits.bit2;
    data_ov000_02385c6c.bits.bit21 |= data_0217d760.flags_0A.bits.bit2;
    data_ov000_02385c6c.bits.bit22 |= data_0217d760.flags_42.bits.bit2;

    if (data_0217d660.flags_D2.bits.bit1 || data_0217d760.flags_0A.bits.bit1 || data_0217d760.flags_42.bits.bit1) {
        phase = data_0217f760.unk_1A;
        amp = data_0217f760.unk_1E;
        base1 = data_0217d660.unk_A4;
        base2 = data_0217d660.unk_DC;
        base3 = data_0217d760.unk_14;
        if (data_0217f660.flags_12C.bits.bit7) {
            i = 0;
            do {
                u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
                phase += data_0217f760.unk_22;
                data_ov000_02200360.bg[0].hofs[i] = base1 + delta;
                data_ov000_02200360.bg[1].hofs[i] = base2 - delta;
                data_ov000_02200360.bg[2].hofs[i] = base3 + delta;
            } while (++i < 0xC0);
        } else {
            i = 0;
            do {
                u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
                phase += data_0217f760.unk_22;
                data_ov000_02200360.bg[0].hofs[i] = base1 + delta;
                data_ov000_02200360.bg[1].hofs[i] = base2 + delta;
                data_ov000_02200360.bg[2].hofs[i] = base3 + delta;
            } while (++i < 0xC0);
        }
    }

    if (data_0217d660.flags_D2.bits.bit2 || data_0217d760.flags_0A.bits.bit2 || data_0217d760.flags_42.bits.bit2) {
        phase = data_0217f760.unk_1A;
        amp = data_0217f760.unk_1E;
        base1 = data_0217d660.unk_A6;
        base2 = data_0217d660.unk_DE;
        base3 = data_0217d760.unk_16;
        if (data_0217f660.flags_12C.bits.bit8) {
            i = 0;
            do {
                u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
                data_ov000_02200360.bg[0].vofs[i] = base1 + delta;
                phase += data_0217f760.unk_22;
                data_ov000_02200360.bg[1].vofs[i] = base2 - delta;
                data_ov000_02200360.bg[2].vofs[i] = base3 + delta;
            } while (++i < 0xC0);
        } else {
            i = 0;
            do {
                u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
                data_ov000_02200360.bg[0].vofs[i] = base1 + delta;
                phase += data_0217f760.unk_22;
                data_ov000_02200360.bg[1].vofs[i] = base2 + delta;
                data_ov000_02200360.bg[2].vofs[i] = base3 + delta;
            } while (++i < 0xC0);
        }
    }

    data_0217f760.unk_1A += data_0217f760.unk_22 * (data_0217d730[data_02153660.flags_08.bits.bits24_25].unk_00 + 1);
}

/* 0x021ba4b4 */
void MapHdma_UpdateBankBWave(void) {
    u16 i;
    u16 phase;
    u16 amp;
    u16 base1;
    u16 base2;
    u16 base3;

    data_ov000_02385c6c.bits.bit25 |= data_0217d760.flags_7A.bits.bit1;
    data_ov000_02385c6c.bits.bit27 |= data_0217d760.flags_B2.bits.bit1;
    data_ov000_02385c6c.bits.bit28 |= data_0217d760.flags_EA.bits.bit1;
    data_ov000_02385c6c.bits.bit26 |= data_0217d760.flags_7A.bits.bit2;
    data_ov000_02385c6c.bits.bit29 |= data_0217d760.flags_B2.bits.bit2;
    data_ov000_02385c6c.bits.bit30 |= data_0217d760.flags_EA.bits.bit2;

    if (data_0217d760.flags_7A.bits.bit1 || data_0217d760.flags_EA.bits.bit1 || data_0217d760.flags_EA.bits.bit1) {
        phase = data_0217f760.unk_1C;
        amp = data_0217f760.unk_20;
        base1 = data_0217d760.unk_4C;
        base2 = data_0217d760.unk_84;
        base3 = data_0217d760.unk_BC;
        if (data_0217f660.flags_12C.bits.bit7) {
            i = 0;
            do {
                u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
                phase += data_0217f760.unk_24;
                data_ov000_02200360.bg[3].hofs[i] = base1 + delta;
                data_ov000_02200360.bg[4].hofs[i] = base2 - delta;
                data_ov000_02200360.bg[5].hofs[i] = base3 + delta;
            } while (++i < 0xC0);
        } else {
            i = 0;
            do {
                u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
                phase += data_0217f760.unk_24;
                data_ov000_02200360.bg[3].hofs[i] = base1 + delta;
                data_ov000_02200360.bg[4].hofs[i] = base2 + delta;
                data_ov000_02200360.bg[5].hofs[i] = base3 + delta;
            } while (++i < 0xC0);
        }
    }

    if (data_0217d760.flags_7A.bits.bit2 || data_0217d760.flags_EA.bits.bit2 || data_0217d760.flags_EA.bits.bit2) {
        phase = data_0217f760.unk_1C;
        amp = data_0217f760.unk_20;
        base1 = data_0217d760.unk_4E;
        base2 = data_0217d760.unk_86;
        base3 = data_0217d760.unk_BE;
        if (data_0217f660.flags_12C.bits.bit8) {
            i = 0;
            do {
                u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
                data_ov000_02200360.bg[3].vofs[i] = base1 + delta;
                phase += data_0217f760.unk_24;
                data_ov000_02200360.bg[4].vofs[i] = base2 - delta;
                data_ov000_02200360.bg[5].vofs[i] = base3 + delta;
            } while (++i < 0xC0);
        } else {
            i = 0;
            do {
                u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
                data_ov000_02200360.bg[3].vofs[i] = base1 + delta;
                phase += data_0217f760.unk_24;
                data_ov000_02200360.bg[4].vofs[i] = base2 + delta;
                data_ov000_02200360.bg[5].vofs[i] = base3 + delta;
            } while (++i < 0xC0);
        }
    }

    data_0217f760.unk_1C += data_0217f760.unk_24 * (data_0217d7d8[data_02153660.flags_1C.bits.bits24_25].unk_00 + 1);
}

/* 0x021ba3c8 */
void MapHdma_UpdateBankAWaveHofs(s32 amp, u16 step, u16 *phasePtr) {
    u16 base1 = data_0217d660.unk_A4;
    u16 base2 = data_0217d660.unk_DC;
    u16 base3 = data_0217d760.unk_14;
    u16 phase = *phasePtr;
    u16 i = 0;

    do {
        u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
        data_ov000_02200360.bg[0].hofs[i] = base1 + delta;
        data_ov000_02200360.bg[1].hofs[i] = base2 + delta;
        data_ov000_02200360.bg[2].hofs[i] = base3 + delta;
        phase += step;
    } while (++i < 0xC0);

    *phasePtr += step * (data_0217d730[data_02153660.flags_08.bits.bits24_25].unk_00 + 1);
}

/* 0x021ba290 */
void MapHdma_UpdateAllWaveHofs(s32 amp, u16 step, u16 *phasePtr) {
    u16 base6 = data_0217d760.unk_BC;
    u16 base1 = data_0217d660.unk_A4;
    u16 base2 = data_0217d660.unk_DC;
    u16 base3 = data_0217d760.unk_14;
    u16 base4 = data_0217d760.unk_4C;
    u16 base5 = data_0217d760.unk_84;
    u16 phase = *phasePtr;
    u16 i = 0;

    do {
        u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
        data_ov000_02200360.bg[0].hofs[i] = base1 + delta;
        data_ov000_02200360.bg[1].hofs[i] = base2 + delta;
        data_ov000_02200360.bg[2].hofs[i] = base3 + delta;
        data_ov000_02200360.bg[3].hofs[i] = base4 + delta;
        data_ov000_02200360.bg[4].hofs[i] = base5 + delta;
        data_ov000_02200360.bg[5].hofs[i] = base6 + delta;
        phase += step;
    } while (++i < 0xC0);

    *phasePtr += step * (data_0217d730[data_02153660.flags_08.bits.bits24_25].unk_00 + 1);
}

/* 0x021ba1ac */
void MapHdma_UpdateBankBWaveHofs(s32 amp, u16 step, u16 *phasePtr) {
    u16 base1 = data_0217d760.unk_4C;
    u16 base2 = data_0217d760.unk_84;
    u16 base3 = data_0217d760.unk_BC;
    u16 phase = *phasePtr;
    u16 i = 0;

    do {
        u16 delta = (u16)((amp * Math_Sin256(phase)) >> 8);
        data_ov000_02200360.bg[3].hofs[i] = base1 + delta;
        data_ov000_02200360.bg[4].hofs[i] = base2 + delta;
        data_ov000_02200360.bg[5].hofs[i] = base3 + delta;
        phase += step;
    } while (++i < 0xC0);

    *phasePtr += step * (data_0217d730[data_02153660.flags_1C.bits.bits24_25].unk_00 + 1);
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
                data_ov000_02200360.win0[bot] = data_ov000_02200360.win0[top] = fill;
            } else {
                data_ov000_02200360.win0[bot] = data_ov000_02200360.win0[top] = 0;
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
                data_ov000_02200360.win0[bot] = data_ov000_02200360.win0[top] = 0xFF;
            } else {
                data_ov000_02200360.win0[bot] = data_ov000_02200360.win0[top] = fill;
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
                data_ov000_02200360.win1[bot] = data_ov000_02200360.win1[top] = 0;
            } else {
                data_ov000_02200360.win1[bot] = data_ov000_02200360.win1[top] = fill;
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
                data_ov000_02200360.win1[bot] = data_ov000_02200360.win1[top] = fill;
            } else {
                data_ov000_02200360.win1[bot] = data_ov000_02200360.win1[top] = 0xFF;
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

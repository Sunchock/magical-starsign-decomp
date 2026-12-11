/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "gfx.h"

typedef struct Ov000GfxState {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 mode : 4;
            u32 unk_4 : 20;
            u32 bits24_25 : 2;
            u32 bits26_27 : 2;
            u32 bit28 : 1;
            u32 bit29 : 1;
            u32 rest : 2;
        } bits;
    } flags_00;
} Ov000GfxState;

typedef struct MapSlotInfo {
    union {
        u16 raw;
        struct {
            u16 pagesXMinus1 : 3;
            u16 pagesYMinus1 : 3;
            u16 scrollModeX : 3;
            u16 scrollModeY : 3;
            u16 bit12 : 1;
            u16 bit13 : 1;
            u16 rest : 2;
        } bits;
    } dims;
    u16 unk_02;
} MapSlotInfo;

typedef struct BgScrollEntry {
    /* 0x00 */ s16 tileX;
    /* 0x02 */ s16 tileY;
    /* 0x04 */ s16 subX;
    /* 0x06 */ s16 subY;
    /* 0x08 */ u16 fineX;
    /* 0x0A */ u16 fineY;
    /* 0x0C */ u8 unk_0C[0x2A];
    /* 0x36 */ u16 flags_36;
} BgScrollEntry;

STATIC_ASSERT(sizeof(BgScrollEntry) == 0x38, BgScrollEntry_size);

typedef struct BgLayerFlags {
    /* 0x00 */ union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 bit1 : 1;
            u16 bit2 : 1;
            u16 rest : 13;
        } bits;
    } flags;
    /* 0x02 */ u8 unk_02[0x36];
} BgLayerFlags;

STATIC_ASSERT(sizeof(BgLayerFlags) == 0x38, BgLayerFlags_size);

typedef struct Ov000Field217F660 {
    /* 0x000 */ u8 unk_00[0x12C];
    /* 0x12C */ union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 unk_1_6 : 6;
            u32 bit7 : 1;
            u32 bit8 : 1;
            u32 rest : 23;
        } bits;
    } flags_12C;
} Ov000Field217F660;

typedef struct Ov000MapState217F760 {
    /* 0x00 */ u8 unk_00[0x1E];
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ u16 unk_22;
    /* 0x24 */ u16 unk_24;
} Ov000MapState217F760;

typedef struct Ov000MapRender22E1360 {
    /* 0x000 */ u8 unk_00[0x1E4];
    /* 0x1E4 */ u32 flags_1E4;
} Ov000MapRender22E1360;

extern Ov000GfxState data_02153660;
extern MapSlotInfo data_02153670[];
extern MapSlotInfo data_02153684[];
extern BgScrollEntry data_0217d6fc[];
extern BgLayerFlags data_0217d732[];
extern BgScrollEntry data_0217d7a4[];
extern BgLayerFlags data_0217d7da[];
extern Ov000Field217F660 data_0217f660;
extern Ov000MapState217F760 data_0217f760;
extern Ov000MapRender22E1360 data_ov000_022e1360;

extern u16 MapSlotBankA_GetPixelHeight(u16 slot);
extern void func_ov000_0219736c(s32 arg0);
extern void MapLayerBankB_SetEnabled(u16 slot, s32 arg1);
extern void MapLayerBankA_SetEnabled(u16 slot, s32 arg1);

void MapLayerBankB_SetScrollClamped(u16 slot, Vec2s *pos);
void MapLayerBankA_SetScrollClamped(u16 slot, Vec2s *pos);
void MapLayerBankB_SetScrollAll(Vec2s *pos);
void MapLayerBankA_SetScrollAll(Vec2s *pos);
void MapLayerBankB_WriteScrollPos(s32 slot, s32 x, s32 y);
void MapLayerBankA_WriteScrollPos(s32 slot, s32 x, s32 y);

/* 0x021b9440 */
void MapLayerBankA_EnableAutoScroll(s32 slot, s32 mode, u16 arg2, u16 arg3) {
    u16 i;

    data_0217f760.unk_1E = arg2;
    data_0217f760.unk_22 = arg3;
    i = 0;
    do {
        if (slot == -1 || i == slot) {
            switch (mode) {
            case 0:
                data_0217d732[i].flags.bits.bit1 = 1;
                break;
            case 1:
                data_0217d732[i].flags.bits.bit2 = 1;
                break;
            case 2:
                data_0217d732[i].flags.bits.bit1 = 1;
                data_0217d732[i].flags.bits.bit2 = 1;
                break;
            }
        }
    } while (++i < 3);

    switch (mode) {
    case 0:
        func_ov000_0219736c(2);
        break;
    case 1:
        func_ov000_0219736c(3);
        break;
    case 2:
        func_ov000_0219736c(1);
        break;
    }
}

/* 0x021b9340 */
void MapLayerBankB_EnableAutoScroll(s32 slot, s32 mode, u16 arg2, u16 arg3) {
    u16 i;

    data_0217f760.unk_20 = arg2;
    data_0217f760.unk_24 = arg3;
    i = 0;
    do {
        if (slot == -1 || i == slot) {
            switch (mode) {
            case 0:
                data_0217d7da[i].flags.bits.bit1 = 1;
                break;
            case 1:
                data_0217d7da[i].flags.bits.bit2 = 1;
                break;
            case 2:
                data_0217d7da[i].flags.bits.bit1 = 1;
                data_0217d7da[i].flags.bits.bit2 = 1;
                break;
            }
        }
    } while (++i < 3);

    switch (mode) {
    case 0:
        func_ov000_0219736c(7);
        break;
    case 1:
        func_ov000_0219736c(8);
        break;
    case 2:
        func_ov000_0219736c(6);
        break;
    }
}

/* 0x021b92a8 */
void MapLayerBankA_DisableAutoScroll(void) {
    u16 i;

    data_0217f660.flags_12C.bits.bit7 = 0;
    data_0217f760.unk_1E = 4;
    data_0217f760.unk_22 = 1;
    data_0217f660.flags_12C.bits.bit8 = 0;
    i = 0;
    do {
        data_0217d732[i].flags.bits.bit1 = 0;
        data_0217d732[i].flags.bits.bit2 = 0;
    } while (++i < 3);
    data_ov000_022e1360.flags_1E4 |= 0x40000;
}

/* 0x021b9210 */
void MapLayerBankB_DisableAutoScroll(void) {
    u16 i;

    data_0217f660.flags_12C.bits.bit7 = 0;
    data_0217f760.unk_20 = 4;
    data_0217f760.unk_24 = 1;
    data_0217f660.flags_12C.bits.bit8 = 0;
    i = 0;
    do {
        data_0217d7da[i].flags.bits.bit1 = 0;
        data_0217d7da[i].flags.bits.bit2 = 0;
    } while (++i < 3);
    data_ov000_022e1360.flags_1E4 |= 0x40000;
}

/* 0x021b9198 */
void MapLayerBankA_WriteScrollPos(s32 slot, s32 x, s32 y) {
    data_0217d6fc[slot].tileX = (s16)(x >> 4);
    data_0217d6fc[slot].tileY = (s16)(y >> 4);
    data_0217d6fc[slot].subX = (s16)(x << 4);
    data_0217d6fc[slot].subY = (s16)(y << 4);
    data_0217d6fc[slot].fineX = (u16)(x & 0xF);
    data_0217d6fc[slot].fineY = (u16)(y & 0xF);
}

/* 0x021b9120 */
void MapLayerBankB_WriteScrollPos(s32 slot, s32 x, s32 y) {
    data_0217d7a4[slot].tileX = (s16)(x >> 4);
    data_0217d7a4[slot].tileY = (s16)(y >> 4);
    data_0217d7a4[slot].subX = (s16)(x << 4);
    data_0217d7a4[slot].subY = (s16)(y << 4);
    data_0217d7a4[slot].fineX = (u16)(x & 0xF);
    data_0217d7a4[slot].fineY = (u16)(y & 0xF);
}

/* 0x021b9084 */
void MapLayer_SetScrollBoth(Vec2s *pos) {
    Vec2s local;

    switch (data_02153660.flags_00.bits.bits24_25) {
    case 0:
        MapLayerBankA_SetScrollAll(pos);
        break;
    case 1:
        local.x = pos->x;
        local.y = pos->y - 0xD0;
        if (local.y < 0) {
            local.y = 0;
        }
        MapLayerBankA_SetScrollAll(pos);
        MapLayerBankB_SetScrollAll(&local);
        break;
    case 2:
        local.x = 0;
        local.y = 0;
        MapLayerBankA_SetScrollAll(pos);
        MapLayerBankB_SetScrollAll(&local);
        break;
    }
}

/* 0x021b9078 */
void MapLayerBankA_SetScrollAllThunk(Vec2s *pos) {
    MapLayerBankA_SetScrollAll(pos);
}

/* 0x021b906c */
void MapLayerBankB_SetScrollAllThunk(Vec2s *pos) {
    MapLayerBankB_SetScrollAll(pos);
}

/* 0x021b9034 */
void MapLayerBankA_SetScrollAll(Vec2s *pos) {
    u16 i = 0;
    do {
        MapLayerBankA_SetScrollClamped(i, pos);
    } while (++i < 3);
}

/* 0x021b8ffc */
void MapLayerBankB_SetScrollAll(Vec2s *pos) {
    u16 i = 0;
    do {
        MapLayerBankB_SetScrollClamped(i, pos);
    } while (++i < 3);
}

/* 0x021b8f34 */
void MapLayerBankA_SetScrollClamped(u16 slot, Vec2s *pos) {
    u32 modeX;
    u32 modeY;
    u16 x;
    u16 y;

    modeX = data_02153670[slot].dims.bits.scrollModeX;
    if (modeX == 1 || modeX == 3) {
        x = 0;
    } else {
        x = pos->x;
    }

    modeY = data_02153670[slot].dims.bits.scrollModeY;
    if (modeY == 1 || modeY == 3) {
        y = 0;
        if (data_0217f660.flags_12C.bits.bit0 &&
            data_02153660.flags_00.bits.bits24_25 == 1 &&
            MapSlotBankA_GetPixelHeight(slot) >= 0xC0) {
            y = 0xD0;
        }
    } else {
        y = pos->y;
    }

    MapLayerBankA_WriteScrollPos(slot, (s16)x, (s16)y);
}

/* 0x021b8eb0 */
void MapLayerBankB_SetScrollClamped(u16 slot, Vec2s *pos) {
    u32 modeX;
    u32 modeY;
    u16 x;
    u16 y;

    modeX = data_02153684[slot].dims.bits.scrollModeX;
    if (modeX == 1 || modeX == 3) {
        x = 0;
    } else {
        x = pos->x;
    }

    modeY = data_02153684[slot].dims.bits.scrollModeY;
    if (modeY == 1 || modeY == 3) {
        y = 0;
    } else {
        y = pos->y;
    }

    MapLayerBankB_WriteScrollPos(slot, (s16)x, (s16)y);
}

/* 0x021b8e78 */
void MapLayerBankA_SetEnabledAll(s32 arg0) {
    u16 i = 0;
    do {
        MapLayerBankA_SetEnabled(i, arg0);
    } while (++i < 3);
}

/* 0x021b8e40 */
void MapLayerBankB_SetEnabledAll(s32 arg0) {
    u16 i = 0;
    do {
        MapLayerBankB_SetEnabled(i, arg0);
    } while (++i < 3);
}

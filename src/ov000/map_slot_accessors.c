/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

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

typedef struct MapSlotInfo {
    union {
        u16 raw;
        struct {
            u16 pagesXMinus1 : 3;
            u16 pagesYMinus1 : 3;
            u16 rest : 10;
        } bits;
    } dims;
    u16 unk_02;
} MapSlotInfo;

extern Ov000GfxState data_02153660;
extern MapSlotInfo data_02153670[];
extern MapSlotInfo data_02153684[];
extern const u16 data_ov000_021f8498[];
extern const u16 data_ov000_021f84b8[];

u16 MapSlotBankA_GetPixelWidth(u16 slot);
u16 MapSlotBankA_GetPixelHeight(u16 slot);
u16 MapSlotBankB_GetPixelWidth(u16 slot);
u16 MapSlotBankB_GetPixelHeight(u16 slot);
u16 MapSlotBankA_GetPagesX(u16 slot);
u16 MapSlotBankB_GetPagesX(u16 slot);
u16 MapSlotBankA_GetPagesY(u16 slot);
u16 MapSlotBankB_GetPagesY(u16 slot);

/* 0x021b87ec */
u16 MapSlotBankA_GetActivePixelWidth(void) {
    return MapSlotBankA_GetPixelWidth(data_02153660.flags_08.bits.bits24_25);
}

/* 0x021b87c4 */
u16 MapSlotBankA_GetActivePixelHeight(void) {
    return MapSlotBankA_GetPixelHeight(data_02153660.flags_08.bits.bits24_25);
}

/* 0x021b879c */
u16 MapSlotBankB_GetActivePixelWidth(void) {
    return MapSlotBankB_GetPixelWidth(data_02153660.flags_1C.bits.bits24_25);
}

/* 0x021b8774 */
u16 MapSlotBankB_GetActivePixelHeight(void) {
    return MapSlotBankB_GetPixelHeight(data_02153660.flags_1C.bits.bits24_25);
}

/* 0x021b874c */
u16 MapSlotBankA_GetPixelWidth(u16 slot) {
    return (data_02153670[slot].dims.bits.pagesXMinus1 + 1) << 8;
}

/* 0x021b871c */
u16 MapSlotBankA_GetPixelHeight(u16 slot) {
    return (data_02153670[slot].dims.bits.pagesYMinus1 + 1) * 0xC0;
}

/* 0x021b86f4 */
u16 MapSlotBankB_GetPixelWidth(u16 slot) {
    return (data_02153684[slot].dims.bits.pagesXMinus1 + 1) << 8;
}

/* 0x021b86c4 */
u16 MapSlotBankB_GetPixelHeight(u16 slot) {
    return (data_02153684[slot].dims.bits.pagesYMinus1 + 1) * 0xC0;
}

/* 0x021b8694 */
u16 MapSlotBankA_GetPageCount(u16 slot) {
    return MapSlotBankA_GetPagesX(slot) * MapSlotBankA_GetPagesY(slot);
}

/* 0x021b8664 */
u16 MapSlotBankB_GetPageCount(u16 slot) {
    return MapSlotBankB_GetPagesX(slot) * MapSlotBankB_GetPagesY(slot);
}

/* 0x021b863c */
u16 MapSlotBankA_GetPagesX(u16 slot) {
    return data_02153670[slot].dims.bits.pagesXMinus1 + 1;
}

/* 0x021b8614 */
u16 MapSlotBankB_GetPagesX(u16 slot) {
    return data_02153684[slot].dims.bits.pagesXMinus1 + 1;
}

/* 0x021b85ec */
u16 MapSlotBankA_GetPagesY(u16 slot) {
    return data_02153670[slot].dims.bits.pagesYMinus1 + 1;
}

/* 0x021b85c4 */
u16 MapSlotBankB_GetPagesY(u16 slot) {
    return data_02153684[slot].dims.bits.pagesYMinus1 + 1;
}

/* 0x021b859c */
u16 func_ov000_021b859c(void) {
    return data_ov000_021f8498[data_02153660.flags_08.bits.bits24_25];
}

/* 0x021b8588 */
u16 func_ov000_021b8588(u16 index) {
    return data_ov000_021f8498[index];
}

/* 0x021b8560 */
u16 func_ov000_021b8560(void) {
    return data_ov000_021f84b8[data_02153660.flags_08.bits.bits24_25];
}

/* 0x021b8538 */
u16 func_ov000_021b8538(void) {
    return data_ov000_021f84b8[data_02153660.flags_1C.bits.bits24_25];
}

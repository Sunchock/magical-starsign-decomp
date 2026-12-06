#ifndef MENU_H
#define MENU_H

#include "types.h"

/* Descriptor entry at 0x021e59fc (38 entries, stride 0x10) */
typedef struct MenuStateDesc {
    u16 scrollOffset;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0A;
    u16 unk_0C;
    u16 unk_0E;
} MenuStateDesc;

/* Main menu navigation & state block at 0x021eda58 */
typedef struct MenuState {
    u8 unk_00[0xC4];
    u16 count;          /* +0xC4 */
    u16 index;          /* +0xC6 */
    u16 state;          /* +0xC8: active menu state (0..0x25) */
    u16 subState;       /* +0xCA */
    u16 unk_CC;         /* +0xCC */
    s16 unk_CE;         /* +0xCE */
    s16 unk_D0;         /* +0xD0 */
    u8 unk_D2[0x1A];
    u16 shopItemCount;  /* +0xEC */
    u16 unk_EE;         /* +0xEE */
    u8 unk_F0[0x0E];
    s16 unk_FE;         /* +0xFE */
} MenuState;

/* UI flags block at 0x021ed158 */
typedef struct MenuUiFlags {
    u32 raw_00;         /* +0x000 */
    u8 unk_04[0x20];
    u32 raw_24;         /* +0x024 */
    u8 unk_28[0x27C];
    u32 flags_2A4;      /* +0x2A4 */
    u8 unk_2A8[0x77C];
    u32 flags_A24;      /* +0xA24 */
} MenuUiFlags;

/* Dirty flags & money block at 0x021e5158 */
typedef struct MenuDirtyMoneyState {
    u8 unk_00[0x6EC];
    u32 unk_6EC;        /* +0x6EC */
    u32 unk_6F0;        /* +0x6F0 */
    u8 unk_6F4[0x1A8];
    u32 money;          /* +0x89C */
    u8 unk_8A0[0x330];
    u32 unk_BD0;        /* +0xBD0 */
    u32 unk_BD4;        /* +0xBD4 */
} MenuDirtyMoneyState;

/* Selected item / encyclopedia cursor state at 0x021ed358 */
typedef struct MenuSelectedState {
    u8 unk_00[0x8E];
    u16 itemId;         /* +0x8E */
    u8 unk_90[0x08];
    s16 unk_98;         /* +0x98 */
} MenuSelectedState;

/* Launch / async context at 0x0218e0c8 */
typedef struct MenuLaunchCtx {
    u8 unk_00[4];
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags4;
} MenuLaunchCtx;

/* Sub-BG state block at 0x021e9d58 */
typedef struct MenuSubBgField3C {
    u8 unk_00[0x3C];
    struct {
        u16 unk_00 : 6;
        u16 unk_06 : 4;
        u16 unk_0A : 6;
    } flags3C;
} MenuSubBgField3C;

/* Global menu flags at 0x02233158 */
typedef struct MenuFlags {
    u32 flags;
} MenuFlags;

/* Layout / cursor state at 0x02233258 */
typedef struct MenuLayoutState {
    u8 unk_00[0x24];
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 rest : 14;
    } flags24;          /* +0x24 */
    u8 unk_26[0x12];
    s16 rowHeight;      /* +0x38 */
    u16 unk_3A;         /* +0x3A */
} MenuLayoutState;

typedef void (*MenuStateFunc)(void);

#endif

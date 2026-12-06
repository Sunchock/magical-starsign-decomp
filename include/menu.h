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
    u8 unk_D0[0x1C];
    u16 shopItemCount;  /* +0xEC */
    u16 unk_EE;
} MenuState;

/* UI flags block at 0x021ed158 */
typedef struct MenuUiFlags {
    u32 raw_00;
    u8 unk_04[0x20];
    u32 raw_24;
} MenuUiFlags;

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

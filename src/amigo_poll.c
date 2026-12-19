#include "types.h"

typedef struct AmigoPollCtrl {
    u32 state;
    u8 pad_04[0x0C];
    u32 counter;
    u8 pad_14[0x12];
    union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 bit1 : 1;
            u16 rest : 14;
        } bits;
    } flags_26;
} AmigoPollCtrl;

typedef struct AmigoPollFlags {
    u8 pad_00[0x218];
    union {
        u32 raw;
        struct {
            u32 unk_0 : 5;
            u32 count : 3;
            u32 unk_8 : 3;
            u32 bit11 : 1;
            u32 bit12 : 1;
            u32 unk_13 : 19;
        } bits;
    } flags;
} AmigoPollFlags;

extern AmigoPollCtrl data_021531ac;
extern AmigoPollFlags g_FieldActiveObjState;
extern u8 g_FieldActiveObjEntries[];

extern u8 *func_02006560(s32 idx);
extern void func_02006b78(s32 arg);
extern void func_0200722c(void *dst, const void *pkt, u16 idx);
extern void func_020072b8(void *dst);
extern void func_020072d8(void *dst, const void *pkt);
extern void func_02007310(void *dst, const void *pkt);

/* Reverse emission order for mwccarm 1.2/sp4 */

s32 Amigo_PollCommState(void) {
    u16 i;
    BOOL missing;
    u8 *entry;

    if (data_021531ac.flags_26.bits.bit1) {
        return 1;
    }
    if (data_021531ac.state != 8 && data_021531ac.state != 9) {
        return 1;
    }

    missing = FALSE;
    entry = g_FieldActiveObjEntries;
    for (i = 0; i < g_FieldActiveObjState.flags.bits.count; i++) {
        u8 *pkt = func_02006560(i);
        switch (*pkt) {
        case 0:
            break;
        case 0x14:
            func_02007310(entry, pkt);
            break;
        case 0x15:
            func_020072d8(entry, pkt);
            break;
        case 0x16:
            func_020072b8(entry);
            break;
        case 0x17:
            func_0200722c(entry, pkt, (u16)(i + 0x14));
            break;
        default:
            if (*pkt >= 10 || *pkt <= 0x0C) {
                missing = TRUE;
            }
            break;
        }
        entry += 0x24;
    }

    if (missing) {
        data_021531ac.counter++;
        if (data_021531ac.counter >= 0xF0) {
            func_02006b78(7);
        }
    } else {
        data_021531ac.counter = 0;
    }

    if (g_FieldActiveObjState.flags.bits.bit11 || g_FieldActiveObjState.flags.bits.bit12) {
        return 2;
    }
    return 1;
}

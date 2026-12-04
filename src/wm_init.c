#include "types.h"
#include "wireless.h"

typedef struct WmInitCtrl {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 ggid;
    u16 unk_24;
    union {
        u16 raw;
        struct {
            u16 active : 1;
            u16 bit1 : 1;
            u16 rest : 14;
        } bits;
    } flags;
} WmInitCtrl;

extern u32 data_02153194[];
extern WmInitCtrl data_021531ac;
extern u8 data_02153184[];
extern u8 data_021531e0[];
extern u8 data_02153260[];
extern u8 data_02153460[];

extern void func_02006d18(void *arg);
extern void func_02006d34(const char *fmt, ...);
extern BOOL func_02007b24(void);
extern void func_02007fb8(void (*cb)(const char *, ...));
extern u16 func_02021f04(void);
extern void func_020223d8(void (*cb)(void *));

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL Wm_InitAmigo(void) {
    u16 i;

    if (!func_02007b24()) {
        data_021531ac.flags.bits.active = 0;
        return FALSE;
    }

    func_020223d8((void (*)(void *))func_02006d18);
    func_02007fec((void *)0x008000A8);
    func_02007fb8(func_02006d34);

    Mem_Zero(data_02153260, 0x200);
    Mem_Zero(data_02153460, 0x200);
    Mem_Zero(data_021531e0, 0x70);
    Mem_Zero(data_02153184, 0x0E);

    for (i = 0; i < 6; i++) {
        data_02153194[i] = 0;
    }

    data_021531ac.ggid = 0x008000A8;
    data_021531ac.flags.bits.active = 1;
    data_021531ac.unk_24 = func_02021f04();
    data_021531ac.unk_00 = 0;
    data_021531ac.unk_04 = 0;
    data_021531ac.unk_08 = 0;
    data_021531ac.unk_0C = 0;
    data_021531ac.unk_10 = 0;
    data_021531ac.flags.bits.bit1 = 0;
    data_021531ac.unk_14 = 0;
    data_021531ac.unk_18 = 0;
    data_021531ac.unk_1C = 0xFFFFFFFF;
    return TRUE;
}

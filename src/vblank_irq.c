#include "types.h"

typedef struct DtcmIrqReg {
    u8 pad[0x3FF8];
    vu32 irqCheck;
} DtcmIrqReg;

extern DtcmIrqReg data_027e0000;
extern u32 data_02078518;

extern void func_020063c4(void);
extern void Wm_QueueSendPacket(s32 a, s32 b);
extern void Wm_PollAmigoState(void);
extern void Wm_StepMpTransfer(void);
extern void func_02014360(s32 enable);
extern void func_02014390(s32 enable);
extern void func_0201616c(s32 irq);
extern void func_020161b4(s32 irq);
extern void func_020162b8(s32 irq, void (*fn)(void));
extern void func_02018ae0(s32 a, u16 b);

void Irq_VBlankHandler(void);

static inline u16 OS_DisableIrq(void) {
    u16 ime = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 0;
    return ime;
}

static inline u16 OS_EnableIrq(void) {
    u16 ime = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    return ime;
}

/* Reverse emission order for mwccarm 1.2/sp4 */

void Irq_DisableVBlankAndDisp(void) {
    if (data_02078518 != 0) {
        u16 prevIme;

        data_02078518 = 0;
        OS_DisableIrq();
        func_0201616c(6);
        func_02014390(0);
        *(vu16 *)0x04000004 &= ~0x20;
        prevIme = OS_EnableIrq();
        func_02018ae0(1, prevIme);
        return;
    }

    OS_DisableIrq();
    func_0201616c(7);
    func_02014360(0);
    func_02014390(0);
    *(vu16 *)0x04000004 &= ~0x20;
    OS_EnableIrq();
}

void Irq_InitVBlank(void) {
    u16 prevIme;

    data_02078518 = 1;
    OS_DisableIrq();
    func_020162b8(1, Irq_VBlankHandler);
    func_020161b4(1);
    func_02014360(1);
    prevIme = OS_EnableIrq();
    func_02018ae0(1, prevIme);
}

void Irq_VBlankHandler(void) {
    Wm_StepMpTransfer();
    Wm_PollAmigoState();
    Wm_QueueSendPacket(2, 0);
    func_020063c4();
    data_027e0000.irqCheck |= 1;
}

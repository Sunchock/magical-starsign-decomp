#include "types.h"

typedef struct CharEntry44 {
    u8 data[0x44];
} CharEntry44;

typedef struct OamPoolStruct {
    u8 pad_00[0x4000];
    u8 entries[0xB10];
    u16 count;
} OamPoolStruct;

extern u8 data_0207851c[];
extern u8 data_0207861c[];
extern CharEntry44 data_02073278[];
extern u16 data_02074300[][8];
extern u16 data_02074378[];
extern vu16 REG_IME_DUMMY;

extern void MIi_CpuClearFast(u32 data, void *dest, u32 size);
extern void OS_Init(void);
extern void OS_InitTick(void);
extern void OS_InitAlarm(void);
extern void TP_Init(void);
extern void FX_Init(void);
extern void GX_Init(void);
extern void RTC_Init(void);
extern void FS_Init(u32 default_dma_no);
extern void func_02014318(void);
extern u32 FS_LoadTable(void *p_mem, u32 max_size);
extern void GlyphStr_CopyRange(const u16 *src, u16 *dst, u32 count);

/* Reverse emission order for mwccarm 1.2/sp4 */

u16 func_020035c4(u32 idx) {
    return data_02074378[idx];
}

void func_020035ac(u32 idx, u16 *dst, u32 count) {
    GlyphStr_CopyRange(data_02074300[idx], dst, count);
}

CharEntry44 *func_02003598(u32 idx) {
    return &data_02073278[idx];
}

static inline void Sys_EnableIrq(void) {
    u16 prev = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    (void)prev;
}

static inline void Sys_DisableIrq(void) {
    u16 prev = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 0;
    (void)prev;
}

void func_020034f4(void) {
    OS_Init();
    OS_InitTick();
    OS_InitAlarm();
    TP_Init();
    FX_Init();
    GX_Init();
    RTC_Init();
    Sys_EnableIrq();
    FS_Init(3);
    Sys_DisableIrq();
    func_02014318();
    *(vu32 *)0x04001000 &= ~0x10000U;
    Sys_EnableIrq();
    FS_LoadTable(data_0207861c, 0x1068);
    Sys_DisableIrq();
}

void func_0200345c(void) {
    MIi_CpuClearFast(0, (void *)0x06000000, 0x80000);
    MIi_CpuClearFast(0, (void *)0x06200000, 0x80000);
    MIi_CpuClearFast(0, (void *)0x06400000, 0x40000);
    MIi_CpuClearFast(0, (void *)0x06600000, 0x40000);
    MIi_CpuClearFast(0xC0, (void *)0x07000000, 0x400);
    MIi_CpuClearFast(0xC0, (void *)0x07000400, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
}

void func_0200340c(void) {
    MIi_CpuClearFast(0, (void *)0x06000000, 0x80000);
    MIi_CpuClearFast(0, (void *)0x06400000, 0x40000);
    MIi_CpuClearFast(0xC0, (void *)0x07000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);
}

void func_020033bc(void) {
    MIi_CpuClearFast(0, (void *)0x06000000, 0x80000);
    MIi_CpuClearFast(0, (void *)0x06400000, 0x40000);
    MIi_CpuClearFast(0xC0, (void *)0x07000000, 0x400);
    MIi_CpuClearFast(0x400, (void *)0x05000000, 0xFFFFFFFFU);
}

void func_02003364(void) {
    MIi_CpuClearFast(0, (void *)0x06200000, 0x20000);
    MIi_CpuClearFast(0, (void *)0x06600000, 0x20000);
    MIi_CpuClearFast(0xC0, (void *)0x07000400, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
}

void func_0200330c(void) {
    MIi_CpuClearFast(0, (void *)0x06200000, 0x20000);
    MIi_CpuClearFast(0, (void *)0x06600000, 0x20000);
    MIi_CpuClearFast(0xC0, (void *)0x07000400, 0x400);
    MIi_CpuClearFast(0x400, (void *)0x05000400, 0xFFFFFFFFU);
}

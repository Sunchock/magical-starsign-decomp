#include "types.h"

extern void *data_020b30b8;
extern s16 data_020b30bc[];
extern u16 data_020b30c8[];
extern s16 data_020b30d4[];
extern u32 data_020b30e0[];
extern u8 data_020b30f4[];
extern u8 data_020b3184[];
extern char data_020604e4[];

extern void func_0200fa9c(void);
extern void func_0201056c(void *handle);
extern void func_020113ac(void *arc, const char *path, void *heap, BOOL flag);
extern void func_020115f0(void *heap);
extern void func_020116b8(void *heap);
extern void *func_02011794(void *buf, u32 size);
extern void func_020122b0(s32 groupNo, void *heap);
extern void func_020122e8(s32 groupNo, void *heap);
extern void func_02012620(void *heap);
extern void func_02013924(s32 count, void *heap);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Snd_InitSystem(void) {
    u16 i;

    func_0200fa9c();
    data_020b30b8 = func_02011794(data_020b3184, 0xA0000);
    func_020113ac(data_020b30f4, data_020604e4, data_020b30b8, FALSE);
    func_02012620(data_020b30b8);
    func_02013924(10, data_020b30b8);
    for (i = 0; i < 5; i++) {
        data_020b30d4[i] = -1;
        data_020b30bc[i] = -1;
        data_020b30c8[i] = 0x7F;
        func_0201056c(&data_020b30e0[i]);
    }
    func_020122e8(1, data_020b30b8);
    func_020122b0(6, data_020b30b8);
    func_020115f0(data_020b30b8);
}

void Snd_ReloadBank(s32 mode) {
    func_020116b8(data_020b30b8);
    func_020113ac(data_020b30f4, data_020604e4, data_020b30b8, FALSE);
    func_02012620(data_020b30b8);
    switch (mode) {
    case 0:
        func_020122e8(1, data_020b30b8);
        func_020122b0(6, data_020b30b8);
        break;
    case 1:
        func_020122e8(0, data_020b30b8);
        func_020122b0(7, data_020b30b8);
        break;
    }
    func_020115f0(data_020b30b8);
}

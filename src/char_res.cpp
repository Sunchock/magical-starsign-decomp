#include "types.h"

typedef struct CharResEntry {
    u8 pad_00[0x16];
    u8 field_16;
    u8 field_17;
} CharResEntry;

struct CharResSub {
    u8 pad[0x20];

    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
};

struct CharResMgr {
    u8 pad_04[0x20];
    CharResSub sub_24;
    u8 pad_48[0x40];
    void *ptr_88;
    u8 pad_8c[8];
    void *ptr_94;

    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
};

extern "C" {

extern CharResEntry data_0203fec8[];

extern void func_0202c710(void *ptr);
extern void func_0200cb18(void *obj);
extern void func_0200c9ec(void *obj);
extern void func_0200c94c(void *obj);
extern void func_0200df04(void *obj);
extern void func_0200e02c(void *obj);

/* Reverse emission order for mwccarm 1.2/sp4 */

u16 func_0200d800(void *unused, s32 count) {
    u16 sum = 0x2C4;
    s32 i;
    (void)unused;

    for (i = 0; i < count; i++) {
        sum += data_0203fec8[i].field_16;
    }
    return sum;
}

u16 func_0200d7b4(void *unused, s32 count) {
    u16 sum = 0xC0;
    s32 i;
    (void)unused;

    for (i = 0; i < count; i++) {
        if (data_0203fec8[i].field_17 > 1) {
            sum += 6;
        } else {
            sum += 1;
        }
    }
    return sum;
}

CharResMgr *func_0200d74c(CharResMgr *self) {
    self->sub_24.vfn_0c();
    self->vfn_0c();
    func_0202c710(self->ptr_94);
    func_0202c710(self->ptr_88);
    func_0200cb18((u8 *)self + 0x60);
    func_0200c9ec((u8 *)self + 0x58);
    func_0200c94c((u8 *)self + 0x34);
    func_0200df04(&self->sub_24);
    func_0200e02c(self);
    return self;
}

}

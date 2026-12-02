#include "gfx.h"
#include "types.h"

extern void Mem_Zero(void *dst, u32 size);

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_02005eb8(BgAnimObj *obj, void *p0, void *p8, u16 f14, u16 type, u16 f16, u16 f18, u16 f1a) {
    Mem_Zero(obj, sizeof(BgAnimObj));
    obj->flags_1e.bits.bit0 = 0;
    obj->type_1c = type;
    obj->ptr_00 = p0;
    obj->ptr_08 = p8;
    obj->ptr_04 = NULL;
    obj->flags_1e.bits.bits5_9 = 0;
    obj->field_0c = 0;
    obj->field_12 = obj->field_14 = f14;
    obj->field_16 = f16;
    obj->field_18 = f18;
    obj->field_1a = f1a;
}

void func_02005e0c(BgAnimObj *obj, void *p0, void *p4, u16 b5, u16 f10, u16 b2, u32 b4) {
    Mem_Zero(obj, sizeof(BgAnimObj));
    obj->flags_1e.bits.bit0 = 0;
    obj->type_1c = 0xC;
    obj->ptr_00 = p0;
    obj->ptr_04 = p4;
    obj->flags_1e.bits.bits5_9 = b5;
    obj->field_0c = obj->field_0e = 0;
    obj->field_12 = 0;
    obj->field_10 = f10;
    obj->flags_1e.bits.bits2_3 = b2;
    obj->flags_1e.bits.bit4 = (u16)b4;
}

void func_02005d80(BgAnimObj *obj, void *p0, void *p4, u16 b5, u16 f10, u16 count) {
    Mem_Zero(obj, sizeof(BgAnimObj));
    obj->flags_1e.bits.bit0 = 0;
    obj->type_1c = 0xD;
    obj->ptr_00 = p0;
    obj->ptr_04 = p4;
    obj->flags_1e.bits.bits5_9 = b5;
    obj->field_0c = obj->field_0e = 0;
    obj->field_12 = 0;
    obj->field_10 = f10;
    obj->field_14 = (u16)(count * f10);
    obj->flags_1e.bits.bit1 = 0;
}

void func_02005cfc(BgAnimObj *obj, void *p4, u16 b5, u16 f10, u16 b10) {
    Mem_Zero(obj, sizeof(BgAnimObj));
    obj->flags_1e.bits.bit0 = 0;
    obj->type_1c = 0xE;
    obj->ptr_04 = p4;
    obj->flags_1e.bits.bits5_9 = b5;
    obj->field_0c = obj->field_0e = 0;
    obj->field_12 = 0;
    obj->field_10 = f10;
    obj->flags_1e.bits.bits10_14 = b10;
}

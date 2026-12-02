#include "types.h"

typedef struct ResTableObj {
    /* 0x00 */ void *vtable;
    /* 0x04 */ u16 count0;
    /* 0x06 */ u16 pad_06;
    /* 0x08 */ u8 *data0;
    /* 0x0C */ u32 *offsets0;
    /* 0x10 */ u16 count1;
    /* 0x12 */ u16 pad_12;
    /* 0x14 */ u8 *data1;
    /* 0x18 */ u32 *offsets1;
    /* 0x1C */ u16 count2;
    /* 0x1E */ u16 pad_1E;
    /* 0x20 */ u8 *data2;
} ResTableObj;

#ifdef __cplusplus
extern "C" {
#endif
extern u32 data_02060df8[];
extern void func_0200c590(ResTableObj *obj, s32 flag);
extern void func_0202c748(void *ptr);
#ifdef __cplusplus
}
#endif

void func_0200c7a4(ResTableObj *obj) {
    obj->count0 = 0;
    obj->data0 = NULL;
    obj->offsets0 = NULL;
    obj->count1 = 0;
    obj->data1 = NULL;
    obj->offsets1 = NULL;
    obj->count2 = 0;
    obj->data2 = NULL;
}

BOOL func_0200c788(ResTableObj *obj, const u32 *src) {
    if (src == NULL) {
        return FALSE;
    }
    obj->count0 = *(const u16 *)src;
    obj->data0 = (u8 *)(src + 1);
    return TRUE;
}

BOOL func_0200c770(ResTableObj *obj, const u32 *src) {
    if (src == NULL) {
        return FALSE;
    }
    obj->offsets0 = (u32 *)(src + 1);
    return TRUE;
}

BOOL func_0200c754(ResTableObj *obj, const u32 *src) {
    if (src == NULL) {
        return FALSE;
    }
    obj->count1 = *(const u16 *)src;
    obj->data1 = (u8 *)(src + 1);
    return TRUE;
}

BOOL func_0200c73c(ResTableObj *obj, const u32 *src) {
    if (src == NULL) {
        return FALSE;
    }
    obj->offsets1 = (u32 *)(src + 1);
    return TRUE;
}

BOOL func_0200c720(ResTableObj *obj, const u32 *src) {
    if (src == NULL) {
        return FALSE;
    }
    obj->count2 = *(const u16 *)src;
    obj->data2 = (u8 *)(src + 1);
    return TRUE;
}

u16 func_0200c718(const ResTableObj *obj) {
    return obj->count0;
}

void *func_0200c704(const ResTableObj *obj, s32 index) {
    return obj->data0 + obj->offsets0[index];
}

u16 func_0200c6fc(const ResTableObj *obj) {
    return obj->count1;
}

void *func_0200c6e8(const ResTableObj *obj, s32 index) {
    return obj->data1 + obj->offsets1[index];
}

u16 func_0200c6e0(const ResTableObj *obj) {
    return obj->count2;
}

void *func_0200c6d8(const ResTableObj *obj) {
    return obj->data2;
}

ResTableObj *func_0200c6b4(ResTableObj *obj) {
    obj->vtable = data_02060df8;
    func_0200c590(obj, 0);
    return obj;
}

ResTableObj *func_0200c690(ResTableObj *obj) {
    obj->vtable = data_02060df8;
    func_0200c590(obj, 1);
    return obj;
}

ResTableObj *func_0200c664(ResTableObj *obj) {
    obj->vtable = data_02060df8;
    func_0200c590(obj, 1);
    func_0202c748(obj);
    return obj;
}

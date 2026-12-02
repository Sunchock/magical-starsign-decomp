#include "types.h"

struct VxStream {
    u32 unk_04;
    u32 unk_08;

    virtual void vfn_00();
    virtual void vfn_04();
};

extern "C" {

extern void *data_02072894;
extern void *data_020728b8;

extern void func_0202c748(void *ptr);
extern void func_02000b44(void *ptr);
extern s32 func_0200e398(void *obj);
extern u32 func_0200e430(void *obj);
extern s32 func_0200e440(void *obj);
extern s32 func_0200e484(void *obj);
extern s32 func_0200e524(void *obj);
extern s32 func_0200e7c4(void *obj);
extern u32 func_0200e95c(void *obj);
extern u32 func_0200e964(void *obj);
extern s32 func_0200ea48(void *a, void *b, s32 c, s32 d);
extern void func_0200ed80(void *obj);
extern void *func_0200ed94(void *obj);
extern void func_0200edc4(void *obj);
extern void *func_0200edd0(u32 size);
extern BOOL func_0200f2ec(void *stream, void *arg);
extern void func_0200f328(void *ptr);
extern void *func_0200f334(u32 size);

s32 func_0200e358(void *a, void *b, s32 c, s32 d);

/* Reverse emission order for mwccarm 1.2/sp4 */

s32 func_0200e358(void *a, void *b, s32 c, s32 d) {
    func_02000b44((void *)0x02000b70);
    return func_0200ea48(a, b, c, d);
}

void *func_0200e32c(void *self) {
    *(void *volatile *)self = &data_020728b8;
    *(void *volatile *)self = &data_02072894;
    func_0200f328(self);
    return self;
}

void *func_0200e230(void *arg0, s32 arg1, s32 arg2) {
    VxStream *stream;
    void *decoder;

    stream = (VxStream *)func_0200f334(0x14);
    if (stream != NULL) {
        *(void *volatile *)stream = &data_02072894;
        stream->unk_04 = 0;
        stream->unk_08 = 0;
        *(void *volatile *)stream = &data_020728b8;
    }
    if (stream == NULL) {
        return NULL;
    }
    if (func_0200f2ec(stream, arg0) == FALSE) {
        if (stream != NULL) {
            stream->vfn_04();
        }
        return NULL;
    }
    decoder = func_0200edd0(0x130);
    if (decoder != NULL) {
        decoder = func_0200ed94(decoder);
    }
    if (func_0200e358(decoder, stream, arg1, arg2 != 0) == FALSE) {
        if (decoder != NULL) {
            func_0200ed80(decoder);
            func_0200edc4(decoder);
        }
        return NULL;
    }
    return decoder;
}

void func_0200e20c(void *obj) {
    if (obj != NULL) {
        if (obj != NULL) {
            func_0200ed80(obj);
            func_0200edc4(obj);
        }
    }
}

u32 func_0200e1e8(void *obj) {
    if (obj == NULL) {
        return 0;
    }
    return func_0200e964(obj);
}

u32 func_0200e1c4(void *obj) {
    if (obj == NULL) {
        return 0;
    }
    return func_0200e95c(obj);
}

BOOL func_0200e194(void *obj) {
    if (obj == NULL) {
        return FALSE;
    }
    return func_0200e7c4(obj) == 1 ? TRUE : FALSE;
}

BOOL func_0200e164(void *obj) {
    if (obj == NULL) {
        return FALSE;
    }
    return func_0200e524(obj) == 1 ? TRUE : FALSE;
}

BOOL func_0200e134(void *obj) {
    if (obj == NULL) {
        return FALSE;
    }
    return func_0200e484(obj) == 1 ? TRUE : FALSE;
}

BOOL func_0200e104(void *obj) {
    if (obj == NULL) {
        return FALSE;
    }
    return func_0200e440(obj) == 1 ? TRUE : FALSE;
}

u32 func_0200e0e0(void *obj) {
    if (obj == NULL) {
        return 0;
    }
    return func_0200e430(obj);
}

BOOL func_0200e0b0(void *obj) {
    if (obj == NULL) {
        return FALSE;
    }
    return func_0200e398(obj) == 1 ? TRUE : FALSE;
}

void *func_0200e090(void *self) {
    *(void **)self = &data_02072894;
    func_0202c748(self);
    return self;
}

void func_0200e080(void *self) {
    *(void **)self = &data_02072894;
}

}

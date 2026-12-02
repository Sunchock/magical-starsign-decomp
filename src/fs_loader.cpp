#include "types.h"

typedef struct PackTocEntry {
    u32 offset;
    u32 size;
} PackTocEntry;

struct FsSubObj {
    u8 data[0x8];

    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08(void *reader);
    virtual void *vfn_0c();
    virtual u32 vfn_10();
};

struct FsLoaderBase {
    u16 fileId;
    u16 pad_06;
    u32 size;
    void *buf;

    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
};

struct FsLoaderDerived {
    FsLoaderBase base;
    FsSubObj sub;
    u32 subSize;
    void *subPtr;
};

typedef struct FsView {
    void *vtable;
    void *ptr;
    u32 size;
} FsView;

extern "C" {

extern void *data_02060ee4;
extern void *data_02060f04;
extern char data_02060f1c[];
extern void *data_02060f3c;
extern u32 data_0206f424[];

extern void func_0202c710(void *ptr);
extern void *func_0202c71c(u32 size);
extern void func_0202c748(void *ptr);
extern void FS_InitFile(void *file);
extern BOOL func_0201c890(void *file, const char *path);
extern BOOL func_0201c6a0(void *file, u32 offset, s32 origin);
extern s32 FS_ReadFile(void *file, void *dst, u32 len);
extern BOOL FS_CloseFile(void *file);
extern void func_0200c690(void *sub);
extern void func_0200c6b4(void *sub);

FsLoaderBase *func_0200df44(FsLoaderBase *self);
FsLoaderBase *func_0200deac(FsLoaderBase *self);
BOOL func_0200de24(FsLoaderBase *self, s32 fileId);
void func_0200de08(FsLoaderBase *self);
void func_0200dde0(FsView *view, const FsLoaderBase *src);

/* Reverse emission order for mwccarm 1.2/sp4 */

FsLoaderDerived *func_0200e058(FsLoaderDerived *self) {
    func_0200df44(&self->base);
    *(void **)self = &data_02060f3c;
    func_0200c6b4(&self->sub);
    return self;
}

FsLoaderDerived *func_0200e02c(FsLoaderDerived *self) {
    *(void **)self = &data_02060f3c;
    func_0200c690(&self->sub);
    func_0200deac(&self->base);
    return self;
}

FsLoaderDerived *func_0200dff8(FsLoaderDerived *self) {
    *(void **)self = &data_02060f3c;
    func_0200c690(&self->sub);
    func_0200deac(&self->base);
    func_0202c748(self);
    return self;
}

BOOL func_0200df80(FsLoaderDerived *self, s32 fileId) {
    FsView view;

    func_0200de24(&self->base, fileId);
    func_0200dde0(&view, &self->base);
    self->sub.vfn_08(&view);
    view.vtable = &data_02060ee4;
    func_0200de08(&self->base);
    self->subPtr = self->sub.vfn_0c();
    self->subSize = self->sub.vfn_10();
    return TRUE;
}

void func_0200df7c(void) {
}

void func_0200df5c(FsView *view, const FsLoaderDerived *src) {
    u32 size = src->subSize;
    void *ptr = src->subPtr;
    view->vtable = &data_02060ee4;
    view->ptr = ptr;
    view->size = size;
}

FsLoaderBase *func_0200df44(FsLoaderBase *self) {
    *(void **)self = &data_02060f04;
    self->fileId = 0;
    return self;
}

FsLoaderBase *func_0200df2c(FsLoaderBase *self) {
    *(void **)self = &data_02060f04;
    self->fileId = 0;
    return self;
}

FsLoaderBase *func_0200df04(FsLoaderBase *self) {
    *(void **)self = &data_02060f04;
    self->vfn_0c();
    return self;
}

FsLoaderBase *func_0200ded4(FsLoaderBase *self) {
    *(void **)self = &data_02060f04;
    self->vfn_0c();
    func_0202c748(self);
    return self;
}

FsLoaderBase *func_0200deac(FsLoaderBase *self) {
    *(void **)self = &data_02060f04;
    self->vfn_0c();
    return self;
}

}

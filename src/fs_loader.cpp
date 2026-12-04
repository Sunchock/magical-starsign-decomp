#include "nns_res.h"
#include "types.h"

extern "C" {

extern void *data_02060ee4;
extern void *data_02060f04;
extern void *data_02060f3c;

/* Reverse emission order for mwccarm 1.2/sp4 */

FsLoaderDerived *func_0200e058(FsLoaderDerived *self) {
    func_0200df44(&self->base);
    *(void **)self = &data_02060f3c;
    func_0200c6b4((ResTableObj *)&self->sub);
    return self;
}

FsLoaderDerived *func_0200e02c(FsLoaderDerived *self) {
    *(void **)self = &data_02060f3c;
    func_0200c690((ResTableObj *)&self->sub);
    func_0200deac(&self->base);
    return self;
}

FsLoaderDerived *func_0200dff8(FsLoaderDerived *self) {
    *(void **)self = &data_02060f3c;
    func_0200c690((ResTableObj *)&self->sub);
    func_0200deac(&self->base);
    func_0202c748(self);
    return self;
}

BOOL func_0200df80(FsLoaderDerived *self, s32 fileId) {
    FsView view;

    FsArc_LoadEntry(&self->base, fileId);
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

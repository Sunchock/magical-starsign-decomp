#include "types.h"

typedef struct FsLoaderBase {
    void *vtable;
    u16 fileId;
    u16 pad_06;
    u32 size;
    void *buf;
} FsLoaderBase;

typedef struct FsView {
    void *vtable;
    void *ptr;
    u32 size;
} FsView;

extern void *data_02060ee4;
extern void func_0202c710(void *ptr);

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_0200de08(FsLoaderBase *self) {
    func_0202c710(self->buf);
    self->buf = NULL;
}

u32 func_0200de00(const FsLoaderBase *self) {
    return self->fileId;
}

void func_0200dde0(FsView *view, const FsLoaderBase *src) {
    u32 size = src->size;
    void *ptr = src->buf;
    view->vtable = &data_02060ee4;
    view->ptr = ptr;
    view->size = size;
}

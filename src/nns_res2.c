#include "nns_res.h"
#include "types.h"

extern u32 data_02060e24;
extern u32 data_02060e80;
extern u32 data_02060e9c;
extern char data_02060eb0;
extern char data_02060eb8;

/* Reverse emission order for mwccarm 1.2/sp4 */

ResBufObj *func_0200cb28(ResBufObj *self) {
    self->vtable = &data_02060e9c;
    func_0200ca40(self);
    return self;
}

void func_0200cb18(ResBufObj *self) {
    self->vtable = &data_02060e9c;
}

ResBufObj *func_0200caf8(ResBufObj *self) {
    self->vtable = &data_02060e9c;
    func_0202c748(self);
    return self;
}

BOOL func_0200ca50(ResBufObj *self, ResReaderBase *src) {
    ResReaderBase reader;
    void *chunk;

    func_0200ca40(self);
    func_0200c514(&reader);
    if (func_0200c4a8(&reader, src) != TRUE || func_0200c440(&reader, &data_02060eb0) != TRUE) {
        func_0200c504(&reader);
        return FALSE;
    }
    chunk = func_0200c300(&reader, &data_02060eb8);
    if (func_0200ca24(self, chunk) == TRUE) {
        func_0200c504(&reader);
        return TRUE;
    }
    func_0200c504(&reader);
    return FALSE;
}

void func_0200ca40(ResBufObj *self) {
    self->count = 0;
    self->data = NULL;
}

BOOL func_0200ca24(ResBufObj *self, void *ptr) {
    u16 *p = (u16 *)ptr;
    if (p == NULL) {
        return FALSE;
    }
    self->count = *p;
    self->data = (u8 *)p + 4;
    return TRUE;
}

u32 func_0200ca1c(const ResBufObj *self) {
    return self->count;
}

void *func_0200ca14(const ResBufObj *self) {
    return self->data;
}

ResListObj *func_0200c9fc(ResListObj *self) {
    self->vtable = &data_02060e80;
    self->table = NULL;
    return self;
}

void func_0200c9ec(ResListObj *self) {
    self->vtable = &data_02060e80;
}

ResListObj *func_0200c9cc(ResListObj *self) {
    self->vtable = &data_02060e80;
    func_0202c748(self);
    return self;
}

BOOL func_0200c9c0(ResListObj *self, ResTableHeader *table) {
    self->table = table;
    return TRUE;
}

u32 func_0200c9ac(const ResListObj *self) {
    if (self->table == NULL) {
        return 0;
    }
    return self->table->count;
}

void *func_0200c97c(const ResListObj *self, s32 index) {
    ResTableHeader *table = self->table;
    if (table == NULL || index >= table->count) {
        return NULL;
    }
    return (u8 *)table + 4 + index * 12;
}

void *func_0200c95c(void *self) {
    *(void **)self = &data_02060e24;
    func_0200c7a4((ResTableObj *)self);
    return self;
}

void func_0200c94c(void *self) {
    *(void **)self = &data_02060e24;
}

void *func_0200c92c(void *self) {
    *(void **)self = &data_02060e24;
    func_0202c748(self);
    return self;
}

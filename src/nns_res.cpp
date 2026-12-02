#include "nns_res.h"
#include "types.h"

extern "C" {
extern u32 data_02060d9c[];
extern u32 data_02060dcc[];
extern void func_0200b3c8(void *arg);
extern void MI_UncompressLZ8(const void *src, void *dst);

void func_0200c590(ResLzBuf *self, s32 freeBuf) {
    if (freeBuf == 1) {
        func_0202c710(self->data);
    }
    self->size = 0;
    self->data = NULL;
}

BOOL func_0200c544(ResLzBuf *self, const u32 *src) {
    if (src == NULL) {
        return FALSE;
    }
    self->size = src[1] >> 8;
    self->data = func_0202c71c(self->size);
    MI_UncompressLZ8(&src[1], self->data);
    return TRUE;
}

void *func_0200c53c(const ResLzBuf *self) {
    return self->data;
}

u32 func_0200c534(const ResLzBuf *self) {
    return self->size;
}

ResReaderBase *func_0200c514(ResReaderBase *self) {
    *(void **)self = data_02060dcc;
    func_0200c49c(self);
    return self;
}

ResReaderBase *func_0200c504(ResReaderBase *self) {
    *(void **)self = data_02060dcc;
    return self;
}

ResReaderBase *func_0200c4e4(ResReaderBase *self) {
    *(void **)self = data_02060dcc;
    func_0202c748(self);
    return self;
}

ResFileHeader *func_0200c4dc(const ResReaderBase *self) {
    return self->header;
}

BOOL func_0200c4a8(ResReaderBase *self, ResReaderBase *src) {
    func_0200c49c(self);
    self->header = (ResFileHeader *)src->getPtr();
    return TRUE;
}

void func_0200c49c(ResReaderBase *self) {
    self->header = NULL;
}

BOOL func_0200c440(const ResReaderBase *self, const char *magic) {
    ResFileHeader *hdr = self->header;

    if (hdr == NULL) {
        return FALSE;
    }
    if (hdr->magic[0] == magic[0] &&
        hdr->magic[1] == magic[1] &&
        hdr->magic[2] == magic[2] &&
        hdr->magic[3] == magic[3]) {
        return TRUE;
    }
    return FALSE;
}

u32 func_0200c42c(const ResReaderBase *self) {
    return (self->header != NULL) ? self->header->unk_04 : 0;
}

u32 func_0200c418(const ResReaderBase *self) {
    return (self->header != NULL) ? self->header->fileSize : 0;
}

u32 func_0200c404(const ResReaderBase *self) {
    return (self->header != NULL) ? self->header->chunkCount : 0;
}

void *func_0200c3b8(const ResReaderBase *self, s32 index) {
    ResFileHeader *hdr = self->header;
    u8 *chunk;
    s32 i;

    if (hdr == NULL || index >= hdr->chunkCount) {
        return NULL;
    }
    chunk = (u8 *)hdr + 0x0C;
    for (i = 0; i < index; i++) {
        chunk += ((ResChunkHeader *)chunk)->size;
    }
    return chunk + 8;
}

void *func_0200c300(ResReaderBase *self, const char *magic) {
    ResFileHeader *hdr = self->header;
    u8 *chunk;
    s32 i;

    if (hdr == NULL) {
        return NULL;
    }
    chunk = (u8 *)hdr + 0x0C;
    for (i = 0; i < self->getCount(); i++) {
        if (chunk[0] == magic[0] &&
            chunk[1] == magic[1] &&
            chunk[2] == magic[2] &&
            chunk[3] == magic[3]) {
            return chunk + 8;
        }
        chunk += ((ResChunkHeader *)chunk)->size;
    }
    return NULL;
}

void func_0200c2ec(void) {
    func_0200b3c8(data_02060d9c);
}

void func_0200c2e8(void) {
}

BOOL func_0200c2e0(void) {
    return TRUE;
}
}

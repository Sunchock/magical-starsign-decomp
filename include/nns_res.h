#ifndef MAGICAL_STARSIGN_NNS_RES_H
#define MAGICAL_STARSIGN_NNS_RES_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ResChunkHeader {
    /* 0x00 */ u8 magic[4];
    /* 0x04 */ u32 size;
} ResChunkHeader;

typedef struct ResFileHeader {
    /* 0x00 */ u8 magic[4];
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u16 chunkCount;
    /* 0x08 */ u32 fileSize;
} ResFileHeader;

typedef struct ResReaderBase {
#ifdef __cplusplus
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void *getPtr();
    virtual void pad5();
    virtual s32 getCount();
#else
    void *vtable;
#endif
    ResFileHeader *header;
    u32 unk_08;
} ResReaderBase;

typedef struct ResLzBuf {
    /* 0x00 */ void *vtable;
    /* 0x04 */ u32 size;
    /* 0x08 */ void *data;
} ResLzBuf;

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

typedef struct ResTableHeader {
    u16 count;
    u16 pad;
} ResTableHeader;

typedef struct ResListObj {
    void *vtable;
    ResTableHeader *table;
} ResListObj;

typedef struct ResBufObj {
    void *vtable;
    u16 count;
    u16 pad;
    void *data;
} ResBufObj;

typedef struct FsSubObj {
#ifdef __cplusplus
    u8 data[0x8];
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08(void *reader);
    virtual void *vfn_0c();
    virtual u32 vfn_10();
#else
    void *vtable;
    u8 data[0x8];
#endif
} FsSubObj;

typedef struct FsLoaderBase {
#ifdef __cplusplus
    u16 fileId;
    u16 pad_06;
    u32 size;
    void *buf;
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
#else
    void *vtable;
    u16 fileId;
    u16 pad_06;
    u32 size;
    void *buf;
#endif
} FsLoaderBase;

typedef struct FsLoaderDerived {
    FsLoaderBase base;
    FsSubObj sub;
    u32 subSize;
    void *subPtr;
} FsLoaderDerived;

typedef struct FsView {
    void *vtable;
    void *ptr;
    u32 size;
} FsView;

typedef struct CharResSub {
#ifdef __cplusplus
    u8 pad[0x20];
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
#else
    void *vtable;
    u8 pad[0x20];
#endif
} CharResSub;

typedef struct CharResMgr {
#ifdef __cplusplus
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
#else
    void *vtable;
    u8 pad_04[0x20];
    CharResSub sub_24;
    u8 pad_48[0x40];
    void *ptr_88;
    u8 pad_8c[8];
    void *ptr_94;
#endif
} CharResMgr;

/* Allocator / delete helpers */
void func_0202c710(void *ptr);
void *func_0202c71c(u32 size);
void func_0202c748(void *ptr);

/* nns_res */
void *func_0200c300(ResReaderBase *self, const char *magic);
void *func_0200c3b8(const ResReaderBase *self, s32 index);
u32 func_0200c404(const ResReaderBase *self);
u32 func_0200c418(const ResReaderBase *self);
u32 func_0200c42c(const ResReaderBase *self);
BOOL func_0200c440(const ResReaderBase *self, const char *magic);
void func_0200c49c(ResReaderBase *self);
BOOL func_0200c4a8(ResReaderBase *self, ResReaderBase *src);
ResFileHeader *func_0200c4dc(const ResReaderBase *self);
ResReaderBase *func_0200c4e4(ResReaderBase *self);
ResReaderBase *func_0200c504(ResReaderBase *self);
ResReaderBase *func_0200c514(ResReaderBase *self);
void func_0200c590(ResLzBuf *self, s32 freeBuf);

/* nns_util */
ResTableObj *func_0200c690(ResTableObj *obj);
ResTableObj *func_0200c6b4(ResTableObj *obj);
void func_0200c7a4(ResTableObj *obj);

/* nns_res2 */
void func_0200c94c(void *self);
void *func_0200c95c(void *self);
void func_0200c9ec(ResListObj *self);
ResListObj *func_0200c9fc(ResListObj *self);
BOOL func_0200ca24(ResBufObj *self, void *ptr);
void func_0200ca40(ResBufObj *self);
void func_0200cb18(ResBufObj *self);
ResBufObj *func_0200cb28(ResBufObj *self);

/* char_res */
CharResMgr *func_0200d74c(CharResMgr *self);

/* fs_view / fs_loader */
void func_0200dde0(FsView *view, const FsLoaderBase *src);
void func_0200de08(FsLoaderBase *self);
BOOL FsArc_LoadEntry(FsLoaderBase *self, s32 fileId);
FsLoaderBase *func_0200deac(FsLoaderBase *self);
FsLoaderBase *func_0200df04(FsLoaderBase *self);
FsLoaderBase *func_0200df2c(FsLoaderBase *self);
FsLoaderBase *func_0200df44(FsLoaderBase *self);
FsLoaderDerived *func_0200e02c(FsLoaderDerived *self);
FsLoaderDerived *func_0200e058(FsLoaderDerived *self);

#ifdef __cplusplus
}
#endif

#endif /* MAGICAL_STARSIGN_NNS_RES_H */

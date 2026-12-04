#include "nns_res.h"
#include "types.h"

typedef struct OamScreenCfg {
    u16 count;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0A;
    u16 unk_0C;
    u16 unk_0E;
    void *vramDst;
    void *palDst;
    void *oamDst;
} OamScreenCfg;

typedef struct CharResLoader1 {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08(u16 arg);
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void getView(FsView *out);
} CharResLoader1;

typedef struct CharResSubObj {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08(void *arg);
    virtual void vfn_0c();
    virtual void *getItem(s32 idx);
} CharResSubObj;

typedef struct CharResInitObj {
    u8 pad_00[0x24];
    CharResLoader1 sub_24;
    u8 pad_28[0x0C];
    CharResSubObj sub_34;
    u8 pad_38[0x20];
    CharResSubObj sub_58;
    u8 pad_5c[0x04];
    CharResSubObj sub_60;
    u8 pad_64[0x08];
    void *oamOut;
    u16 tileCursor;
    u16 pad_72;
    void *vramDst;
    u16 palCursor;
    u16 pad_7A;
    void *palDst;
    s32 tileCap;
    s32 tileCount;
    void *tileCache;
    s32 palCap;
    s32 palCount;
    void *palCache;
} CharResInitObj;

extern "C" {

extern void *data_02060ee4;
extern OamScreenCfg data_02072f20;

extern u16 func_0200d7b4(void *self, s32 count);
extern u16 func_0200d800(void *self, s32 count);

/* Reverse emission order for mwccarm 1.2/sp4 */

CharResInitObj *CharResMgr_Ctor(CharResInitObj *self) {
    FsView view0;
    FsView view1;

    func_0200e058((FsLoaderDerived *)self);
    func_0200df2c((FsLoaderBase *)&self->sub_24);
    func_0200c95c(&self->sub_34);
    func_0200c9fc((ResListObj *)&self->sub_58);
    func_0200cb28((ResBufObj *)&self->sub_60);

    self->tileCap = 0;
    self->tileCount = 0;
    self->tileCache = NULL;
    self->palCap = 0;
    self->palCount = 0;
    self->palCache = NULL;

    self->oamOut = data_02072f20.oamDst;
    self->tileCursor = 0;
    self->vramDst = data_02072f20.vramDst;
    self->palCursor = 0;
    self->palDst = data_02072f20.palDst;

    ((CharResLoader1 *)self)->vfn_08(func_0200d800(self, data_02072f20.count));
    self->sub_24.vfn_08(func_0200d7b4(self, data_02072f20.count));

    ((CharResLoader1 *)self)->getView(&view0);
    self->sub_34.vfn_08(&view0);
    view0.vtable = &data_02060ee4;

    self->sub_58.vfn_08(self->sub_34.getItem(0));

    self->sub_24.getView(&view1);
    self->sub_60.vfn_08(&view1);
    view1.vtable = &data_02060ee4;

    return self;
}

}

#include "nns_res.h"
#include "types.h"

typedef struct OamCacheKey6 {
    s32 key;
    u16 val;
    u16 pad;
} OamCacheKey6;

typedef struct OamCacheKey8 {
    s32 key;
    u16 size;
    u16 vramTile;
} OamCacheKey8;

typedef struct OamSprEntry {
    s16 x;
    s16 y;
    u8 attrByte;
    u8 w;
    u8 h;
    u8 flags;
    u16 tileIdx;
    u8 palIdx;
    u8 pad_0B;
} OamSprEntry;

typedef struct OamScreenCtx {
    u16 unk_00;
    u16 unk_02;
    u16 palBase;
    u16 unk_06;
    s16 baseX;
    s16 baseY;
    u16 tileCount;
    u16 oamCount;
    void *vramDst;
    void *palDst;
    void *oamDst;
} OamScreenCtx;

typedef struct OamListObj {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08(void *arg);
    virtual s32 getCount();
    virtual OamSprEntry *getEntry(s32 idx);
} OamListObj;

typedef struct OamBufObj {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08(void *arg);
    virtual void vfn_0c();
    virtual s32 getBase();
} OamBufObj;

typedef struct OamMgrWork {
    u8 pad_00[0x34];
    OamBufObj unk_34;
    u8 pad_38[0x20];
    OamListObj list_58;
    u8 pad_5c[0x04];
    OamBufObj buf_60;
    u8 pad_64[0x08];
    u32 *oamOut;
    u16 tileCursor;
    u16 pad_72;
    u8 *vramDst;
    u16 palCursor;
    u16 pad_7A;
    u8 *palDst;
    s32 tileCap;
    s32 tileCount;
    OamCacheKey8 *tileCache;
    s32 palCap;
    s32 palCount;
    OamCacheKey6 *palCache;
} OamMgrWork;

extern "C" {

extern OamScreenCtx data_02072f20;

extern void func_0202c710(void *ptr);
extern void MI_CpuCopy8(const void *src, void *dst, u32 size);

u16 OamMgr_AllocPalette(OamMgrWork *self, s32 palIdx);
u16 OamMgr_AllocTiles(OamMgrWork *self, s32 tileIdx, s32 w, s32 h);
u32 OamMgr_GetShapeSizeBits(OamMgrWork *self, s32 w, s32 h);
u32 OamMgr_GetFlipBits(OamMgrWork *self, s32 hflip, s32 vflip);
void OamMgr_BuildOamList(OamMgrWork *self);

/* Reverse emission order for mwccarm 1.2/sp4 */

void OamMgr_BuildOamList(OamMgrWork *self) {
    s32 i = 0;
    u32 *oam;

    self->tileCursor = 0;
    self->palCursor = 0;
    self->tileCount = 0;
    self->palCount = 0;
    oam = self->oamOut;

    for (i = 0; i < self->list_58.getCount(); i++) {
        OamSprEntry *spr = self->list_58.getEntry(i);
        u16 tile = OamMgr_AllocTiles(self, spr->tileIdx, spr->w, spr->h);
        u16 pal = OamMgr_AllocPalette(self, spr->palIdx);
        u16 palBase = data_02072f20.palBase;
        u16 unk02 = data_02072f20.unk_02;
        u32 objMode = (spr->flags & 4) ? 1 : 0;
        u32 shapeBits = OamMgr_GetShapeSizeBits(self, spr->w, spr->h);
        u32 flipBits = OamMgr_GetFlipBits(self, (spr->flags & 0x20) ? 1 : 0, (spr->flags & 0x40) ? 1 : 0);
        u16 unk06 = data_02072f20.unk_06;
        u8 attrByte = spr->attrByte;
        u32 prio = spr->flags & 3;
        s32 y = data_02072f20.baseY + spr->y;
        s32 x = data_02072f20.baseX + spr->x;
        u32 attr01;

        if (flipBits == 0x100 || flipBits == 0x300) {
            if (prio == 3) {
                attr01 = flipBits | shapeBits | (y & 0xFF) | 0xC00 | ((x & 0x1FF) << 16);
            } else {
                attr01 = flipBits | shapeBits | (y & 0xFF) | (objMode << 13) | (prio << 10) | ((x & 0x1FF) << 16);
            }
        } else if (prio == 3) {
            attr01 = flipBits | shapeBits | (y & 0xFF) | 0xC00 | ((x & 0x1FF) << 16);
        } else {
            attr01 = flipBits | shapeBits | (y & 0xFF) | (objMode << 13) | (prio << 10) | ((x & 0x1FF) << 16);
        }

        oam[0] = attr01;
        *((u16 *)oam + 2) = (u16)((unk02 + tile) / 2) | (u16)((unk06 + attrByte) * 0x400) | (u16)((palBase + pal) * 0x1000);
        oam += 2;
    }

    data_02072f20.tileCount = self->tileCursor;
    data_02072f20.oamCount = (u16)(((u8 *)oam - (u8 *)self->oamOut) / 8);
}

u32 OamMgr_GetFlipBits(OamMgrWork *self, s32 hflip, s32 vflip) {
    (void)self;
    if (hflip == 1 && vflip == 1) {
        return 0x30000000;
    }
    if (hflip == 1) {
        return 0x10000000;
    }
    if (vflip == 1) {
        return 0x20000000;
    }
    return 0;
}

u32 OamMgr_GetShapeSizeBits(OamMgrWork *self, s32 w, s32 h) {
    (void)self;
    if (w == 8) {
        if (h == 8) {
            return 0;
        }
        if (h == 16) {
            return 0x8000;
        }
        if (h == 32) {
            return 0x40008000;
        }
    } else if (w == 16) {
        if (h == 8) {
            return 0x4000;
        }
        if (h == 16) {
            return 0x40000000;
        }
        if (h == 32) {
            return 0x80008000;
        }
    } else if (w == 32) {
        if (h == 8) {
            return 0x40004000;
        }
        if (h == 16) {
            return 0x80004000;
        }
        if (h == 32) {
            return 0x80000000;
        }
        if (h == 64) {
            return 0xC0008000;
        }
    } else if (w == 64) {
        if (h == 32) {
            return 0xC0004000;
        }
        if (h == 64) {
            return 0xC0000000;
        }
    }
    return 0;
}

u16 OamMgr_AllocTiles(OamMgrWork *self, s32 tileIdx, s32 w, s32 h) {
    s32 tiles = (w / 8) * (h / 8);
    s32 step = tiles;
    s32 base;
    u16 cur;
    s32 i;

    while ((step % 2) != 0) {
        step++;
    }

    base = self->unk_34.getBase();
    cur = self->tileCursor;
    for (i = 0; i < self->tileCount; i++) {
        if (base + tileIdx == self->tileCache[i].key && (u16)tiles == self->tileCache[i].size) {
            return self->tileCache[i].vramTile;
        }
    }

    if (self->tileCap < self->tileCount + 1) {
        s32 newCap = self->tileCap + (self->tileCap >> 1);
        OamCacheKey8 *newArr;
        if (newCap <= self->tileCount + 1) {
            newCap = self->tileCount + 1;
        }
        newArr = (OamCacheKey8 *)func_0202c71c((u32)(newCap * 8));
        for (i = 0; i < self->tileCount; i++) {
            newArr[i] = self->tileCache[i];
        }
        func_0202c710(self->tileCache);
        self->tileCap = newCap;
        self->tileCache = newArr;
    }

    i = self->tileCount++;
    self->tileCache[i].key = base + tileIdx;
    self->tileCache[i].size = (u16)tiles;
    self->tileCache[i].vramTile = cur;

    base = self->unk_34.getBase();
    MI_CpuCopy8((const void *)(base + tileIdx * 0x20), self->vramDst + cur * 0x20, (u32)(tiles * 0x20));
    self->tileCursor += (u16)step;
    return cur;
}

u16 OamMgr_AllocPalette(OamMgrWork *self, s32 palIdx) {
    s32 key = self->buf_60.getBase() + palIdx;
    u16 cur = self->palCursor;
    s32 i;

    for (i = 0; i < self->palCount; i++) {
        if (key == self->palCache[i].key) {
            return self->palCache[i].val;
        }
    }

    if (self->palCap < self->palCount + 1) {
        s32 newCap = self->palCap + (self->palCap >> 1);
        OamCacheKey6 *newArr;
        if (newCap <= self->palCount + 1) {
            newCap = self->palCount + 1;
        }
        newArr = (OamCacheKey6 *)func_0202c71c((u32)(newCap * 8));
        for (i = 0; i < self->palCount; i++) {
            newArr[i].key = self->palCache[i].key;
            newArr[i].val = self->palCache[i].val;
        }
        func_0202c710(self->palCache);
        self->palCap = newCap;
        self->palCache = newArr;
    }

    i = self->palCount++;
    self->palCache[i].key = key;
    self->palCache[i].val = cur;

    MI_CpuCopy8((const void *)(self->buf_60.getBase() + palIdx * 0x20), self->palDst + cur * 0x20, 0x20);
    self->palCursor++;
    return cur;
}

}

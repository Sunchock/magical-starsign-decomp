#include "types.h"

typedef struct ItemDataEntry {
    u16 id;
    u16 unk_02;
    u32 unk_04;
    u32 unk_08;
    u16 power;
    u8 pad[0x48 - 0x0E];
} ItemDataEntry;

struct ItemEffectObj {
    ItemDataEntry *entry;

    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual u32 getType();
    virtual s32 getPower();
};

typedef struct ItemTargetStats {
    u8 pad_00[0x10];
    s32 hp;
    s32 mp;
    s32 maxHp;
    s32 maxMp;
    s32 stat0;
    s32 stat1;
    s32 stat2;
    s32 stat3;
    s32 stat4;
} ItemTargetStats;

extern "C" {

extern ItemDataEntry data_0204a300[];
extern void *data_02060ec8;
extern void *data_02191028;

extern void *MSL_OperatorNew(u32 size);
extern void func_0202c748(void *ptr);
extern void OamMgr_BuildOamList(void *obj);
extern void func_0200d74c(void *obj);
extern void *CharResMgr_Ctor(void *obj);

void func_0200d070(ItemEffectObj *self);
void func_0200d080(ItemEffectObj *self, s32 itemId);
void func_0200cf64(ItemEffectObj *self, ItemTargetStats *target);
void func_0200cf60(ItemEffectObj *self, ItemTargetStats *target);
void func_0200cf1c(ItemEffectObj *self, ItemTargetStats *target);
void func_0200ced8(ItemEffectObj *self, ItemTargetStats *target);
void func_0200ced4(ItemEffectObj *self, ItemTargetStats *target);
void func_0200ced0(ItemEffectObj *self, ItemTargetStats *target);
void func_0200ce04(ItemEffectObj *self, ItemTargetStats *target);
void func_0200ce00(ItemEffectObj *self, ItemTargetStats *target);

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_0200d0f4(void) {
    void *obj = MSL_OperatorNew(0x98);
    if (obj != NULL) {
        obj = CharResMgr_Ctor(obj);
    }
    data_02191028 = obj;
}

void func_0200d0dc(void) {
    OamMgr_BuildOamList(data_02191028);
}

void func_0200d0a4(void) {
    void *obj = data_02191028;
    if (obj != NULL) {
        func_0200d74c(obj);
        func_0202c748(obj);
    }
    data_02191028 = NULL;
}

void func_0200d080(ItemEffectObj *self, s32 itemId) {
    *(void **)self = &data_02060ec8;
    self->entry = &data_0204a300[itemId];
}

void func_0200d070(ItemEffectObj *self) {
    *(void **)self = &data_02060ec8;
}

ItemEffectObj *func_0200d050(ItemEffectObj *self) {
    *(void **)self = &data_02060ec8;
    func_0202c748(self);
    return self;
}

void func_0200cf64(ItemEffectObj *self, ItemTargetStats *target) {
    switch (self->getType()) {
    case 0:
        func_0200cf60(self, target);
        break;
    case 1:
        func_0200cf1c(self, target);
        break;
    case 2:
        func_0200ced8(self, target);
        break;
    case 3:
        func_0200ced0(self, target);
        break;
    case 4:
        func_0200ced4(self, target);
        break;
    case 5:
        func_0200ce04(self, target);
        break;
    case 13:
        func_0200ce00(self, target);
        break;
    }
}

void func_0200cf60(ItemEffectObj *self, ItemTargetStats *target) {
    (void)self;
    (void)target;
}

static inline s32 ClampS32(s32 val, s32 minVal, s32 maxVal) {
    if (val < minVal) {
        return minVal;
    }
    if (val > maxVal) {
        return maxVal;
    }
    return val;
}

void func_0200cf1c(ItemEffectObj *self, ItemTargetStats *target) {
    target->hp += self->getPower() << 4;
    target->hp = ClampS32(target->hp, 0, target->maxHp);
}

void func_0200ced8(ItemEffectObj *self, ItemTargetStats *target) {
    target->mp += self->getPower() << 4;
    target->mp = ClampS32(target->mp, 0, target->maxMp);
}

void func_0200ced4(ItemEffectObj *self, ItemTargetStats *target) {
    (void)self;
    (void)target;
}

void func_0200ced0(ItemEffectObj *self, ItemTargetStats *target) {
    (void)self;
    (void)target;
}

void func_0200ce04(ItemEffectObj *self, ItemTargetStats *target) {
    s32 val;

    switch (self->entry->id) {
    case 0x1C:
        val = target->stat0 + 0x10;
        if (val < 0) {
            val = 0;
        } else if (val > 0xFF0) {
            val = 0xFF0;
        }
        target->stat0 = val;
        break;
    case 0x1D:
        val = target->stat1 + 0x10;
        if (val < 0) {
            val = 0;
        } else if (val > 0xFF0) {
            val = 0xFF0;
        }
        target->stat1 = val;
        break;
    case 0x1E:
        val = target->stat2 + 0x10;
        if (val < 0) {
            val = 0;
        } else if (val > 0xFF0) {
            val = 0xFF0;
        }
        target->stat2 = val;
        break;
    case 0x1F:
        val = target->stat3 + 0x10;
        if (val < 0) {
            val = 0;
        } else if (val > 0xFF0) {
            val = 0xFF0;
        }
        target->stat3 = val;
        break;
    case 0x20:
        val = target->stat4 + 0x10;
        if (val < 0) {
            val = 0;
        } else if (val > 0xFF0) {
            val = 0xFF0;
        }
        target->stat4 = val;
        break;
    }
}

void func_0200ce00(ItemEffectObj *self, ItemTargetStats *target) {
    (void)self;
    (void)target;
}

u32 func_0200cdf4(const ItemEffectObj *self) {
    return self->entry->unk_04;
}

u32 func_0200cde8(const ItemEffectObj *self) {
    return self->entry->power;
}

void func_0200cdb0(s32 itemId, ItemTargetStats *target) {
    u8 obj[8];

    func_0200d080((ItemEffectObj *)obj, itemId);
    func_0200cf64((ItemEffectObj *)obj, target);
    func_0200d070((ItemEffectObj *)obj);
}

}

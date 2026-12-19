/* Reverse emission order for mwccarm 1.2/sp4 */

#include "field_core.h"
#include "field_map.h"
#include "file.h"
#include "gfx.h"
#include "types.h"

typedef union FieldOamWorkFlags {
    u16 raw;
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 rest : 13;
    } bits;
} FieldOamWorkFlags;

typedef struct FieldMainOamWork {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ u16 oamCount;
    /* 0x66 */ u8 unk_66[0x04];
    /* 0x6A */ FieldOamWorkFlags flags_6A;
} FieldMainOamWork;

typedef struct FieldSubOamWork {
    /* 0x00 */ u8 unk_00[0x94];
    /* 0x94 */ u16 oamCount;
    /* 0x96 */ u8 unk_96[0x04];
    /* 0x9A */ FieldOamWorkFlags flags_9A;
} FieldSubOamWork;

typedef struct FieldOamHwEntry {
    /* 0x00 */ u16 attr0;
    /* 0x02 */ u16 attr1;
    /* 0x04 */ u16 attr2;
    /* 0x06 */ s16 affineParam;
} FieldOamHwEntry;

typedef struct FieldOamSortEntry {
    /* 0x00 */ u8 unk_00[0x03];
    /* 0x03 */ u8 slotIdx;
} FieldOamSortEntry;

typedef struct FieldMainResWork {
    /* 0x000 */ u8 unk_000[0x25C];
    /* 0x25C */ const void *unk_25C;
    /* 0x260 */ const void *unk_260;
    /* 0x264 */ const void *unk_264;
    /* 0x268 */ const void *unk_268;
    /* 0x26C */ const void *unk_26C;
    /* 0x270 */ const void *unk_270;
    /* 0x274 */ const void *unk_274;
    /* 0x278 */ const void *unk_278;
    /* 0x27C */ const void *unk_27C;
} FieldMainResWork;

typedef struct FieldSubResWork {
    /* 0x000 */ u8 unk_000[0xE8C];
    /* 0xE8C */ const void *unk_E8C;
    /* 0xE90 */ const void *unk_E90;
    /* 0xE94 */ const void *unk_E94;
    /* 0xE98 */ const void *unk_E98;
    /* 0xE9C */ u8 unk_E9C[0x04];
    /* 0xEA0 */ const void *unk_EA0;
    /* 0xEA4 */ const void *unk_EA4;
    /* 0xEA8 */ const void *unk_EA8;
    /* 0xEAC */ const void *unk_EAC;
} FieldSubResWork;

extern u8 data_ov000_02204428[];
extern u8 data_ov000_02204e60[];
extern u8 data_ov000_02208f44[];
extern u8 data_ov000_02209960[];
extern u8 data_ov000_02230360[];
extern u8 data_ov000_02282360[];
extern u8 g_FieldSubOamSortTable[];
extern u8 g_FieldMainOamSortTable[];

BOOL Mtx2x2_SetInvScaleRot(Mtx2x2 *mtx, u16 sx, u16 sy, u32 angle);
void FieldActor_SortSubEntries(u16 count);
void FieldActor_SortMainEntries(u16 count);

void FieldOam_BeginSubCommit(void);
void FieldOam_BeginMainCommit(void);

#define MAIN_OAM_WORK ((FieldMainOamWork *)g_FieldMainOamWork)
#define SUB_OAM_WORK  ((FieldSubOamWork *)g_FieldSubOamWork)
#define MAIN_RES_WORK ((FieldMainResWork *)data_ov000_02230360)
#define SUB_RES_WORK  ((FieldSubResWork *)data_ov000_02282360)

/* 0x021e52ec */
void FieldOam_InitWork(void) {
    const void *entry1;

    MAIN_OAM_WORK->flags_6A.bits.bit0 = 0;
    SUB_OAM_WORK->flags_9A.bits.bit0 = 0;
    MAIN_OAM_WORK->flags_6A.bits.bit1 = 0;
    SUB_OAM_WORK->flags_9A.bits.bit1 = 0;
    MAIN_OAM_WORK->flags_6A.bits.bit2 = 1;
    SUB_OAM_WORK->flags_9A.bits.bit2 = 0;

    MAIN_RES_WORK->unk_25C = Pack_GetEntryPtr(g_FieldWorkState.unk_914, 0);
    SUB_RES_WORK->unk_E8C = NULL;
    entry1 = Pack_GetEntryPtr(g_FieldWorkState.unk_914, 1);
    SUB_RES_WORK->unk_E90 = entry1;
    MAIN_RES_WORK->unk_260 = entry1;
    MAIN_RES_WORK->unk_264 = Pack_GetEntryPtr(g_FieldWorkState.unk_914, 2);
    SUB_RES_WORK->unk_E94 = NULL;
    MAIN_RES_WORK->unk_26C = NULL;
    MAIN_RES_WORK->unk_268 = NULL;
    SUB_RES_WORK->unk_E98 = Pack_GetEntryPtr(g_FieldWorkState.unk_914, 3);
    MAIN_RES_WORK->unk_270 = NULL;
    SUB_RES_WORK->unk_EA0 = Pack_GetEntryPtr(g_FieldWorkState.unk_914, 4);
    MAIN_RES_WORK->unk_274 = NULL;
    SUB_RES_WORK->unk_EA4 = Pack_GetEntryPtr(g_FieldWorkState.unk_914, 5);
    MAIN_RES_WORK->unk_278 = Pack_GetEntryPtr(g_FieldWorkState.unk_914, 7);
    SUB_RES_WORK->unk_EA8 = Pack_GetEntryPtr(g_FieldWorkState.unk_914, 6);
    MAIN_RES_WORK->unk_27C = Pack_GetEntryPtr(g_FieldWorkState.unk_914, 8);
    SUB_RES_WORK->unk_EAC = NULL;
}

/* 0x021e52e8 */
void FieldOam_Noop(void) {
}

/* 0x021e52b0 */
void FieldOam_ResetCounts(void) {
    *(u16 *)(data_ov000_02204e60 + 0xDA) = 0;
    *(u16 *)(data_ov000_02209960 + 0xF6) = 0;
    MAIN_OAM_WORK->oamCount = 0;
    SUB_OAM_WORK->oamCount = 0;
}

/* 0x021e5084 */
void FieldOam_CommitMainSlots(void) {
    FieldMainOamWork *work;
    FieldOamHwEntry *oam;
    s16 *affine;
    FieldOamSortEntry *sortEntry;
    FieldOamSlot *slots;
    u16 affineIdx;
    u16 i;

    if (MAIN_OAM_WORK->flags_6A.bits.bit0) {
        return;
    }

    FieldOam_BeginMainCommit();

    work = MAIN_OAM_WORK;
    oam = (FieldOamHwEntry *)data_ov000_02204428;
    affineIdx = 0;
    i = 0;
    affine = &((FieldOamHwEntry *)data_ov000_02204428)->affineParam;
    sortEntry = (FieldOamSortEntry *)g_FieldMainOamSortTable;

    while (i < work->oamCount) {
        slots = g_FieldMainOamSlots;
        {
            FieldOamSlot *slot = &slots[sortEntry->slotIdx];
            u16 attr0 = slot->attr0;
            if (attr0 & 0x100) {
                Mtx2x2 mtx;
                if (Mtx2x2_SetInvScaleRot(&mtx, slot->scaleX, slot->scaleY, (u16)slot->rotation)) {
                    u16 flip;

                    oam->attr0 = slot->attr0;
                    oam->attr1 = (slot->attr1 & 0xC1FF) | (affineIdx << 9);
                    oam->attr2 = slot->attr2;
                    oam++;

                    flip = slot->attr1 & 0x3000;
                    if (flip == 0x3000) {
                        affine[0] = -mtx.pa;
                        affine[4] = -mtx.pb;
                        affine[8] = -mtx.pc;
                        affine[12] = -mtx.pd;
                    } else if (flip == 0x1000) {
                        affine[0] = -mtx.pa;
                        affine[4] = -mtx.pb;
                        affine[8] = mtx.pc;
                        affine[12] = mtx.pd;
                    } else if (flip == 0x2000) {
                        affine[0] = mtx.pa;
                        affine[4] = mtx.pb;
                        affine[8] = -mtx.pc;
                        affine[12] = -mtx.pd;
                    } else {
                        affine[0] = mtx.pa;
                        affine[4] = mtx.pb;
                        affine[8] = mtx.pc;
                        affine[12] = mtx.pd;
                    }

                    affineIdx++;
                    affine += 16;
                    if (affineIdx > 0x20) {
                        break;
                    }
                }
            } else {
                oam->attr0 = attr0;
                oam->attr1 = slot->attr1;
                oam->attr2 = slot->attr2;
                oam++;
            }
        }
        i++;
        sortEntry++;
    }

    for (; i < 0x80; i++) {
        oam->attr0 = 0x200;
        oam->attr1 = 0;
        oam->attr2 = 0;
        oam++;
    }

    MAIN_OAM_WORK->oamCount = 0;
}

/* 0x021e4e74 */
void FieldOam_CommitSubSlots(void) {
    FieldSubOamWork *work;
    FieldOamHwEntry *oam;
    s16 *affine;
    FieldOamSortEntry *sortEntry;
    FieldOamSlot *slots;
    u16 i;

    if (SUB_OAM_WORK->flags_9A.bits.bit0) {
        return;
    }

    FieldOam_BeginSubCommit();

    work = SUB_OAM_WORK;
    oam = (FieldOamHwEntry *)data_ov000_02208f44;
    affine = &((FieldOamHwEntry *)data_ov000_02208f44)->affineParam;
    sortEntry = (FieldOamSortEntry *)g_FieldSubOamSortTable;
    i = 0;

    while (i < work->oamCount) {
        slots = g_FieldSubOamSlots;
        {
            FieldOamSlot *slot = &slots[sortEntry->slotIdx];
            u16 attr0 = slot->attr0;
            if (attr0 & 0x100) {
                Mtx2x2 mtx;
                if (Mtx2x2_SetInvScaleRot(&mtx, slot->scaleX, slot->scaleY, (u16)slot->rotation)) {
                    u16 flip;

                    oam->attr0 = slot->attr0;
                    oam->attr1 = slot->attr1 & 0xC1FF;
                    oam->attr2 = slot->attr2;
                    oam++;

                    flip = slot->attr1 & 0x3000;
                    if (flip == 0x3000) {
                        affine[0] = -mtx.pa;
                        affine[4] = -mtx.pb;
                        affine[8] = -mtx.pc;
                        affine[12] = -mtx.pd;
                    } else if (flip == 0x1000) {
                        affine[0] = -mtx.pa;
                        affine[4] = -mtx.pb;
                        affine[8] = mtx.pc;
                        affine[12] = mtx.pd;
                    } else if (flip == 0x2000) {
                        affine[0] = mtx.pa;
                        affine[4] = mtx.pb;
                        affine[8] = -mtx.pc;
                        affine[12] = -mtx.pd;
                    } else {
                        affine[0] = mtx.pa;
                        affine[4] = mtx.pb;
                        affine[8] = mtx.pc;
                        affine[12] = mtx.pd;
                    }

                    affine += 16;
                }
            } else {
                oam->attr0 = attr0;
                oam->attr1 = slot->attr1;
                oam->attr2 = slot->attr2;
                oam++;
            }
        }
        i++;
        sortEntry++;
    }

    for (; i < 0x80; i++) {
        oam->attr0 = 0x200;
        oam->attr1 = 0;
        oam->attr2 = 0;
        oam++;
    }

    SUB_OAM_WORK->oamCount = 0;
}

/* 0x021e4e34 */
void FieldOam_BeginMainCommit(void) {
    if (((FieldMainOamWork *)g_FieldMainOamWork)->flags_6A.bits.bit2) {
        FieldActor_SortMainEntries(((FieldMainOamWork *)g_FieldMainOamWork)->oamCount);
    }
    ((FieldMainOamWork *)g_FieldMainOamWork)->flags_6A.bits.bit2 = 1;
}

/* 0x021e4df4 */
void FieldOam_BeginSubCommit(void) {
    if (((FieldSubOamWork *)g_FieldSubOamWork)->flags_9A.bits.bit2) {
        FieldActor_SortSubEntries(((FieldSubOamWork *)g_FieldSubOamWork)->oamCount);
    }
    ((FieldSubOamWork *)g_FieldSubOamWork)->flags_9A.bits.bit2 = 0;
}

/* Reverse emission order for mwccarm 1.2/sp4 */

#include "types.h"
#include "arm9_common.h"
#include "gfx.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "field_dialog.h"
#include "save.h"

typedef struct FieldBlendFlags {
    u16 bit0 : 1;
    u16 rest : 15;
} FieldBlendFlags;

typedef struct FieldBlendAnim {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 state;
    /* 0x04 */ u16 timer;
    /* 0x06 */ union {
        u16 raw;
        FieldBlendFlags bits;
    } flags;
} FieldBlendAnim;

typedef struct FieldHdmaWork {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ vu16 bldCnt;
    /* 0x66 */ vu16 bldAlpha;
    /* 0x68 */ vu16 bldY;
    /* 0x6A */ u16 pad_6A;
    /* 0x6C */ vu32 flags_6C;
} FieldHdmaWork;

extern FieldHdmaWork g_FieldHdmaWork;
extern u8 data_ov000_02204d28[];
extern u8 data_02184d4c[];
extern u8 data_ov000_02209844[];
extern u8 data_0218514c[];
extern u8 g_FieldBubbleCursor[];
extern u8 data_02185642[];
extern u8 data_02187e42[];
extern u8 data_ov000_02209360[];

/* 0x021cc674 */
void Field_StartBlendOut(void) {
    if (g_FieldOverlayFlagB.flags_3A.bit0) {
        g_FieldOverlayFlagB.unk_36 = 2;
        g_FieldOverlayFlagB.unk_38 = 0;
    }
}

/* 0x021cc504 */
void Field_UpdateBlendAnim(FieldBlendAnim *anim) {
    u16 eva;
    u16 evb;

    if (!anim->flags.bits.bit0) {
        return;
    }

    switch (anim->state) {
    case 0:
        eva = (u16)Math_LerpAlt(0, 0x10, anim->timer, 0x20);
        evb = (u16)Math_LerpAlt(0x10, 0, anim->timer, 0x20);
        anim->timer++;
        if (anim->timer >= 0x20) {
            anim->state = 1;
        }
        break;
    case 1:
        eva = 0x10;
        evb = 0;
        break;
    case 2:
        if (anim->timer < 0x10) {
            eva = (u16)Math_LerpAlt(0x10, 0, anim->timer, 0x10);
            evb = (u16)Math_LerpAlt(0, 0x10, anim->timer, 0x10);
        } else {
            eva = 0;
            evb = 0x10;
        }
        anim->timer++;
        if (anim->timer >= 0x20) {
            anim->flags.bits.bit0 = 0;
        }
        break;
    }

    if (!anim->flags.bits.bit0) {
        g_FieldHdmaWork.bldCnt = 0;
        g_FieldHdmaWork.bldAlpha = 0;
        g_FieldHdmaWork.bldY = 0;
        return;
    }

    g_FieldHdmaWork.bldCnt = 0x1e41;
    g_FieldHdmaWork.bldAlpha = (u16)(eva | (evb << 8));
    g_FieldHdmaWork.bldY = 0;
    g_FieldHdmaWork.flags_6C |= 0x100;
}

/* 0x021cc490 */
void Field_SyncAllPalettes(void) {
    u8 *work = g_FieldMainPalWork;
    u8 *palBuf = *(u8 **)((u8 *)&g_SaveSlotHeaders + 0x200);

    Mem_Copy(work, palBuf, 0x400);
    Mem_Copy(work, data_02184d4c, 0x400);

    work = g_FieldSubPalWork;
    Mem_Copy(work, palBuf + 0x400, 0x400);
    Mem_Copy(work, data_0218514c, 0x400);
}

/* 0x021cc3d4 */
void Field_BackupAndLoadPalettes(void) {
    u8 *work = g_FieldMainPalWork;
    u8 *palBuf = *(u8 **)((u8 *)&g_SaveSlotHeaders + 0x200);

    Mem_Copy(palBuf, work, 0x200);
    Mem_Copy(palBuf + 0x200, data_ov000_02204d28, 0x180);
    Mem_Copy(work, g_FieldMainPalBackup, 0x400);

    if (g_FieldGfxState.flags_00.bits.bits26_27 == 3) {
        work = g_FieldSubPalWork;
        Mem_Copy(palBuf + 0x400, work, 0x200);
        Mem_Copy(palBuf + 0x600, data_ov000_02209844, 0x180);
        Mem_Copy(work, g_FieldSubPalBackup, 0x400);
    }
}

/* 0x021cc3a4 */
void Field_CopyMainObjPalette(s32 slot) {
    u8 *palBuf = *(u8 **)((u8 *)&g_SaveSlotHeaders + 0x200);
    u8 *dst;

    slot += 0x10;
    dst = palBuf + slot * 0x20;
    Mem_Copy(g_FieldMainPalWork + slot * 0x20, dst, 0x20);
}

/* 0x021cc370 */
void Field_CopySubObjPalette(s32 slot) {
    u8 *palBuf = *(u8 **)((u8 *)&g_SaveSlotHeaders + 0x200);
    s32 off = (slot + 0x10) * 0x20;

    Mem_Copy(g_FieldSubPalWork + off, palBuf + 0x400 + off, 0x20);
}

/* 0x021cc2bc */
void Field_BackupSubBgAndResetBubble(void) {
    void *tilePtr;

    Mem_Copy((u8 *)0x06208000 + *(s16 *)(g_FieldBubbleCursor + 0xca) * 0x800, data_02185642, 0x2800);
    tilePtr = Gx2d_GetBgTilePtr(g_FieldSubBgWork, 1, 0, (u16)(*(s16 *)(g_FieldBubbleCursor + 0xca) << 1));
    Mem_Copy(tilePtr, data_02187e42, 0x280);

    if (g_FieldActiveObjState.unk_DA4 != NULL && g_FieldActiveObjState.unk_DA4->textBuf < g_FieldActiveObjState.unk_DA4->textPtr) {
        g_FieldActiveObjState.unk_DA4->textPtr = g_FieldActiveObjState.unk_DA4->textBuf;
        g_FieldActiveObjState.unk_DA4->curX = g_FieldActiveObjState.unk_DA4->startX;
        g_FieldActiveObjState.unk_DA4->curY = g_FieldActiveObjState.unk_DA4->startY;
    }
}

/* 0x021cc210 */
void Field_RestoreSubBg(void) {
    u8 *tilePtr;
    u8 *src;
    u16 i;

    Mem_Copy(data_02185642, (u8 *)0x06208000 + *(s16 *)(g_FieldBubbleCursor + 0xca) * 0x800, 0x2800);
    src = data_02187e42;
    tilePtr = (u8 *)Gx2d_GetBgTilePtr(g_FieldSubBgWork, 1, 0, (u16)(*(s16 *)(g_FieldBubbleCursor + 0xca) << 1));

    i = 0;
    do {
        Mem_Copy(src, tilePtr, 0x40);
        i++;
        src += 0x40;
        tilePtr += 0x40;
    } while (i < 10);

    *(u32 *)(data_ov000_02209360 + 0x6e8) = 1;
}

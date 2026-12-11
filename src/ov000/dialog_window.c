/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"
#include "gfx.h"

typedef union Ov000DialogStateFlags30 {
    u16 raw;
    struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 bit4 : 1;
        u16 bit5 : 1;
        u16 bit6 : 1;
        u16 bit7 : 1;
        u16 bits8_9 : 2;
        u16 bit10 : 1;
        u16 bit11 : 1;
        u16 bit12 : 1;
        u16 bits13_14 : 2;
        u16 bit15 : 1;
    } bits;
} Ov000DialogStateFlags30;

typedef struct Ov000DialogState {
    /* 0x00 */ u8 unk_00[0x04];
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 unk_0A[0x06];
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u16 unk_16;
    /* 0x18 */ u16 unk_18;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u8 unk_20[0x08];
    /* 0x28 */ u16 unk_28;
    /* 0x2A */ u16 unk_2A;
    /* 0x2C */ u16 unk_2C;
    /* 0x2E */ u16 unk_2E;
    /* 0x30 */ Ov000DialogStateFlags30 flags_30;
} Ov000DialogState;

typedef struct Ov000DialogCtrl {
    /* 0x00 */ u8 unk_00[0xE4];
    /* 0xE4 */ u16 unk_E4;
    /* 0xE6 */ u16 unk_E6;
    /* 0xE8 */ u16 unk_E8;
    /* 0xEA */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 bit4 : 1;
        u16 rest : 11;
    } flags_EA;
    /* 0xEC */ s16 unk_EC;
    /* 0xEE */ s16 unk_EE;
    /* 0xF0 */ s16 unk_F0;
    /* 0xF2 */ s16 unk_F2;
} Ov000DialogCtrl;

typedef struct Ov000DialogBuf {
    /* 0x0000 */ u8 unk_00[0x08];
    /* 0x0008 */ u16 *curPtr;
    /* 0x000C */ u16 buf[0x800];
    /* 0x100C */ u8 unk_100C[0x2AC];
    /* 0x12B8 */ u16 unk_12B8;
    /* 0x12BA */ u8 unk_12BA[0x08];
    /* 0x12C2 */ u16 unk_12C2;
    /* 0x12C4 */ u16 unk_12C4;
    /* 0x12C6 */ u8 unk_12C6[0x1A];
    /* 0x12E0 */ Ov000DialogStateFlags30 flags_12E0;
} Ov000DialogBuf;

typedef struct Ov000DialogLine {
    /* 0x00 */ u16 state;
    /* 0x02 */ u16 startTick;
    /* 0x04 */ s16 tileIdx;
    /* 0x06 */ u16 timer;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ void *slot;
    /* 0x14 */ const u16 *textPtr;
} Ov000DialogLine;

typedef struct Ov000DialogSlot {
    /* 0x00 */ u8 unk_00[0x3C];
    /* 0x3C */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_3C;
} Ov000DialogSlot;

typedef struct Ov000DialogQueue {
    /* 0x00 */ u8 unk_00[0x5C];
    /* 0x5C */ u16 lineCount;
    /* 0x5E */ u16 curTick;
    /* 0x60 */ u16 unk_60;
    /* 0x62 */ u16 unk_62;
    /* 0x64 */ u16 unk_64;
    /* 0x66 */ s16 unk_66;
    /* 0x68 */ u8 unk_68[0x08];
    /* 0x70 */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_70;
} Ov000DialogQueue;

typedef struct Ov000DialogVramCtrl {
    /* 0x000 */ u8 unk_000[0x668];
    /* 0x668 */ u32 unk_668;
    /* 0x66C */ u16 *unk_66C;
} Ov000DialogVramCtrl;

typedef struct Ov000Dialog2217660 {
    /* 0x00 */ u8 unk_00[0x7A];
    /* 0x7A */ u16 unk_7A;
    /* 0x7C */ u8 unk_7C[0x04];
    /* 0x80 */ u16 unk_80;
    /* 0x82 */ u16 flags_82;
} Ov000Dialog2217660;

typedef struct Ov000Dialog222DE60 {
    /* 0x00 */ u8 unk_00[0x8C];
    /* 0x8C */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_8C;
} Ov000Dialog222DE60;

typedef struct Ov000Dialog22E1360 {
    /* 0x000 */ u8 unk_00[0x1E4];
    /* 0x1E4 */ struct {
        u32 bits0_8 : 9;
        u32 bit9 : 1;
        u32 rest : 22;
    } flags_1E4;
} Ov000Dialog22E1360;

typedef struct Ov000DialogFieldFlagsCB0 {
    u32 bits0_5 : 6;
    u32 bit6 : 1;
    u32 bits7_9 : 3;
    u32 bits10_13 : 4;
    u32 rest : 18;
} Ov000DialogFieldFlagsCB0;

typedef struct Ov000Dialog2182260 {
    /* 0x00 */ u8 unk_00[0x88];
    /* 0x88 */ s16 speakerActorIdx;
} Ov000Dialog2182260;

typedef struct Ov000DialogActor {
    /* 0x00 */ u8 unk_00[0xA8];
    /* 0xA8 */ struct {
        u32 bits0_4 : 5;
        u32 bit5 : 1;
        u32 bits6_9 : 4;
        u32 bit10 : 1;
        u32 bits11_23 : 13;
        u32 bit24 : 1;
        u32 rest : 7;
    } flags_A8;
} Ov000DialogActor;

typedef struct Ov000Dialog2153660 {
    /* 0x00 */ u8 unk_00[0x04];
    /* 0x04 */ struct {
        u16 bits0_5 : 6;
        u16 bits6_7 : 2;
        u16 rest : 8;
    } flags_04;
} Ov000Dialog2153660;

typedef struct Ov000Dialog2184660 {
    /* 0x000 */ u8 unk_000[0xEFC];
    /* 0xEFC */ u32 frameCounter;
} Ov000Dialog2184660;

typedef struct Ov000Dialog2184460 {
    /* 0x00 */ u8 unk_00[0xCC];
    /* 0xCC */ s16 unk_CC;
    /* 0xCE */ s16 unk_CE;
    /* 0xD0 */ u8 unk_D0[0x12];
    /* 0xE2 */ u16 unk_E2;
    /* 0xE4 */ u16 unk_E4;
    /* 0xE6 */ u16 unk_E6;
    /* 0xE8 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 rest : 14;
    } flags_E8;
} Ov000Dialog2184460;

typedef struct Ov000Dialog2183660 {
    /* 0x000 */ u8 unk_000[0xDA4];
    /* 0xDA4 */ void *unk_DA4;
} Ov000Dialog2183660;

typedef struct Ov000Dialog21531AC {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u32 unk_18;
} Ov000Dialog21531AC;

typedef struct Ov000SubWindow {
    /* 0x00 */ struct Ov000SubTimer *timer;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ const u16 *unk_08;
    /* 0x0C */ const u16 *unk_0C;
    /* 0x10 */ u8 unk_10[0x7C];
    /* 0x8C */ s16 unk_8C;
    /* 0x8E */ s16 unk_8E;
    /* 0x90 */ s16 unk_90;
    /* 0x92 */ s16 unk_92;
    /* 0x94 */ u16 unk_94;
    /* 0x96 */ u16 unk_96;
    /* 0x98 */ u16 unk_98;
    /* 0x9A */ u16 unk_9A;
    /* 0x9C */ u16 unk_9C;
    /* 0x9E */ u16 unk_9E;
    /* 0xA0 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 rest : 14;
    } flags_A0;
    /* 0xA2 */ u16 pad_A2;
} Ov000SubWindow;

typedef struct Ov000SubTimer {
    /* 0x00 */ Ov000SubWindow *win;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u16 minutes;
    /* 0x0A */ u16 seconds;
    /* 0x0C */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_0C;
    /* 0x0E */ u16 pad_0E;
} Ov000SubTimer;

typedef struct Ov000Dialog220AC3C {
    /* 0x00 */ struct {
        u16 bit0 : 1;
        u16 rest : 15;
    } flags_00;
    /* 0x02 */ u8 unk_02[0x48];
} Ov000Dialog220AC3C;

typedef struct Ov000Dialog2200360Sub {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x48];
} Ov000Dialog2200360Sub;

typedef struct Ov000Dialog2200360 {
    /* 0x0000 */ u8 unk_0000[0x24];
    /* 0x0024 */ u16 unk_24;
    /* 0x0026 */ u8 unk_0026[0xA8B0];
    /* 0xA8D6 */ Ov000Dialog2200360Sub unk_A8D6[8];
} Ov000Dialog2200360;

typedef struct Ov000Dialog2209360 {
    /* 0x000 */ u8 unk_000[0x850];
    /* 0x850 */ const u16 *unk_850;
    /* 0x854 */ const u16 *unk_854;
} Ov000Dialog2209360;

typedef struct Ov000Dialog220AB60 {
    /* 0x00 */ u8 unk_00[0x5C];
    /* 0x5C */ u16 unk_5C;
} Ov000Dialog220AB60;

typedef struct Ov000Dialog220A360 {
    /* 0x000 */ u8 unk_000[0xB0C];
    /* 0xB0C */ u32 unk_B0C;
} Ov000Dialog220A360;

extern Ov000Dialog21531AC data_021531ac;
extern Ov000Dialog2153660 data_02153660;
extern Ov000Dialog2183660 data_02183660;
extern Ov000SubWindow data_0218387c[18];
extern Ov000SubTimer data_02184408[18];
extern Ov000Dialog2184460 data_02184460;
extern Ov000Dialog2184660 data_02184660;
extern const u16 *data_ov000_02200300;
extern u32 data_ov000_02200304;
extern u16 *data_ov000_02200308;
extern Ov000Dialog2200360 data_ov000_02200360;
extern Ov000Dialog2209360 data_ov000_02209360;
extern Ov000DialogBuf data_ov000_02209bb0;
extern Ov000Dialog220A360 data_ov000_0220a360;
extern Ov000Dialog220AB60 data_ov000_0220ab60;
extern u8 data_ov000_0220abec[];
extern Ov000Dialog220AC3C data_ov000_0220ac3c[8];
extern Ov000DialogCtrl data_ov000_0220ad60;
extern Ov000DialogState data_ov000_0220ae60;
extern Ov000DialogLine data_ov000_0220ae94[80];
extern Ov000DialogVramCtrl data_ov000_0220b360;
extern Ov000DialogSlot data_ov000_0220b614[13];
extern Ov000DialogQueue data_ov000_0220b960;
extern u8 data_ov000_0220ba4c[];
extern Ov000Dialog2217660 data_ov000_02217660;
extern Ov000Dialog222DE60 data_ov000_0222de60;
extern Ov000Dialog22E1360 data_ov000_022e1360;

extern u16 func_02004048(u16 ch);
extern u16 func_02004064(u16 ch);
extern s32 func_0202a528(s32 a, s32 b);
extern void func_ov000_0219d988(void *arg0);
extern void func_ov000_0219dbf8(void *arg0);
extern void func_ov000_021a0880(void);
extern void func_ov000_021a10f8(void);
extern s32 DialogCtrl_GetArgCount(u16 tag);
extern void DialogLabel_AddListC(void *slot, const u16 *textPtr, s32 arg2, u16 tileIdx, s32 arg4);
extern void DialogChoice_ExpandSlot(Ov000DialogLine *line);
extern u16 *Dialog_ExpandTag(u16 tag, const u16 *src, u16 *dst);
extern void Dialog_ExpandText(Ov000SubWindow *win, const u16 *msg);
extern void func_ov000_021ce678(s32 arg0);
extern Ov000DialogActor *func_ov000_021e8194(u16 index);
extern void func_ov000_021e8344(Ov000DialogActor *actor, u16 arg1);
extern void func_ov000_021eb1c8(void);
extern void func_ov000_021ed688(void *arg0);

void DialogBuf_ParseMessage(Ov000DialogBuf *buf, const u16 *src);
Ov000SubTimer *SubTimer_Alloc(void);
Ov000SubWindow *SubWindow_Alloc(void);
void SubWindow_Open(const u16 *msg, u16 arg1, u32 frames, s32 arg3);
void DialogBuf_ApplyTextSpeed(Ov000DialogBuf *buf);
void Dialog_Open(const u16 *msg);
void DialogSlot_Free(void *target);
Ov000DialogSlot *DialogSlot_Alloc(void);
void Dialog_UpdateLines(void);
void Dialog_ResetSpeakerActor(void);
void func_ov000_021ca220(void);
void Dialog_ResetState(void);

void Dialog_ResetState(void) {
    if (data_ov000_0220ae60.flags_30.bits.bit11) {
        data_ov000_02217660.flags_82 |= 0x40;
    } else {
        func_ov000_021a10f8();
    }
    data_ov000_0220ae60.flags_30.bits.bit0 = 0;
    data_ov000_0220ae60.unk_28 = 0x48;
    data_ov000_0220ae60.unk_2A = 0x7E;
    data_ov000_0220ae60.unk_2C = 0;
    data_ov000_0220ae60.unk_2E = 0x10;
    data_ov000_02217660.unk_7A = 0;
    if (data_ov000_0220ae60.flags_30.bits.bit3 &&
        data_ov000_0220ae60.flags_30.bits.bits8_9 == 1 &&
        data_ov000_0220ae60.flags_30.bits.bit11) {
        data_ov000_0220ae60.flags_30.raw |= 0x1000;
    }
    data_ov000_022e1360.flags_1E4.bit9 = data_ov000_0222de60.flags_8C.bit0;
}

void func_ov000_021ca220(void) {
    Dialog_ResetSpeakerActor();
    func_ov000_021ce678(0);
}

void Dialog_ResetSpeakerActor(void) {
    Ov000DialogActor *actor;

    if (((Ov000Dialog2182260 *)data_02182260)->speakerActorIdx < 0) {
        return;
    }
    actor = func_ov000_021e8194((u16)((Ov000Dialog2182260 *)data_02182260)->speakerActorIdx);
    actor->flags_A8.bit24 = 0;
    if (!((Ov000DialogFieldFlagsCB0 *)&data_02181660.flags_CB0)->bit6) {
        return;
    }
    if (!actor->flags_A8.bit10) {
        func_ov000_021eb1c8();
    }
    if (actor->flags_A8.bit5) {
        return;
    }
    func_ov000_021e8344(actor, ((Ov000DialogFieldFlagsCB0 *)&data_02181660.flags_CB0)->bits10_13);
}

void Dialog_UpdateLines(void) {
    Ov000DialogLine *line;
    u16 i;
    s32 rem;
    u16 tile;
    s32 threshold;

    line = data_ov000_0220ae94;
    for (i = 0; i < data_ov000_0220b960.lineCount; i++, line++) {
        switch (line->state) {
            case 0:
                line->timer--;
                if (line->timer == 0) {
                    line->state = 1;
                    DialogSlot_Free(line->slot);
                }
                break;
            case 1:
                break;
            case 2:
                if (line->startTick == data_ov000_0220b960.curTick) {
                    if (DialogSlot_Alloc() != NULL) {
                        DialogChoice_ExpandSlot(line);
                        DialogLabel_AddListC(line->slot, line->textPtr, 6, line->tileIdx, 0xF);
                        line->state = 0;
                        data_ov000_0220b360.unk_668 = line->unk_08;
                        data_ov000_0220b360.unk_66C = (u16 *)0x06020000;
                        data_ov000_0220b360.unk_66C += line->tileIdx * 0x20;
                    }
                }
                break;
        }
    }

    data_ov000_0220b960.curTick++;
    threshold = data_ov000_0220b960.unk_62 * (data_ov000_0220b960.lineCount * 0x10);
    if (data_ov000_0220b960.curTick >= threshold) {
        data_ov000_0220b960.flags_70.bit0 = 1;
        tile = data_ov000_0220b960.unk_64 + 2;
        rem = func_0202a528(data_ov000_0220b960.curTick - threshold, data_ov000_0220b960.unk_62 << 3);
        tile = (u16)(rem + tile) & 0x1F;
        data_ov000_0220b360.unk_66C = (u16 *)0x06020000;
        data_ov000_0220b360.unk_66C += tile * 0x20;
    }

    if (HW_DivMod(data_02184660.frameCounter, data_ov000_0220b960.unk_62) == 0) {
        data_ov000_0220b960.unk_66++;
    }
    data_ov000_02200360.unk_24 = data_ov000_0220b960.unk_66;
}

Ov000DialogSlot *DialogSlot_Alloc(void) {
    u16 i = 0;
    Ov000DialogSlot *slot = data_ov000_0220b614;

    do {
        if (!slot->flags_3C.bit0) {
            slot->flags_3C.bit0 = 1;
            return slot;
        }
        i++;
        slot++;
    } while (i < 13);

    return NULL;
}

void DialogSlot_Free(void *target) {
    u16 i = 0;
    Ov000DialogSlot *slot = data_ov000_0220b614;

    do {
        if (slot->flags_3C.bit0 && slot == target) {
            slot->flags_3C.bit0 = 0;
        }
        i++;
        slot++;
    } while (i < 13);
}

void Dialog_Open(const u16 *msg) {
    s16 var_r5;
    s16 var_r4;
    u16 i;

    data_ov000_0220ad60.flags_EA.bit0 = 0;
    data_ov000_0220ad60.flags_EA.bit1 = 0;
    data_ov000_0220ad60.flags_EA.bit2 = 0;
    data_ov000_0220ae60.flags_30.bits.bit0 = 1;
    data_ov000_0220ad60.flags_EA.bit3 = 0;
    data_ov000_0220ab60.unk_5C = 0xFFFF;
    data_ov000_02200304 = 0;
    data_ov000_02209360.unk_854 = msg;
    data_ov000_02209360.unk_850 = msg;
    data_ov000_0220ad60.unk_E4 = 0;
    data_ov000_0220ad60.unk_E6 = 2;
    data_ov000_0220ad60.unk_E8 = 5;
    data_ov000_0220ad60.flags_EA.bit4 = 0;
    func_ov000_0219d988(data_ov000_0220ba4c);

    data_ov000_02217660.flags_82 &= ~0x10;
    data_ov000_02217660.unk_80 = 0;
    switch (data_ov000_0220ae60.flags_30.bits.bits13_14) {
        case 0:
        case 1:
            data_ov000_0220ae60.unk_28 = 0x18;
            data_ov000_0220ae60.unk_2A = 0x7E;
            var_r5 = 1;
            var_r4 = 0;
            break;
        case 2:
        case 3:
            data_ov000_0220ae60.unk_28 = 0x18;
            data_ov000_0220ae60.unk_2A = 0x7E;
            var_r5 = 2;
            var_r4 = 1;
            break;
    }

    if (data_ov000_0220ae60.flags_30.bits.bit12) {
        data_ov000_0220ad60.unk_F0 = var_r5;
        data_ov000_0220ad60.unk_EC = data_ov000_0220ad60.unk_F0;
    } else {
        data_ov000_0220ad60.unk_EC = var_r5;
        data_ov000_0220ad60.unk_EE = var_r4;
        data_ov000_0220ad60.unk_F0 = data_ov000_0220ad60.unk_EC;
        data_ov000_0220ad60.unk_F2 = data_ov000_0220ad60.unk_EE;
    }

    data_ov000_0220ae60.flags_30.bits.bit1 = 0;
    data_ov000_0220ae60.flags_30.bits.bit2 = 0;
    data_ov000_0220ae60.unk_12 = 1;
    data_ov000_0220ae60.flags_30.bits.bit3 = 0;
    data_ov000_0220ae60.unk_08 = 5;
    data_ov000_0220ae60.flags_30.bits.bit4 = 0;
    data_ov000_0220a360.unk_B0C = 0;
    data_ov000_0220ae60.unk_10 = 0xD;
    data_ov000_0220ae60.flags_30.bits.bit5 = 0;
    data_ov000_0220ae60.unk_04 = 0;
    data_ov000_0220ae60.unk_16 = 0;
    data_ov000_0220ae60.flags_30.bits.bit6 = 0;
    data_ov000_0220ae60.unk_18 = 0;
    data_ov000_0220ae60.unk_1A = 0;
    data_ov000_0220ae60.flags_30.bits.bit7 = 0;
    data_ov000_0220ae60.unk_1C = 0;
    data_ov000_0220ae60.unk_1E = 0;
    data_ov000_0220ae60.flags_30.bits.bit11 = 0;
    data_ov000_0220ae60.unk_06 = -1;
    data_ov000_0220ae60.flags_30.bits.bit12 = 0;
    DialogBuf_ApplyTextSpeed(&data_ov000_02209bb0);

    i = 0;
    do {
        data_ov000_0220ac3c[i].flags_00.bit0 = 0;
        data_ov000_02200360.unk_A8D6[i].unk_00 = i;
        i++;
    } while (i < 8);

    func_ov000_021ed688(data_ov000_0220abec);
    func_ov000_0219dbf8(data_ov000_0220ba4c);
    DialogBuf_ParseMessage(&data_ov000_02209bb0, msg);
}

void DialogBuf_ApplyTextSpeed(Ov000DialogBuf *buf) {
    buf->flags_12E0.bits.bit15 = 0;
    buf->unk_12C4 = 0;
    switch (data_02153660.flags_04.bits6_7) {
        case 0:
            buf->unk_12C2 = 1;
            buf->unk_12B8 = 10;
            break;
        case 1:
            buf->unk_12C2 = 1;
            buf->unk_12B8 = 5;
            break;
        case 2:
            buf->unk_12C2 = 2;
            buf->unk_12B8 = 3;
            break;
    }
}

void SubWindow_Open(const u16 *msg, u16 arg1, u32 frames, s32 arg3) {
    Ov000SubWindow *win;
    Ov000SubTimer *timer;
    u32 hours;
    u32 rem;
    u32 minutes;
    u32 seconds;

    win = SubWindow_Alloc();
    if (win == NULL) {
        return;
    }
    win->flags_A0.bit0 = 1;
    win->unk_04 = data_02184660.frameCounter;
    win->flags_A0.bit1 = 0;
    win->timer = NULL;
    win->unk_0C = msg;
    win->unk_08 = win->unk_0C;
    win->unk_94 = 0xD;
    win->unk_96 = 1;
    win->unk_98 = data_02184460.unk_E2;
    win->unk_9A = data_02184460.unk_E4;
    win->unk_9C = data_02184460.unk_E6;
    win->unk_9E = arg1;
    win->unk_8C = data_02184460.unk_CC;
    win->unk_8E = data_02184460.unk_CE;
    win->unk_90 = data_02184460.unk_CC;
    win->unk_92 = data_02184460.unk_CE;
    if (data_02183660.unk_DA4 == NULL) {
        data_02183660.unk_DA4 = win;
    } else {
        win->flags_A0.bit1 = 1;
    }
    Dialog_ExpandText(win, msg);
    func_ov000_021a0880();
    data_02184460.flags_E8.bit0 = 1;
    if (arg3 != 0) {
        return;
    }
    timer = SubTimer_Alloc();
    if (timer == NULL) {
        return;
    }
    if (frames == 0xFFFFFFFF) {
        frames = data_021531ac.unk_18;
    }
    if (frames > 0x57E04) {
        frames = 0x57E04;
    }
    hours = HW_Div(frames, 0x34BC0);
    rem = HW_DivMod(frames, 0x34BC0);
    minutes = HW_Div(rem, 0xE10);
    rem = HW_DivMod(rem, 0xE10);
    seconds = HW_Div(rem, 0x3C);
    if (hours >= 1) {
        minutes += 0x3C;
        if (minutes > 99) {
            minutes = 99;
        }
    }
    timer->flags_0C.bit0 = 1;
    timer->minutes = minutes;
    timer->seconds = seconds;
    timer->win = win;
    timer->unk_04 = 8;
    timer->unk_06 = data_02184460.unk_CE << 4;
    if (data_02184460.flags_E8.bit1) {
        timer->unk_06 += 0x10;
    }
    win->timer = timer;
}

Ov000SubWindow *SubWindow_Alloc(void) {
    u16 i = 0;
    Ov000SubWindow *win = data_0218387c;

    do {
        if (!win->flags_A0.bit0) {
            return win;
        }
        i++;
        win++;
    } while (i < 18);

    return NULL;
}

Ov000SubTimer *SubTimer_Alloc(void) {
    u16 i = 0;
    Ov000SubTimer *timer = data_02184408;

    do {
        if (!timer->flags_0C.bit0) {
            return timer;
        }
        i++;
        timer++;
    } while (i < 18);

    return NULL;
}

void DialogBuf_ParseMessage(Ov000DialogBuf *buf, const u16 *src) {
    u16 *dst;
    u16 ch;

    buf->curPtr = buf->buf;
    data_ov000_02200308 = buf->curPtr;
    Mem_Fill(buf->buf, 0x1000, 0xFFFFFFFF);
    dst = buf->buf;
    while (1) {
        if (*src == 0xFFFF) {
            break;
        }
        if (*src >= 0xFF00) {
            data_ov000_02200300 = NULL;
            dst = Dialog_ExpandTag(*src, src + 1, dst);
            if (data_ov000_02200300 != NULL) {
                src = data_ov000_02200300;
            } else {
                src += DialogCtrl_GetArgCount(*src) + 1;
            }
        } else {
            if (data_ov000_0220ad60.flags_EA.bit2 || data_ov000_0220ad60.flags_EA.bit1) {
                if (data_ov000_0220ad60.flags_EA.bit2) {
                    *dst = func_02004064(*src);
                } else {
                    *dst = func_02004048(*src);
                }
                switch (data_ov000_0220ad60.unk_E6) {
                    case 3:
                        data_ov000_0220ad60.unk_E6 = 2;
                        data_ov000_0220ad60.flags_EA.bit1 = 0;
                        data_ov000_0220ad60.flags_EA.bit2 = data_ov000_0220ad60.flags_EA.bit1;
                        break;
                    case 0:
                        if (*dst == 0) {
                            data_ov000_0220ad60.unk_E6 = 2;
                            data_ov000_0220ad60.flags_EA.bit1 = 0;
                            data_ov000_0220ad60.flags_EA.bit2 = data_ov000_0220ad60.flags_EA.bit1;
                        }
                        break;
                }
                dst++;
                src++;
            } else {
                ch = *src++;
                *dst++ = ch;
            }
        }
    }
}

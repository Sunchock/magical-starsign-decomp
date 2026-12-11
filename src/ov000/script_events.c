#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct FieldFlagsCB0 {
    u32 bit0 : 1;
    u32 bit1 : 1;
    u32 bit2 : 1;
    u32 bit3 : 1;
    u32 bit4 : 1;
    u32 bit5 : 1;
    u32 bit6 : 1;
    u32 bit7 : 1;
    u32 bit8 : 1;
    u32 bit9 : 1;
    u32 unk_10_13 : 4;
    u32 bit14 : 1;
    u32 bit15 : 1;
    u32 unk_16_19 : 4;
    u32 bit20 : 1;
    u32 bit21 : 1;
    u32 bit22 : 1;
    u32 bit23 : 1;
    u32 bit24 : 1;
    u32 bit25 : 1;
    u32 bit26 : 1;
    u32 unk_27_30 : 4;
    u32 bit31 : 1;
} FieldFlagsCB0;

typedef struct FieldFlagsCB4 {
    u32 bit0 : 1;
    u32 bit1 : 1;
    u32 unk_2_31 : 30;
} FieldFlagsCB4;

typedef struct FieldStateLocal {
    /* 0x000 */ u8 unk_000[0xCAC];
    /* 0xCAC */ u32 unk_CAC;
    /* 0xCB0 */ FieldFlagsCB0 flags_CB0;
    /* 0xCB4 */ FieldFlagsCB4 flags_CB4;
} FieldStateLocal;

typedef union FieldScriptFlags {
    u32 raw;
    struct {
        u32 mode : 4;
        u32 unk_4_7 : 4;
        u32 unk_8_11 : 4;
        u32 unk_12_15 : 4;
        u32 unk_16_19 : 4;
        u32 unk_20_23 : 4;
        u32 unk_24_25 : 2;
        u32 unk_26_31 : 6;
    } bits;
} FieldScriptFlags;

typedef struct Unk2153660State {
    /* 0x00000 */ FieldScriptFlags flags;
    /* 0x00004 */ u8 unk_00004[0x2ECB8];
    /* 0x2ECBC */ u32 unk_2ECBC[4];
    /* 0x2ECCC */ u16 unk_2ECCC[4];
} Unk2153660State;

typedef struct FieldMapIdHolder {
    u8 unk_00[0x08];
    u16 mapId;
} FieldMapIdHolder;

typedef struct FieldUnk2182260 {
    u8 unk_00[0xA6];
    u16 unk_A6;
} FieldUnk2182260;

typedef struct Unk2209B60 {
    /* 0x00 */ u8 unk_00[0x42];
    /* 0x42 */ u16 unk_42;
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u8 unk_46[0x06];
    /* 0x4C */ struct {
        u16 unk_0_4 : 5;
        u16 bit5 : 1;
        u16 bit6 : 1;
        u16 unk_7_15 : 9;
    } flags_4C;
    /* 0x4E */ u16 unk_4E;
} Unk2209B60;

typedef struct Unk2182248SubA {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u8 unk_12[0x04];
    /* 0x16 */ struct {
        u16 bit0 : 1;
        u16 unk_1_15 : 15;
    } flags_16;
    /* 0x18 */ u8 unk_18[0x18];
} Unk2182248SubA;

typedef struct Unk2182248SubB {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ struct {
        u16 bit0 : 1;
        u16 unk_1_15 : 15;
    } flags_08;
    /* 0x0A */ u8 unk_0A[0x04];
} Unk2182248SubB;

typedef struct Unk2182248 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ Unk2182248SubA subA[2];
    /* 0x78 */ u8 unk_78[0x36];
    /* 0xAE */ u16 unk_AE;
    /* 0xB0 */ u16 unk_B0;
    /* 0xB2 */ u16 unk_B2;
    /* 0xB4 */ u16 unk_B4;
    /* 0xB6 */ u16 unk_B6;
    /* 0xB8 */ u16 unk_B8;
    /* 0xBA */ u16 unk_BA;
    /* 0xBC */ u16 unk_BC;
    /* 0xBE */ u16 unk_BE;
    /* 0xC0 */ u8 unk_C0[0x04];
    /* 0xC4 */ u32 unk_C4;
    /* 0xC8 */ FieldFlagsCB0 flags_C8;
    /* 0xCC */ FieldFlagsCB4 flags_CC;
} Unk2182248;

typedef struct Unk2182248Overlay {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ Unk2182248SubB subB[2];
} Unk2182248Overlay;

typedef struct Unk218231C {
    /* 0x000 */ u8 unk_000[0x18];
    /* 0x018 */ u32 unk_18;
    /* 0x01C */ u32 unk_1C;
    /* 0x020 */ u32 unk_20;
    /* 0x024 */ u32 unk_24;
    /* 0x028 */ u32 unk_28;
    /* 0x02C */ u8 unk_02C[0xF98];
    /* 0xFC4 */ u16 unk_FC4;
    /* 0xFC6 */ u8 unk_FC6[0x0A];
    /* 0xFD0 */ u32 unk_FD0;
    /* 0xFD4 */ u16 unk_FD4;
    /* 0xFD6 */ u16 unk_FD6;
    /* 0xFD8 */ u16 unk_FD8;
    /* 0xFDA */ u16 unk_FDA;
    /* 0xFDC */ u16 unk_FDC;
    /* 0xFDE */ struct {
        u16 unk_0_2 : 3;
        u16 bit3 : 1;
        u16 bit4 : 1;
        u16 bit5 : 1;
        u16 bit6 : 1;
        u16 bit7 : 1;
        u16 bit8 : 1;
        u16 bit9 : 1;
        u16 unk_10_15 : 6;
    } flags_FDE;
} Unk218231C;

typedef struct Unk2209BB0Sub {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ struct {
        u16 bit0 : 1;
        u16 unk_1_15 : 15;
    } flags;
} Unk2209BB0Sub;

typedef struct Unk2209BB0 {
    /* 0x0000 */ u32 unk_00;
    /* 0x0004 */ u32 unk_04;
    /* 0x0008 */ u32 unk_08;
    /* 0x000C */ u8 unk_0C[0x1038];
    /* 0x1044 */ Unk2209BB0Sub sub[8];
    /* 0x1294 */ u16 unk_1294;
    /* 0x1296 */ u16 unk_1296;
    /* 0x1298 */ u16 unk_1298;
    /* 0x129A */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 bit4 : 1;
        u16 unk_5_15 : 11;
    } flags_129A;
    /* 0x129C */ u8 unk_129C[0x08];
    /* 0x12A4 */ u16 unk_12A4[8];
    /* 0x12B4 */ u16 unk_12B4;
    /* 0x12B6 */ s16 unk_12B6;
    /* 0x12B8 */ u8 unk_12B8[0x18];
    /* 0x12D0 */ u16 unk_12D0;
    /* 0x12D2 */ u16 unk_12D2;
    /* 0x12D4 */ u16 unk_12D4;
    /* 0x12D6 */ u16 unk_12D6;
    /* 0x12D8 */ u16 unk_12D8;
    /* 0x12DA */ u16 unk_12DA;
    /* 0x12DC */ u16 unk_12DC;
    /* 0x12DE */ u16 unk_12DE;
    /* 0x12E0 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 unk_3_7 : 5;
        u16 bits_8_9 : 2;
        u16 bit10 : 1;
        u16 bit11 : 1;
        u16 bit12 : 1;
        u16 unk_13_15 : 3;
    } flags_12E0;
} Unk2209BB0;

typedef struct Unk218387CSubA {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u8 unk_14[0x84];
    /* 0x98 */ u16 unk_98;
    /* 0x9A */ u16 unk_9A;
    /* 0x9C */ u16 unk_9C;
    /* 0x9E */ u16 unk_9E;
    /* 0xA0 */ struct {
        u16 bit0 : 1;
        u16 unk_1_15 : 15;
    } flags_A0;
    /* 0xA2 */ u16 unk_A2;
} Unk218387CSubA;

typedef struct Unk218387CSubB {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ struct {
        u16 bit0 : 1;
        u16 unk_1_15 : 15;
    } flags_0C;
    /* 0x0E */ u16 unk_0E;
} Unk218387CSubB;

typedef struct Unk218387C {
    /* 0x000 */ Unk218387CSubA subA[18];
    /* 0xB88 */ u32 unk_B88;
    /* 0xB8C */ Unk218387CSubB subB[18];
    /* 0xCAC */ s16 unk_CAC;
    /* 0xCAE */ s16 unk_CAE;
    /* 0xCB0 */ s16 unk_CB0;
    /* 0xCB2 */ s16 unk_CB2;
    /* 0xCB4 */ u16 unk_CB4[8];
    /* 0xCC4 */ u16 unk_CC4;
    /* 0xCC6 */ u16 unk_CC6;
    /* 0xCC8 */ u16 unk_CC8;
    /* 0xCCA */ u16 unk_CCA;
    /* 0xCCC */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 unk_2_15 : 14;
    } flags_CCC;
} Unk218387C;

typedef struct Unk220B9D4Entry {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ struct {
        u16 bit0 : 1;
        u16 val : 3;
        u16 unk_4_15 : 12;
    } flags_08;
    /* 0x0A */ u16 unk_0A;
} Unk220B9D4Entry;

typedef struct Unk220B9D4 {
    /* 0x00 */ Unk220B9D4Entry arr0[5];
    /* 0x3C */ Unk220B9D4Entry arr1[5];
} Unk220B9D4;

typedef struct Unk222FF94 {
    /* 0x00 */ u8 unk_00[0x04];
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ struct {
        u16 bit0 : 1;
        u16 unk_1_15 : 15;
    } flags_06;
} Unk222FF94;

typedef struct Unk220AE94Line {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u32 vramAddr;
    /* 0x0C */ u16 *textPtr;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
} Unk220AE94Line;

typedef struct Unk220AE94Slot {
    /* 0x00 */ u8 unk_00[0x3C];
    /* 0x3C */ struct {
        u16 bit0 : 1;
        u16 unk_1_15 : 15;
    } flags_3C;
} Unk220AE94Slot;

typedef struct Unk220AE94 {
    /* 0x000 */ Unk220AE94Line lines[80];
    /* 0x780 */ Unk220AE94Slot slots[13];
    /* 0xAA6 */ u8 unk_AA6[0x82];
    /* 0xB28 */ u16 unk_B28;
    /* 0xB2A */ u16 unk_B2A;
    /* 0xB2C */ u16 unk_B2C;
    /* 0xB2E */ u16 unk_B2E;
    /* 0xB30 */ u16 unk_B30;
    /* 0xB32 */ u16 unk_B32;
    /* 0xB34 */ u8 unk_B34[0x08];
    /* 0xB3C */ struct {
        u16 bit0 : 1;
        u16 unk_1_15 : 15;
    } flags_B3C;
} Unk220AE94;

typedef struct Unk220B960 {
    /* 0x00 */ u8 unk_00[0x5C];
    /* 0x5C */ u16 unk_5C;
    /* 0x5E */ u16 unk_5E;
    /* 0x60 */ u16 unk_60;
    /* 0x62 */ u16 unk_62;
    /* 0x64 */ u16 unk_64;
} Unk220B960;

extern Unk2153660State data_02153660;
extern FieldMapIdHolder data_0217f760;
extern Unk2182248 data_02182248;
extern Unk218231C data_0218231c;
extern Unk218387C data_0218387c;
extern Unk2209B60 data_ov000_02209b60;
extern Unk2209BB0 data_ov000_02209bb0;
extern Unk220AE94 data_ov000_0220ae94;
extern Unk220B960 data_ov000_0220b960;
extern Unk220B9D4 data_ov000_0220b9d4;
extern u8 data_ov000_0220ba4c[];
extern u8 data_ov000_02216360[];
extern Unk222FF94 data_ov000_0222ff94;
extern u8 data_ov000_0233b7c4[];
extern u8 data_ov000_0233b8f0[];
extern u8 data_ov000_02342444[];
extern u8 data_ov000_0234c444[];
extern u8 data_ov000_0236044c[];
extern u8 data_ov000_0236a44c[];

extern void *Heap_Alloc(u32 size);
extern void Heap_Free(void *ptr);
extern void Mem_Copy(const void *src, void *dst, u32 size);

extern void Field_RequestExit(s32 arg0);
extern void func_ov000_0219dd40(void *arg0, u16 arg1);
extern void func_ov000_021bc770(u32 slot);
extern u16 *DialogStr_FindNextLine(u16 *textPtr);
extern void func_ov000_021cc01c(u8 *dst);
extern void func_ov000_021cc14c(u8 *dst);
extern void func_ov000_021cddd4(void);
extern void func_ov000_021d3f7c(void);
extern void func_ov000_021d409c(void);

void Dialogue_ResetLineSlots(Unk220AE94 *arg0);
void func_ov000_021cb14c(Unk222FF94 *arg0);
void func_ov000_021cb164(Unk220B9D4 *arg0);
void func_ov000_021cb1e0(Unk218387C *arg0);
void func_ov000_021cb2e8(Unk2209BB0 *arg0);
void func_ov000_021cb440(Unk218231C *arg0, s32 clearBuf);
void func_ov000_021cb528(Unk2182248 *arg0);
void Field_ReloadMapScriptsAndState(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_ov000_021cba48(void) {
    if (((FieldStateLocal *)&data_02181660)->flags_CB0.bit0) {
        data_02181660.flags_CB0 &= ~0x00008000U;
        data_02181660.flags_CB0 &= ~0x00200000U;
    }
}

void Field_ReloadMapScriptsAndState(void) {
    u8 *scriptBuf = data_ov000_02342444;

    func_ov000_021cb2e8(&data_ov000_02209bb0);
    func_ov000_021cb164(&data_ov000_0220b9d4);
    func_ov000_021cb14c(&data_ov000_0222ff94);

    ((FieldStateLocal *)&data_02181660)->flags_CB0.bit31 = 1;
    if (((FieldStateLocal *)&data_02181660)->flags_CB0.bit0) {
        void *buf;

        data_02181660.flags_CB0 &= ~0x00000002U;
        data_02181660.flags_CB0 &= ~0x00000040U;
        data_02181660.flags_CB0 &= ~0x00000200U;
        data_02181660.flags_CB0 &= ~0x00000080U;
        data_02181660.flags_CB0 &= ~0x00000100U;
        data_02181660.flags_CB0 &= ~0x00004000U;
        data_02181660.flags_CB0 &= ~0x00008000U;
        data_02181660.flags_CB0 &= ~0x00100000U;
        data_02181660.flags_CB0 &= ~0x00200000U;
        data_02181660.flags_CB0 &= ~0x00400000U;
        data_02181660.flags_CB0 &= ~0x00800000U;
        data_02181660.flags_CB0 &= ~0x01000000U;
        data_02181660.flags_CB0 &= ~0x02000000U;
        data_02181660.flags_CB0 &= ~0x04000000U;

        data_02153660.flags.bits.mode = 1;
        data_02153660.flags.bits.unk_8_11 = 0;
        data_02153660.flags.bits.unk_12_15 = 0;
        data_02153660.flags.bits.unk_16_19 = 0;
        data_02153660.flags.bits.unk_20_23 = 0;
        data_02153660.flags.bits.unk_24_25 = 0;

        data_02181660.flags_CB4 &= ~0x00000002U;
        data_02181660.unk_CAC = 0;
        ((FieldUnk2182260 *)data_02182260)->unk_A6 = 0;

        func_ov000_021d409c();
        func_ov000_021d3f7c();

        buf = Heap_Alloc(0xA000);
        Mem_Copy(scriptBuf, buf, 0xA000);
        Script_LoadMapBytecode(data_0217f760.mapId, scriptBuf);
        func_ov000_021bc770(1);
        Mem_Copy(buf, scriptBuf, 0xA000);
        Heap_Free(buf);
    } else {
        Script_LoadMapBytecode(data_0217f760.mapId, scriptBuf);
        Dialogue_LoadMapMessages(data_0217f760.mapId, data_ov000_0236044c);
        func_ov000_021cb528(&data_02182248);
        func_ov000_021cb440(&data_0218231c, 1);

        data_02153660.flags.bits.unk_8_11 = 0;
        data_02153660.flags.bits.unk_12_15 = 0;
        data_02153660.flags.bits.unk_16_19 = 0;
        data_02153660.flags.bits.unk_20_23 = 0;
        data_02153660.flags.bits.unk_24_25 = 0;

        if (data_ov000_02209b60.flags_4C.bit5) {
            data_02153660.flags.bits.unk_8_11 = data_ov000_02209b60.unk_42;
            data_ov000_02209b60.flags_4C.bit5 = 0;
        }
        if (data_ov000_02209b60.flags_4C.bit6) {
            data_02153660.flags.bits.unk_16_19 = data_ov000_02209b60.unk_44;
            data_ov000_02209b60.flags_4C.bit6 = 0;
        }
        func_ov000_021bc770(1);
    }

    Map_LoadEventData(data_0217f760.mapId, 7, data_ov000_0233b7c4);
    Map_LoadEventData(data_0217f760.mapId, 4, data_ov000_0233b8f0);
}

void Field_ReloadMapScriptsPreserveMode(void) {
    u16 saved = data_02153660.flags.bits.unk_24_25;
    Field_ReloadMapScriptsAndState();
    data_02153660.flags.bits.unk_24_25 = saved;
}

void Field_ResetAllMapBuffers(void) {
    Map_LoadEventData(data_0217f760.mapId, 7, data_ov000_0233b7c4);
    Map_LoadEventData(data_0217f760.mapId, 4, data_ov000_0233b8f0);
    func_ov000_021cddd4();
    func_ov000_021cc14c(data_ov000_0234c444);
    Script_LoadMapBytecode(data_0217f760.mapId, data_ov000_02342444);
    func_ov000_021cc01c(data_ov000_0236a44c);
    Dialogue_LoadMapMessages(data_0217f760.mapId, data_ov000_0236044c);
    func_ov000_021cb2e8(&data_ov000_02209bb0);
    func_ov000_021cb1e0(&data_0218387c);
    func_ov000_021cb164(&data_ov000_0220b9d4);
    func_ov000_021cb14c(&data_ov000_0222ff94);
    data_02181660.flags_CB0 &= ~0x80000000U;
    func_ov000_021cb528(&data_02182248);
    func_ov000_021cb440(&data_0218231c, 1);
}

void func_ov000_021cb528(Unk2182248 *arg0) {
    arg0->flags_C8.bit0 = 0;
    arg0->flags_C8.bit1 = 0;
    arg0->flags_C8.bit2 = 0;
    arg0->flags_C8.bit3 = 0;
    arg0->flags_C8.bit4 = 0;
    arg0->flags_C8.bit5 = 0;
    arg0->flags_C8.bit6 = 0;
    arg0->flags_C8.bit9 = 0;
    arg0->flags_C8.bit7 = 0;
    arg0->flags_C8.bit8 = 0;
    arg0->flags_C8.bit14 = 0;
    arg0->flags_C8.bit15 = 0;
    arg0->flags_C8.bit20 = 0;
    arg0->flags_C8.bit21 = 0;
    arg0->flags_CC.bit0 = 0;
    arg0->flags_CC.bit1 = 0;
    arg0->unk_C4 = 0;
    arg0->unk_BE = 0;
    arg0->unk_AE = 0;
    arg0->unk_B2 = 0;
    arg0->unk_B4 = 0;
    arg0->unk_B6 = 0;
    arg0->unk_B8 = 0;
    arg0->unk_BA = 0;
    arg0->subA[0].flags_16.bit0 = 0;
    arg0->subA[0].unk_08 = 0;
    arg0->subA[0].unk_0C = 0;
    arg0->subA[0].unk_0E = 0;
    arg0->subA[0].unk_10 = 0;
    arg0->subA[1].flags_16.bit0 = 0;
    arg0->subA[1].unk_08 = 0;
    arg0->subA[1].unk_0C = 0;
    arg0->subA[1].unk_0E = 0;
    arg0->subA[1].unk_10 = 0;
    ((Unk2182248Overlay *)arg0)->subB[0].flags_08.bit0 = 0;
    ((Unk2182248Overlay *)arg0)->subB[0].unk_00 = 0;
    ((Unk2182248Overlay *)arg0)->subB[0].unk_02 = 0;
    ((Unk2182248Overlay *)arg0)->subB[0].unk_04 = 0;
    ((Unk2182248Overlay *)arg0)->subB[0].unk_06 = 0;
    ((Unk2182248Overlay *)arg0)->subB[1].flags_08.bit0 = 0;
    ((Unk2182248Overlay *)arg0)->subB[1].unk_00 = 0;
    ((Unk2182248Overlay *)arg0)->subB[1].unk_02 = 0;
    ((Unk2182248Overlay *)arg0)->subB[1].unk_04 = 0;
    ((Unk2182248Overlay *)arg0)->subB[1].unk_06 = 0;
}

void func_ov000_021cb440(Unk218231C *arg0, s32 clearBuf) {
    u16 i;

    arg0->unk_1C = 0;
    arg0->unk_18 = 0;
    arg0->unk_20 = 0;
    arg0->unk_FD0 = 0;
    arg0->unk_FD4 = 0;
    arg0->unk_FD6 = 0;
    arg0->unk_FDA = 0;
    arg0->unk_FDC = 0;
    arg0->flags_FDE.bit3 = 0;
    arg0->flags_FDE.bit4 = 0;
    arg0->flags_FDE.bit5 = 0;
    arg0->flags_FDE.bit6 = 0;
    arg0->flags_FDE.bit7 = 0;
    arg0->flags_FDE.bit8 = 0;
    arg0->flags_FDE.bit9 = 0;
    arg0->unk_24 = 0;
    arg0->unk_28 = 0;
    arg0->unk_FC4 = 0;

    if (clearBuf != 0) {
        Mem_Zero(&arg0->unk_24, 4000);
    }

    i = 0;
    do {
        data_02153660.unk_2ECBC[i] = 0;
        data_02153660.unk_2ECCC[i] = 0;
    } while (++i < 4);
}

void func_ov000_021cb2e8(Unk2209BB0 *arg0) {
    u16 i;

    arg0->unk_00 = 0;
    arg0->unk_04 = 0;
    arg0->unk_08 = 0;
    arg0->flags_12E0.bit0 = 0;
    arg0->flags_12E0.bit2 = 0;
    arg0->flags_12E0.bit1 = 0;
    arg0->flags_12E0.bit11 = 0;
    arg0->flags_12E0.bit12 = 0;
    arg0->unk_12B6 = -1;
    arg0->flags_12E0.bits_8_9 = 0;
    arg0->flags_12E0.bit10 = 0;
    arg0->unk_12D0 = 0;
    arg0->unk_12D2 = 2;
    arg0->unk_12D4 = 0;
    arg0->unk_12D6 = 0;
    arg0->unk_12D8 = 0x48;
    arg0->unk_12DA = 0x7E;
    arg0->unk_12DC = 0;
    arg0->unk_12DE = 0x10;

    i = 0;
    do {
        arg0->sub[i].flags.bit0 = 0;
    } while (++i < 8);

    i = 0;
    do {
        arg0->unk_12A4[i] = 0;
    } while (++i < 8);

    arg0->unk_1294 = 0;
    arg0->unk_1296 = 2;
    arg0->unk_1298 = 5;
    arg0->flags_129A.bit0 = 0;
    arg0->flags_129A.bit1 = 0;
    arg0->flags_129A.bit2 = 0;
    arg0->flags_129A.bit3 = 0;
    arg0->flags_129A.bit4 = 0;
}

void func_ov000_021cb1e0(Unk218387C *arg0) {
    Unk218387CSubA *pA;
    Unk218387CSubB *pB;
    u16 i;

    arg0->unk_B88 = 0;
    arg0->flags_CCC.bit0 = 0;
    arg0->flags_CCC.bit1 = 0;
    arg0->unk_CC4 = 0;
    arg0->unk_CC6 = 0;
    arg0->unk_CC8 = 0;
    arg0->unk_CCA = 0;
    arg0->unk_CAC = 5;
    arg0->unk_CAE = 6;
    arg0->unk_CB0 = arg0->unk_CAC;
    arg0->unk_CB2 = arg0->unk_CAE;

    i = 0;
    do {
        arg0->unk_CB4[i] = 0;
    } while (++i < 8);

    pA = arg0->subA;
    i = 0;
    do {
        pA->unk_08 = 0;
        pA->unk_0C = 0;
        pA->unk_10 = 0;
        pA->flags_A0.bit0 = 0;
        pA->unk_98 = 0;
        pA->unk_9A = 0;
        pA->unk_9C = 0;
        pA++;
    } while (++i < 18);

    pB = arg0->subB;
    i = 0;
    do {
        pB->flags_0C.bit0 = 0;
        pB->unk_08 = 0;
        pB->unk_0A = 0;
        pB++;
    } while (++i < 18);
}

void func_ov000_021cb164(Unk220B9D4 *arg0) {
    s32 i = 0;
    do {
        arg0->arr0[i].flags_08.bit0 = 0;
        arg0->arr0[i].flags_08.val = (u16)i;
        arg0->arr1[i].flags_08.bit0 = 0;
        arg0->arr1[i].flags_08.val = (u16)i;
        i = (u16)(i + 1);
    } while (i < 5);
}

void func_ov000_021cb14c(Unk222FF94 *arg0) {
    arg0->flags_06.bit0 = 0;
    arg0->unk_04 = 0;
}

void Dialogue_LayoutLines(u16 *textPtr) {
    u32 vramAddr;
    u16 i;
    u16 v6;
    Unk220AE94Line *line;

    *(u16 *)(*(u8 **)(data_ov000_02216360 + 0x4DC) + 4) = 0;
    func_ov000_0219dd40(data_ov000_0220ba4c, 0);
    Dialogue_ResetLineSlots(&data_ov000_0220ae94);

    data_ov000_0220b960.unk_62 = 6;
    v6 = 0x18;
    i = 0;
    vramAddr = 0x06000800;
    line = data_ov000_0220ae94.lines;
    do {
        line->unk_00 = 2;
        line->unk_02 = data_ov000_0220b960.unk_62 * (i * 0x10);
        line->unk_04 = v6;
        line->unk_06 = data_ov000_0220b960.unk_62 * 0xD0;
        line->vramAddr = vramAddr;
        line->textPtr = textPtr;
        data_ov000_0220b960.unk_5C++;
        textPtr = DialogStr_FindNextLine(textPtr);
        if (textPtr == NULL) {
            break;
        }
        v6 = (u16)(v6 + 2) & 0x1F;
        vramAddr += 0x800;
        if (vramAddr >= 0x06008000) {
            vramAddr = 0x06000800;
        }
        line++;
    } while (++i < 80);

    data_ov000_0220b960.unk_64 = v6;
    data_ov000_0220b960.unk_60 = data_ov000_0220b960.unk_62 * (data_ov000_0220b960.unk_5C * 0x10 + 0xC0);
}

void Dialogue_ResetLineSlots(Unk220AE94 *arg0) {
    Unk220AE94Line *line;
    Unk220AE94Slot *slot;
    u16 i;

    arg0->unk_B28 = 0;
    arg0->unk_B2A = 0;
    arg0->unk_B2C = 0;
    arg0->unk_B2E = 0;
    arg0->unk_B30 = 0;
    arg0->unk_B32 = 0;
    arg0->flags_B3C.bit0 = 0;

    i = 0;
    line = arg0->lines;
    do {
        line->unk_00 = 1;
        line->unk_04 = 0xC0;
        line->textPtr = NULL;
        line->unk_10 = 0;
        line->unk_14 = 0;
        line->vramAddr = 0;
        line++;
    } while (++i < 80);

    i = 0;
    slot = arg0->slots;
    do {
        Mem_Fill(slot, 0x3C, 0xFFFFFFFF);
        slot->flags_3C.bit0 = 0;
        slot++;
    } while (++i < 13);
}

void Script_StartEvent(s32 eventId) {
    const u8 *code;
    u16 pc;

    Script_GetEventBytecode(eventId, &code, &pc);
    if (code != NULL) {
        ScriptVM_InitContext(code, pc);
        ScriptVM_Update();
    }
    Field_RequestExit(0);
}

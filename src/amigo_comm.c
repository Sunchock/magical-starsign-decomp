#include "types.h"

typedef struct AmigoGlobalState {
    u8 pad_00[0x78];
    u32 unk_78;
    u8 pad_7C[6];
    u16 unk_82;
} AmigoGlobalState;

typedef struct AmigoCommCtrl {
    u8 pad_00[0x18];
    u32 unk_18;
    u8 pad_1C[0x0A];
    union {
        u16 raw;
        struct {
            u16 bit0 : 1;
            u16 rest : 15;
        } bits;
    } flags_26;
} AmigoCommCtrl;

typedef struct AmigoBuffer {
    u8 pad_00[0xFE0];
    u8 field_fe0;
    u8 field_fe1;
} AmigoBuffer;

typedef struct AmigoFlagsStruct {
    u8 pad_00[0x218];
    union {
        u32 raw;
        struct {
            u32 unk_0 : 11;
            u32 bit11 : 1;
            u32 bit12 : 1;
            u32 unk_13 : 19;
        } bits;
    } flags;
} AmigoFlagsStruct;

typedef struct AmigoStageInfo {
    u16 unk_00;
    u16 unk_02;
    u8 pad_04[6];
    u16 unk_0A;
} AmigoStageInfo;

typedef struct AmigoTableEntry {
    s16 id;
    u16 unk_02;
    u16 unk_04;
    u8 pad_06[8];
} AmigoTableEntry;

typedef struct AmigoMsgPacket {
    u8 type;
    u8 pad_01[0x0F];
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
} AmigoMsgPacket;

typedef struct AmigoTargetObj {
    u8 pad_00[0x1E];
    u16 unk_1E;
} AmigoTargetObj;

typedef struct AmigoEventPkt {
    u8 unk_00;
    u8 subType;
    u8 pad_02[0x0C];
    u16 unk_0E;
    u16 unk_10;
    u8 unk_12;
    u8 unk_13;
    union {
        u16 raw;
        struct {
            u16 low3 : 3;
            u16 rest : 13;
        } bits;
    } unk_14;
} AmigoEventPkt;

typedef struct AmigoEventPkt2 {
    u8 unk_00;
    u8 subType;
    u8 pad_02[0x0E];
    u16 unk_10;
    u8 unk_12;
    u8 unk_13;
    u8 unk_14;
    union {
        u8 raw;
        struct {
            u8 bit0 : 1;
            u8 bits1_3 : 3;
            u8 rest : 4;
        } bits;
    } unk_15;
} AmigoEventPkt2;

extern AmigoCommCtrl data_021531ac;
extern AmigoGlobalState g_AmigoState;
extern AmigoFlagsStruct g_FieldActiveObjState;
extern AmigoStageInfo data_02183860;
extern AmigoBuffer g_GameFrameState;
extern u8 data_021855a0[];
extern u8 data_021855dc[];
extern u8 data_02185618[];
extern u8 data_0218562c[];
extern AmigoTableEntry *data_020604fc[];

extern AmigoMsgPacket *func_02006560(s32 arg);

void func_0200715c(const AmigoEventPkt2 *pkt, u8 val);
void func_020070c0(const AmigoEventPkt2 *pkt, u8 val);
void func_02007078(s32 id);
AmigoTableEntry *func_02007028(s32 id);
void func_02006f30(s32 idx, u8 val);
void func_02006f20(s32 idx, u8 val);
void func_02006f10(s32 idx, u8 val);
void func_02006f00(s32 idx, u8 val);
void func_02006ef0(u8 val);
void func_02006ee0(u8 val);
u8 func_02006ed0(s32 idx);

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_02007310(AmigoTargetObj *dst, const AmigoEventPkt *pkt) {
    dst->unk_1E = pkt->unk_0E;
}

void func_020072d8(AmigoTargetObj *dst, const AmigoEventPkt *pkt) {
    dst->unk_1E = pkt->unk_0E;
    g_FieldActiveObjState.flags.bits.bit11 = 1;
    g_AmigoState.unk_82 = pkt->unk_14.bits.low3;
}

void func_020072b8(AmigoTargetObj *dst, const AmigoEventPkt *pkt) {
    dst->unk_1E = pkt->unk_0E;
    g_FieldActiveObjState.flags.bits.bit12 = 1;
}

void func_0200722c(AmigoTargetObj *dst, const AmigoEventPkt2 *pkt, u8 val) {
    dst->unk_1E = pkt->unk_10;
    switch (pkt->subType) {
    case 0:
        func_0200715c(pkt, val);
        break;
    case 1:
        func_020070c0(pkt, val);
        break;
    case 2:
    case 3:
        break;
    }
    if (pkt->unk_15.bits.bit0) {
        g_FieldActiveObjState.flags.bits.bit11 = 1;
        g_AmigoState.unk_82 = pkt->unk_15.bits.bits1_3;
    }
}

void func_0200715c(const AmigoEventPkt2 *pkt, u8 val) {
    switch (pkt->unk_13) {
    case 0:
        func_02006f30(pkt->unk_12, 1);
        func_02006f20(pkt->unk_12, val);
        break;
    case 2:
        if (func_02006ed0(pkt->unk_12) != 2) {
            func_02006f30(pkt->unk_12, 2);
            data_02183860.unk_0A++;
        }
        break;
    case 3:
        func_02006f30(pkt->unk_12, 0);
        func_02006f20(pkt->unk_12, 0x1A);
        break;
    case 4:
        func_02006f30(pkt->unk_12, 0);
        func_02006f20(pkt->unk_12, 0x1A);
        break;
    }
}

void func_020070c0(const AmigoEventPkt2 *pkt, u8 val) {
    switch (pkt->unk_13) {
    case 0:
        func_02007078(pkt->unk_12);
        break;
    case 1:
        func_02006f10(pkt->unk_12, 1);
        func_02006f00(pkt->unk_12, val);
        break;
    case 2:
        func_02006ef0(1);
        func_02006ee0(val);
        if (g_AmigoState.unk_78 == 0) {
            g_AmigoState.unk_78 = data_021531ac.unk_18;
        }
        break;
    }
}

void func_02007078(s32 id) {
    AmigoTableEntry *entry = func_02007028(id);
    if (entry == NULL) {
        return;
    }
    if (entry->unk_04 == 1) {
        func_02006ef0(0);
    } else {
        func_02006f10((u16)entry->id, 0);
    }
}

AmigoTableEntry *func_02007028(s32 id) {
    AmigoTableEntry *entry = data_020604fc[data_02183860.unk_02 * 4 + data_02183860.unk_00];

    while (entry->id != -1) {
        if (entry->id == id) {
            return entry;
        }
        entry++;
    }
    return NULL;
}

void func_02006f60(void) {
    AmigoMsgPacket *pkt = func_02006560(0);

    switch (pkt->type) {
    case 0:
        data_021531ac.unk_18 = pkt->unk_10;
        break;
    case 0x14:
        data_021531ac.unk_18 = pkt->unk_10;
        break;
    case 0x15: {
        u32 val = pkt->unk_10;
        data_021531ac.unk_18 = val;
        if (g_AmigoState.unk_78 == 0) {
            g_AmigoState.unk_78 = val;
        }
        break;
    }
    case 0x16:
        data_021531ac.unk_18 = pkt->unk_10;
        break;
    case 0x17:
        data_021531ac.unk_18 = pkt->unk_18;
        break;
    }
}

void func_02006f40(u32 val) {
    g_FieldActiveObjState.flags.bits.bit12 = val;
}

void func_02006f30(s32 idx, u8 val) {
    data_021855a0[idx] = val;
}

void func_02006f20(s32 idx, u8 val) {
    data_021855dc[idx] = val;
}

void func_02006f10(s32 idx, u8 val) {
    data_02185618[idx] = val;
}

void func_02006f00(s32 idx, u8 val) {
    data_0218562c[idx] = val;
}

void func_02006ef0(u8 val) {
    g_GameFrameState.field_fe0 = val;
}

void func_02006ee0(u8 val) {
    g_GameFrameState.field_fe1 = val;
}

u8 func_02006ed0(s32 idx) {
    return data_021855a0[idx];
}

u8 func_02006ec0(s32 idx) {
    return data_021855dc[idx];
}

u8 func_02006eb0(s32 idx) {
    return data_02185618[idx];
}

u8 func_02006ea0(s32 idx) {
    return data_0218562c[idx];
}

u8 func_02006e90(void) {
    return g_GameFrameState.field_fe0;
}

u8 func_02006e80(void) {
    return g_GameFrameState.field_fe1;
}

void func_02006e68(void) {
    data_021531ac.flags_26.bits.bit0 = 0;
}

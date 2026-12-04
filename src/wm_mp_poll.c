#include "game_state.h"
#include "types.h"
#include "wireless.h"

typedef struct WmPlayerPos {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u16 unk_08;
    u16 unk_0A;
    s16 unk_0C;
} WmPlayerPos;

typedef struct WmCommWork {
    u32 state;
    u32 timer;
    u32 status;
    u32 counter;
    u32 unk_10;
    u32 frameCounter;
    u32 unk_18;
    s32 countdown;
    u32 ggid;
    u16 tgid;
    union {
        u16 raw;
        struct {
            u16 active : 1;
            u16 bit1 : 1;
            u16 rest : 14;
        } bits;
    } flags;
} WmCommWork;

typedef struct WmSendHeader {
    u8 unk_00;
    u8 type;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u16 unk_0A;
    u16 unk_0C;
    s16 unk_0E;
    u32 unk_10;
    union {
        u16 raw;
        struct {
            u16 subType : 3;
            u16 rest : 13;
        } bits;
    } flags;
} WmSendHeader;

extern WmPlayerPos data_02153184;
extern u32 data_02153194[];
extern WmCommWork data_021531ac;
extern u8 data_021531e0[];
extern u8 data_02153260[];

extern u32 *func_02006588(void);
extern void *func_02006594(u32 idx);
extern BOOL func_020065a4(void);
extern void func_02006b78(u32 state);
extern void func_02006f40(s32 arg);
extern void func_02006f60(void);
extern BOOL func_02007710(void *buf);
extern void *func_020077b4(u32 aid);
extern u16 func_02007c8c(void);
extern s32 func_02007f98(void);
extern void func_02007fd8(void *buf, u16 size);
extern u32 func_020220c4(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Wm_PollParentStart(void) {
    s32 state;
    u16 chan;

    if (!data_021531ac.flags.bits.active) {
        return;
    }
    state = func_02007f98();
    if (state != 7) {
        if (state == 9) {
            func_02006b78(7);
        }
        return;
    }

    chan = func_02007c8c();
    func_02007fd8(data_021531e0, 0x70);
    data_021531ac.tgid++;
    Wh_ParentConnect(4, data_021531ac.tgid, chan);
}

s32 Wm_StepMpTransfer(void) {
    u16 i;

    if (StoryFlag_Get(0x69) && StoryFlag_Get(0x73)) {
        return 2;
    }
    if (!data_021531ac.flags.bits.active) {
        return 0;
    }

    data_021531ac.frameCounter++;
    if (data_021531ac.countdown != -1) {
        if (data_021531ac.countdown > 0) {
            data_021531ac.countdown--;
        }
        if (data_021531ac.countdown == 0) {
            func_02006f40(1);
            StoryFlag_Set(0x71, 1);
            return 2;
        }
    }

    if (func_02007f98() != 5) {
        data_021531ac.counter++;
        if (data_021531ac.counter > 0xEF) {
            func_02006b78(7);
        }
        for (i = 0; i < 6; i++) {
            data_02153194[i] = 0;
        }
        data_021531ac.flags.bits.bit1 = 0;
        if (data_021531ac.state == 7) {
            StoryFlag_Set(0x72, 1);
            return 2;
        }
        return 1;
    }

    if (!func_02007710(data_02153260)) {
        data_021531ac.counter++;
        if (data_021531ac.counter > 0xEF) {
            func_02006b78(7);
        }
        for (i = 0; i < 6; i++) {
            data_02153194[i] = 0;
        }
        data_021531ac.flags.bits.bit1 = 1;
        if (data_021531ac.state == 7) {
            StoryFlag_Set(0x72, 1);
            return 2;
        }
        return 1;
    }

    if (func_020065a4()) {
        for (i = 0; i < 6; i++) {
            void *src = func_020077b4(i);
            u32 *slot = (u32 *)func_02006594(i);
            if (src == NULL) {
                *slot &= ~0x18;
                data_02153194[i] = 0;
            } else {
                Mem_Copy(src, slot, 0x20);
                data_02153194[i] = 1;
            }
        }
        data_021531ac.counter = 0;
        data_021531ac.flags.bits.bit1 = 0;
        if (data_021531ac.state == 7) {
            StoryFlag_Set(0x72, 1);
            return 2;
        }
        return 1;
    }

    data_021531ac.counter++;
    if (data_021531ac.counter > 0xEF) {
        func_02006b78(7);
    }
    for (i = 0; i < 6; i++) {
        data_02153194[i] = 0;
    }
    data_021531ac.flags.bits.bit1 = 0;
    if (data_021531ac.state == 7) {
        StoryFlag_Set(0x72, 1);
        return 2;
    }
    return 1;
}

u16 Wm_PollAmigoState(void) {
    u16 res;

    if (StoryFlag_Get(0x69) && StoryFlag_Get(0x73)) {
        return 2;
    }
    if (!data_021531ac.flags.bits.active) {
        return 0;
    }
    if (!data_021531ac.flags.bits.bit1) {
        func_02006f60();
    }
    res = (u16)Amigo_PollCommState();
    if (res == 2) {
        StoryFlag_Set(0x71, 1);
    }
    return res;
}

void Wm_BuildSendPacket(void *dst, u8 type, u16 subType);

void Wm_QueueSendPacket(u8 type, u16 subType) {
    u32 *buf;

    if (!data_021531ac.flags.bits.active) {
        return;
    }
    if (data_021531ac.flags.bits.bit1) {
        return;
    }
    buf = func_02006588();
    *buf &= ~7;
    *buf = (*buf & ~0x18) | ((func_020220c4() & 3) << 3);
    Wm_BuildSendPacket(buf + 1, type, subType);
}

void Wm_BuildSendPacket(void *dst, u8 type, u16 subType) {
    WmSendHeader hdr;

    Mem_Zero(&hdr, 0x18);
    hdr.unk_0A = data_02153184.unk_08;
    hdr.unk_10 = data_021531ac.frameCounter;
    hdr.unk_0C = data_02153184.unk_0A;
    hdr.unk_0E = data_02153184.unk_0C;
    hdr.x0 = data_02153184.x0;
    hdr.y0 = data_02153184.y0;
    hdr.x1 = data_02153184.x1;
    hdr.y1 = data_02153184.y1;
    hdr.unk_00 = 0;
    hdr.flags.bits.subType = subType;
    hdr.type = type;
    Mem_Copy(&hdr, dst, 0x18);
}

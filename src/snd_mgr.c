#include "types.h"

extern void *data_020b30b8;
extern s16 data_020b30bc[];
extern u16 data_020b30c8[];
extern s16 data_020b30d4[];
extern u32 data_020b30e0[];

extern void func_0200fa68(void);
extern void func_020103bc(void *handle, u32 trackBitMask, s32 pan);
extern void func_0201041c(void *handle, s32 volume, s32 frames);
extern void func_02010474(void *handle, s32 volume);
extern void func_02010578(void *handle, BOOL flag);
extern void func_020105cc(void *handle, s32 fadeFrame);
extern s32 func_020114f8(void *heap);
extern void func_02011504(void *heap, s32 level);
extern void func_020115f0(void *heap);
extern BOOL func_02012280(s32 seqNo, u32 loadFlag, void *heap);
extern BOOL func_02012534(void *handle, s32 arcNo, s32 index);
extern BOOL func_020125cc(void *handle, s32 seqNo);

void func_020062c8(s32 ch, s16 seqNo);
void func_02006184(s32 ch, s16 seqNo);
void func_02006004(s32 ch);

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_020063c4(void) {
    func_0200fa68();
}

void func_020063b0(s16 seqNo) {
    func_020062c8(0, seqNo);
}

void func_0200639c(s16 seqNo) {
    func_020062c8(1, seqNo);
}

void func_020062c8(s32 ch, s16 seqNo) {
    u32 *handle;
    s32 level;

    if (seqNo == 0) {
        func_02006004(ch);
        return;
    }
    data_020b30bc[ch] = data_020b30d4[ch];
    data_020b30d4[ch] = seqNo;
    data_020b30c8[ch] = 0x7F;
    handle = &data_020b30e0[ch];
    func_020105cc(handle, 0);
    level = func_020114f8(data_020b30b8);
    if (level > 1) {
        func_02011504(data_020b30b8, level - 1);
    }
    func_02012280(seqNo, 3, data_020b30b8);
    func_020115f0(data_020b30b8);
    func_02012280(seqNo, 4, data_020b30b8);
    func_020125cc(handle, seqNo);
}

void func_020062b4(s16 seqNo) {
    func_02006184(0, seqNo);
}

void func_02006184(s32 ch, s16 seqNo) {
    u32 *handle;

    if (seqNo == 0) {
        func_02006004(ch);
        return;
    }
    data_020b30bc[ch] = data_020b30d4[ch];
    data_020b30d4[ch] = seqNo;
    data_020b30c8[ch] = 0x7F;
    if (data_020b30bc[ch] == data_020b30d4[ch]) {
        func_02012280(seqNo, 3, data_020b30b8);
        func_02012280(seqNo, 4, data_020b30b8);
        handle = &data_020b30e0[ch];
        func_02010578(handle, FALSE);
    } else {
        s32 level;
        handle = &data_020b30e0[ch];
        func_020105cc(handle, 0);
        level = func_020114f8(data_020b30b8);
        if (level > 1) {
            func_02011504(data_020b30b8, level - 1);
        }
        func_02012280(seqNo, 3, data_020b30b8);
        func_020115f0(data_020b30b8);
        func_02012280(seqNo, 4, data_020b30b8);
        func_020125cc(handle, seqNo);
    }
    func_02010474(handle, data_020b30c8[ch]);
}

void func_020060fc(s32 ch, s16 seId) {
    u32 *handle;

    switch (ch) {
    case 2:
    case 3:
    case 4:
        data_020b30bc[ch] = data_020b30d4[ch];
        data_020b30d4[ch] = seId;
        data_020b30c8[ch] = 0x7F;
        handle = &data_020b30e0[ch];
        func_020105cc(handle, 0);
        func_02012534(handle, 1, seId);
        break;
    }
}

void func_020060b0(s32 ch, s32 frames) {
    u32 *handle = &data_020b30e0[ch];
    func_02010474(handle, 0);
    func_0201041c(handle, 0x7F, frames);
    data_020b30c8[ch] = 0x7F;
}

void func_02006078(s32 ch, s32 frames) {
    func_0201041c(&data_020b30e0[ch], 0, frames);
    data_020b30c8[ch] = 0x7F;
}

void func_02006004(s32 ch) {
    switch (ch) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        func_020105cc(&data_020b30e0[ch], 0);
        data_020b30bc[ch] = data_020b30d4[ch];
        data_020b30d4[ch] = 0;
        data_020b30c8[ch] = 0x7F;
        break;
    }
}

void func_02005fac(s32 ch, u16 volume) {
    switch (ch) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        func_02010474(&data_020b30e0[ch], volume);
        data_020b30c8[ch] = volume;
        break;
    }
}

u16 func_02005f98(s32 ch) {
    return data_020b30c8[ch];
}

void func_02005f5c(s32 ch, s32 pan) {
    if (pan > 127) {
        pan = 127;
    } else if (pan < -128) {
        pan = -128;
    }
    func_020103bc(&data_020b30e0[ch], 0xFFFF, pan);
}

s16 func_02005f48(s32 ch) {
    return data_020b30d4[ch];
}

void *func_02005f38(void) {
    return data_020b30b8;
}

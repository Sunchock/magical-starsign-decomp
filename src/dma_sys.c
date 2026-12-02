#include "game_state.h"

#define REG_DISPCNT_MAIN (*(vu32 *)0x04000000)
#define REG_DISPCNT_SUB  (*(vu32 *)0x04001000)
#define HW_PLTT_MAIN     ((void *)0x05000000)
#define HW_PLTT_SUB      ((void *)0x05000400)
#define HW_OAM_MAIN      ((void *)0x07000000)
#define HW_OAM_SUB       ((void *)0x07000400)
#define HW_BUTTON_XY_BUF (*(vu16 *)0x027FFFA8)

typedef struct InputState {
    u16 unk_00;
    u16 held;
    u16 unk_04;
    u16 mode;
} InputState;

#ifdef __cplusplus
extern "C" {
#endif
extern u32 data_020728d8;

extern void func_02006c00(void);
extern void func_0200fa04(void);
extern void func_020178b8(const void *startAddr, u32 nBytes);
extern void func_02018b64(void);
extern void func_02018b8c(u32 param);
extern void OS_Terminate(void);
extern void func_0201920c(u32 dmaNo, const void *src, void *dest, u32 size);
extern void func_02019284(u32 dmaNo, void *dest, u32 data, u32 size);
extern void func_02019314(u32 dmaNo, const void *src, void *dest, u32 size);
extern void func_02019390(u32 dmaNo, void *dest, u32 data, u32 size);
extern void func_0201ec60(s32 arg);
extern void func_0201ed70(s32 trigger, s32 logic, s32 keyPattern);
#ifdef __cplusplus
}
#endif

void func_020029c8(void);
void func_02002a34(void);

void func_02002ab4(void) {
    if (((s32)(HW_BUTTON_XY_BUF & 0x8000) >> 15) != 0) {
        func_0201ed70(0xC, 0, 0);
    }
}

void func_02002a44(InputState *input) {
    if (StoryFlag_Get(0x69) != 0) {
        return;
    }

    if (input->mode == 3 && ((u32 *)&g_CurrentSceneId)[1] != 0) {
        if (input->held != 0) {
            return;
        }
        ((u32 *)&g_CurrentSceneId)[1] = 0;
    }

    if (input->held == 0x030C) {
        func_02006c00();
        func_020029c8();
        func_0201ec60(0);
        func_02002a34();
    }
}

void func_02002a34(void) {
    func_02018b8c(0);
}

void func_02002a1c(void) {
    func_0200fa04();
    OS_Terminate();
}

void func_020029fc(void) {
    REG_DISPCNT_MAIN &= ~0x1F00;
    *(vu16 *)HW_PLTT_MAIN = 0;
}

void func_020029d4(void) {
    REG_DISPCNT_SUB &= ~0x1F00;
    *(vu16 *)HW_PLTT_SUB = 0;
}

void func_020029c8(void) {
    func_02018b64();
}

void func_02002994(u8 *buf) {
    func_020178b8(buf + 0x4000, 0x400);
    func_02019314(data_020728d8, buf + 0x4000, HW_OAM_MAIN, 0x400);
}

void func_0200295c(u8 *buf) {
    func_020178b8(buf + 0x4000, 0x400);
    func_02019314(data_020728d8, buf + 0x4000, HW_OAM_SUB, 0x400);
}

void func_02002928(u8 *buf) {
    func_020178b8(buf + 0x4700, 0x400);
    func_02019314(data_020728d8, buf + 0x4700, HW_PLTT_MAIN, 0x400);
}

void func_020028f0(u8 *buf) {
    func_020178b8(buf + 0x4700, 0x400);
    func_02019314(data_020728d8, buf + 0x4700, HW_PLTT_SUB, 0x400);
}

void func_020028d4(void *dst, u32 size) {
    func_02019284(3, dst, 0, size);
}

void func_020028ac(const void *src, void *dst, u32 size) {
    func_0201920c(3, src, dst, size);
}

void func_02002890(void *dst, u32 size) {
    func_02019390(3, dst, 0, size);
}

void func_02002868(const void *src, void *dst, u32 size) {
    func_02019314(3, src, dst, size);
}

void func_02002850(void *dst, u32 size, u32 value) {
    func_02019390(3, dst, value, size);
}

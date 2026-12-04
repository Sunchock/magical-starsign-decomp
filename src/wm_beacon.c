#include "game_state.h"
#include "types.h"
#include "wireless.h"

#define REG_KEYINPUT     (*(vu16 *)0x04000130)
#define HW_BUTTON_XY_BUF (*(vu16 *)0x027FFFA8)
#define PAD_KEY_MASK     0x2FFF
#define PAD_BOOT_RESET   0x030C

typedef struct WmCommBeaconCtrl {
    u8 pad_00[0x20];
    u32 ggid;
    u16 tgid;
    union {
        u16 raw;
        struct {
            u16 active : 1;
            u16 rest : 15;
        } bits;
    } flags;
} WmCommBeaconCtrl;

extern WmCommBeaconCtrl data_021531ac;
extern u8 data_021531e0[];

extern void func_02002a34(void);
extern void func_02006b98(void);
extern BOOL func_02007550(void);
extern s32 func_02007f98(void);
extern void func_02018b64(void);
extern void func_0201ec60(s32 arg);
extern void func_02022af0(void *cb);
extern void func_02023f24(void (*cb)(void), void *data, u32 size, u32 ggid, u16 tgid, u32 attr);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Wm_Shutdown(void) {
    u32 i;

    if (!data_021531ac.flags.bits.active) {
        return;
    }
    data_021531ac.flags.bits.active = 0;
    Wh_Finalize();
    StoryFlag_Set(0x73, 1);

    for (i = 0; i < 600; i++) {
        if (func_02007f98() == 1) {
            u32 j;
            for (j = 0; j < 600; j++) {
                if (func_02007550()) {
                    return;
                }
                func_02018b64();
                if ((((REG_KEYINPUT | HW_BUTTON_XY_BUF) ^ PAD_KEY_MASK) & PAD_KEY_MASK) == PAD_BOOT_RESET) {
                    func_0201ec60(0);
                    func_02002a34();
                }
            }
            func_02022af0(NULL);
            return;
        }
        func_02018b64();
        if ((((REG_KEYINPUT | HW_BUTTON_XY_BUF) ^ PAD_KEY_MASK) & PAD_KEY_MASK) == PAD_BOOT_RESET) {
            func_0201ec60(0);
            func_02002a34();
        }
    }
    func_02022af0(NULL);
}

void Wm_SetUserGameInfo(const void *src, s32 updateBeacon, s32 attr) {
    Mem_Copy(src, data_021531e0, 0x70);
    if (updateBeacon != 0) {
        func_02023f24(func_02006b98, data_021531e0, 0x70, data_021531ac.ggid, data_021531ac.tgid, (u8)attr);
    }
}

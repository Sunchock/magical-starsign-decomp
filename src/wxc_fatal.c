#include "types.h"
#include "wireless.h"

extern void func_0200b17c(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Wxc_HandleWmError(void *work, u32 apiid, s32 err) {
    if (err == 0) {
        return;
    }

    switch (apiid) {
    case 0:
    case 2:
    case 9:
    case 10:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
        func_0200b17c();
        break;
    case 0x0C:
        if (err == 1 || err == 11 || err == 12) {
            *(u32 *)((u8 *)work + 0x50F0) = 5;
            func_02009e94((WxcDriverWork *)work, 3);
        } else {
            func_0200b17c();
        }
        break;
    case 0x0F:
    case 0x81:
        break;
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
        func_0200b17c();
        break;
    case 7:
    case 8:
    case 0x0B:
    case 0x0D:
    case 0x0E:
    case 0x1E:
    case 0x26:
        func_0200b17c();
        break;
    case 0x80:
        func_0200b17c();
        break;
    default:
        func_0200b17c();
        break;
    }
}

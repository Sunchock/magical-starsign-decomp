#include "types.h"
#include "wireless.h"

/* Reverse emission order for mwccarm 1.2/sp4 */

WxcProtocolReg *Wxc_FindProtocolReg(WxcProtocolCtx *ctx, WxcProtocolReg *cur, u32 ggid, BOOL match) {
    u8 *base = (u8 *)ctx + 0x24;
    u8 *end = (u8 *)ctx + 0x324;
    u8 *pos;

    if (cur == NULL) {
        cur = (WxcProtocolReg *)((u8 *)ctx + 0x2F4);
    }

    pos = (u8 *)cur;
    while (TRUE) {
        BOOL eq;
        pos += 0x30;
        if (pos >= end) {
            pos = base;
        }
        eq = (*(u32 *)(pos + 4) == ggid);
        if (match && eq) {
            break;
        }
        if (!match && !eq) {
            break;
        }
        if (pos == (u8 *)cur) {
            pos = NULL;
            break;
        }
    }
    return (WxcProtocolReg *)pos;
}

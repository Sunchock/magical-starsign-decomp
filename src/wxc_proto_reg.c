#include "types.h"
#include "wireless.h"

extern u8 *data_02190704;

extern void func_0200b1a0(WxcProtocolReg *reg, void *arg3, void *arg4, void *arg5, void *arg6);
extern void func_0200b1b8(WxcProtocolReg *reg, u32 ggid, void *arg2, void *arg3);
extern void *func_0200b370(void *arg);

/* Reverse emission order for mwccarm 1.2/sp4 */

u16 Wxc_GetConnectedAidBitmap(void) {
    u16 bmp = *(u16 *)(data_02190704 + 0x5206);
    if (bmp != 0) {
        bmp |= 1 << *(u16 *)(data_02190704 + 0x5204);
    }
    return bmp;
}

void Wxc_RegisterProtocol(u32 ggid, void *arg2, void *arg3, void *arg4, void *arg5, void *arg6, void *arg7) {
    u32 intr = OS_DisableInterrupts();
    WxcProtocolReg *reg = Wxc_FindProtocolReg((WxcProtocolCtx *)(data_02190704 + 0x5760), NULL, ggid, TRUE);

    if (reg == NULL) {
        reg = Wxc_FindProtocolReg((WxcProtocolCtx *)(data_02190704 + 0x5760), NULL, 0, TRUE);
        if (reg == NULL) {
            OS_Terminate();
        } else {
            void *impl = func_0200b370(arg7);
            if (impl == NULL) {
                OS_Terminate();
            }
            func_0200b1b8(reg, ggid, arg2, impl);
            func_0200b1a0(reg, arg3, arg4, arg5, arg6);
        }
    }
    OS_RestoreInterrupts(intr);
}

#include "script.h"
#include "field_core.h"
#include "field_map.h"

extern u8 data_ov000_021f8780[];
extern ScriptSyscallFunc data_ov000_021f8880[];

void func_ov000_021ed65c(void);
void func_ov000_021ca220(void);

s32 ScriptVM_CallSyscall(u32 syscallId, s32 *args) {
    ScriptSyscallFunc func;
    if (syscallId >= 0x100 || (func = data_ov000_021f8880[syscallId]) == NULL) {
        ScriptVM_End();
        return 1;
    }
    return func(args);
}

u8 ScriptVM_GetSyscallArgCount(s32 syscallId) {
    return data_ov000_021f8780[syscallId];
}

s32 ScriptVM_End(void) {
    if (((ScriptVMContextBits *)&g_ScriptVM)->state == 4) {
        func_ov000_021ed65c();
        g_FieldMapRenderState.flags_1E4.bits.bit10 = g_FieldOverlayFlagA.flags_8C.bit0 | g_FieldOverlayFlagB.flags_32.bit0;
        g_FieldMapRenderState.flags_1E4.bits.bit11 = g_FieldOverlayFlagB.flags_32.bit0;
        func_ov000_021ca220();
    }
    return 1;
}

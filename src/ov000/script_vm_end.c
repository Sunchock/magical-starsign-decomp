#include "script.h"

typedef struct Ov000Unk222DE60 {
    u8 unk_00[0x8C];
    u16 bit0 : 1;
} Ov000Unk222DE60;

typedef struct Ov000Unk222FF60 {
    u8 unk_00[0x32];
    u16 bit0 : 1;
} Ov000Unk222FF60;

typedef struct Ov000Unk22E1360 {
    u8 unk_00[0x1E4];
    u32 pad_0 : 10;
    u32 bit10 : 1;
    u32 bit11 : 1;
} Ov000Unk22E1360;

extern Ov000Unk222DE60 data_ov000_0222de60;
extern Ov000Unk222FF60 data_ov000_0222ff60;
extern Ov000Unk22E1360 g_FieldMapRenderState;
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
        g_FieldMapRenderState.bit10 = data_ov000_0222de60.bit0 | data_ov000_0222ff60.bit0;
        g_FieldMapRenderState.bit11 = data_ov000_0222ff60.bit0;
        func_ov000_021ca220();
    }
    return 1;
}

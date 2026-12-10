#include "types.h"
#include "field.h"

typedef union ScriptVMOperand {
    s32 i;
    u32 u;
    u8 bytes[4];
    struct {
        u32 b0 : 8;
        u32 mid16 : 16;
        u32 b3 : 8;
    } f;
} ScriptVMOperand;

typedef struct ScriptVMContextLocal {
    /* 0x00 */ u8 unk_00[0x90];
    /* 0x90 */ u16 sp;
    /* 0x92 */ u16 eventIndex;
    /* 0x94 */ u16 savedSp;
    /* 0x96 */ u16 waitFrames;
    /* 0x98 */ u16 unk_98;
    /* 0x9A */ struct {
        u16 state : 3;
        u16 b3 : 1;
        u16 b4 : 1;
        u16 b5 : 1;
        u16 b6_8 : 3;
        u16 b9 : 1;
        u16 rest : 6;
    } flags;
} ScriptVMContextLocal;

typedef struct ScriptVMPcHolderLocal {
    /* 0x000 */ u8 unk_00[0xC8C];
    /* 0xC8C */ u16 *pcPtr;
} ScriptVMPcHolderLocal;

typedef struct Ov000Unk217F760 {
    u8 unk_00[0x08];
    u16 unk_08;
} Ov000Unk217F760;

typedef struct Ov000FieldFlagsCB0 {
    u32 b0 : 1;
    u32 b1_2 : 2;
    u32 b3 : 1;
    u32 rest : 28;
} Ov000FieldFlagsCB0;

typedef struct Ov000Unk2182260 {
    u8 unk_00[0x90];
    u16 unk_90;
} Ov000Unk2182260;

extern ScriptVMPcHolderLocal data_02182660;
extern ScriptVMContextLocal data_02183260;
extern s32 data_02182340[];
extern u16 data_021832e0[];
extern u16 data_021832f2;
extern u32 data_02153660;
extern u16 data_ov000_021ff354[];
extern s32 data_ov000_021ff360[];
extern Ov000Unk217F760 data_0217f760;
extern const u8 *data_0218231c[];
extern u16 data_0218232c[];

void Mem_Copy(const void *src, void *dst, s32 size);
const u8 *Script_GetCommonBytecodePtr(void);
void Script_GetMapSlotBytecode(u16 arg0, u32 slot, const u8 **outPtr, u16 *outPc);

s32 ScriptVM_End(void);
u8 ScriptVM_GetSyscallArgCount(s32 syscallId);
s32 ScriptVM_CallSyscall(u32 syscallId, s32 *args);

const u8 *ScriptVM_FetchInstruction(const u8 *code, u8 *outBytes, u16 *pc);
void ScriptVM_Execute(const u8 *code, u16 *pc, s32 singleStep);
void ScriptVM_Update(void);
void func_ov000_021bc770(u32 slot);
void ScriptVM_InitContext(const u8 *code, u16 eventIndex);
s32 func_ov000_021bbe8c(s32 *args, s32 index);
void func_ov000_021bbe98(s32 val);
void func_ov000_021bbec0(s32 *args, s32 index, s32 val);

void ScriptVM_InitContext(const u8 *code, u16 eventIndex) {
    data_02183260.eventIndex = eventIndex;
    data_02183260.flags.b4 = 0;
    data_02181660.curInstrPtr = NULL;
    data_02181660.mainScriptPtr = code;
    data_02183260.savedSp = 0;
    data_02183260.waitFrames = 0;
    data_02183260.unk_98 = 0;
    data_02183260.flags.b5 = 0;
}

void func_ov000_021bc770(u32 slot) {
    u16 backupFp[5];
    s32 backupStack[1000];
    u16 *pcPtr;
    u16 savedB4;
    u16 savedB5;
    u16 savedSlotPc;
    u16 savedSp;
    const u8 *savedActivePtr;
    BOOL saveStack;

    if (slot > 4) {
        return;
    }
    pcPtr = &data_0218232c[slot];
    Script_GetMapSlotBytecode(data_0217f760.unk_08, slot, &data_0218231c[slot], pcPtr);
    if (data_0218231c[slot] == NULL) {
        return;
    }

    savedB4 = data_02183260.flags.b4;
    savedB5 = data_02183260.flags.b5;
    savedSlotPc = data_0218232c[slot];
    savedSp = data_02183260.sp;
    savedActivePtr = data_02181660.activeScriptPtr;

    saveStack = FALSE;
    if (slot == 0 && ((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->b3) {
        saveStack = TRUE;
    } else if (slot == 2 && ((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->b0) {
        saveStack = TRUE;
    }

    if (saveStack) {
        Mem_Copy(data_021832e0, backupFp, 10);
        Mem_Copy(data_02182340, backupStack, 4000);
    }

    data_02183260.flags.state = slot;
    data_02183260.sp = 0;
    data_02183260.flags.b4 = 0;
    data_02183260.flags.b5 = 0;
    ScriptVM_Execute(data_0218231c[slot], pcPtr, 1);

    data_0218232c[slot] = savedSlotPc;
    data_02183260.flags.b4 = savedB4;
    data_02183260.flags.b5 = savedB5;
    data_02183260.sp = savedSp;
    data_02181660.activeScriptPtr = savedActivePtr;

    if (saveStack) {
        Mem_Copy(backupFp, data_021832e0, 10);
        Mem_Copy(backupStack, data_02182340, 4000);
    }
}

void ScriptVM_Update(void) {
    u16 mode;

    if (data_02183260.waitFrames != 0) {
        data_02183260.waitFrames--;
        return;
    }

    mode = ((Ov000Unk2182260 *)data_02182260)->unk_90;
    data_02153660 &= ~0x10000000;
    if (mode == 6 && data_02181660.unk_CA8 == 0) {
        Mem_Copy(data_021832e0, data_ov000_021ff354, 10);
        Mem_Copy(data_02182340, data_ov000_021ff360, 4000);
    }

    data_02183260.flags.state = 4;
    data_02183260.sp = data_02183260.savedSp;
    ScriptVM_Execute(data_02181660.mainScriptPtr, &data_021832f2, 0);
    mode = ((Ov000Unk2182260 *)data_02182260)->unk_90;
    data_02183260.savedSp = data_02183260.sp;
    if (mode == 6 && !((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->b0) {
        Mem_Copy(data_ov000_021ff354, data_021832e0, 10);
        Mem_Copy(data_ov000_021ff360, data_02182340, 4000);
    }
}

void ScriptVM_Execute(const u8 *code, u16 *pc, s32 singleStep) {
    ScriptVMOperand op;
    s32 done;
    u16 sp;
    s32 *stack;
    u16 *fp;
    ScriptVMContextLocal *ctx;

    if (data_02183260.flags.b4) {
        code = Script_GetCommonBytecodePtr();
    } else {
        data_02181660.activeScriptPtr = code;
    }

    ctx = &data_02183260;
    sp = ctx->sp;
    stack = data_02182340;
    fp = data_021832e0;
    data_02182660.pcPtr = pc;
    done = 0;

    do {
        const u8 *instr = ScriptVM_FetchInstruction(code, op.bytes, pc);
        data_02181660.curInstrPtr = instr;
        switch (*instr) {
        case 0:
            stack[sp] = stack[fp[op.f.b0] + (s16)op.f.mid16];
            sp++;
            break;
        case 1:
            stack[sp] = op.i;
            sp++;
            break;
        case 2:
            stack[sp] = fp[op.f.b0] + (s16)op.f.mid16;
            sp++;
            break;
        case 3:
            sp--;
            stack[fp[op.f.b0] + (s16)op.f.mid16] = stack[sp];
            break;
        case 4: {
            s32 argCount;
            u16 newSp;
            s32 retVal;
            BOOL hasRet;
            ctx->sp = sp;
            ctx->flags.b9 = (op.f.b0 != 0);
            argCount = ScriptVM_GetSyscallArgCount((u16)op.f.mid16);
            done = ScriptVM_CallSyscall((u16)op.f.mid16, &stack[sp - 1]);
            if (ctx->flags.b5) {
                return;
            }
            newSp = ctx->sp;
            if (newSp != sp) {
                sp = newSp - 1;
                retVal = stack[sp];
                hasRet = TRUE;
            } else {
                hasRet = FALSE;
                retVal = 0;
            }
            sp -= argCount;
            if (hasRet) {
                stack[sp] = retVal;
                sp++;
            }
            break;
        }
        case 5: {
            u16 idx = op.f.b0 + 1;
            ctx->flags.b4 = 1;
            code = Script_GetCommonBytecodePtr();
            stack[sp] = fp[idx];
            stack[sp + 1] = *pc;
            fp[idx] = sp;
            *pc = (u16)op.f.mid16;
            break;
        }
        case 6: {
            u16 idx;
            s32 retVal;
            ctx->flags.b4 = 0;
            retVal = stack[(u16)(sp - 1)];
            idx = op.f.b0;
            sp = fp[idx];
            fp[idx] = (u16)stack[sp];
            *pc = (u16)stack[sp + 1];
            sp -= op.f.mid16;
            stack[sp] = retVal;
            sp++;
            code = data_02181660.activeScriptPtr;
            break;
        }
        case 7: {
            u16 idx = op.f.b0 + 1;
            stack[sp] = fp[idx];
            stack[sp + 1] = *pc;
            fp[idx] = sp;
            *pc = (u16)op.f.mid16;
            break;
        }
        case 8: {
            u16 idx;
            s32 retVal;
            retVal = stack[(u16)(sp - 1)];
            idx = op.f.b0;
            sp = fp[idx];
            fp[idx] = (u16)stack[sp];
            *pc = (u16)stack[sp + 1];
            sp -= op.f.mid16;
            stack[sp] = retVal;
            sp++;
            if (*pc == 0) {
                done = 1;
                ScriptVM_End();
            }
            break;
        }
        case 9:
            done = 1;
            ScriptVM_End();
            break;
        case 10:
            fp[1] = (u16)op.i;
            break;
        case 11:
            sp += op.i;
            break;
        case 12:
            *pc = (u16)op.f.mid16;
            break;
        case 13:
            sp--;
            if (stack[sp] == 0) {
                *pc = (u16)op.f.mid16;
            }
            break;
        case 14:
            switch (op.i) {
            case 0:
                stack[sp - 1] = -stack[sp - 1];
                break;
            case 1:
                sp--;
                stack[sp - 1] = stack[sp - 1] + stack[sp];
                break;
            case 2:
                sp--;
                stack[sp - 1] = stack[sp - 1] - stack[sp];
                break;
            case 3:
                sp--;
                stack[sp - 1] = stack[sp - 1] * stack[sp];
                break;
            case 4:
                sp--;
                stack[sp - 1] = stack[sp - 1] / stack[sp];
                break;
            case 5:
                sp--;
                stack[sp - 1] = stack[sp - 1] % stack[sp];
                break;
            case 6:
                stack[sp - 1] = stack[sp - 1] + 1;
                break;
            case 7:
                stack[sp - 1] = stack[sp - 1] - 1;
                break;
            case 8:
                sp--;
                stack[sp - 1] = stack[sp - 1] & stack[sp];
                break;
            case 9:
                sp--;
                stack[sp - 1] = stack[sp - 1] | stack[sp];
                break;
            case 10:
                sp--;
                stack[sp - 1] = (stack[sp - 1] == stack[sp]);
                break;
            case 11:
                sp--;
                stack[sp - 1] = (stack[sp - 1] != stack[sp]);
                break;
            case 12:
                sp--;
                stack[sp - 1] = (stack[sp - 1] < stack[sp]);
                break;
            case 13:
                sp--;
                stack[sp - 1] = (stack[sp - 1] > stack[sp]);
                break;
            case 14:
                sp--;
                stack[sp - 1] = (stack[sp - 1] <= stack[sp]);
                break;
            case 15:
                sp--;
                stack[sp - 1] = (stack[sp - 1] >= stack[sp]);
                break;
            case 16:
                stack[sp] = stack[sp - 1];
                sp++;
                break;
            case 17:
                sp--;
                break;
            }
            break;
        }
    } while (done == 0);

    data_02183260.sp = sp;
}

const u8 *ScriptVM_FetchInstruction(const u8 *code, u8 *outBytes, u16 *pc) {
    const u8 *ptr = code + (*pc * 4);
    outBytes[0] = ptr[1];
    outBytes[1] = ptr[2];
    outBytes[2] = ptr[3];
    if ((outBytes[2] & 0x80) == 0) {
        outBytes[3] = 0;
    } else {
        outBytes[3] = 0xFF;
    }
    (*pc)++;
    return ptr;
}

void func_ov000_021bbec0(s32 *args, s32 index, s32 val) {
    data_02182340[args[-index]] = val;
}

void func_ov000_021bbe98(s32 val) {
    data_02182340[data_02183260.sp] = val;
    data_02183260.sp++;
}

s32 func_ov000_021bbe8c(s32 *args, s32 index) {
    return args[-index];
}

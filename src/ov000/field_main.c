#include "field.h"
#include "game_state.h"
#include "script.h"

typedef union FieldGfxFlags {
    u32 raw;
    struct {
        u32 mode : 4;
        u32 unk_4 : 25;
        u32 bit29 : 1;
        u32 unk_30 : 2;
    } bits;
} FieldGfxFlags;

typedef union FieldBitFlags {
    u32 raw;
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 rest : 30;
    } bits;
} FieldBitFlags;

typedef struct FieldMapRenderState {
    u8 unk_00[0x1E4];
    u32 flags_1E4;
} FieldMapRenderState;

typedef struct FieldWorkState {
    u8 unk_00[0x90C];
    union {
        u32 raw;
        struct {
            u32 unk_0 : 31;
            u32 bit31 : 1;
        } bits;
    } flags_90C;
} FieldWorkState;

typedef struct FieldSubState {
    u8 unk_00[0xA64];
    FieldBitFlags flags_A64;
} FieldSubState;

typedef struct FieldMapIdHolder {
    u8 unk_00[0x08];
    u16 mapId;
} FieldMapIdHolder;

typedef struct FieldActor {
    s16 x;
    s16 y;
    u8 unk_04[0x6E];
    u16 dir;
} FieldActor;

extern FieldGfxFlags data_02153660;
extern FieldFadeState data_0217d860;
extern FieldWorkState data_ov000_02385360;
extern FieldMapRenderState data_ov000_022e1360;
extern FieldSubState data_02187660;
extern FieldMapIdHolder data_0217f760;
extern u16 data_ov000_02200360[];
extern u8 data_ov000_02209a70[];
extern u16 data_02072ef0[];

extern void Heap_Init(void);
extern void func_020029c8(void);
extern void func_020029d4(void);
extern void func_020029fc(void);
extern void func_02002cfc(void *arg);
extern void func_02002d00(void *arg);
extern void func_0200330c(void);
extern void func_02003364(void);
extern void func_020033bc(void);
extern void func_0200340c(void);
extern u16 func_02014360(s32 enable);
extern u16 func_02014390(s32 enable);
extern void func_0201616c(u32 mask);
extern u32 func_020161b4(u32 mask);
extern void func_020162b8(u32 mask, void (*handler)(void));
extern u32 func_02018ae0(void);

extern void func_ov000_0219676c(void);
extern void func_ov000_02199abc(void);
extern void func_ov000_02199b4c(u16 mapId);
extern void func_ov000_0219bfa4(void);
extern void func_ov000_0219ca30(void);
extern void func_ov000_021b3fa0(void);
extern void func_ov000_021b41d4(void);
extern void func_ov000_021b642c(void);
extern void func_ov000_021cdec4(void);
extern void func_ov000_021ce808(void);
extern void func_ov000_021d7208(void);
extern void func_ov000_021e7dac(void);
extern FieldActor *func_ov000_021e8194(s32 index);
extern void func_ov000_021f5504(void);
extern void func_ov011_01ffeec0(void);
extern void func_ov011_01fff240(void);

void func_ov000_02197518(void);
void func_ov000_0219744c(void);
void func_ov000_02197408(void);
void func_ov000_021973c4(void);
void func_ov000_0219736c(void);
void func_ov000_02197328(void);
void func_ov000_021972c4(void);
void Field_Main(void);
void func_ov000_021971a0(void);
void func_ov000_02197100(void);
void func_ov000_02196f9c(void);
void func_ov000_02196f2c(void);

static inline u16 Field_DisableIrq(void) {
    u16 prev = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 0;
    return prev;
}

static inline u16 Field_EnableIrq(void) {
    u16 prev = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    return prev;
}

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_ov000_02197518(void) {
    if (data_02153660.bits.bit29 && (g_SceneSubState == 2 || g_SceneSubState == 3)) {
        Field_DisableIrq();
        func_0201616c(2);
        func_02014390(0);
        *(vu16 *)0x04000004 &= ~0x20;
        Field_EnableIrq();
        func_02018ae0();
    } else {
        Field_DisableIrq();
        func_020162b8(1, func_ov011_01fff240);
        func_020162b8(2, func_ov011_01ffeec0);
        func_0201616c(3);
        func_02014360(0);
        func_02014390(0);
        *(vu16 *)0x04000004 &= ~0x20;
        Field_EnableIrq();
        func_02018ae0();
    }
}

void func_ov000_0219744c(void) {
    if (data_02153660.bits.bit29 && (g_SceneSubState == 2 || g_SceneSubState == 3)) {
        Field_DisableIrq();
        func_020162b8(1, func_ov011_01fff240);
        func_020162b8(2, func_ov011_01ffeec0);
        func_0201616c(3);
        func_02014360(0);
        func_02014390(0);
        *(vu16 *)0x04000004 &= ~0x20;
        Field_EnableIrq();
        func_02018ae0();
    }
}

void func_ov000_02197408(void) {
    Field_DisableIrq();
    func_020161b4(1);
    func_02014360(1);
    Field_EnableIrq();
}

void func_ov000_021973c4(void) {
    Field_DisableIrq();
    func_0201616c(1);
    func_02014360(0);
    Field_EnableIrq();
}

void func_ov000_0219736c(void) {
    data_ov000_022e1360.flags_1E4 &= ~0x40000U;
    Field_DisableIrq();
    func_020161b4(2);
    func_02014390(1);
    Field_EnableIrq();
}

void func_ov000_02197328(void) {
    Field_DisableIrq();
    func_0201616c(2);
    func_02014390(0);
    Field_EnableIrq();
}

void func_ov000_021972c4(void) {
    if (data_ov000_02385360.flags_90C.bits.bit31) {
        data_ov000_02385360.flags_90C.bits.bit31 = 0;
        Field_DisableIrq();
        func_020162b8(2, func_ov011_01ffeec0);
        Field_EnableIrq();
    }
}

void Field_Main(void) {
    Heap_Init();
    if (g_SceneSubState == 5 && data_02072ef0[1] == 0x1B) {
        func_020033bc();
        func_0200330c();
    } else {
        func_0200340c();
        func_02003364();
    }
    func_ov000_02197518();
    func_ov000_021b642c();
    Script_InitArchiveHeaders();
    func_ov000_021d7208();
    func_ov000_021e7dac();
    switch (g_SceneSubState) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        func_ov000_0219ca30();
        func_ov000_021971a0();
        break;
    case 1:
        func_ov000_0219bfa4();
        func_ov000_021971a0();
        break;
    case 7:
        func_ov000_0219ca30();
        data_02182060.unk_8C = 0;
        *(u16 *)&data_02182160.mapBytecodeOffset = 0;
        data_02181660.flags_CB0 &= ~1U;
        Field_LoadMapScriptsAndDialogues();
        Script_StartEvent(0);
        break;
    }
}

void func_ov000_021971a0(void) {
    func_ov000_02196f9c();
    func_ov000_02197100();
    func_ov000_021cdec4();
    func_ov000_021f5504();
    StoryFlag_Set(100, 0);
}

void func_ov000_02197100(void) {
    FieldActor *actor;
    u16 i;

    func_ov000_021e8194(0);
    g_GameState.currentMapId = data_0217f760.mapId;
    i = 0;
    do {
        actor = func_ov000_021e8194(i);
        g_GameState.partyPosX[i] = actor->x >> 4;
        g_GameState.partyPosY[i] = actor->y >> 4;
        if ((actor->dir >> 3) < 5) {
            g_GameState.partyDir[i] = actor->dir & 7;
        } else {
            g_GameState.partyDir[i] = 0;
        }
        i++;
    } while (i < 6);

    if (g_FieldExitReason == 1) {
        g_GameState.flags.bits.unk_9 = 0;
    }
}

void func_ov000_02196f9c(void) {
    FieldBitFlags *warpFlags;
    FieldBitFlags *fieldFlags;

    func_ov000_0219744c();
    func_ov000_02197408();
    func_ov000_02199b4c(data_0217f760.mapId);
    data_ov000_02200360[0x1C] = 0;
    data_ov000_02200360[0x1E] = 0;
    data_ov000_02200360[0x1D] = 0;
    warpFlags = (FieldBitFlags *)&data_02182060.flags_12C;
    data_ov000_02200360[0] = data_02182060.unk_EC;
    data_ov000_02200360[1] = data_02182060.unk_EE;
    data_ov000_02200360[2] = data_02182060.unk_F0;
    if (warpFlags->bits.bit0) {
        data_ov000_02200360[0x32] = data_02182060.unk_F2;
        data_ov000_02200360[0x33] = data_02182060.unk_F4;
        data_ov000_02200360[0x34] = data_02182060.unk_F6;
    }

    fieldFlags = (FieldBitFlags *)&data_02181660.flags_CB0;
    if (!fieldFlags->bits.bit0 || g_SceneSubState != 2) {
        if (g_SceneSubState == 4) {
            func_ov000_021ce808();
        } else {
            data_02153660.bits.mode = 3;
            data_0217d860.flags_1A |= 8;
            func_ov000_021b41d4();
        }
    }

    if (fieldFlags->bits.bit0) {
        data_02153660.bits.mode = 1;
    } else {
        data_02153660.bits.mode = 0;
    }

    do {
        func_ov000_02196f2c();
        func_ov000_021b3fa0();
    } while (!data_02187660.flags_A64.bits.bit0);

    func_ov000_021973c4();
    func_ov000_02197328();
    func_020029fc();
    func_020029d4();
}

void func_ov000_02196f2c(void) {
    data_02187660.flags_A64.bits.bit1 = 1;
    func_02002d00(data_ov000_02209a70);
    while (!data_02187660.flags_A64.bits.bit0) {
        func_ov000_0219676c();
        func_020029c8();
        func_ov000_02199abc();
    }
    func_02002cfc(data_ov000_02209a70);
    data_02187660.flags_A64.bits.bit1 = 0;
}

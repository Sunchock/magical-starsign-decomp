#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000GfxState {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 mode : 4;
            u32 bit4 : 1;
            u32 rest : 27;
        } bits;
    } flags_00;
    /* 0x04 */ struct {
        u16 bit0 : 1;
        u16 bit1 : 1;
        u16 bit2 : 1;
        u16 bit3 : 1;
        u16 rest : 12;
    } flags_04;
} Ov000GfxState;

typedef struct Ov000FieldFadeState {
    /* 0x00 */ u8 unk_00[0x0E];
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ u8 unk_16[0x04];
    /* 0x1A */ u16 flags_1A;
} Ov000FieldFadeState;

typedef struct Ov000Unk217D760 {
    /* 0x00 */ u8 unk_00[0xF0];
    /* 0xF0 */ u16 unk_F0;
    /* 0xF2 */ u16 unk_F2;
    /* 0xF4 */ u8 unk_F4[0x04];
    /* 0xF8 */ u16 unk_F8;
} Ov000Unk217D760;

typedef struct Ov000Unk2385360 {
    /* 0x000 */ u8 unk_00[0x910];
    /* 0x910 */ struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags_910;
} Ov000Unk2385360;

typedef struct Ov000FieldFlagsCB0 {
    u32 rest : 31;
    u32 bit31 : 1;
} Ov000FieldFlagsCB0;

typedef struct Ov000Unk217F660 {
    /* 0x00 */ u8 unk_00[0xEC];
    /* 0xEC */ u16 unk_EC;
    /* 0xEE */ u16 unk_EE;
    /* 0xF0 */ u16 unk_F0;
} Ov000Unk217F660;

typedef struct Ov000Unk217F760 {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u16 mapId;
} Ov000Unk217F760;

typedef struct Ov000MapEntry {
    /* 0x00 */ u32 unk_0_23 : 24;
    /* 0x00 */ u32 unk_24_25 : 2;
    /* 0x00 */ u32 unk_26_31 : 6;
} Ov000MapEntry;

typedef struct Ov000WarpEntry {
    /* 0x00 */ struct {
        u32 xOff : 5;
        u32 yOff : 5;
        u32 dir : 4;
        u32 arg1 : 2;
        u32 arg5 : 5;
        u32 arg6 : 5;
        u32 rest : 6;
    } bits;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u16 mapId;
    /* 0x0A */ u8 x;
    /* 0x0B */ u8 y;
} Ov000WarpEntry;

extern Ov000GfxState data_02153660;
extern Ov000Unk217D760 data_0217d760;
extern Ov000FieldFadeState data_0217d860;
extern Ov000Unk217F660 data_0217f660;
extern Ov000Unk217F760 data_0217f760;
extern Ov000Unk2385360 data_ov000_02385360;
extern u8 data_0218454c[];
extern u8 data_0218494c[];
extern u16 data_ov000_02200360[];
extern u8 data_ov000_02200428[];
extern u8 data_ov000_02204b28[];
extern u8 data_ov000_02204f44[];
extern u8 data_ov000_02209644[];
extern u16 data_ov000_02209a60[];

extern void Mem_Copy(const void *src, void *dst, s32 size);
extern void func_020028f0(void *screen);
extern void func_02002928(void *screen);
extern u16 Anim_RandU16(void);
extern s32 HW_DivMod(s32 num, s32 den);

extern void Field_WarpTransition(s32 arg0);
extern void func_ov000_021b3fa0(void);
extern void func_ov000_021b41d4(void);
extern Ov000MapEntry *func_ov000_021b5bbc(u16 mapId);
extern void func_ov000_021b5da0(u16 warpId, Ov000WarpEntry *dst);
extern void Field_ApplyLightDarkTransition(void);
extern u16 func_ov000_021b8588(u16 index);
extern void Field_PrepareMainWarp(u16 mapId, u16 arg1, u16 posX, u16 posY, u16 dir, u16 arg5, u16 arg6);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern void func_ov000_021bbec0(s32 *args, s32 index, s32 val);
extern void func_ov000_021ccca0(void);
extern void func_ov000_021ccd20(void);
extern u16 func_ov000_021e7f78(void *actor);
extern void *func_ov000_021e8194(s32 index);

s32 func_ov000_021bd018(s32 *args);
s32 ScriptSys_GetSceneMode(void);
s32 ScriptSys_GetFadeParams(s32 *args);
s32 ScriptSys_GetMapBytecodeOffset(void);
s32 func_ov000_021bced0(void);
s32 ScriptSys_RandRange(s32 *args);
s32 func_ov000_021bce70(s32 *args);
s32 func_ov000_021bcd78(s32 *args);
s32 func_ov000_021bcca8(s32 *args);
s32 ScriptSys_WarpToCoords(s32 *args);
s32 ScriptSys_WarpById(s32 *args);

/* Reverse emission order for mwccarm 1.2/sp4 */

s32 func_ov000_021bd018(s32 *args) {
    data_02153660.flags_04.bit0 = (func_ov000_021bbe8c(args, 2) == 0);
    data_02153660.flags_04.bit2 = func_ov000_021bbe8c(args, 1);
    data_02153660.flags_04.bit3 = func_ov000_021bbe8c(args, 0);
    return 0;
}

s32 ScriptSys_GetSceneMode(void) {
    if (((Ov000FieldFlagsCB0 *)&data_02181660.flags_CB0)->bit31) {
        func_ov000_021bbe98(3);
    } else {
        switch (g_SceneSubState) {
        case 0:
        case 1:
            func_ov000_021bbe98(0);
            break;
        case 2:
            func_ov000_021bbe98(1);
            break;
        case 3:
        case 4:
            func_ov000_021bbe98(2);
            break;
        case 5:
            func_ov000_021bbe98(4);
            break;
        case 6:
            func_ov000_021bbe98(5);
            break;
        }
    }

    return 0;
}

s32 ScriptSys_GetFadeParams(s32 *args) {
    func_ov000_021bbec0(args, 3, data_0217d860.unk_0E);
    func_ov000_021bbec0(args, 2, data_0217d860.unk_10);
    func_ov000_021bbec0(args, 1, data_0217d860.unk_12);
    func_ov000_021bbec0(args, 0, data_0217d860.unk_14);
    return 0;
}

s32 ScriptSys_GetMapBytecodeOffset(void) {
    func_ov000_021bbe98(*(u16 *)&data_02182160.mapBytecodeOffset);
    return 0;
}

s32 func_ov000_021bced0(void) {
    func_ov000_021bbe98(data_ov000_02209a60[1]);
    return 0;
}

s32 ScriptSys_RandRange(s32 *args) {
    s32 max = func_ov000_021bbe8c(args, 0);
    func_ov000_021bbe98((u16)HW_DivMod(Anim_RandU16(), max));
    return 0;
}

s32 func_ov000_021bce70(s32 *args) {
    func_ov000_021bbe8c(args, 0);
    data_02153660.flags_00.raw |= 0x10;
    return 0;
}

s32 func_ov000_021bcd78(s32 *args) {
    u16 savedMode;

    if (data_0217d760.unk_F0 == 1) {
        return 0;
    }
    Mem_Copy(data_0218454c, data_ov000_02204b28, 0x400);
    Mem_Copy(data_0218494c, data_ov000_02209644, 0x400);
    savedMode = data_02153660.flags_00.bits.mode;
    data_02153660.flags_00.bits.mode = 3;
    data_0217d860.flags_1A |= 8;
    data_ov000_02200360[0x1C] = 0;
    data_ov000_02200360[0x1E] = 0;
    data_ov000_02200360[0x1D] = 0;
    data_ov000_02200360[0] = data_0217f660.unk_EC;
    data_ov000_02200360[1] = data_0217f660.unk_EE;
    data_ov000_02200360[2] = data_0217f660.unk_F0;
    data_0217d760.unk_F8 = func_ov000_021bbe8c(args, 0);
    func_ov000_021b41d4();
    data_02153660.flags_00.bits.mode = savedMode;
    return 0;
}

s32 func_ov000_021bcca8(s32 *args) {
    u16 savedMode;

    if (data_0217d760.unk_F2 == 1) {
        return 0;
    }
    Mem_Copy(data_ov000_02204b28, data_0218454c, 0x400);
    Mem_Copy(data_ov000_02209644, data_0218494c, 0x400);
    savedMode = data_02153660.flags_00.bits.mode;
    data_02153660.flags_00.bits.mode = 4;
    data_0217d860.flags_1A |= 8;
    data_0217d760.unk_F8 = func_ov000_021bbe8c(args, 0);
    func_ov000_021b3fa0();
    data_02153660.flags_00.bits.mode = savedMode;
    return 0;
}

s32 ScriptSys_WarpToCoords(s32 *args) {
    u16 mapId;
    u16 arg1;
    s32 dir;
    s16 posX;
    s16 posY;
    BOOL flagB;
    u16 arg5;
    u16 storyFlag;
    BOOL flagA;

    mapId = func_ov000_021bbe8c(args, 3);
    posX = func_ov000_021bbe8c(args, 2);
    posY = func_ov000_021bbe8c(args, 1);
    dir = func_ov000_021bbe8c(args, 0);
    arg1 = func_ov000_021b8588(func_ov000_021b5bbc(mapId)->unk_24_25);

    if (dir == -1) {
        dir = func_ov000_021e7f78(func_ov000_021e8194(0));
    }

    if (mapId > 0x320) {
        return 0;
    }

    flagB = FALSE;
    if (data_0217f760.mapId == 0x1F && data_0217d760.unk_F2 == 7) {
        flagB = TRUE;
    }
    if (mapId == 0x1F && data_0217d760.unk_F2 == 3) {
        flagB = TRUE;
    }

    arg5 = data_0217d760.unk_F0;
    if (arg5 != 2) {
        arg5 = 0;
    }

    Field_PrepareMainWarp(mapId, arg1, (s16)(posX + 8), posY, dir, arg5, 0);
    storyFlag = StoryFlag_Get(0x46C);
    data_02181660.flags_CB0 |= 2;
    Field_ApplyLightDarkTransition();
    flagA = FALSE;
    if (data_0217f760.mapId == 0x1F && data_ov000_02385360.flags_910.bit0 && storyFlag != 0) {
        flagA = TRUE;
    }

    Field_WarpTransition(0);
    func_ov000_021ccd20();
    if (!flagA) {
        func_ov000_021ccca0();
    }
    if (flagB) {
        func_02002928(data_ov000_02200428);
        func_020028f0(data_ov000_02204f44);
    }
    return 1;
}

s32 ScriptSys_WarpById(s32 *args) {
    Ov000WarpEntry entry;
    u16 warpId;
    u16 arg5;
    u16 posX;
    u16 posY;

    warpId = func_ov000_021bbe8c(args, 0);
    func_ov000_021b5da0(warpId, &entry);

    posX = entry.x * 16 + ((entry.bits.xOff + 1) * 16 >> 1);
    posY = entry.y * 16 + 8 + ((entry.bits.yOff + 1) * 16 >> 1);

    arg5 = data_0217d760.unk_F0;
    if (arg5 != 2) {
        arg5 = entry.bits.arg5;
    }

    Field_PrepareMainWarp(entry.mapId, entry.bits.arg1, posX, posY, entry.bits.dir, arg5, entry.bits.arg6);
    data_0217d860.unk_10 = warpId;
    data_02181660.flags_CB0 |= 2;
    Field_ApplyLightDarkTransition();
    Field_WarpTransition(0);
    func_ov000_021ccd20();
    func_ov000_021ccca0();
    return 1;
}

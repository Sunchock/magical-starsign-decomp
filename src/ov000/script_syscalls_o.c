/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "field.h"
#include "script.h"
#include "game_state.h"

typedef struct Ov000GfxState {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 mode : 4;
            u32 unk_4 : 20;
            u32 bits24_25 : 2;
            u32 bits26_27 : 2;
            u32 rest : 4;
        } bits;
    } flags_00;
    /* 0x04 */ u8 unk_04[0x2C];
    /* 0x30 */ void *unk_30;
    /* 0x34 */ void *unk_34;
} Ov000GfxState;

typedef struct Ov000FieldFadeState {
    /* 0x00 */ u8 unk_00[0x1A];
    /* 0x1A */ struct {
        u16 bits0_2 : 3;
        u16 bit3 : 1;
        u16 rest : 12;
    } flags_1A;
} Ov000FieldFadeState;

typedef struct Ov000Unk217F660 {
    /* 0x000 */ u8 unk_00[0x12C];
    /* 0x12C */ struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } flags_12C;
} Ov000Unk217F660;

typedef struct Ov000Unk217F760 {
    /* 0x00 */ u8 unk_00[0x08];
    /* 0x08 */ u16 mapId;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 unk_0E;
} Ov000Unk217F760;

typedef struct Ov000Unk2385360 {
    /* 0x000 */ u8 unk_00[0x910];
    /* 0x910 */ struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 bit2 : 1;
        u32 rest : 29;
    } flags_910;
} Ov000Unk2385360;

typedef struct ScriptVMContextBits {
    /* 0x00 */ u8 unk_00[0x9A];
    /* 0x9A */ u16 state : 3;
    u16 rest : 13;
} ScriptVMContextBits;

typedef struct Ov000Actor {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ u16 unk_64;
} Ov000Actor;

typedef struct Ov000PartyInfo {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ s16 unk_08;
} Ov000PartyInfo;

typedef struct Ov000PartyStats {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
} Ov000PartyStats;

typedef struct Ov000PosPair {
    s16 x;
    s16 y;
} Ov000PosPair;

extern Ov000GfxState data_02153660;
extern Ov000FieldFadeState data_0217d860;
extern Ov000Unk217F660 data_0217f660;
extern Ov000Unk217F760 data_0217f760;
extern u8 data_0218454c[];
extern u8 data_0218494c[];
extern u8 data_ov000_02200428[];
extern u8 data_ov000_02204b28[];
extern u8 data_ov000_02204f44[];
extern u8 data_ov000_02209644[];
extern u8 data_ov000_02311564[];
extern u8 data_ov000_02311964[];
extern Ov000Unk2385360 data_ov000_02385360;

extern void Mem_Copy(const void *src, void *dst, s32 size);
extern void func_02002f34(void *dst, const void *src, s32 offset, s32 size);

extern void *func_ov000_021b5b94(u16 mapId);
extern void func_ov000_021b6258(const void *info, void *dst);
extern void func_ov000_021b62a8(const void *info, void *dst);
extern u16 Map_GetEffectiveLightDarkPhase(void);
extern u16 Field_GetLightDarkPhase(void);
extern void Field_SetLightDarkPhase(u16 phase, u16 arg1);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern void func_ov000_021bbec0(s32 *args, s32 index, s32 val);
extern void func_ov000_021d8180(void);
extern void func_ov000_021d8470(u16 slot);
extern void func_ov000_021d8bd0(u16 charId);
extern void func_ov000_021d8f80(u16 slot, u16 charId, u16 dir, Ov000PosPair *pos);
extern s32 func_ov000_021da7e4(u16 charId);
extern Ov000PartyInfo *func_ov000_021da824(u16 slot);
extern Ov000PartyStats *func_ov000_021da838(u16 slot);
extern void func_ov000_021dabb0(u16 slot, u16 hpDelta, u16 mpDelta);
extern void func_ov000_021dabbc(u16 hpDelta, u16 mpDelta);
extern void func_ov000_021dac0c(u16 mode);
extern Ov000Actor *func_ov000_021e80b4(s32 index);
extern void func_ov000_021f2ed8(void);

s32 ScriptSys_GetPartyCount(void);
s32 ScriptSys_IsPartyMember(s32 *args);
s32 ScriptSys_GetPartySlot(s32 *args);
s32 ScriptSys_RestorePartyHpMp(s32 *args);
s32 ScriptSys_GetPartyMemberHpMp(s32 *args);
s32 ScriptSys_ModifyPartyHpMp(s32 *args);
s32 ScriptSys_AddPartyMember(s32 *args);
s32 ScriptSys_RemovePartyMember(s32 *args);
s32 ScriptSys_SetPartyMemberSpawn(s32 *args);
s32 ScriptSys_SetLightDarkPhase(s32 *args);
s32 ScriptSys_GetLightDarkPhase(void);
s32 ScriptSys_GetPlayTimeSeconds(void);

s32 ScriptSys_GetPartyCount(void) {
    func_ov000_021bbe98(data_02182060.unk_8C);
    return 0;
}

s32 ScriptSys_IsPartyMember(s32 *args) {
    s16 charId = func_ov000_021bbe8c(args, 0);

    if (charId == -1) {
        charId = g_GameState.flags.bits.heroGender + 1;
    }
    if (charId != 0 && charId < 30) {
        if (func_ov000_021da7e4((u16)charId) != -1) {
            func_ov000_021bbe98(1);
        } else {
            func_ov000_021bbe98(0);
        }
    }
    return 0;
}

s32 ScriptSys_GetPartySlot(s32 *args) {
    s16 charId = func_ov000_021bbe8c(args, 0);

    if (charId == -1) {
        charId = g_GameState.flags.bits.heroGender + 1;
    }
    if (charId != 0 && charId < 30) {
        func_ov000_021bbe98(func_ov000_021da7e4((u16)charId));
    } else {
        func_ov000_021bbe98(-1);
    }
    return 0;
}

s32 ScriptSys_RestorePartyHpMp(s32 *args) {
    u16 mode = func_ov000_021bbe8c(args, 0);

    if (mode < 3) {
        func_ov000_021dac0c(mode);
    }
    return 0;
}

s32 ScriptSys_GetPartyMemberHpMp(s32 *args) {
    u16 slot = func_ov000_021bbe8c(args, 4);

    if (slot < 6) {
        Ov000PartyStats *stats = func_ov000_021da838(slot);
        Ov000PartyInfo *info = func_ov000_021da824(slot);
        func_ov000_021bbec0(args, 3, stats->unk_10 >> 4);
        func_ov000_021bbec0(args, 2, info->unk_00);
        func_ov000_021bbec0(args, 1, stats->unk_14 >> 4);
        func_ov000_021bbec0(args, 0, info->unk_08);
    }
    return 0;
}

s32 ScriptSys_ModifyPartyHpMp(s32 *args) {
    s32 target = func_ov000_021bbe8c(args, 2);
    u16 hpDelta = func_ov000_021bbe8c(args, 1);
    u16 mpDelta = func_ov000_021bbe8c(args, 0);
    Ov000Actor *actor;

    if (target == -2) {
        func_ov000_021dabbc(hpDelta, mpDelta);
        return 0;
    }
    actor = func_ov000_021e80b4(target);
    if (actor == NULL) {
        return 0;
    }
    if (actor->unk_64 < 6) {
        func_ov000_021dabb0(actor->unk_64, hpDelta, mpDelta);
    }
    return 0;
}

s32 ScriptSys_AddPartyMember(s32 *args) {
    s16 charId = func_ov000_021bbe8c(args, 0);

    if (charId == -1) {
        charId = g_GameState.flags.bits.heroGender + 1;
    }
    if (charId != 0 && charId < 30) {
        if (func_ov000_021da7e4((u16)charId) == -1) {
            func_ov000_021d8bd0((u16)charId);
            func_ov000_021d8180();
        }
    }
    return 0;
}

s32 ScriptSys_RemovePartyMember(s32 *args) {
    s16 charId = func_ov000_021bbe8c(args, 0);
    s32 slot;

    if (charId == -1) {
        charId = g_GameState.flags.bits.heroGender + 1;
    }
    if (charId != 0 && charId < 30) {
        slot = func_ov000_021da7e4((u16)charId);
        if (slot != -1) {
            func_ov000_021d8470((u16)slot);
            func_ov000_021d8180();
        }
    }
    return 0;
}

s32 ScriptSys_SetPartyMemberSpawn(s32 *args) {
    s16 charId;
    u16 slot;
    Ov000PosPair pos;
    u16 dir;

    slot = func_ov000_021bbe8c(args, 4);
    charId = func_ov000_021bbe8c(args, 3);

    pos.x = func_ov000_021bbe8c(args, 2);
    pos.y = func_ov000_021bbe8c(args, 1);
    dir = func_ov000_021bbe8c(args, 0);
    if (charId == -1) {
        charId = g_GameState.flags.bits.heroGender + 1;
    }
    pos.x += 8;
    pos.y += 16;
    if (slot < 6) {
        func_ov000_021d8f80(slot, (u16)charId, dir, &pos);
    }
    return 0;
}

s32 ScriptSys_SetLightDarkPhase(s32 *args) {
    u16 phase = func_ov000_021bbe8c(args, 1);
    u16 apply = func_ov000_021bbe8c(args, 0);
    u16 prevPhase;

    if (phase < 2) {
        prevPhase = g_GameState.flags.bits.lightDarkPhase;
        if (prevPhase != phase && apply != 0) {
            data_ov000_02385360.flags_910.bit0 = 1;
            g_GameState.flags.bits.lightDarkPhase = !g_GameState.flags.bits.lightDarkPhase;
            data_0217f760.unk_0C = Field_GetLightDarkPhase();
            data_0217f760.unk_0E = Map_GetEffectiveLightDarkPhase();
            func_ov000_021f2ed8();
            data_ov000_02385360.flags_910.bit0 = 0;
            func_ov000_021b62a8(func_ov000_021b5b94(data_0217f760.mapId), data_ov000_02311564);
            func_02002f34(data_ov000_02200428, data_02153660.unk_30, 0, 0x1C0);
            if (((ScriptVMContextBits *)&data_02183260)->state == 4) {
                Mem_Copy(data_ov000_02204b28, data_0218454c, 0x1C0);
            }
            if (data_0217f660.flags_12C.bit0 && data_02153660.flags_00.bits.bits24_25 == 1) {
                func_ov000_021b6258(func_ov000_021b5b94(data_0217f760.unk_0A), data_ov000_02311964);
                func_02002f34(data_ov000_02204f44, data_02153660.unk_34, 0, 0x1C0);
                if (((ScriptVMContextBits *)&data_02183260)->state == 4) {
                    Mem_Copy(data_ov000_02209644, data_0218494c, 0x1C0);
                }
            }
        }
        if (prevPhase == phase && apply != 0 &&
            data_02153660.flags_00.bits.bits26_27 == 1 &&
            data_0217d860.flags_1A.bit3) {
            data_0217d860.flags_1A.bit3 = 0;
        }
        Field_SetLightDarkPhase(phase, apply);
        if (apply != 0) {
            data_0217f760.unk_0C = Field_GetLightDarkPhase();
            data_0217f760.unk_0E = Map_GetEffectiveLightDarkPhase();
        }
    }
    data_ov000_02385360.flags_910.bit2 = 0;
    return 0;
}

s32 ScriptSys_GetLightDarkPhase(void) {
    func_ov000_021bbe98(Field_GetLightDarkPhase());
    return 0;
}

s32 ScriptSys_GetPlayTimeSeconds(void) {
    func_ov000_021bbe98(g_GameState.playTimeFrames / 60);
    return 0;
}

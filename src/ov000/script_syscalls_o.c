/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "gfx.h"
#include "script.h"
#include "game_state.h"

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

extern u8 g_FieldMainPalBackup[];
extern u8 g_FieldSubPalBackup[];
extern u8 g_FieldMainPalWork[];
extern u8 g_FieldSubPalWork[];
extern u8 data_ov000_02311564[];
extern u8 data_ov000_02311964[];

extern void *func_ov000_021b5b94(u16 mapId);
extern void func_ov000_021b6258(const void *info, void *dst);
extern void func_ov000_021b62a8(const void *info, void *dst);
extern u16 Map_GetEffectiveLightDarkPhase(void);
extern u16 Field_GetLightDarkPhase(void);
extern void Field_SetLightDarkPhase(u16 phase, u16 arg1);
extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern void func_ov000_021bbec0(s32 *args, s32 index, s32 val);
extern void Field_CopyScriptGfxState(void);
extern void Party_RemoveMember(u16 slot);
extern void Field_AddPartyMemberActor(u16 charId);
extern void Field_SetPartySlotState(u16 slot, u16 charId, u16 dir, Vec2s *pos);
extern s32 FieldParty_FindMemberSlot(u16 charId);
extern Ov000PartyInfo *Party_GetStatsCache(u16 slot);
extern Ov000PartyStats *FieldParty_GetCharacter(u16 slot);
extern void FieldParty_ApplySlotHpMpDelta(u16 slot, u16 hpDelta, u16 mpDelta);
extern void FieldParty_ApplyAllHpMpDelta(u16 hpDelta, u16 mpDelta);
extern void Field_SyncPartyHpMpFromEquip(u16 mode);
extern FieldActor *func_ov000_021e80b4(s32 index);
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
    func_ov000_021bbe98(g_FieldWarpState.unk_8C);
    return 0;
}

s32 ScriptSys_IsPartyMember(s32 *args) {
    s16 charId = func_ov000_021bbe8c(args, 0);

    if (charId == -1) {
        charId = g_GameState.flags.bits.heroGender + 1;
    }
    if (charId != 0 && charId < 30) {
        if (FieldParty_FindMemberSlot((u16)charId) != -1) {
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
        func_ov000_021bbe98(FieldParty_FindMemberSlot((u16)charId));
    } else {
        func_ov000_021bbe98(-1);
    }
    return 0;
}

s32 ScriptSys_RestorePartyHpMp(s32 *args) {
    u16 mode = func_ov000_021bbe8c(args, 0);

    if (mode < 3) {
        Field_SyncPartyHpMpFromEquip(mode);
    }
    return 0;
}

s32 ScriptSys_GetPartyMemberHpMp(s32 *args) {
    u16 slot = func_ov000_021bbe8c(args, 4);

    if (slot < 6) {
        Ov000PartyStats *stats = FieldParty_GetCharacter(slot);
        Ov000PartyInfo *info = Party_GetStatsCache(slot);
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
    FieldActor *actor;

    if (target == -2) {
        FieldParty_ApplyAllHpMpDelta(hpDelta, mpDelta);
        return 0;
    }
    actor = func_ov000_021e80b4(target);
    if (actor == NULL) {
        return 0;
    }
    if (actor->unk_64 < 6) {
        FieldParty_ApplySlotHpMpDelta(actor->unk_64, hpDelta, mpDelta);
    }
    return 0;
}

s32 ScriptSys_AddPartyMember(s32 *args) {
    s16 charId = func_ov000_021bbe8c(args, 0);

    if (charId == -1) {
        charId = g_GameState.flags.bits.heroGender + 1;
    }
    if (charId != 0 && charId < 30) {
        if (FieldParty_FindMemberSlot((u16)charId) == -1) {
            Field_AddPartyMemberActor((u16)charId);
            Field_CopyScriptGfxState();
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
        slot = FieldParty_FindMemberSlot((u16)charId);
        if (slot != -1) {
            Party_RemoveMember((u16)slot);
            Field_CopyScriptGfxState();
        }
    }
    return 0;
}

s32 ScriptSys_SetPartyMemberSpawn(s32 *args) {
    s16 charId;
    u16 slot;
    Vec2s pos;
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
        Field_SetPartySlotState(slot, (u16)charId, dir, &pos);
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
            g_FieldWorkState.flags_910.bits.bit0 = 1;
            g_GameState.flags.bits.lightDarkPhase = !g_GameState.flags.bits.lightDarkPhase;
            g_FieldMapState.unk_0C = Field_GetLightDarkPhase();
            g_FieldMapState.unk_0E = Map_GetEffectiveLightDarkPhase();
            func_ov000_021f2ed8();
            g_FieldWorkState.flags_910.bits.bit0 = 0;
            func_ov000_021b62a8(func_ov000_021b5b94(g_FieldMapState.mapId), data_ov000_02311564);
            func_02002f34(g_FieldMainBgWork, g_FieldGfxState.unk_30, 0, 0x1C0);
            if (((ScriptVMContextBits *)&g_ScriptVM)->state == 4) {
                Mem_Copy(g_FieldMainPalWork, g_FieldMainPalBackup, 0x1C0);
            }
            if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
                func_ov000_021b6258(func_ov000_021b5b94(g_FieldMapState.subMapId), data_ov000_02311964);
                func_02002f34(g_FieldSubBgWork, g_FieldGfxState.unk_34, 0, 0x1C0);
                if (((ScriptVMContextBits *)&g_ScriptVM)->state == 4) {
                    Mem_Copy(g_FieldSubPalWork, g_FieldSubPalBackup, 0x1C0);
                }
            }
        }
        if (prevPhase == phase && apply != 0 &&
            g_FieldGfxState.flags_00.bits.bits26_27 == 1 &&
            g_FieldFadeState.flags_1A.bits.bit3) {
            g_FieldFadeState.flags_1A.bits.bit3 = 0;
        }
        Field_SetLightDarkPhase(phase, apply);
        if (apply != 0) {
            g_FieldMapState.unk_0C = Field_GetLightDarkPhase();
            g_FieldMapState.unk_0E = Map_GetEffectiveLightDarkPhase();
        }
    }
    g_FieldWorkState.flags_910.bits.bit2 = 0;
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

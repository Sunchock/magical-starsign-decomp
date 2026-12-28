/* Reverse emission order for mwccarm 1.2/sp4 */
#include "types.h"
#include "arm9_common.h"
#include "character.h"
#include "equip_stats.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"
#include "field_dialog.h"
#include "gfx.h"
#include "script.h"
#include "game_state.h"

typedef union MagicSlotBits {
    u32 raw;
    struct {
        u32 bit0 : 1;
        u32 bit1 : 1;
        u32 unk_02 : 5;
        u32 element : 3;
        u32 rest : 22;
    } bits;
} MagicSlotBits;

typedef struct Ov000GfxStateBackup {
    /* 0x00000 */ u8 unk_00[0x2EA84];
    /* 0x2EA84 */ u8 battleFormationBackup[BATTLE_FORMATION_SLOTS];
} Ov000GfxStateBackup;

extern void func_02003f58(void);

extern s32 func_ov000_021bbe8c(s32 *args, s32 index);
extern void func_ov000_021bbe98(s32 val);
extern void func_ov000_021bbec0(s32 *args, s32 index, s32 val);
extern void Field_CopyScriptGfxState(void);
extern void Field_RespawnPartyActors(u16 arg0);
extern s32 FieldParty_FindMemberSlot(s32 arg0);
extern EquipTargetStats *Party_GetStatsCache(s32 slot);
extern Character *FieldParty_GetCharacter(s32 slot);

s32 ScriptSys_SetAuxFlagD(s32 *args);
s32 ScriptSys_GetAuxFlagD(s32 *args);
s32 ScriptSys_GetHeroGenderAndElement(s32 *args);
s32 ScriptSys_SetMagicSlotState(s32 *args);
s32 ScriptSys_GetMagicSlotState(s32 *args);
s32 ScriptSys_BackupRestoreFormation(s32 *args);
s32 ScriptSys_SetHeroElement(s32 *args);
s32 ScriptSys_RecruitPartyMember(s32 *args);
s32 ScriptSys_WaitSeconds(s32 *args);
s32 ScriptSys_UnlockMagicSlot(s32 *args);
s32 ScriptSys_SetPartyMemberHpMp(s32 *args);

s32 ScriptSys_SetAuxFlagD(s32 *args) {
    u16 flagId = func_ov000_021bbe8c(args, 1);
    u16 value = func_ov000_021bbe8c(args, 0) & 1;

    if (flagId < 0x400) {
        AuxFlagD_SetBit(flagId, value);
    }
    return 0;
}

s32 ScriptSys_GetAuxFlagD(s32 *args) {
    u16 flagId = func_ov000_021bbe8c(args, 0);

    if (flagId < 0x400) {
        func_ov000_021bbe98(AuxFlagD_GetBit(flagId));
    }
    return 0;
}

s32 ScriptSys_GetHeroGenderAndElement(s32 *args) {
    func_ov000_021bbec0(args, 1, g_GameState.flags.bits.heroGender);
    func_ov000_021bbec0(args, 0, g_GameState.flags.bits.heroElement);
    return 0;
}

s32 ScriptSys_SetMagicSlotState(s32 *args) {
    u16 slot = func_ov000_021bbe8c(args, 1);
    u16 mode = func_ov000_021bbe8c(args, 0);

    if (slot < 7) {
        switch (mode) {
        case 0:
            ((MagicSlotBits *)g_MagicSlots)[slot].bits.bit0 = 0;
            ((MagicSlotBits *)g_MagicSlots)[slot].bits.bit1 = 0;
            ((MagicSlotBits *)g_MagicSlots)[slot].bits.element = 0;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            ((MagicSlotBits *)g_MagicSlots)[slot].bits.bit0 = 1;
            ((MagicSlotBits *)g_MagicSlots)[slot].bits.bit1 = 0;
            ((MagicSlotBits *)g_MagicSlots)[slot].bits.element = mode;
            break;
        case 7:
            ((MagicSlotBits *)g_MagicSlots)[slot].bits.bit0 = 1;
            ((MagicSlotBits *)g_MagicSlots)[slot].bits.bit1 = 1;
            ((MagicSlotBits *)g_MagicSlots)[slot].bits.element = 7;
            break;
        }
    }
    return 0;
}

s32 ScriptSys_GetMagicSlotState(s32 *args) {
    u16 slot = func_ov000_021bbe8c(args, 0);

    if (slot < 7) {
        MagicSlotBits *slots = (MagicSlotBits *)g_MagicSlots;
        if (!slots[slot].bits.bit0) {
            func_ov000_021bbe98(0);
        } else if (!slots[slot].bits.bit1) {
            func_ov000_021bbe98(slots[slot].bits.element);
        } else {
            func_ov000_021bbe98(7);
        }
    }
    return 0;
}

s32 ScriptSys_BackupRestoreFormation(s32 *args) {
    u16 mode = func_ov000_021bbe8c(args, 0);

    if (mode != 0) {
        u16 i = 0;
        do {
            g_GameState.battleFormation[i] = ((Ov000GfxStateBackup *)&g_FieldGfxState)->battleFormationBackup[i];
            i++;
        } while (i < 8);
    } else {
        u16 i = 0;
        do {
            ((Ov000GfxStateBackup *)&g_FieldGfxState)->battleFormationBackup[i] = g_GameState.battleFormation[i];
            i++;
        } while (i < 8);
    }
    return 0;
}

s32 ScriptSys_SetHeroElement(s32 *args) {
    u16 val = func_ov000_021bbe8c(args, 0);
    Character *hero = FieldParty_GetCharacter(0);

    if (val == 0) {
        g_GameState.flags.bits.heroElement = 0;
        hero->flags.bits.element = 5;
    } else if (val == 1) {
        g_GameState.flags.bits.heroElement = 1;
        hero->flags.bits.element = 6;
    }
    return 0;
}

s32 ScriptSys_RecruitPartyMember(s32 *args) {
    s16 val = func_ov000_021bbe8c(args, 0);

    if (val == -1) {
        val = g_GameState.flags.bits.heroGender + 1;
    }
    if (val != 0 && val < 0x1E) {
        u16 id = val;
        if (FieldParty_FindMemberSlot(id) == -1) {
            Field_RespawnPartyActors(id);
            Field_CopyScriptGfxState();
        }
    }
    return 0;
}

s32 ScriptSys_WaitSeconds(s32 *args) {
    u16 i;
    s32 frames = (u16)func_ov000_021bbe8c(args, 0) * 60;

    for (i = 0; i < frames; i++) {
        func_02003f58();
    }
    return 0;
}

s32 ScriptSys_UnlockMagicSlot(s32 *args) {
    u16 mode = func_ov000_021bbe8c(args, 0);
    s32 slot = -1;

    switch (mode) {
    case 0: {
        u16 i;
        slot = (s16)HW_DivMod(LCG_Next(), 5);
        i = 0;
        do {
            if (!((MagicSlotBits *)g_MagicSlots)[slot].bits.bit0) {
                break;
            }
            slot = (s16)(slot + 1);
            if (slot >= 5) {
                slot = 0;
            }
            i++;
        } while (i < 5);
        break;
    }
    case 1:
        if (!g_GameState.flags.bits.heroElement) {
            slot = 6;
        } else {
            slot = 5;
        }
        break;
    }

    if (slot != -1) {
        MagicSlotBits *slots = (MagicSlotBits *)g_MagicSlots;
        if (!slots[slot].bits.bit0) {
            slots[slot].bits.bit0 = 1;
            slots[slot].bits.bit1 = 0;
            slots[slot].bits.element = 1;
        }
        func_ov000_021bbe98(1);
    } else {
        func_ov000_021bbe98(0);
    }
    return 0;
}

s32 ScriptSys_SetPartyMemberHpMp(s32 *args) {
    u16 slot = func_ov000_021bbe8c(args, 2);
    s32 hp = func_ov000_021bbe8c(args, 1);
    s32 mp = func_ov000_021bbe8c(args, 0);

    if (slot < 6) {
        Character *ch = FieldParty_GetCharacter(slot);
        EquipTargetStats *stats = Party_GetStatsCache(slot);
        if (hp > 0) {
            ch->hpQ4 = hp << 4;
        }
        if (mp > 0) {
            ch->mpQ4 = mp << 4;
        }
        if (ch->hpQ4 >> 4 > stats->hp) {
            ch->hpQ4 = stats->hp << 4;
        }
        if (ch->mpQ4 >> 4 > stats->mp) {
            ch->mpQ4 = stats->mp << 4;
        }
    }
    return 0;
}

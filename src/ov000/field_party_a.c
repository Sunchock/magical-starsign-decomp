/* Reverse emission order for mwccarm 1.2/sp4 */

#include "arm9_common.h"
#include "character.h"
#include "field_actor.h"
#include "field_core.h"
#include "field_map.h"
#include "game_state.h"
#include "script.h"
#include "types.h"

extern FieldActor *func_ov000_021e8194(u16 index);
extern Character *FieldParty_GetCharacter(s32 slot);
extern void Party_RecalcAllWarpStats_Thunk(void *arg0);
extern void FieldActor_InitAllGfx(void);

extern FieldActor data_0217f790[];
extern FieldActor data_02180aa8[];
extern u8 data_ov000_02204d28[];
extern u8 data_0218474c[];
extern u8 data_ov000_02209844[];
extern u8 data_02184b4c[];
extern u8 g_PartyMemberIds[];
extern u8 g_BattleFormation[];
extern u8 g_PartyStatsCache[];

typedef struct FieldGfxPartyBlock {
    u8 unk_00[0x2EA7E];
    u8 unk_2EA7E[6];
} FieldGfxPartyBlock;

#define g_FieldPartyOrder (((FieldGfxPartyBlock *)&g_FieldGfxState)->unk_2EA7E)

void Party_RemoveFromFieldOrder(u32 charId);
void Party_RemoveFromBattleFormation(u32 slot);

u16 Party_InsertMemberId(u8 charId) {
    u16 insertIdx;
    u16 i;
    u16 ret;
    u8 arr[6];

    i = 0;
    insertIdx = 0;
    do {
        arr[i] = 0;
        i++;
    } while (i < 6);

    i = 0;
    while (i < g_FieldWarpState.unk_8C) {
        if (FieldParty_GetCharacter(i)->charId >= 8) {
            break;
        }
        arr[insertIdx] = g_GameState.partyMemberIds[i];
        i++;
        insertIdx++;
    }

    ret = insertIdx;
    arr[insertIdx++] = charId;
    for (; i < g_FieldWarpState.unk_8C; i++) {
        arr[insertIdx++] = g_GameState.partyMemberIds[i];
    }

    i = 0;
    do {
        g_FieldPartyOrder[i] = arr[i];
        g_GameState.partyMemberIds[i] = g_FieldPartyOrder[i];
        i++;
    } while (i < 6);

    return ret;
}

void Party_RemoveMember(s32 slot) {
    u8 tmpPartyIds[6];
    u32 savedUnk40[6];
    u8 *memberSlot;
    u8 *buf;
    u8 *dst;
    u16 i;
    u16 j;

    if (g_FieldWarpState.unk_8C <= 1) {
        return;
    }

    memberSlot = &g_PartyMemberIds[slot];
    Party_RemoveFromFieldOrder(*memberSlot);
    Party_RemoveFromBattleFormation(slot);
    buf = (u8 *)Heap_Alloc(sizeof(FieldActor) * 6);

    i = 0;
    j = 0;
    do {
        savedUnk40[i] = *(u32 *)&func_ov000_021e8194(i)->unk_3C[4];
        tmpPartyIds[i] = 0;
        i++;
    } while (i < 6);

    *memberSlot = 0;
    g_FieldWarpState.unk_8C = 0;
    dst = buf;
    do {
        u8 id = g_GameState.partyMemberIds[j];
        if (id != 0) {
            FieldActor *actor;
            tmpPartyIds[g_FieldWarpState.unk_8C] = id;
            actor = func_ov000_021e8194(j);
            actor->unk_64 = g_FieldWarpState.unk_8C;
            *(u32 *)&actor->unk_3C[4] = savedUnk40[g_FieldWarpState.unk_8C];
            Mem_Copy(actor, dst, sizeof(FieldActor));
            dst += sizeof(FieldActor);
            g_FieldWarpState.unk_8C++;
        }
        j++;
    } while (j < 6);

    i = 0;
    do {
        g_GameState.partyMemberIds[i] = tmpPartyIds[i];
        i++;
    } while (i < 6);

    Mem_Zero(data_0217f790, sizeof(FieldActor) * 6);
    Mem_Copy(buf, data_0217f790, g_FieldWarpState.unk_8C * sizeof(FieldActor));
    if (g_FieldCtrlState.flags_12C.bits.bit0 && g_FieldGfxState.flags_00.bits.bits24_25 == 1) {
        Mem_Zero(data_02180aa8, sizeof(FieldActor) * 6);
        Mem_Copy(buf, data_02180aa8, g_FieldWarpState.unk_8C * sizeof(FieldActor));
    }
    Heap_Free(buf);
    Party_RecalcAllWarpStats_Thunk(g_PartyStatsCache);
    FieldActor_InitAllGfx();
}

void Party_RemoveFromFieldOrder(u32 charId) {
    u16 dstIdx;
    u16 i;
    u8 arr[6];

    i = 0;
    dstIdx = 0;
    do {
        arr[i] = dstIdx;
        i++;
    } while (i < 6);

    i = dstIdx;
    do {
        u8 id = g_FieldPartyOrder[i];
        if (charId != id) {
            arr[dstIdx] = id;
            dstIdx++;
        }
        i++;
    } while (i < 6);

    i = 0;
    do {
        g_FieldPartyOrder[i] = arr[i];
        i++;
    } while (i < 6);
}

void Party_AddToBattleFormation(u8 slot) {
    u16 i;

    i = 0;
    do {
        if (g_GameState.battleFormation[i] == 0xFF) {
            g_BattleFormation[i] = slot;
            return;
        }
        i++;
    } while (i < 4);

    i = 4;
    do {
        if (g_GameState.battleFormation[i] == 0xFF) {
            g_BattleFormation[i] = slot;
            return;
        }
        i++;
    } while (i < 8);
}

void Party_RemoveFromBattleFormation(u32 slot) {
    u16 backCount;
    u16 frontCount;
    u16 i;
    u16 front[4];
    u16 back[4];

    backCount = 0;
    frontCount = 0;
    i = 0;
    do {
        front[i] = 0xFF;
        back[i] = 0xFF;
        i++;
    } while (i < 4);

    i = 0;
    do {
        u8 val = g_GameState.battleFormation[i];
        if (slot != val) {
            if (i < 4) {
                front[frontCount] = val;
                if (front[frontCount] != 0xFF && slot < front[frontCount]) {
                    front[frontCount]--;
                }
                frontCount++;
            } else {
                back[backCount] = val;
                if (back[backCount] != 0xFF && slot < back[backCount]) {
                    back[backCount]--;
                }
                backCount++;
            }
        }
        i++;
    } while (i < 8);

    i = 0;
    do {
        g_GameState.battleFormation[i] = (u8)front[i];
        g_GameState.battleFormation[i + 4] = (u8)back[i];
        i++;
    } while (i < 4);
}

void Field_CopyScriptGfxState(void) {
    if (((ScriptVMContextBits *)&g_ScriptVM)->state != 4) {
        return;
    }
    if (g_FieldGfxState.flags_00.bits.bits26_27 == 0) {
        g_FieldMapRenderState.flags_1F4 |= 4;
    }
    Mem_Copy(data_ov000_02204d28, data_0218474c, 0x180);
    if (g_FieldCtrlState.flags_12C.bits.bit0) {
        Mem_Copy(data_ov000_02209844, data_02184b4c, 0x180);
    }
}

/* Reverse emission order for mwccarm 1.2/sp4 */

#include "types.h"
#include "arm9_common.h"
#include "game_state.h"
#include "field_core.h"
#include "field_map.h"
#include "field_actor.h"

typedef struct FieldObjectTrigger {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 type : 4;
            u32 bits5_6 : 2;
            u32 mode : 5;
            u32 eventId : 9;
            u32 count : 7;
            u32 bits28_31 : 4;
        } bits;
    } flags_00;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u8 unk_0E[0x0A];
    /* 0x18 */ u16 unk_18;
    /* 0x1A */ u16 flags_1A;
} FieldObjectTrigger;

void Field_TickFlaggedMapSlot(void);
void Field_EnterEventMode(u16 arg0);
void func_ov000_021acc9c(u16 arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4, s32 arg5);
u16 func_ov000_021e7f78(void *actor);
void func_ov000_021ead70(FieldActor *actor, u16 targetId, u16 arg2);
void func_ov000_021eb278(FieldActor *actor, u16 arg1, u16 arg2);
void Field_ResetEventFadeState(s32 arg0);
void FieldEvent_GiveItem(void *obj, s32 itemId, u16 count, s32 arg3);
void FieldEvent_GiveMoney(void *obj, u16 amount);

void func_ov000_021cf1d4(s32 arg0, u32 arg1, u16 arg2) {
    if (g_FieldState.flags_CB0.bits.bit0) {
        return;
    }
    if (arg1 >= 7) {
        return;
    }

    g_FieldState.flags_CB0.bits.bit2 = 0;
    g_FieldState.flags_CB0.bits.bit5 = 0;
    g_FieldState.flags_CB0.bits.bit6 = 0;

    g_FieldEventState.speakerActorIdx = -1;
    g_FieldEventState.unk_8A = -1;
    g_FieldEventState.unk_8C = -1;
    g_FieldEventState.unk_8E = g_FieldMapState.mapId;
    g_FieldEventState.unk_92 = arg2;
    g_FieldEventState.unk_94 = 0;
    g_FieldEventState.unk_98 = 0;

    g_FieldState.flags_CB0.bits.bit9 = 0;
    g_FieldState.unk_CA8 = 0xFFFFFFFF;

    switch (arg1) {
    case 0:
    case 1:
        Field_EnterEventMode(0);
        Field_TickFlaggedMapSlot();
        break;
    }

    if (g_FieldState.flags_CB0.bits.bit0) {
        Field_ResetEventFadeState(1);
    }
}

void Field_TriggerActorEvent(FieldActor *actor, u32 arg1, s32 arg2, s32 arg3, u32 arg4) {
    u16 dir;

    if (g_FieldState.flags_CB0.bits.bit0) {
        return;
    }
    if (arg1 == 0) {
        return;
    }
    if (arg1 >= 2) {
        return;
    }
    if (actor->flags_A8.bit5 || actor->flags_A8.bit10) {
        arg3 = 0;
    }

    g_FieldEventState.speakerActorIdx = actor->unk_64;
    g_FieldState.flags_CB0.bits.bit2 = 0;
    g_FieldState.flags_CB0.bits.bit5 = g_FieldGfxState.flags_00.bits.bit7;
    g_FieldState.flags_CB0.bits.bit6 = arg4;

    g_FieldEventState.unk_8A = -1;
    g_FieldEventState.unk_8C = -1;
    g_FieldEventState.unk_8E = g_FieldMapState.mapId;
    g_FieldEventState.unk_92 = arg2;
    g_FieldEventState.unk_94 = 0;
    g_FieldEventState.unk_98 = 0;

    g_FieldState.flags_CB0.bits.bit9 = 0;
    g_FieldState.unk_CA8 = 0xFFFFFFFF;

    if (arg3 != 0) {
        dir = func_ov000_021e7f78(actor);
        g_FieldState.flags_CB0.bits.bits10_13 = dir;
        func_ov000_021ead70(actor, 0, 0);
        func_ov000_021eb278(actor, 0, actor->flags_A8.bits2_4);
    }

    actor->flags_A8.bit24 = 1;

    if (arg1 == 1) {
        Field_EnterEventMode(0);
        Field_TickFlaggedMapSlot();
    }

    if (g_FieldState.flags_CB0.bits.bit0) {
        if (g_FieldGfxState.flags_00.bits.bit29 && arg2 == 0) {
            Field_ResetEventFadeState(0);
            return;
        }
        Field_ResetEventFadeState(1);
    }
}

void func_ov000_021cef60(s32 arg0, u32 arg1, u16 arg2) {
    if (g_FieldState.flags_CB0.bits.bit0) {
        return;
    }
    if (arg1 >= 7) {
        return;
    }

    g_FieldState.flags_CB0.bits.bit2 = 1;
    g_FieldState.flags_CB0.bits.bit5 = 0;
    g_FieldState.flags_CB0.bits.bit6 = 0;

    g_FieldEventState.speakerActorIdx = -1;
    g_FieldEventState.unk_8A = -1;
    g_FieldEventState.unk_8C = -1;
    g_FieldEventState.unk_8E = g_FieldMapState.mapId;
    g_FieldEventState.unk_92 = arg2;
    g_FieldEventState.unk_94 = 0;
    g_FieldEventState.unk_98 = 0;

    g_FieldState.flags_CB0.bits.bit9 = 0;
    g_FieldState.unk_CA8 = 0xFFFFFFFF;

    if (arg1 == 0) {
        Field_EnterEventMode(0);
        Field_TickFlaggedMapSlot();
    }

    if (g_FieldState.flags_CB0.bits.bit0) {
        Field_ResetEventFadeState(0);
    }
}

void Field_TriggerObjectEvent(FieldObjectTrigger *obj) {
    if (g_FieldState.flags_CB0.bits.bit0) {
        return;
    }
    if (obj->flags_00.bits.mode >= 2) {
        return;
    }

    g_FieldState.flags_CB0.bits.bit2 = 0;
    g_FieldEventState.speakerActorIdx = -1;
    g_FieldEventState.unk_8A = -1;
    g_FieldEventState.unk_8C = -1;
    g_FieldEventState.unk_8E = g_FieldMapState.mapId;
    g_FieldState.flags_CB0.bits.bit5 = 0;
    g_FieldState.flags_CB0.bits.bit6 = 0;
    g_FieldState.flags_CB0.bits.bit9 = 0;
    g_FieldEventState.unk_92 = obj->flags_00.bits.eventId;
    g_FieldEventState.unk_94 = 0;
    g_FieldEventState.unk_98 = 0;
    g_FieldState.unk_CA8 = 0xFFFFFFFF;
    g_FieldState.flags_CB0.bits.bit1 = 1;

    obj->flags_1A |= 0x10;
    obj->flags_1A |= 0x40;
    obj->unk_18 = 0;

    AuxFlagD_SetBit(obj->unk_0C, 1);

    g_FieldEventState.unk_A4 = obj->flags_00.bits.type;
    g_FieldEventState.unk_9E = obj->unk_08;
    g_FieldEventState.unk_A0 = obj->flags_00.bits.count;
    g_FieldEventState.unk_A2 = obj->unk_0A;

    switch (obj->flags_00.bits.mode) {
    case 0:
        switch (obj->flags_00.bits.type) {
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            func_020060fc(4, 0x79);
            break;
        default:
            func_020060fc(4, 0xB4);
            break;
        }
        FieldEvent_GiveItem(obj, obj->unk_08, obj->flags_00.bits.count, 1);
        Field_EnterEventMode(6);
        break;
    case 1:
        func_020060fc(4, 0xB4);
        FieldEvent_GiveMoney(obj, obj->unk_0A);
        Field_EnterEventMode(6);
        break;
    }

    if (g_FieldState.flags_CB0.bits.bit0) {
        Field_ResetEventFadeState(1);
        switch (obj->flags_00.bits.type) {
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            if (g_FieldEventState.unk_92 != 0x12) {
                func_ov000_021acc9c(obj->unk_06, obj->unk_07, 1, 1, 1, 0);
            }
            StoryFlag_Set(100, 1);
            StoryFlag_Set(0x65, 1);
            break;
        default:
            StoryFlag_Set(100, 0);
            StoryFlag_Set(0x65, 0);
            break;
        }
    }
}

void func_ov000_021cec18(s32 arg0, u32 arg1, u16 arg2, u16 arg3, u32 arg4) {
    if (g_FieldState.flags_CB0.bits.bit0) {
        return;
    }
    if (arg1 >= 7) {
        return;
    }

    g_FieldState.flags_CB0.bits.bit2 = 0;
    g_FieldState.flags_CB0.bits.bit5 = 0;
    g_FieldState.flags_CB0.bits.bit6 = 0;
    g_FieldState.flags_CB0.bits.bit9 = arg4;

    g_FieldEventState.speakerActorIdx = -1;
    g_FieldEventState.unk_8A = -1;
    g_FieldEventState.unk_8C = -1;
    g_FieldEventState.unk_8E = g_FieldMapState.mapId;
    g_FieldEventState.unk_92 = arg3;
    g_FieldEventState.unk_94 = 0;
    g_FieldEventState.unk_98 = arg2;
    g_FieldState.unk_CA8 = 0xFFFFFFFF;

    switch (arg1) {
    case 0:
    case 1:
        Field_EnterEventMode(6);
        break;
    }

    if (g_FieldState.flags_CB0.bits.bit0) {
        Field_ResetEventFadeState(1);
    }
}

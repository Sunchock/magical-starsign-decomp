#include "game_state.h"

#ifdef __cplusplus
extern "C" {
#endif
extern const u8 data_0202d110[];
extern u8 data_02074790[];
extern u8 g_StoryFlags[STORY_FLAGS_BYTES];
extern u8 g_EventVars[EVENT_VARS_BYTES];
extern u8 data_02075410[];
extern u8 data_02075450[];
extern u8 data_02075490[];
extern u8 data_020758b3[];
#ifdef __cplusplus
}
#endif

void StoryFlag_Set(s32 flagId, s32 value) {
    s32 bit = flagId % 8;

    g_StoryFlags[flagId >> 3] &= ~(1 << bit);
    g_StoryFlags[flagId >> 3] |= (value & 1) << bit;

    if ((u32)flagId >= 550 && (u32)flagId <= 599) {
        Flag_RecordTriggeredEvent((u16)(flagId - 550));
    }
}

void EventVar_SetNibble(s32 varId, s32 value) {
    g_EventVars[varId >> 1] = ((varId & 1) != 0)
        ? ((g_EventVars[varId >> 1] & 0x0F) | (value << 4))
        : ((value & 0x0F) | (g_EventVars[varId >> 1] & 0xF0));
}

void AuxFlagB_SetByte(s32 index, s32 value) {
    data_02075410[index] = value;
}

void AuxFlagC_SetU16(s32 index, s32 value) {
    data_02075450[index * 2] = value;
    data_02075450[index * 2 + 1] = value >> 8;
}

void BitFlag_SetAux(s32 flagId, s32 value) {
    s32 bit = flagId % 8;

    data_02074790[flagId >> 3] &= ~(1 << bit);
    data_02074790[flagId >> 3] |= (value & 1) << bit;
}

u16 StoryFlag_Get(s32 flagId) {
    return (g_StoryFlags[flagId >> 3] >> (flagId & 7)) & 1;
}

u16 EventVar_GetNibble(s32 varId) {
    return (g_EventVars[varId >> 1] >> ((varId & 1) << 2)) & 0xF;
}

u8 AuxFlagB_GetByte(s32 index) {
    return data_02075410[index];
}

u16 AuxFlagC_GetU16(s32 index) {
    return data_02075450[index * 2] + (data_02075450[index * 2 + 1] << 8);
}

void AuxFlagD_SetBit(s32 flagId, s32 value) {
    s32 bit = flagId & 7;

    data_02075490[flagId >> 3] &= ~(1 << bit);
    data_02075490[flagId >> 3] |= (value & 1) << bit;
}

u16 AuxFlagD_GetBit(s32 flagId) {
    return (data_02075490[flagId >> 3] >> (flagId % 8)) & 1;
}

void Flag_RecordTriggeredEvent(u16 eventIndex) {
    u16 i;

    for (i = 0; i < TRIGGERED_EVENT_LOG_SIZE; i++) {
        u8 cur = g_GameState.triggeredEventLog[i];
        if (eventIndex == cur) {
            return;
        }
        if (cur == 0xFF) {
            data_020758b3[i] = eventIndex;
            return;
        }
    }
}

u8 GameState_GetDefaultTableByte(s32 index) {
    return data_0202d110[index];
}

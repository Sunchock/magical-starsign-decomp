#include "game_state.h"

#ifdef __cplusplus
extern "C" {
#endif
extern u8 g_StoryFlags[STORY_FLAGS_BYTES];
extern u8 g_EventVars[EVENT_VARS_BYTES];
#ifdef __cplusplus
}
#endif

u16 StoryFlag_Get(s32 flagId) {
    return (g_StoryFlags[flagId >> 3] >> (flagId & 7)) & 1;
}

u16 EventVar_GetNibble(s32 varId) {
    return (g_EventVars[varId >> 1] >> ((varId & 1) << 2)) & 0xF;
}

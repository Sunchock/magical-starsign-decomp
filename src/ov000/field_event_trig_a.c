/* Reverse emission order for mwccarm 1.2/sp4 */

#include "types.h"
#include "arm9_common.h"
#include "game_state.h"
#include "field_core.h"
#include "field_map.h"
#include "field_dialog.h"

void func_ov000_021eac2c(s32, s32, s32);
void Field_EnterEventMode(u16 arg0);
void func_ov000_021ed2d4(void);
void FieldEff_LoadObjPalette(s32 arg0);
void func_ov000_021ed60c(void);

void Field_ResetEventFadeState(s32 arg0);

void Field_TriggerEvent15(void) {
    if (g_FieldState.flags_CB0.bits.bit0) {
        return;
    }
    if (StoryFlag_Get(0x6E) == 0) {
        g_FieldState.flags_CB0.bits.bit2 = 0;
        g_FieldState.flags_CB0.bits.bit5 = 0;
        g_FieldEventState.speakerActorIdx = -1;
        g_FieldEventState.unk_8A = -1;
        g_FieldEventState.unk_8C = -1;
        g_FieldEventState.unk_8E = g_FieldMapState.mapId;
        g_FieldState.flags_CB0.bits.bit6 = 0;
        g_FieldEventState.unk_92 = 0x15;
        g_FieldEventState.unk_94 = 0;
        g_FieldEventState.unk_98 = 0;
        g_FieldState.flags_CB0.bits.bit9 = 0;
        g_FieldState.unk_CA8 = 0xFFFFFFFF;
        Field_EnterEventMode(6);
        if (g_FieldState.flags_CB0.bits.bit0) {
            Field_ResetEventFadeState(1);
            func_ov000_021ed2d4();
            StoryFlag_Set(0x6E, 1);
            FieldEff_LoadObjPalette(0x1F);
            g_FieldActiveObjState.flags_218 |= 0x80000;
        }
    }
}

void Field_TriggerEvent19(void) {
    if (g_FieldState.flags_CB0.bits.bit0) {
        return;
    }
    if (StoryFlag_Get(0x6F) == 0) {
        if (g_FieldSubState.flags_A64.bits.bit0 && g_FieldExitReason == 6) {
            return;
        }
        g_FieldState.flags_CB0.bits.bit2 = 0;
        g_FieldState.flags_CB0.bits.bit5 = 0;
        g_FieldEventState.speakerActorIdx = -1;
        g_FieldEventState.unk_8A = -1;
        g_FieldEventState.unk_8C = -1;
        g_FieldEventState.unk_8E = g_FieldMapState.mapId;
        g_FieldState.flags_CB0.bits.bit6 = 0;
        g_FieldEventState.unk_92 = 0x19;
        g_FieldEventState.unk_94 = 0;
        g_FieldEventState.unk_98 = 0;
        g_FieldState.flags_CB0.bits.bit9 = 0;
        g_FieldState.unk_CA8 = 0xFFFFFFFF;
        Field_EnterEventMode(6);
        if (g_FieldState.flags_CB0.bits.bit0) {
            Field_ResetEventFadeState(1);
            func_ov000_021ed2d4();
            StoryFlag_Set(0x6F, 1);
            FieldEff_LoadObjPalette(0x1E);
            g_FieldActiveObjState.flags_218 |= 0x100000;
        }
    }
}

void Field_TriggerEvent1A(void) {
    if (g_FieldState.flags_CB0.bits.bit0) {
        g_FieldActiveObjState.flags_218 |= 0x40000;
        return;
    }
    if (StoryFlag_Get(0x70) == 0) {
        if (g_FieldSubState.flags_A64.bits.bit0 && g_FieldExitReason == 6) {
            return;
        }
        g_FieldState.flags_CB0.bits.bit2 = 0;
        g_FieldState.flags_CB0.bits.bit5 = 0;
        g_FieldEventState.speakerActorIdx = -1;
        g_FieldEventState.unk_8A = -1;
        g_FieldEventState.unk_8C = -1;
        g_FieldEventState.unk_8E = g_FieldMapState.mapId;
        g_FieldState.flags_CB0.bits.bit6 = 0;
        g_FieldEventState.unk_92 = 0x1A;
        g_FieldEventState.unk_94 = 0;
        g_FieldEventState.unk_98 = 0;
        g_FieldState.flags_CB0.bits.bit9 = 0;
        g_FieldState.unk_CA8 = 0xFFFFFFFF;
        Field_EnterEventMode(6);
        if (g_FieldState.flags_CB0.bits.bit0) {
            Field_ResetEventFadeState(1);
            func_ov000_021ed2d4();
            StoryFlag_Set(0x70, 1);
            g_FieldActiveObjState.flags_218 |= 0x200000;
        }
    }
}

void Field_TriggerEvent1B(void) {
    if (g_FieldState.flags_CB0.bits.bit0) {
        return;
    }
    g_FieldState.flags_CB0.bits.bit2 = 0;
    g_FieldState.flags_CB0.bits.bit5 = 0;
    g_FieldState.flags_CB0.bits.bit6 = 0;
    g_FieldEventState.speakerActorIdx = -1;
    g_FieldEventState.unk_8A = -1;
    g_FieldEventState.unk_8C = -1;
    g_FieldEventState.unk_8E = g_FieldMapState.mapId;
    g_FieldEventState.unk_92 = 0x1B;
    g_FieldEventState.unk_94 = 0;
    g_FieldEventState.unk_98 = 0;
    g_FieldState.flags_CB0.bits.bit9 = 0;
    g_FieldState.unk_CA8 = 0xFFFFFFFF;
    Field_EnterEventMode(6);
    if (g_FieldState.flags_CB0.bits.bit0) {
        Field_ResetEventFadeState(1);
    }
}

void Field_ResetEventFadeState(s32 arg0) {
    if (arg0 != 0) {
        func_ov000_021eac2c(0, -1, 0);
        func_ov000_021eac2c(0, -1, 1);
    }
    *(u16 *)g_FieldWarpState.unk_90 = g_FieldWarpState.unk_8E;
    if (StoryFlag_Get(0x46F) == 0) {
        g_FieldWorkState.flags_910.bits.bit0 = g_FieldWorkState.flags_910.bits.bit1 = 0;
    }
    func_ov000_021ed60c();
}

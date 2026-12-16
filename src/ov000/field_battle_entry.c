/* Reverse emission order for mwccarm 1.2/sp4 */

#include "field_core.h"
#include "field_map.h"
#include "field_dialog.h"
#include "game_state.h"
#include "gfx.h"
#include "types.h"
#include "arm9_common.h"

typedef struct MapEventEntry {
    union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 bits1_22 : 22;
            u32 bit23 : 1;
            u32 bits24_30 : 7;
            u32 bit31 : 1;
        } bits;
    } flags;
    u32 unk_04;
    u32 unk_08;
} MapEventEntry;

extern u16 data_02072f20[];
extern u8 data_021822c4[];
extern u8 data_ov000_02209b60[];
extern u8 data_ov000_02225b60[];
extern u8 data_ov000_0220ad60[];
extern u8 data_ov000_0220ba4c[];
extern u8 data_ov000_021f7ba4[];
extern u8 g_FieldHdmaWork[];
extern MapEventEntry g_MapEventDataA[];
extern MapEventEntry g_MapEventDataB[];

extern u32 func_ov000_021e8194(s32);
extern u16 func_0200cccc(void);
extern void func_0200d0f4(void);
extern void func_0200d0dc(void);
extern void func_0200d0a4(void);
extern void func_ov000_021eac2c(s32, s32, s32);
extern void func_ov000_021e7fcc(u32, void *);
extern void Field_SyncAllPalettes(void);
extern void func_ov000_0219dd40(void *, s32);
extern void func_ov000_021a120c(FieldRect16 *, u16);
extern void func_ov000_021a1518(void *, s32);

void Field_StartBattle(s32 param_1, s16 param_2) {
    u32 r4;
    u16 warpBit;
    u16 gfxBit;
    u16 unk3e;
    u16 unk40;

    r4 = func_ov000_021e8194(0);
    g_Encounter.mapId = g_FieldMapState.mapId;
    *(s16 *)&g_Encounter.unk_08[0] = param_2;
    warpBit = (u16)(((u32)*(u16 *)&g_FieldWarpState.flags_98 << 29) >> 31);
    *(u16 *)&g_Encounter.unk_08[2] = warpBit;
    gfxBit = g_FieldGfxState.flags_00.bits.bit29;
    *(u16 *)&g_Encounter.unk_08[4] = gfxBit;
    g_Encounter.pad_15[0] = (u8)g_FieldMapState.unk_0C;

    if (param_1 == -1) {
        g_Encounter.mode = 0;
        g_Encounter.fixedId = 0;
        data_02072f20[0] = func_0200cccc();
        if (g_FieldGfxState.flags_00.bits.bits26_27 == 0) {
            data_02072f20[1] = 0x300;
            data_02072f20[2] = 8;
        } else {
            data_02072f20[1] = 0x700;
            data_02072f20[2] = 0xe;
        }
        unk3e = *(u16 *)(data_ov000_02209b60 + 0x3e);
        if (unk3e != 0) {
            g_Encounter.groupId = unk3e - 1;
        }
        unk40 = *(u16 *)(data_ov000_02209b60 + 0x40);
        if (unk40 != 0) {
            g_Encounter.subIdx = unk40 - 1;
        }
        func_0200d0f4();
        func_0200d0dc();
        func_0200d0a4();
        g_FieldMapRenderState.flags_1F4 |= 0x100;
    } else {
        g_Encounter.mode = 1;
        g_Encounter.fixedId = (u16)param_1;
        g_Encounter.areaIdx = 0;
        data_02072f20[0] = func_0200cccc();
        data_02072f20[2] = (g_FieldGfxState.flags_00.bits.bits26_27 == 0) ? 8 : 0xe;
    }

    if (g_Encounter.mode == 0) {
        func_ov000_021eac2c(0, -1, 0);
        func_ov000_021eac2c(0, -1, 1);
        *(u16 *)(data_ov000_02225b60 + 0x8a) = g_FieldGfxState.flags_00.bits.mode;
        g_FieldGfxState.flags_00.bits.mode = 7;
        g_FieldTransitionState.unk_F2 = 5;
    }

    g_FieldState.flags_CB0.bits.bit7 = 1;
    g_FieldState.flags_CB0.bits.bit8 = 1;
    func_ov000_021e7fcc(r4, data_021822c4);
    func_02006004(4);
    Field_SyncAllPalettes();
}

void Field_SaveMapEventFlags(void) {
    MapEventEntry *entry;
    u16 i;

    if (g_FieldExitReason != 1 && g_FieldExitReason != 2) {
        return;
    }

    entry = g_MapEventDataA;
    i = 0;
    do {
        if (!entry->flags.bits.bit0) {
            break;
        }
        ((u8 *)&g_FieldGfxState + i)[0x31f00] = entry->flags.bits.bit23;
        i++;
        entry++;
    } while (i < 25);

    entry = g_MapEventDataB;
    i = 0;
    do {
        if (!entry->flags.bits.bit0) {
            return;
        }
        ((u8 *)&g_FieldGfxState + i)[0x31f20] = entry->flags.bits.bit31;
        i++;
        entry++;
    } while (i < 25);
}

void Field_RestoreMapEventFlags(void) {
    MapEventEntry *entry;
    u16 i;

    if (g_SceneSubState != 1 && g_SceneSubState != 2 && g_SceneSubState != 3 && g_SceneSubState != 5) {
        return;
    }

    entry = g_MapEventDataA;
    i = 0;
    do {
        if (!entry->flags.bits.bit0) {
            break;
        }
        entry->flags.bits.bit23 = ((u8 *)&g_FieldGfxState + i)[0x31f00];
        i++;
        entry++;
    } while (i < 25);

    entry = g_MapEventDataB;
    i = 0;
    do {
        if (!entry->flags.bits.bit0) {
            return;
        }
        entry->flags.bits.bit31 = ((u8 *)&g_FieldGfxState + i)[0x31f20];
        i++;
        entry++;
    } while (i < 25);
}

void func_ov000_021cdd58(u16 param_1) {
    g_FieldDialogueState.flags_30.bits.bits13_14 = param_1;
    g_FieldDialogueState.unk_24 = 0;
    if (g_FieldDialogueState.flags_30.bits.bit11 != 0) {
        g_FieldDialogueState.unk_22 = 1;
    } else {
        switch (param_1) {
        case 2:
            g_FieldDialogueState.unk_22 = 1;
            break;
        default:
            g_FieldDialogueState.unk_22 = 0;
            break;
        }
    }
    func_ov000_0219dd40(data_ov000_0220ba4c, param_1 != 3);
}

void func_ov000_021cdc48(void) {
    FieldRect16 rect;

    switch (g_FieldDialogueState.unk_22) {
    case 0:
        if (g_FieldDialogueState.flags_30.bits.bit12 != 0) {
            s16 v = *(s16 *)(data_ov000_0220ad60 + 0xf2);
            rect.x = 0;
            rect.y = v * 16 + 0x78;
            rect.w = 0x100;
            rect.h = g_FieldDialogRenderState.unk_76 + 0x10;
            func_ov000_021a120c(&rect, (u16)(v * 2 + 1));
            g_FieldDialogueState.unk_22 = 2;
        } else {
            func_ov000_021a1518(data_ov000_021f7ba4, (s16)g_FieldDialogueState.unk_24);
            g_FieldDialogueState.unk_24++;
            if (g_FieldDialogueState.unk_24 >= 6) {
                g_FieldDialogueState.unk_22 = 1;
            }
        }
        break;
    case 1:
        func_ov000_021a1518(data_ov000_021f7ba4, -1);
        g_FieldDialogueState.unk_22 = 2;
        break;
    case 2:
        break;
    }

    *(vu16 *)(g_FieldHdmaWork + 0x24) = g_FieldDialogueState.unk_26;
    *(vu16 *)(g_FieldHdmaWork + 0x24) = *(vu16 *)(g_FieldHdmaWork + 0x24);
}

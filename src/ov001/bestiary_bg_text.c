#include "enemy.h"
#include "types.h"

typedef struct BestiaryCursorState {
    u8 unk_00[0xFE];
    u16 index;
} BestiaryCursorState;

typedef struct BestiaryUiFlags {
    u8 unk_00[0xA24];
    struct {
        u32 unk_00     : 16;
        u32 detailOpen : 1;
        u32 unk_11     : 15;
    } bits;
} BestiaryUiFlags;

typedef struct BestiaryMenuListParam {
    u16 unk_00;
    u16 count;
    u16 unk_04[2];
    u16 scrollOffset;
} BestiaryMenuListParam;

extern BestiaryUiFlags data_ov001_021ed158;
extern BestiaryEntry data_ov001_021e946c[];
extern BestiaryCursorState data_ov001_021eda58;
extern u16 data_ov001_021ed4e0[];
extern u16 data_ov001_021edb20[];

extern u16 Menu_ClampAddU16(u16 a, u16 b, u16 limit);
extern const u16 *NameTable_GetStringPtr(s32 tableId, u16 index);
extern const u16 *MenuMsg_GetStringPtr(s32 index);
extern u8 func_0200dcb0(u16 id);
extern void MenuText_QueueRangeAltSub(const u16 *start, const u16 *end, u16 x, u16 y, u16 color);
extern void MenuText_SetLastOamEntryFlagsSub(s32 a, s32 b);

void Bestiary_QueueBgText(BestiaryMenuListParam *param) {
    if (data_ov001_021ed158.bits.detailOpen == 0) {
        u16 visCount = Menu_ClampAddU16(param->scrollOffset, param->count, 8);
        u16 i;
        BestiaryEntry *entry = &data_ov001_021e946c[param->scrollOffset];

        for (i = 0; i < visCount; i++) {
            const u16 *s0;
            const u16 *s1;

            if (entry->state >= 1) {
                s0 = NameTable_GetStringPtr(3, entry->enemyId);
                s1 = NameTable_GetStringPtr(3, (u16)(entry->enemyId + 1));
            } else {
                s0 = MenuMsg_GetStringPtr(0x21);
                s1 = MenuMsg_GetStringPtr(0x22);
            }
            MenuText_QueueRangeAltSub(s0, s1, 4, (u16)(i + 2), 0xD);
            MenuText_SetLastOamEntryFlagsSub(1, 0);
            entry++;
        }
    } else {
        u16 selIdx = data_ov001_021eda58.index;
        const u16 *s0;
        const u16 *s1;
        BestiaryEntry *entry = &data_ov001_021e946c[selIdx];

        s0 = MenuMsg_GetStringPtr(0x1D);
        s1 = MenuMsg_GetStringPtr(0x1E);
        MenuText_QueueRangeAltSub(s0, s1, 8, 2, 0xD);
        MenuText_SetLastOamEntryFlagsSub(1, 0);

        s0 = MenuMsg_GetStringPtr(0x1E);
        s1 = MenuMsg_GetStringPtr(0x1F);
        MenuText_QueueRangeAltSub(s0, s1, 8, 4, 0xD);
        MenuText_SetLastOamEntryFlagsSub(1, 0);

        s0 = MenuMsg_GetStringPtr(0x1F);
        s1 = MenuMsg_GetStringPtr(0x20);
        MenuText_QueueRangeAltSub(s0, s1, 8, 5, 0xD);
        MenuText_SetLastOamEntryFlagsSub(1, 0);

        if (func_0200dcb0((u16)entry->enemyId) != 0) {
            MenuText_QueueRangeAltSub(data_ov001_021ed4e0, data_ov001_021edb20, 2, 7, 0xD);
        }
    }
}

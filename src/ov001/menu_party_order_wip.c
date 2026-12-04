#include "game_state.h"

extern u8 data_ov001_021d3158[];
extern u16 data_ov001_021edb58[];
extern u16 data_ov001_021edb5c[];

void Menu_InitPartyDisplayOrder(void) {
    u16 i;

    data_ov001_021edb58[10] = 0;
    for (i = 0; i < 5; i++) {
        *(u16 *)(data_ov001_021d3158 + i * 2 + 0x1AA04) = i;
        data_ov001_021edb58[10]++;
    }
    for (; i < 8; i++) {
        *(s16 *)(data_ov001_021d3158 + i * 2 + 0x1AA04) = -1;
    }

    if (StoryFlag_Get(0x462) != 0) {
        data_ov001_021edb5c[data_ov001_021edb58[10]] = 5;
        data_ov001_021edb58[10]++;
    }
    if (StoryFlag_Get(0x463) != 0) {
        data_ov001_021edb5c[data_ov001_021edb58[10]] = 6;
        data_ov001_021edb58[10]++;
    }
}

#include "item.h"

typedef struct MenuSelectedItemState {
    u8 unk_00[0x8E];
    u16 itemId;
} MenuSelectedItemState;

extern MenuSelectedItemState data_ov001_021ed358;

extern void Menu_DrawPartyStatusGrid(void);
extern void Menu_DrawPartyEquipDiffCards(void);
extern void Menu_DrawPartyStatBoostPreviewCards(void);
extern void Menu_DrawPartyHpMpTargetCards(void);

void Menu_DispatchEquipDetailView(void) {
    u32 itemId = data_ov001_021ed358.itemId;

    if (itemId == 0) {
        Menu_DrawPartyHpMpTargetCards();
        return;
    }

    switch (data_0204a300[itemId].type) {
    case 1:
    case 2:
        Menu_DrawPartyHpMpTargetCards();
        break;
    case 4:
    case 5:
        Menu_DrawPartyStatBoostPreviewCards();
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        Menu_DrawPartyEquipDiffCards();
        break;
    case 0:
    case 3:
    default:
        Menu_DrawPartyStatusGrid();
        break;
    }
}

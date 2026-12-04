#include "item.h"

typedef struct MenuSelectedItemState {
    u8 unk_00[0x8E];
    u16 itemId;
} MenuSelectedItemState;

extern MenuSelectedItemState data_ov001_021ed358;

extern void func_ov001_021a7a78(void);
extern void func_ov001_021a7be4(void);
extern void func_ov001_021a7ff0(void);
extern void func_ov001_021a835c(void);

void Menu_DispatchEquipDetailView(void) {
    u32 itemId = data_ov001_021ed358.itemId;

    if (itemId == 0) {
        func_ov001_021a835c();
        return;
    }

    switch (data_0204a300[itemId].type) {
    case 1:
    case 2:
        func_ov001_021a835c();
        break;
    case 4:
    case 5:
        func_ov001_021a7ff0();
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        func_ov001_021a7be4();
        break;
    case 0:
    case 3:
    default:
        func_ov001_021a7a78();
        break;
    }
}

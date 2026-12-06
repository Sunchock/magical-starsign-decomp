#include "menu.h"

extern MenuLayoutState data_ov001_02233258;
extern MenuState data_ov001_021eda58;
extern MenuStateFunc data_ov001_021c79cc[];

void Menu_DispatchSubScreenState(void) {
    if (data_ov001_02233258.flags24.bit0) {
        return;
    }
    if (data_ov001_02233258.flags24.bit1) {
        return;
    }
    if (data_ov001_021eda58.state < 0x26) {
        data_ov001_021c79cc[data_ov001_021eda58.state]();
    }
}

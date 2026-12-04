#include "character.h"
#include "menu_item_collect.h"

typedef struct EquipMenuState {
    u8 unk_00[0xEC];
    u16 count;
} EquipMenuState;

extern void Mem_Zero(void *dst, u32 size);
extern MenuItemListEntry data_ov001_021e8c6c[];
extern EquipMenuState data_ov001_021eda58;

void ItemCat_BuildEquipListForSlot(const Character *ch, s32 slot, s32 includeEmpty) {
    MenuItemListEntry *dst;
    u16 i;

    Mem_Zero(data_ov001_021e8c6c, 0x800);
    data_ov001_021eda58.count = 0;
    dst = data_ov001_021e8c6c;

    for (i = 1; i < INVENTORY_MAX_ITEMS; i++) {
        u32 qty = Menu_GetCappedItemQty(i);
        if (qty != 0) {
            ItemCatInfo *info = &data_0204a300[i];
            u32 type = info->type;
            if ((u32)(slot + 6) == type) {
                dst->itemId = i;
                dst->qty = qty;
                dst->itemType = type;
                dst->isValid = 1;
                dst->canEquip = 1;
                if (info->hasElementReq == 1 && ch->flags.bits.element != info->element) {
                    dst->canEquip = 0;
                }
                dst++;
                data_ov001_021eda58.count++;
            }
        }
    }

    if (includeEmpty != 0) {
        dst->itemId = 0;
        dst->qty = 1;
        dst->itemType = 0;
        dst->isValid = 1;
        data_ov001_021eda58.count++;
    }
}

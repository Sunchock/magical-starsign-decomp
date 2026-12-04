#include "item.h"

extern void func_ov001_0219cffc(s32 spriteId, s32 pal, s32 x, s32 y, s32 flags);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Item_DrawTypeIcon(s32 itemId, s32 x, s32 y, s32 isSelected) {
    u16 spriteId;

    switch ((u16)data_0204a300[itemId].type) {
    case 1:
        spriteId = 0x0E;
        break;
    case 2:
        spriteId = 0x10;
        break;
    case 5:
        spriteId = 0x16;
        break;
    case 6:
        spriteId = 0x1A;
        break;
    case 8:
        spriteId = 0x1E;
        break;
    case 7:
        spriteId = 0x1C;
        break;
    case 9:
        spriteId = 0x20;
        break;
    case 10:
        spriteId = 0x22;
        break;
    case 0:
        spriteId = 0x0C;
        break;
    case 3:
        spriteId = 0x12;
        break;
    case 4:
        spriteId = 0x14;
        break;
    case 12:
        spriteId = 0x24;
        break;
    case 11:
        spriteId = 0x18;
        break;
    case 13:
        spriteId = 0x26;
        break;
    default:
        spriteId = 0x26;
        break;
    }

    if (isSelected != 0) {
        spriteId++;
    }
    func_ov001_0219cffc(spriteId, 0, x, y, 0);
}

void Item_DrawIcon(s32 itemId, s32 x, s32 y) {
    s32 spriteId;

    switch ((u16)data_0204a300[itemId].type) {
    case 1:
        spriteId = 0x06;
        break;
    case 2:
        spriteId = 0x08;
        break;
    case 5:
        spriteId = 0x0E;
        break;
    case 6:
        spriteId = 0x12;
        break;
    case 8:
        spriteId = 0x16;
        break;
    case 7:
        spriteId = 0x14;
        break;
    case 9:
        spriteId = 0x18;
        break;
    case 10:
        spriteId = 0x1A;
        break;
    case 0:
        spriteId = 0x04;
        break;
    case 3:
        spriteId = 0x0A;
        break;
    case 4:
        spriteId = 0x0C;
        break;
    case 12:
        spriteId = 0x1C;
        break;
    case 11:
        spriteId = 0x10;
        break;
    case 13:
        spriteId = 0x1E;
        break;
    default:
        spriteId = 0x1E;
        break;
    }

    func_ov001_0219cffc(spriteId, 0, x, y, 0);
}

#ifndef MAGICAL_STARSIGN_ITEM_H
#define MAGICAL_STARSIGN_ITEM_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ITEM_COUNT 512

typedef enum ItemType {
    ITEM_TYPE_0 = 0,
    ITEM_TYPE_HP_RESTORE = 1,
    ITEM_TYPE_MP_RESTORE = 2,
    ITEM_TYPE_3 = 3,
    ITEM_TYPE_4 = 4,
    ITEM_TYPE_KEY_STAT = 5,
    ITEM_TYPE_EQUIP_WEAPON = 6,
    ITEM_TYPE_EQUIP_HEAD = 7,
    ITEM_TYPE_EQUIP_BODY = 8,
    ITEM_TYPE_EQUIP_HAND = 9,
    ITEM_TYPE_EQUIP_ACCESSORY = 10,
    ITEM_TYPE_EMPTY_11 = 11,
    ITEM_TYPE_KEY_12 = 12,
    ITEM_TYPE_13 = 13
} ItemType;

/* Static item table entry (0x48 bytes, data_0204a300[512] at 0x0204a300-0x02053300). */
typedef struct ItemDataEntry {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u32 type;             /* ItemType (0..13), low 5 bits cached in MenuItemListEntry */
    /* 0x08 */ u32 element;          /* 0..6 element, 7 = none */
    /* 0x0C */ u32 power;            /* consumable effect power */
    /* 0x10 */ u32 unk_10;           /* always 0 in ROM */
    /* 0x14 */ u32 equipElementRule; /* 0 = any, 1 = requires ch->element == element, 2 = ? */
    /* 0x18 */ s32 hpQ4;
    /* 0x1C */ s32 mpQ4;
    /* 0x20 */ s32 powerQ4;
    /* 0x24 */ s32 defenseQ4;
    /* 0x28 */ s32 spiritQ4;
    /* 0x2C */ s32 magicDefQ4;
    /* 0x30 */ s32 agilityQ4;
    /* 0x34 */ s8 crit;
    /* 0x35 */ u8 pad_35[3];
    /* 0x38 */ u32 buyPrice;
    /* 0x3C */ u32 sellPrice;
    /* 0x40 */ u32 unk_40;           /* battle/effect parameters */
    /* 0x44 */ u32 unk_44;           /* battle/effect parameters */
} ItemDataEntry;

STATIC_ASSERT(sizeof(ItemDataEntry) == 0x48, ItemDataEntry_size);

extern ItemDataEntry data_0204a300[ITEM_COUNT];

#ifdef __cplusplus
}
#endif

#endif /* MAGICAL_STARSIGN_ITEM_H */

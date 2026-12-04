#ifndef MAGICAL_STARSIGN_ITEM_H
#define MAGICAL_STARSIGN_ITEM_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ITEM_COUNT 512
#define EQUIP_SET_COUNT 12

typedef enum ItemType {
    ITEM_TYPE_BOMB = 0,              /* Elemental/status attack bombs */
    ITEM_TYPE_HP_RESTORE = 1,        /* HP-restoring consumables */
    ITEM_TYPE_MP_RESTORE = 2,        /* MP-restoring consumables */
    ITEM_TYPE_STATUS_CURE = 3,       /* Status-curing consumables */
    ITEM_TYPE_TEMP_STAT_BOOST = 4,   /* Battle stat-boosting jams */
    ITEM_TYPE_PERM_STAT_BOOST = 5,   /* Permanent stat-boosting leaves */
    ITEM_TYPE_EQUIP_HEAD = 6,        /* Headgear (equip slot 0) */
    ITEM_TYPE_EQUIP_WRIST = 7,       /* Wristgear/gloves (equip slot 1) */
    ITEM_TYPE_EQUIP_BODY = 8,        /* Body armor/shirts (equip slot 2) */
    ITEM_TYPE_EQUIP_FEET = 9,        /* Footwear (equip slot 3) */
    ITEM_TYPE_EQUIP_ACCESSORY = 10,  /* Accessories (equip slot 4) */
    ITEM_TYPE_KEY_ITEM = 11,         /* Story/key items */
    ITEM_TYPE_BATTLE_UTILITY = 12,   /* Formation whistles & battle tools */
    ITEM_TYPE_MISC_OR_EMPTY = 13     /* Empty (0), spell books, misc/reserved */
} ItemType;

/* Static item table entry (0x48 bytes, data_0204a300[512] at 0x0204a300-0x02053300). */
typedef struct ItemDataEntry {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u32 type;             /* ItemType (0..13), low 5 bits cached in MenuItemListEntry */
    /* 0x08 */ u32 element;          /* 0..6 element, 7 = none */
    /* 0x0C */ u32 power;            /* consumable heal/damage power */
    /* 0x10 */ u32 unk_10;           /* always 0 in ROM */
    /* 0x14 */ u32 equipElementRule; /* 0 = any, 1 = requires ch->element == element, 2 = set piece */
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
    /* 0x40 */ u8 statusEffectId;    /* status/buff effect ID for consumables/bombs */
    /* 0x41 */ u8 statusChance;      /* status/buff trigger chance (%) */
    /* 0x42 */ u16 targetScope;      /* target/action scope (1=party, 2=ally, 0x2d=all enemies, etc.) */
    /* 0x44 */ u16 battleSubParam;   /* secondary battle action parameter */
    /* 0x46 */ u16 battleAnimId;     /* battle animation / visual effect ID */
} ItemDataEntry;

STATIC_ASSERT(sizeof(ItemDataEntry) == 0x48, ItemDataEntry_size);

extern ItemDataEntry data_0204a300[ITEM_COUNT];

#ifdef __cplusplus
}
#endif

#endif /* MAGICAL_STARSIGN_ITEM_H */

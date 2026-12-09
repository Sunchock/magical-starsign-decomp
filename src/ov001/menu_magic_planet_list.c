#include "game_state.h"
#include "types.h"

typedef struct MenuMagicPlanetNavState {
    u8 unk_00[0xEE];
    u16 unk_EE;         /* +0xEE */
    u8 unk_F0[2];
    u16 unk_F2;         /* +0xF2 */
    u16 unk_F4;         /* +0xF4 */
} MenuMagicPlanetNavState;

typedef struct MenuSlotCoord {
    u16 unk_00;         /* +0x00 */
    u16 unk_02;         /* +0x02 */
    u16 unk_04;         /* +0x04 */
    u16 unk_06;         /* +0x06 */
    s16 x;              /* +0x08 */
    s16 y;              /* +0x0A */
} MenuSlotCoord;

typedef union MagicSlotBits {
    u32 raw;
    struct {
        u32 bit0 : 1;
        u32 rest : 31;
    } bits;
} MagicSlotBits;

typedef union MenuGfxBgSlotEntry {
    u16 raw;
    struct {
        u16 palOffset : 4;
        u16 slotIdx   : 4;
        u16 rest      : 8;
    } bits;
} MenuGfxBgSlotEntry;

typedef union MenuPlanetItemRef {
    u16 raw;
    struct {
        u16 slot    : 4;
        u16 entryId : 8;
        u16 rest    : 4;
    } bits;
} MenuPlanetItemRef;

typedef struct MenuPlanetNoteEntry {
    u16 type;           /* +0x00 */
    u8 unk_02[0x10];
} MenuPlanetNoteEntry;

extern const MenuSlotCoord data_ov001_021c5604[];
extern const MenuSlotCoord data_ov001_021c564c[];
extern const MenuPlanetNoteEntry data_ov001_021c6bd0[];
extern MenuPlanetItemRef data_ov001_021e9c66[];
extern MenuGfxBgSlotEntry data_ov001_021e9d98[];
extern MenuMagicPlanetNavState data_ov001_021eda58;

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_BuildPlanetNotesList(void) {
    const MenuPlanetNoteEntry *entry;
    MenuPlanetItemRef *dst;
    u16 i;
    u16 baseFlag;
    s32 base;

    Mem_Zero(data_ov001_021e9c66, 0x26);
    base = data_ov001_021eda58.unk_EE * 0x13;
    i = 0;
    entry = &data_ov001_021c6bd0[base];
    dst = data_ov001_021e9c66;
    data_ov001_021eda58.unk_F2 = 0;
    baseFlag = (u16)(base + 0x258);

    do {
        if (entry->type != 2 && StoryFlag_Get((u16)(baseFlag + i)) != 0) {
            dst->bits.slot = data_ov001_021eda58.unk_F2;
            dst->bits.entryId = (u16)(data_ov001_021eda58.unk_EE * 0x13 + i);
            data_ov001_021eda58.unk_F2++;
            dst++;
        }
        i++;
        entry++;
    } while (i < 0x13);
}

void Menu_BuildUnlockedPlanetsList(void) {
    const MenuSlotCoord *slot;
    MenuGfxBgSlotEntry *dst;
    u16 i;

    Mem_Zero(data_ov001_021e9d98, 0xE);
    dst = data_ov001_021e9d98;
    data_ov001_021eda58.unk_F4 = 0;
    slot = data_ov001_021c5604;
    dst->bits.palOffset = data_ov001_021eda58.unk_F4;
    dst->bits.slotIdx = 0;
    dst++;
    slot++;
    data_ov001_021eda58.unk_F4++;

    for (i = 1; i < 6; i++) {
        if (StoryFlag_Get(slot->unk_04) != 0) {
            dst->bits.palOffset = data_ov001_021eda58.unk_F4;
            dst->bits.slotIdx = i;
            data_ov001_021eda58.unk_F4++;
            dst++;
        }
        slot++;
    }
}

void Menu_BuildOwnedMagicList(void) {
    const MenuSlotCoord *slot;
    MenuGfxBgSlotEntry *dst;
    u16 i;

    Mem_Zero(data_ov001_021e9d98, 0xE);
    data_ov001_021eda58.unk_F4 = 0;
    i = 0;
    slot = data_ov001_021c564c;
    dst = data_ov001_021e9d98;

    do {
        if (((MagicSlotBits *)g_MagicSlots)[slot->unk_06].bits.bit0 != 0) {
            dst->bits.palOffset = data_ov001_021eda58.unk_F4;
            dst->bits.slotIdx = i;
            data_ov001_021eda58.unk_F4++;
            dst++;
        }
        i++;
        slot++;
    } while (i < 7);
}

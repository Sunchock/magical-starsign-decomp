#ifndef MAGICAL_STARSIGN_SAVE_H
#define MAGICAL_STARSIGN_SAVE_H

#include "types.h"

#define SAVE_SLOT_COUNT 3
#define SAVE_BUFFER_SIZE 0x2000

/* Save slot preview header (0x200 bytes, g_SaveSlotHeaders at 0x0207306C). */
typedef struct SaveSlotHeader {
    /* 0x000 */ u16 unk_00;
    /* 0x002 */ char magic[4];       /* "MV2 " */
    /* 0x006 */ u8 unk_06[6];
    /* 0x00C */ u32 playTimeFrames;
    /* 0x010 */ u32 money;
    /* 0x014 */ u16 mapId;
    /* 0x016 */ u16 unk_16;
    /* 0x018 */ u8 partyCount;
    /* 0x019 */ u8 unk_19;
    /* 0x01A */ u8 partyMemberIds[6];
    /* 0x020 */ u8 unk_20[16];
    /* 0x030 */ u16 heroName[6];
    /* 0x03C */ u16 heroLevel;
    /* 0x03E */ u16 heroHp;
    /* 0x040 */ u16 heroMaxHp;
    /* 0x042 */ u16 heroMp;
    /* 0x044 */ u16 heroMaxMp;
    /* 0x046 */ u8 unk_46[18];
    /* 0x058 */ u32 isValid;
    /* 0x05C */ u8 unk_5C[420];
} SaveSlotHeader;

STATIC_ASSERT(sizeof(SaveSlotHeader) == 0x200, SaveSlotHeader_size);

extern SaveSlotHeader g_SaveSlotHeaders[SAVE_SLOT_COUNT];
extern u8 g_SaveBuffer[SAVE_BUFFER_SIZE];

#endif /* MAGICAL_STARSIGN_SAVE_H */

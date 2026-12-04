#ifndef MAGICAL_STARSIGN_SAVE_H
#define MAGICAL_STARSIGN_SAVE_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SAVE_SLOT_COUNT 3
#define SAVE_SECTOR_SIZE 0x1000
#define SAVE_HEADER_SIZE 0x1F0
#define SAVE_BUFFER_SIZE 0x4000

/*
 * 128 KB (32 x 4 KB sectors) FLASH Backup Layout (Save_GetSlotSector = slot * 8 + 8 + copy * 4):
 *   Sectors  0.. 1 (0x00000..0x01FFF): SaveHeaderBlock (0x1F0) + mirror (+0x1000)
 *   Sectors  2.. 7 (0x02000..0x07FFF): Shared / Amigo block (0x3000) + mirror (+0x3000)
 *   Sectors  8..15 (0x08000..0x0FFFF): Slot 0 primary (4 sectors, 16 KB) + mirror (4 sectors)
 *   Sectors 16..23 (0x10000..0x17FFF): Slot 1 primary (4 sectors, 16 KB) + mirror (4 sectors)
 *   Sectors 24..31 (0x18000..0x1FFFF): Slot 2 primary (4 sectors, 16 KB) + mirror (4 sectors)
 */

/* Per-slot summary stored inside SaveHeaderBlock (0x50 bytes). */
typedef struct SaveSlotSummary {
    /* 0x00 */ u32 playTimeFrames;
    /* 0x04 */ u32 money;
    /* 0x08 */ union {
        u16 raw;
        struct {
            u16 unk_0 : 1;
            u16 unk_1 : 1;
            u16 planetId : 7;
            u16 unk_9 : 7;
        } bits;
    } flags;                         /* bit 0: state bit7, bit 1: EventVar(0x47)!=0, bits 2..8: planetId */
    /* 0x0A */ u16 mapId;
    /* 0x0C */ u16 partyCount;
    /* 0x0E */ u8 partyMemberIds[6];
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u8 unk_16[10];
    /* 0x20 */ u8 heroCharId;
    /* 0x21 */ u8 heroSpriteId;
    /* 0x22 */ u16 heroName[8];      /* 0xFFFF-padded */
    /* 0x32 */ u16 heroLevel;
    /* 0x34 */ u16 heroHp;
    /* 0x36 */ u16 heroMaxHp;
    /* 0x38 */ u16 heroMp;
    /* 0x3A */ u16 heroMaxMp;
    /* 0x3C */ u8 unk_3C[16];
    /* 0x4C */ union {
        u16 raw;
        struct {
            u16 isValid : 1;
            u16 unk_1 : 15;
        } bits;
    } slotFlags;                     /* bit 0: isValid */
    /* 0x4E */ u16 unk_4E;
} SaveSlotSummary;

STATIC_ASSERT(sizeof(SaveSlotSummary) == 0x50, SaveSlotSummary_size);

/* Save slot directory header block (0x1F0 bytes, g_SaveSlotHeaders at 0x0207306C). */
typedef struct SaveHeaderBlock {
    /* 0x000 */ u16 version;         /* 1 */
    /* 0x002 */ char magic[4];       /* "MV2 " */
    /* 0x006 */ u8 lastUsedSlot;
    /* 0x007 */ u8 unk_07[5];
    /* 0x00C */ SaveSlotSummary slots[SAVE_SLOT_COUNT]; /* 3 x 0x50 = 0xF0 -> 0xFC */
    /* 0x0FC */ u8 unk_FC[0xF0];
    /* 0x1EC */ u16 checksum;        /* ~Save_CalcChecksum16(header, 0x1F0) */
    /* 0x1EE */ u16 unk_1EE;
} SaveHeaderBlock;

STATIC_ASSERT(sizeof(SaveHeaderBlock) == 0x1F0, SaveHeaderBlock_size);

/* Runtime save card status flags (0x0207326C). */
typedef struct SaveCardState {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u16 lastError;
    /* 0x0A */ union {
        u16 raw;
        struct {
            u16 cardDetected : 1;
            u16 headerCorrupt : 1;
            u16 unk_2 : 2;
            u16 sharedDirty : 1;
            u16 needsSharedFlush : 1;
            u16 unk_6 : 10;
        } bits;
    } flags;
} SaveCardState;

/* Shared Amigo record entry (0x70 bytes, g_AmigoRecords[101] at 0x020758E8). */
typedef struct AmigoRecord {
    /* 0x00 */ union {
        u32 raw;
        struct {
            u32 isValid : 1;
            u32 unk_1 : 31;
        } bits;
    } flags;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ u16 name[8];
    /* 0x1C */ u8 unk_1C[0x54];
} AmigoRecord;

STATIC_ASSERT(sizeof(AmigoRecord) == 0x70, AmigoRecord_size);

extern SaveHeaderBlock g_SaveSlotHeaders;
extern SaveCardState data_0207326c;
extern AmigoRecord g_AmigoRecords[];
extern u8 g_SaveBuffer[SAVE_BUFFER_SIZE];

s32 Save_CalcChecksum16(const u16 *data, u32 byteSize);
void Mem_Copy(const void *src, void *dst, u32 size);

#ifdef __cplusplus
}
#endif

#endif /* MAGICAL_STARSIGN_SAVE_H */

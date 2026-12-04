#include "character.h"
#include "game_state.h"
#include "save.h"

extern void Mem_Zero(void *dst, u32 size);
extern void Mem_Fill(void *dst, u32 byteSize, u32 value);
extern void GlyphStr_CopyRange(u16 *dst, const u16 *start, const u16 *end);
extern u16 Map_GetCurrentPlanetId(void);

extern Character *func_ov001_021c1950(u16 partyIdx);

extern Character g_Characters[MAX_CHARACTERS];
extern u16 data_02074de0[];
extern u16 data_02074df0[];
extern u8 data_020758a8[];
extern u8 data_ov001_021e5958[];

void SaveHeader_UpdateSlotSummary(SaveHeaderBlock *hdr, s32 slot, u32 isValid, s32 copyLiveData);

void SaveHeader_PackSectorBuffer(void *buf, s32 slot, u32 isValid, s32 copyLiveData) {
    Mem_Zero(buf, 0x1000);
    Mem_Copy(&g_SaveSlotHeaders, buf, sizeof(SaveHeaderBlock));
    SaveHeader_UpdateSlotSummary(&g_SaveSlotHeaders, slot, isValid, copyLiveData);
    Mem_Copy(&g_SaveSlotHeaders, buf, sizeof(SaveHeaderBlock));
}

void SaveHeader_UpdateSlotSummary(SaveHeaderBlock *hdr, s32 slot, u32 isValid, s32 copyLiveData) {
    SaveSlotSummary *summary;
    u16 i;
    Character *hero;
    volatile s32 checksum;

    hdr->version = 1;
    summary = &hdr->slots[slot];
    hdr->magic[0] = 'M';
    hdr->magic[1] = 'V';
    hdr->magic[2] = '2';
    hdr->magic[3] = ' ';
    hdr->checksum = 0;
    hdr->lastUsedSlot = (u8)slot;

    summary->slotFlags.bits.isValid = (u16)isValid;

    if (copyLiveData != 0) {
        summary->playTimeFrames = g_GameState.playTimeFrames;
        summary->money = g_GameState.money;
        summary->flags.bits.unk_0 = g_GameState.flags.bits.unk_7;
        summary->flags.bits.planetId = Map_GetCurrentPlanetId();
        summary->mapId = g_GameState.currentMapId;
        summary->partyCount = *(u16 *)(data_ov001_021e5958 + 0xA2);
        summary->unk_14 = *(u16 *)(data_020758a8 + 0x3E);

        if (EventVar_GetNibble(0x47) != 0) {
            summary->flags.bits.unk_1 = 1;
        } else {
            summary->flags.bits.unk_1 = 0;
        }

        for (i = 0; i < *(u16 *)(data_ov001_021e5958 + 0xA2); i++) {
            summary->partyMemberIds[i] = func_ov001_021c1950(i)->charId;
        }

        hero = &g_Characters[g_GameState.partyMemberIds[0]];
        summary->heroCharId = hero->charId;
        summary->heroSpriteId = hero->spriteId;
        summary->heroLevel = (u16)hero->level;
        summary->heroHp = (u16)(hero->hpQ4 >> 4);
        summary->heroMaxHp = (u16)(hero->maxHpQ4 >> 4);
        summary->heroMp = (u16)(hero->mpQ4 >> 4);
        summary->heroMaxMp = (u16)(hero->maxMpQ4 >> 4);
        Mem_Fill(summary->heroName, 0x10, 0xFFFFFFFF);
        GlyphStr_CopyRange(summary->heroName, data_02074de0, data_02074df0);
    }

    checksum = Save_CalcChecksum16((const u16 *)hdr, sizeof(SaveHeaderBlock));
    hdr->checksum = ~checksum;
}

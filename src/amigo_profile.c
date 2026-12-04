#include "character.h"
#include "game_state.h"
#include "types.h"

typedef struct AmigoSelfRecord {
    union {
        u32 raw;
        struct {
            u32 bit0 : 1;
            u32 gender : 2;
            u32 element : 1;
            u32 rest : 28;
        } bits;
    } flags;
    u32 unk_04;
    u8 charId;
    u8 spriteId;
    u16 unk_0A;
    u16 name[8];
    u8 unk_1C[0x52];
    u16 profileId;
} AmigoSelfRecord;

typedef struct AmigoSeedEntry {
    u32 unk_00;
    u32 unk_04;
    u16 unk_08;
    u16 unk_0A;
    u16 unk_0C;
    u8 unk_0E[0x12];
    u8 unk_20;
    u8 unk_21;
    u16 list[8];
    u16 unk_32;
    u16 unk_34;
    u16 unk_36;
    u16 unk_38;
    u16 unk_3A;
    u8 unk_3C[0x10];
    u16 flags;
    u16 pad_4E;
} AmigoSeedEntry;

typedef struct OwnerInfo {
    u8 language;
    u8 pad[0x53];
} OwnerInfo;

typedef struct RtcTime {
    s32 hour;
    s32 minute;
    s32 second;
} RtcTime;

extern AmigoSelfRecord g_AmigoRecords[];
extern u16 data_02074de0[];
extern u8 data_020758a8[];
extern u16 data_020758f4[];
extern AmigoSeedEntry data_02073078[];

extern u32 RNG_Next(void);
extern void Mem_Fill(void *dst, u32 size, u32 fill);
extern void GlyphStr_CopyRange(u16 *dst, const u16 *start, const u16 *end);
extern void func_02018ce8(OwnerInfo *info);
extern s32 func_0201fc9c(RtcTime *time);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Amigo_GenerateProfileId(u16 seed) {
    while (TRUE) {
        RtcTime time;
        u16 sum;
        u16 i;
        AmigoSeedEntry *entry;

        if (func_0201fc9c(&time) == 0) {
            seed += (u16)time.hour;
            seed += (u16)time.minute;
            seed += (u16)time.second;
        }

        sum = (u16)(seed + *(vu16 *)0x04000006);
        sum += (u16)RNG_Next();
        sum += g_GameState.flags.bits.heroGender;
        sum += g_GameState.flags.bits.heroElement;

        for (i = 0; i < 8; i++) {
            sum += g_GameState.heroName[i];
        }

        entry = data_02073078;
        for (i = 0; i < 6; i++) {
            if ((entry->flags & 1) != 0) {
                u16 j;
                sum += (u16)entry->unk_00;
                sum += (u16)entry->unk_04;
                sum += entry->unk_0A;
                sum += entry->unk_0C;
                sum += entry->unk_20;
                sum += entry->unk_21;
                sum += entry->unk_32;
                sum += entry->unk_34;
                sum += entry->unk_36;
                sum += entry->unk_38;
                sum += entry->unk_3A;
                for (j = 0; j < 8; j++) {
                    u16 val = entry->list[j];
                    if (val == 0xFFFF) {
                        break;
                    }
                    sum += val;
                }
            }
            entry++;
        }

        sum += *(vu16 *)0x04000006;
        seed = 0;
        if (sum != 0) {
            u16 *out = (u16 *)(data_020758a8 + 0x3E);
            *out = 0;
            do {
                sum &= 0xFFF;
                for (i = 0; i < sum; i++) {
                    *out += (u16)RNG_Next();
                    *out += *(vu16 *)0x04000006;
                }
            } while (*out == 0);
            return;
        }
    }
}

void Amigo_InitSelfRecord(void) {
    Character *ch;
    u16 *name;

    ch = &g_Characters[g_GameState.partyMemberIds[0]];
    g_AmigoRecords[0].flags.bits.bit0 = 1;
    g_AmigoRecords[0].flags.bits.gender = g_GameState.flags.bits.heroGender;
    g_AmigoRecords[0].flags.bits.element = g_GameState.flags.bits.heroElement;
    g_AmigoRecords[0].flags.raw &= 0xFFFFC00F;
    g_AmigoRecords[0].profileId = *(u16 *)(data_020758a8 + 0x3E);
    g_AmigoRecords[0].flags.raw &= 0xFFE03FFF;
    g_AmigoRecords[0].charId = ch->charId;
    g_AmigoRecords[0].spriteId = ch->spriteId;
    g_AmigoRecords[0].unk_0A = 0;

    Mem_Fill(data_020758f4, 0x10, 0xFFFFFFFF);
    name = data_02074de0;
    GlyphStr_CopyRange(data_020758f4, name, name + 8);
}

void Amigo_SyncSelfRecord(void) {
    Character *ch;
    u16 *name;

    ch = &g_Characters[g_GameState.partyMemberIds[0]];
    g_AmigoRecords[0].flags.bits.bit0 = 1;
    g_AmigoRecords[0].flags.bits.gender = g_GameState.flags.bits.heroGender;
    g_AmigoRecords[0].flags.bits.element = g_GameState.flags.bits.heroElement;
    g_AmigoRecords[0].profileId = *(u16 *)(data_020758a8 + 0x3E);
    g_AmigoRecords[0].charId = ch->charId;
    g_AmigoRecords[0].spriteId = ch->spriteId;

    Mem_Fill(data_020758f4, 0x10, 0xFFFFFFFF);
    name = data_02074de0;
    GlyphStr_CopyRange(data_020758f4, name, name + 8);
}

void GameState_LoadFirmwareLanguage(void) {
    OwnerInfo info;

    func_02018ce8(&info);
    switch (info.language) {
    case 1:
        g_GameState.flags.bits.language = 0;
        return;
    case 2:
        g_GameState.flags.bits.language = 1;
        return;
    case 3:
        g_GameState.flags.bits.language = 2;
        return;
    case 4:
        g_GameState.flags.bits.language = 3;
        return;
    case 5:
        g_GameState.flags.bits.language = 4;
        return;
    case 0:
    default:
        g_GameState.flags.bits.language = 0;
        return;
    }
}

#include "menu.h"
#include "menu_item_collect.h"
#include "save.h"

typedef struct AmigoRecordDetail {
    union {
        u32 raw;
        struct {
            u32 isValid : 1;
            u32 gender  : 2;
            u32 element : 1;
            u32 unk_04  : 10;
            u32 level   : 7;
            u32 badge   : 4;
            u32 unk_19  : 7;
        } bits;
    } flags;            /* +0x00 */
    struct {
        u32 year    : 7;
        u32 month   : 4;
        u32 day     : 5;
        u32 weekday : 3;
        u32 hour    : 5;
        u32 minute  : 6;
        u32 unk_1E  : 2;
    } date;             /* +0x04 */
    u8 charId;          /* +0x08 */
    u8 spriteId;        /* +0x09 */
    u16 unk_0A;         /* +0x0A */
    u16 name[8];        /* +0x0C */
    u8 unk_1C[0x54];    /* +0x1C */
} AmigoRecordDetail;

typedef struct AmigoListEntry {
    AmigoRecord record;     /* +0x00 */
    union {
        u16 raw;
        struct {
            u16 isValid      : 1;
            u16 displayOrder : 7;
            u16 recordIdx    : 7;
            u16 unk_0F       : 1;
        } bits;
    } flags;                /* +0x70 */
    u16 unk_72;             /* +0x72 */
} AmigoListEntry;

typedef struct AmigoBuildState {
    u8 unk_00[0x16];
    u16 amigoCount;         /* +0x16 */
    u16 mode;               /* +0x18 */
    u16 sortOrder;          /* +0x1A */
} AmigoBuildState;

typedef struct AmigoPartyChar {
    u8 unk_00[0x5];
    u8 spriteId;            /* +0x05 */
} AmigoPartyChar;

extern MenuStateDesc data_ov001_021e59fc[];
extern MenuStateDesc data_ov001_021e5c5c;
extern MenuItemListEntry data_ov001_021e5c6c[][0x200];
extern AmigoListEntry data_ov001_021ea620[];
extern MenuSelectedState data_ov001_021ed358;
extern u16 data_ov001_021edb38[];
extern AmigoBuildState data_ov001_021edb58;
extern MenuStateFunc data_ov001_021c7c8c[];
extern u16 data_02072f00;
extern u16 data_02074de0[];
extern u16 data_020758f4[];

extern u16 Menu_ClampAddU16(s32 cur, s32 max, u16 delta);
extern s32 HW_Div(s32 numer, s32 denom);
extern s32 HW_DivMod(s32 numer, s32 denom);
extern AmigoPartyChar *Party_GetCharacter(s32 index);
extern void GlyphStr_CopyRange(u16 *dst, const u16 *start, const u16 *end);

void Menu_SyncItemUseSubCursor(void);
void Amigo_InitAndBuildList(void);
void Amigo_SortAndBuildList(void);
void Amigo_BuildListDescending(void);
void Amigo_BuildListAscending(void);
void Amigo_ValidateRecords(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_SyncItemUseSubCursor(void) {
    MenuStateDesc *desc = &data_ov001_021e5c5c;
    s32 descIdx;
    MenuStateDesc *subDesc;
    u16 tabIdx;
    u16 visCount;
    u16 i;
    u16 curPage;
    u16 totalPages;
    MenuItemListEntry *list;
    MenuItemListEntry *entry;

    if ((s16)desc->unk_06 == -1) {
        return;
    }

    descIdx = (s16)desc->unk_0C;
    subDesc = &data_ov001_021e59fc[descIdx];
    tabIdx = (u16)(descIdx - 4);
    visCount = Menu_ClampAddU16(subDesc->unk_08, subDesc->unk_02, 6);
    list = data_ov001_021e5c6c[tabIdx];
    entry = &list[subDesc->unk_08];

    for (i = 0; i < visCount; i++, entry++) {
        if (entry->itemId == data_ov001_021ed358.itemId) {
            desc->unk_06 = i;
            return;
        }
    }

    curPage = (u16)(HW_Div(subDesc->unk_08, 6) + 1);
    totalPages = (u16)HW_Div(data_ov001_021edb38[tabIdx], 6);
    if (HW_DivMod(data_ov001_021edb38[tabIdx], 6) > 0) {
        totalPages++;
    }
    if (totalPages == 1 || curPage >= totalPages) {
        return;
    }

    subDesc->unk_08 += 6;
    visCount = Menu_ClampAddU16(subDesc->unk_08, subDesc->unk_02, 6);
    entry = &list[subDesc->unk_08];
    for (i = 0; i < visCount; i++, entry++) {
        if (entry->itemId == data_ov001_021ed358.itemId) {
            desc->unk_06 = i;
            return;
        }
    }
    subDesc->unk_08 += 6;
}

void Amigo_InitAndBuildList(void) {
    g_AmigoRecords[0].flags.bits.isValid = 1;
    if (data_02072f00 != 1) {
        AmigoPartyChar *ch = Party_GetCharacter(0);
        const u16 *src = data_02074de0;
        ((AmigoRecordDetail *)&g_AmigoRecords[0])->spriteId = ch->spriteId;
        GlyphStr_CopyRange(data_020758f4, src, src + 8);
    }
    Amigo_ValidateRecords();
    data_ov001_021edb58.amigoCount = 0;
    if (data_ov001_021edb58.mode < 1) {
        data_ov001_021c7c8c[data_ov001_021edb58.mode]();
    }
}

void Amigo_SortAndBuildList(void) {
    switch (data_ov001_021edb58.sortOrder) {
    case 0:
        Amigo_BuildListDescending();
        break;
    case 1:
        Amigo_BuildListAscending();
        break;
    }
}

void Amigo_BuildListDescending(void) {
    AmigoListEntry *dst = data_ov001_021ea620;
    u16 i;
    u16 recIdx;

    recIdx = 0x64;
    i = 0;

    do {
        if (g_AmigoRecords[recIdx].flags.bits.isValid != 0) {
            dst->flags.bits.isValid = 1;
            dst->flags.bits.displayOrder = (u16)(i + 1);
            dst->flags.bits.recordIdx = recIdx;
            Mem_Copy(&g_AmigoRecords[recIdx], dst, sizeof(AmigoRecord));
            data_ov001_021edb58.amigoCount++;
            dst++;
        }
        i++;
        recIdx--;
    } while (i < 0x65);
}

void Amigo_BuildListAscending(void) {
    AmigoListEntry *dst = data_ov001_021ea620;
    u16 i = 0;

    do {
        if (g_AmigoRecords[i].flags.bits.isValid != 0) {
            dst->flags.bits.isValid = 1;
            dst->flags.bits.displayOrder = (u16)(i + 1);
            dst->flags.bits.recordIdx = i;
            Mem_Copy(&g_AmigoRecords[i], dst, sizeof(AmigoRecord));
            data_ov001_021edb58.amigoCount++;
            dst++;
        }
        i++;
    } while (i < 0x65);
}

void Amigo_ValidateRecords(void) {
    u16 i;
    AmigoRecordDetail *rec;

    for (i = 0; i < 0x65; i++) {
        rec = &((AmigoRecordDetail *)g_AmigoRecords)[i];
        if (rec->flags.bits.isValid == 0) {
            continue;
        }
        rec->flags.bits.gender = (rec->flags.bits.gender >= 1) ? 1 : rec->flags.bits.gender;
        rec->flags.bits.element = (rec->flags.bits.element >= 1) ? 1 : rec->flags.bits.element;
        rec->flags.bits.unk_04 = (rec->flags.bits.unk_04 >= 0x31F) ? 0x31F : rec->flags.bits.unk_04;
        if (rec->charId == 0 || rec->charId > 2) {
            rec->spriteId = (u8)(rec->flags.bits.gender + 1);
            rec->charId = rec->spriteId;
        }
        rec->unk_0A = (rec->unk_0A >= 0x1FF) ? 0x1FF : rec->unk_0A;
        rec->flags.bits.level = (rec->flags.bits.level >= 99) ? 99 : rec->flags.bits.level;
        rec->flags.bits.badge = (rec->flags.bits.badge >= 7) ? 7 : rec->flags.bits.badge;
        rec->date.year = (rec->date.year >= 99) ? 99 : rec->date.year;
        rec->date.month = (rec->date.month >= 12) ? 12 : rec->date.month;
        rec->date.day = (rec->date.day >= 31) ? 31 : rec->date.day;
        rec->date.weekday = (rec->date.weekday >= 6) ? 6 : rec->date.weekday;
        rec->date.hour = (rec->date.hour >= 23) ? 23 : rec->date.hour;
        rec->date.minute = (rec->date.minute >= 59) ? 59 : rec->date.minute;
    }
}

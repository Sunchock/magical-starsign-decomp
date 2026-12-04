#include "types.h"

typedef struct BestiaryDescView {
    u8 unk_00[0x88];
    u16 endMarker;
} BestiaryDescView;

typedef struct BestiaryDescLineInfo {
    u16 unk_00;
    u16 lineCount;
} BestiaryDescLineInfo;

extern BestiaryDescView data_ov001_021ed458;
extern BestiaryDescLineInfo data_ov001_021edb58;
extern u16 data_ov001_021ed4e0[];

extern const u8 *BestiaryMsg_GetDescPtr(s32 index);
extern const u8 *func_02004694(const u8 *str, u16 lineIndex);
extern void Mem_Copy(const void *src, void *dst, u32 size);
extern void Mem_Fill(void *dst, u32 size, u32 value);
extern void func_ov001_021ac570(u16 *dst, const u16 *src);

void Bestiary_LoadEnemyDesc(s32 enemyId, s16 lineIdx) {
    u16 buf[800];
    const u8 *text;
    const u8 *start;
    const u8 *end;
    u32 len;
    u16 *dst;

    data_ov001_021ed458.endMarker = 0xFFFF;
    text = BestiaryMsg_GetDescPtr(enemyId);
    data_ov001_021edb58.lineCount = 1;
    start = func_02004694(text, (u16)lineIdx);
    if (start == NULL) {
        return;
    }
    end = func_02004694(text, (u16)(lineIdx + 1));
    if (end == NULL) {
        return;
    }
    len = (u16)((u32)end - (u32)start);
    Mem_Copy(start, buf, len);
    dst = data_ov001_021ed4e0;
    buf[(u16)(len >> 1)] = 0xFFFF;
    Mem_Fill(dst, 0x640, 0xFFFFFFFF);
    func_ov001_021ac570(dst, buf);
}

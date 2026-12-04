#include "gfx.h"
#include "types.h"

extern u32 RNG_Next(void);

u16 AnimSeq4_GetDuration(const void *seq);
void *AnimSeq4_GetEntry(void *bank, u16 idx);
u16 AnimSeq6_GetDuration(const void *seq);
void *AnimSeq6_GetEntry(void *bank, u16 idx);
u16 AnimSeq2_GetDuration(const void *seq);
void *AnimSeq2_GetEntry(void *bank, u16 idx);
u16 AnimSeq14_GetDuration(const void *seq);
void *AnimSeq14_GetEntry(void *bank, u16 idx);

/* Reverse emission order for mwccarm 1.2/sp4 */

u16 Anim_RandU16(void) {
    return (u16)RNG_Next();
}

void *CellBank_GetEntry(void *bank, u16 idx) {
    u8 *p = (u8 *)bank + 2;
    u8 *res;
    u16 i = 0;

    do {
        u16 count = *(u16 *)p;
        res = p;
        p = p + 2 + count * 6;
        i++;
    } while (i <= idx);
    return res;
}

u8 AnimSeq4_SampleFrame(void *bank, u16 idx, u16 time) {
    u8 *seq = (u8 *)AnimSeq4_GetEntry(bank, idx);
    u16 total = AnimSeq4_GetDuration(seq);
    u8 *frame;
    u16 sum;

    if (time >= total) {
        time = (u16)HW_DivMod(time, total);
    }
    frame = seq + 2;
    sum = 0;
    while (1) {
        sum += *(u16 *)(frame + 2);
        if (sum >= time) {
            break;
        }
        frame += 4;
    }
    return *frame;
}

void *AnimSeq4_GetEntry(void *bank, u16 idx) {
    u8 *p = (u8 *)bank + 2;
    u16 i;

    for (i = 0; i < idx; i++) {
        u8 count = *p;
        p += 2;
        p += count * 4;
    }
    return p;
}

u16 AnimSeq4_GetDuration(const void *seq) {
    u8 count = *(const u8 *)seq;
    const u8 *p = (const u8 *)seq + 2;
    u16 sum = 0;
    u16 i;

    for (i = 0; i < count; i++) {
        sum += *(const u16 *)(p + 2);
        p += 4;
    }
    return sum;
}

void *func_02004d74(void *hdr) {
    return (u8 *)hdr + *(u16 *)((u8 *)hdr + 2);
}

void *func_02004d68(void *hdr) {
    return (u8 *)hdr + *(u16 *)((u8 *)hdr + 4);
}

void *func_02004d24(void *bank, u16 idx) {
    u8 *p = (u8 *)bank + 2;
    u8 *res;
    u16 i = 0;

    do {
        u16 count1 = *(u16 *)p;
        u16 count2;
        res = p + 2 + count1 * 6;
        count2 = *(u16 *)res;
        p = res + 2 + count2 * 6;
        i++;
    } while (i <= idx);
    return res;
}

void *func_02004cec(void *bank, u16 idx) {
    u8 *p = (u8 *)bank + 2;
    u8 *res;
    u16 i = 0;

    do {
        u16 count = *(u16 *)p;
        res = p;
        p = p + 2 + count * 6;
        i++;
    } while (i <= idx);
    return res;
}

void *func_02004cb4(void *bank, u16 idx) {
    u8 *p = (u8 *)bank + 2;
    u8 *res;
    u16 i = 0;

    do {
        u16 count = *(u16 *)p;
        res = p;
        p = p + 2 + count * 6;
        i++;
    } while (i <= idx);
    return res;
}

u8 AnimSeq6_SampleFrame(void *bank, u16 idx, u16 time) {
    u8 *seq = (u8 *)AnimSeq6_GetEntry(bank, idx);
    u16 total = AnimSeq6_GetDuration(seq);
    u8 *frame;
    u16 sum;

    if (time >= total) {
        time = (u16)HW_DivMod(time, total);
    }
    frame = seq + 6;
    sum = 0;
    while (1) {
        sum += *(frame + 1);
        if (sum >= time) {
            break;
        }
        frame += 2;
    }
    return *frame;
}

u8 AnimSeq2_SampleFrame(void *bank, u16 idx, u16 time) {
    u8 *seq = (u8 *)AnimSeq2_GetEntry(bank, idx);
    u16 total = AnimSeq2_GetDuration(seq);
    u8 *frame;
    u16 sum;

    if (time >= total) {
        time = (u16)HW_DivMod(time, total);
    }
    frame = seq + 2;
    sum = 0;
    while (1) {
        sum += *(frame + 1);
        if (sum >= time) {
            break;
        }
        frame += 2;
    }
    return *frame;
}

u8 AnimSeq14_SampleFrame(void *bank, u16 idx, u16 time) {
    u8 *seq = (u8 *)AnimSeq14_GetEntry(bank, idx);
    u16 total = AnimSeq14_GetDuration(seq);
    u8 *frame;
    u16 sum;

    if (time >= total) {
        time = (u16)HW_DivMod(time, total);
    }
    frame = seq + 2;
    sum = 0;
    while (1) {
        sum += *(u16 *)(frame + 2);
        if (sum >= time) {
            break;
        }
        frame += 0x0E;
    }
    return *frame;
}

void *AnimSeq6_GetEntry(void *bank, u16 idx) {
    u8 *p = (u8 *)bank + 2;
    u16 i;

    for (i = 0; i < idx; i++) {
        u8 count = *(p + 4);
        p += 6;
        p += count * 2;
    }
    return p;
}

void *AnimSeq2_GetEntry(void *bank, u16 idx) {
    u8 *p = (u8 *)bank + 2;
    u16 i;

    for (i = 0; i < idx; i++) {
        u16 count = *(u16 *)p;
        p += 2;
        p += count * 2;
    }
    return p;
}

void *AnimSeq14_GetEntry(void *bank, u16 idx) {
    u8 *p = (u8 *)bank + 2;
    u16 i;

    for (i = 0; i < idx; i++) {
        u16 count = *(u16 *)p;
        p += 2;
        p += count * 0x0E;
    }
    return p;
}

u16 AnimSeq6_GetDuration(const void *seq) {
    u8 count = *((const u8 *)seq + 4);
    const u8 *p = (const u8 *)seq + 6;
    u16 sum = 0;
    u16 i;

    for (i = 0; i < count; i++) {
        sum += *(p + 1);
        p += 2;
    }
    return sum;
}

u16 AnimSeq2_GetDuration(const void *seq) {
    const u8 *p = (const u8 *)seq + 2;
    u16 sum = 0;
    u16 i;

    for (i = 0; i < *(const u16 *)seq; i++) {
        sum += *(p + 1);
        p += 2;
    }
    return sum;
}

u16 AnimSeq14_GetDuration(const void *seq) {
    const u8 *p = (const u8 *)seq + 2;
    u16 sum = 0;
    u16 i;

    for (i = 0; i < *(const u16 *)seq; i++) {
        sum += *(const u16 *)(p + 2);
        p += 0x0E;
    }
    return sum;
}

void *func_020049e8(void *hdr) {
    return (u8 *)hdr + *(u16 *)((u8 *)hdr + 2);
}

void *func_020049dc(void *hdr) {
    return (u8 *)hdr + *(u16 *)((u8 *)hdr + 4);
}

#include "types.h"

extern u32 RNG_Next(void);
extern u32 func_02005170(u32 a, u32 b);

u16 func_02004d80(const void *seq);
void *func_02004dd4(void *bank, u16 idx);
u16 func_02004a9c(const void *seq);
void *func_02004b54(void *bank, u16 idx);
u16 func_02004a48(const void *seq);
void *func_02004b24(void *bank, u16 idx);
u16 func_020049f4(const void *seq);
void *func_02004af0(void *bank, u16 idx);

/* Reverse emission order for mwccarm 1.2/sp4 */

u16 func_02004ea0(void) {
    return (u16)RNG_Next();
}

void *func_02004e68(void *bank, u16 idx) {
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

u8 func_02004e04(void *bank, u16 idx, u16 time) {
    u8 *seq = (u8 *)func_02004dd4(bank, idx);
    u16 total = func_02004d80(seq);
    u8 *frame;
    u16 sum;

    if (time >= total) {
        time = (u16)func_02005170(time, total);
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

void *func_02004dd4(void *bank, u16 idx) {
    u8 *p = (u8 *)bank + 2;
    u16 i;

    for (i = 0; i < idx; i++) {
        u8 count = *p;
        p += 2;
        p += count * 4;
    }
    return p;
}

u16 func_02004d80(const void *seq) {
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

u8 func_02004c50(void *bank, u16 idx, u16 time) {
    u8 *seq = (u8 *)func_02004b54(bank, idx);
    u16 total = func_02004a9c(seq);
    u8 *frame;
    u16 sum;

    if (time >= total) {
        time = (u16)func_02005170(time, total);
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

u8 func_02004bec(void *bank, u16 idx, u16 time) {
    u8 *seq = (u8 *)func_02004b24(bank, idx);
    u16 total = func_02004a48(seq);
    u8 *frame;
    u16 sum;

    if (time >= total) {
        time = (u16)func_02005170(time, total);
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

u8 func_02004b88(void *bank, u16 idx, u16 time) {
    u8 *seq = (u8 *)func_02004af0(bank, idx);
    u16 total = func_020049f4(seq);
    u8 *frame;
    u16 sum;

    if (time >= total) {
        time = (u16)func_02005170(time, total);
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

void *func_02004b54(void *bank, u16 idx) {
    u8 *p = (u8 *)bank + 2;
    u16 i;

    for (i = 0; i < idx; i++) {
        u8 count = *(p + 4);
        p += 6;
        p += count * 2;
    }
    return p;
}

void *func_02004b24(void *bank, u16 idx) {
    u8 *p = (u8 *)bank + 2;
    u16 i;

    for (i = 0; i < idx; i++) {
        u16 count = *(u16 *)p;
        p += 2;
        p += count * 2;
    }
    return p;
}

void *func_02004af0(void *bank, u16 idx) {
    u8 *p = (u8 *)bank + 2;
    u16 i;

    for (i = 0; i < idx; i++) {
        u16 count = *(u16 *)p;
        p += 2;
        p += count * 0x0E;
    }
    return p;
}

u16 func_02004a9c(const void *seq) {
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

u16 func_02004a48(const void *seq) {
    const u8 *p = (const u8 *)seq + 2;
    u16 sum = 0;
    u16 i;

    for (i = 0; i < *(const u16 *)seq; i++) {
        sum += *(p + 1);
        p += 2;
    }
    return sum;
}

u16 func_020049f4(const void *seq) {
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

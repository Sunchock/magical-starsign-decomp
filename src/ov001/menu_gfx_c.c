#include "gfx.h"
#include "menu.h"

typedef struct MenuGfxDirtyFlags {
    u8 unk_00[0x128];
    struct {
        u32 unk_00 : 24;
        u32 bit24 : 1;
        u32 unk_19 : 7;
    } flags_128;        /* +0x128 */
    u8 unk_12C[0x10];
    struct {
        u32 unk_00 : 13;
        u32 bit13 : 1;
        u32 unk_0E : 18;
    } flags_13C;        /* +0x13C */
} MenuGfxDirtyFlags;

typedef struct MenuGfxSubBgDirtyState {
    u8 unk_00[0xBCC];
    u32 bg1Dirty;       /* +0xBCC */
} MenuGfxSubBgDirtyState;

typedef struct MenuGfxMainBgDirtyState {
    u8 unk_00[0x6E8];
    u32 bg1Dirty;       /* +0x6E8 */
} MenuGfxMainBgDirtyState;

typedef struct MenuGfxA8Flags {
    u8 unk_00[0xA8];
    struct {
        u16 unk_00 : 7;
        u16 bit7 : 1;
        u16 unk_08 : 8;
    } flags_A8;         /* +0xA8 */
} MenuGfxA8Flags;

extern u16 data_02072f00;

extern const u8 data_ov001_021c54ac[];
extern const u8 data_ov001_021c7540[];
extern ScreenBuf data_ov001_021dc220;
extern u8 data_ov001_021dd220[];
extern MenuGfxSubBgDirtyState data_ov001_021e0158;
extern u8 data_ov001_021e0aa0[];
extern u8 data_ov001_021e0ce0[];
extern ScreenBuf data_ov001_021e0d3c;
extern u8 data_ov001_021e1d3c[];
extern MenuGfxMainBgDirtyState data_ov001_021e5158;
extern u8 data_ov001_021e55bc[];
extern u8 data_ov001_021e57fc[];
extern MenuGfxA8Flags data_ov001_02209758;
extern MenuGfxDirtyFlags data_ov001_02233158;
extern u8 data_ov001_0223b48c[];
extern u8 data_ov001_0223b60c[];
extern u8 data_ov001_0223b68c[];
extern u8 data_ov001_0223b84c[];
extern u8 data_ov001_0223b88c[];
extern u8 data_ov001_0223ba0c[];
extern u8 data_ov001_0223ba6c[];
extern u8 data_ov001_0223ba8c[];
extern u8 data_ov001_0223bc2c[];
extern u8 data_ov001_0223bc4c[];
extern u8 data_ov001_0223bc6c[];

extern void *Heap_Alloc(u32 size);
extern void Heap_Free(void *ptr);
extern void Mem_Copy(const void *src, void *dst, u32 size);
extern void Mem_Zero(void *dst, u32 size);
extern void LZ_Decompress16(const void *src, void *dst);
extern void func_02002868(const void *src, void *dst, u32 size);
extern void func_020028ac(const void *src, void *dst, u32 size);
extern void func_02002f34(ScreenBuf *scr, const void *src, u32 palIdx, u32 size);

extern void Menu_LoadMainBg1CommonLayout(s32 entryIdx);
extern void Menu_LoadSubBg1CommonLayout(s32 entryIdx);
extern void Menu_LoadLangEntry(s32 entryIdx, void *dst, s32 size);
extern void Menu_LoadCommonEntry(s32 entryIdx, void *dst, s32 size);

void Menu_LoadMainWindowTheme(u32 themeIdx);
void Menu_LoadSubWindowTheme(u32 themeIdx);
void Menu_SetWindowAccentPal(s32 colorIdx, s32 isSub);
void Menu_LoadMainScreenGfx(void);
void Menu_LoadSubObjAltGfxAndPal(void);
void Menu_LoadSubObjCommon4AGfx(void);
void Menu_InitSubScreenGfx(void);
void Menu_LoadSubBgGfxAndPal(void);
void Menu_LoadSubObjGfxAndPal(void);
void Menu_LoadSubObjLang1BTiles(void);
void Menu_LoadSubObjLang1ETiles(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Menu_LoadMainWindowTheme(u32 themeIdx) {
    void *buf;
    u16 baseEntry;

    buf = Heap_Alloc(0x8000);
    if (themeIdx > 7) {
        themeIdx = 0;
    }
    baseEntry = (u16)(themeIdx * 3 + 0x18);
    Menu_LoadCommonEntry(baseEntry, buf, -1);
    LZ_Decompress16(buf, (void *)0x06008000);
    Menu_LoadCommonEntry((u16)(baseEntry + 1), buf, 0x20);
    func_02002f34(&data_ov001_021dc220, buf, 0xC, 0x20);
    if (data_ov001_02233158.flags_128.bit24 != 0) {
        Mem_Copy(buf, data_ov001_0223b60c, 0x20);
    }
    Heap_Free(buf);
    Menu_LoadSubBg1CommonLayout((u16)(baseEntry + 2));
    Menu_SetWindowAccentPal((s32)themeIdx, 0);
    if (data_ov001_02233158.flags_128.bit24 == 0) {
        void *bg1 = data_ov001_021dd220;
        func_020178b8(bg1, 0x1000);
        func_02002868(bg1, (void *)0x0601D000, 0x1000);
        data_ov001_021e0158.bg1Dirty = 0;
        func_020028ac(data_ov001_021e0aa0, (void *)0x05000180, 0x20);
        func_020028ac(data_ov001_021e0ce0, (void *)0x050003C0, 0x20);
    }
    if (data_ov001_02209758.flags_A8.bit7 != 0) {
        func_020028d4((void *)0x0640C400, 0x800);
    }
}

void Menu_LoadSubWindowTheme(u32 themeIdx) {
    void *buf;
    u16 baseEntry;

    buf = Heap_Alloc(0x8000);
    if (themeIdx > 7) {
        themeIdx = 0;
    }
    baseEntry = (u16)(themeIdx * 3 + 0x18);
    Menu_LoadCommonEntry(baseEntry, buf, -1);
    LZ_Decompress16(buf, (void *)0x06208000);
    Menu_LoadCommonEntry((u16)(baseEntry + 1), buf, 0x20);
    func_02002f34(&data_ov001_021e0d3c, buf, 0xC, 0x20);
    if (data_ov001_02233158.flags_13C.bit13 != 0) {
        Mem_Copy(buf, data_ov001_0223ba0c, 0x20);
    }
    Heap_Free(buf);
    Menu_LoadMainBg1CommonLayout((u16)(baseEntry + 2));
    Menu_SetWindowAccentPal((s32)themeIdx, 1);
    if (data_ov001_02233158.flags_13C.bit13 == 0) {
        void *bg1 = data_ov001_021e1d3c;
        func_020178b8(bg1, 0x1000);
        func_02002868(bg1, (void *)0x0620E000, 0x1000);
        data_ov001_021e5158.bg1Dirty = 0;
        func_020028ac(data_ov001_021e55bc, (void *)0x05000580, 0x20);
        func_020028ac(data_ov001_021e57fc, (void *)0x050007C0, 0x20);
    }
}

void Menu_SetWindowAccentPal(s32 colorIdx, s32 isSub) {
    u16 *pal;
    s32 idx;

    pal = (u16 *)Heap_Alloc(0x20);
    Mem_Zero(pal, 0x20);
    idx = colorIdx * 3;
    pal[0xD] = (u16)(data_ov001_021c7540[idx] |
                     (data_ov001_021c7540[idx + 1] << 5) |
                     (data_ov001_021c7540[idx + 2] << 10));
    if (isSub != 0) {
        func_02002f34(&data_ov001_021e0d3c, pal, 0x1E, 0x20);
    } else {
        func_02002f34(&data_ov001_021dc220, pal, 0x1E, 0x20);
    }
    if (isSub != 0) {
        if (data_ov001_02233158.flags_13C.bit13 != 0) {
            Mem_Copy(pal, data_ov001_0223bc4c, 0x20);
        }
    } else {
        if (data_ov001_02233158.flags_128.bit24 != 0) {
            Mem_Copy(pal, data_ov001_0223b84c, 0x20);
        }
    }
    Heap_Free(pal);
}

void Menu_LoadMainScreenGfx(void) {
    void *buf;

    buf = Heap_Alloc(0x8000);
    Menu_LoadLangEntry(0x28, buf, 0x4000);
    func_020028ac(buf, (void *)0x06000000, 0x4000);
    Menu_LoadLangEntry(0x29, buf, 0x80);
    func_02002f34(&data_ov001_021dc220, buf, 0, 0x80);
    if (data_ov001_02233158.flags_128.bit24 != 0) {
        Mem_Copy(buf, data_ov001_0223b48c, 0x80);
    }
    Menu_LoadLangEntry(0x1C, buf, 0x2400);
    func_020028ac(buf, (void *)0x06408000, 0x2400);
    Menu_LoadLangEntry(0x20, buf, 0x160);
    func_02002f34(&data_ov001_021dc220, buf, 0x10, 0x160);
    if (data_ov001_02233158.flags_128.bit24 != 0) {
        Mem_Copy(buf, data_ov001_0223b68c, 0x160);
    }
    Heap_Free(buf);
}

void Menu_LoadSubObjAltGfxAndPal(void) {
    void *buf;

    buf = Heap_Alloc(0x8000);
    Menu_LoadLangEntry(0x1C, buf, 0x2400);
    func_020028ac(buf, (void *)0x06608000, 0x2400);
    Menu_LoadLangEntry(0x20, buf, 0x160);
    func_02002f34(&data_ov001_021e0d3c, buf, 0x10, 0x160);
    if (data_ov001_02233158.flags_13C.bit13 != 0) {
        Mem_Copy(buf, data_ov001_0223ba8c, 0x160);
    }
    Heap_Free(buf);
}

void Menu_LoadSubObjCommon4AGfx(void) {
    void *buf;

    buf = Heap_Alloc(0x8000);
    Menu_LoadCommonEntry(0x4A, buf, 0x400);
    func_020028ac(buf, (void *)0x0660BC00, 0x400);
    Menu_LoadCommonEntry(0x4B, buf, 0x20);
    func_02002f34(&data_ov001_021e0d3c, buf, 0x1D, 0x20);
    if (data_ov001_02233158.flags_13C.bit13 != 0) {
        Mem_Copy(buf, data_ov001_0223bc2c, 0x20);
    }
    Heap_Free(buf);
}

void Menu_InitSubScreenGfx(void) {
    Menu_LoadSubBgGfxAndPal();
    Menu_LoadSubObjGfxAndPal();
    func_02002f34(&data_ov001_021e0d3c, data_ov001_021c54ac, 0xF, 0x20);
    func_02002f34(&data_ov001_021e0d3c, data_ov001_021c54ac, 0x1F, 0x20);
    if (data_ov001_02233158.flags_13C.bit13 != 0) {
        Mem_Copy(data_ov001_021c54ac, data_ov001_0223ba6c, 0x20);
        Mem_Copy(data_ov001_021c54ac, data_ov001_0223bc6c, 0x20);
    }
}

void Menu_LoadSubBgGfxAndPal(void) {
    void *buf;

    buf = Heap_Alloc(0x8000);
    Menu_LoadLangEntry(0, buf, -1);
    LZ_Decompress16(buf, (void *)0x06200000);
    Menu_LoadLangEntry(1, buf, 0x100);
    func_02002f34(&data_ov001_021e0d3c, buf, 0, 0x100);
    if (data_ov001_02233158.flags_13C.bit13 != 0) {
        Mem_Copy(buf, data_ov001_0223b88c, 0x100);
    }
    Heap_Free(buf);
}

void Menu_LoadSubObjGfxAndPal(void) {
    void *buf;

    buf = Heap_Alloc(0x8000);
    if (data_02072f00 == 2) {
        Menu_LoadLangEntry(0x26, buf, 0x3800);
        func_020028ac(buf, (void *)0x06600000, 0x3800);
        Menu_LoadLangEntry(0x27, buf, 0x120);
        func_02002f34(&data_ov001_021e0d3c, buf, 0x10, 0x120);
    } else {
        Menu_LoadLangEntry(0x1A, buf, 0x8000);
        func_020028ac(buf, (void *)0x06600000, 0x8000);
        Menu_LoadLangEntry(0x1B, buf, 0x3400);
        func_020028ac(buf, (void *)0x06608000, 0x3400);
        Menu_LoadCommonEntry(0x4C, buf, 0x400);
        func_020028ac(buf, (void *)0x0660B800, 0x400);
        Menu_LoadLangEntry(0x1F, buf, 0x120);
        func_02002f34(&data_ov001_021e0d3c, buf, 0x10, 0x120);
        if (data_ov001_02233158.flags_13C.bit13 != 0) {
            Mem_Copy(buf, data_ov001_0223ba8c, 0x120);
        }
    }
    Heap_Free(buf);
}

void Menu_LoadSubObjLang1BTiles(void) {
    void *buf;

    buf = Heap_Alloc(0x8000);
    Menu_LoadLangEntry(0x1B, buf, 0x3400);
    func_020028ac(buf, (void *)0x06608000, 0x3400);
    Heap_Free(buf);
}

void Menu_LoadSubObjLang1ETiles(void) {
    void *buf;

    buf = Heap_Alloc(0x8000);
    Menu_LoadLangEntry(0x1E, buf, 0x3000);
    func_020028ac(buf, (void *)0x06608000, 0x2E00);
    Heap_Free(buf);
}

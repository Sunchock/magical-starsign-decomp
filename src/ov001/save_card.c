#include "save.h"

typedef struct SaveAsyncCtx {
    u8 unk_00[0x18];
    u32 unk_18;
    u8 unk_1C[8];
    u32 flags;
} SaveAsyncCtx;

extern void Mem_Fill(void *dst, u32 byteSize, u32 value);
extern s32 OS_GetLockID(void);
extern void OS_ReleaseLockID(u16 id);
extern void CARD_LockBackup(u16 id);
extern void CARD_UnlockBackup(u16 id);
extern s32 func_0202055c(u16 type);
extern u32 func_020206a4(void);
extern s32 func_020206b8(u32 src, u32 dst, u32 len, void *callback, void *arg,
                        s32 isAsync, s32 reqType, s32 retryCount, s32 mode);
extern void Menu_WaitWirelessSync(void);

extern SaveAsyncCtx data_0218e0c8;
extern u8 data_ov001_021d3158[];

void SaveCard_WriteAsyncCallback(void);
s32 SaveCard_WriteSectors(u16 sector, const void *src, u16 count);
s32 SaveCard_WriteSectorRaw(u32 sector, const void *src);
s32 SaveCard_VerifySectorRaw(u32 sector, const void *src);
s32 SaveCard_ReadSectorRaw(u32 sector, void *dst);
s32 SaveCard_WriteSectorsSync(u16 sector, const u8 *src, u16 count);
s32 SaveCard_ReadSectors(u16 sector, u8 *dst, u16 count);
s32 SaveCard_IdentifyFlash(void);

s32 SaveCard_CheckAndProbe(void) {
    u8 buf[0x1000];

    data_0207326c.lastError = 0;
    if (!data_0207326c.flags.bits.cardDetected) {
        data_0207326c.lastError = 4;
        return 0;
    }

    if (SaveCard_IdentifyFlash() == 0) {
        data_0207326c.lastError = 4;
        data_0207326c.flags.bits.cardDetected = 0;
        return 0;
    }

    return SaveCard_ReadSectors(0, buf, 1) != 0;
}

s32 SaveCard_IdentifyFlash(void) {
    s32 lockId;

    lockId = OS_GetLockID();
    if (lockId == -3) {
        return 0;
    }

    CARD_LockBackup((u16)lockId);
    func_0202055c(0x1202);
    CARD_UnlockBackup((u16)lockId);
    OS_ReleaseLockID((u16)lockId);
    return (u8)func_020206a4() == 2;
}

s32 SaveCard_ReadSectors(u16 sector, u8 *dst, u16 count) {
    s32 lockId;

    lockId = OS_GetLockID();
    if (lockId == -3) {
        return 0;
    }

    CARD_LockBackup((u16)lockId);
    while (count-- != 0) {
        if (SaveCard_ReadSectorRaw(sector, dst) == 0) {
            data_0207326c.lastError = 1;
            CARD_UnlockBackup((u16)lockId);
            OS_ReleaseLockID((u16)lockId);
            return 0;
        }
        if (SaveCard_VerifySectorRaw(sector, dst) == 0) {
            data_0207326c.lastError = 3;
            CARD_UnlockBackup((u16)lockId);
            OS_ReleaseLockID((u16)lockId);
            return 0;
        }
        sector++;
        dst += 0x1000;
    }

    CARD_UnlockBackup((u16)lockId);
    OS_ReleaseLockID((u16)lockId);
    return 1;
}

s32 SaveCard_WriteSectorsSync(u16 sector, const u8 *src, u16 count) {
    s32 lockId;

    lockId = OS_GetLockID();
    if (lockId == -3) {
        return 0;
    }

    CARD_LockBackup((u16)lockId);
    while (count-- != 0) {
        if (SaveCard_WriteSectorRaw(sector, src) == 0) {
            data_0207326c.lastError = 2;
            CARD_UnlockBackup((u16)lockId);
            OS_ReleaseLockID((u16)lockId);
            return 0;
        }
        if (SaveCard_VerifySectorRaw(sector, src) == 0) {
            data_0207326c.lastError = 3;
            CARD_UnlockBackup((u16)lockId);
            OS_ReleaseLockID((u16)lockId);
            return 0;
        }
        sector++;
        src += 0x1000;
    }

    CARD_UnlockBackup((u16)lockId);
    OS_ReleaseLockID((u16)lockId);
    return 1;
}

s32 SaveCard_ReadSectorRaw(u32 sector, void *dst) {
    return func_020206b8(sector << 12, (u32)dst, 0x1000, 0, 0, 0, 6, 1, 0);
}

s32 SaveCard_WriteSectorRaw(u32 sector, const void *src) {
    return func_020206b8((u32)src, sector << 12, 0x1000, 0, 0, 0, 7, 10, 1);
}

s32 SaveCard_VerifySectorRaw(u32 sector, const void *src) {
    return func_020206b8((u32)src, sector << 12, 0x1000, 0, 0, 0, 9, 1, 1);
}

s32 SaveCard_WriteSectors(u16 sector, const void *src, u16 count) {
    s32 lockId;

    lockId = OS_GetLockID();
    if (lockId == -3) {
        return 0;
    }

    CARD_LockBackup((u16)lockId);
    func_020206b8((u32)src, (u32)sector << 12, (u32)count << 12,
                  (void *)SaveCard_WriteAsyncCallback, 0, 1, 7, 10, 2);
    data_0218e0c8.flags |= 0x20;
    data_0218e0c8.flags &= ~0x40;
    Menu_WaitWirelessSync();
    CARD_UnlockBackup((u16)lockId);
    OS_ReleaseLockID((u16)lockId);
    return 1;
}

void SaveCard_WriteAsyncCallback(void) {
    data_0218e0c8.flags |= 0x40;
}

void SaveCard_EraseHeaderSectors(void) {
    Mem_Fill(data_ov001_021d3158, 0x2000, 0xFFFFFFFF);
    SaveCard_WriteSectorsSync(0, data_ov001_021d3158, 2);
}

void SaveCard_EraseAllSectors(void) {
    u8 *buf;
    u16 i;

    buf = data_ov001_021d3158;
    Mem_Fill(buf, 0x4000, 0xFFFFFFFF);
    data_0218e0c8.unk_18 = 0;

    for (i = 0; i < 0x10; i++) {
        SaveCard_WriteSectors((u16)(i << 2), buf, 4);
    }
}

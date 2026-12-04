#include "types.h"

typedef struct HeapBlock {
    u32 size;
    u16 magic;
    u8 used;
    u8 pad_07;
    struct HeapBlock *next;
    struct HeapBlock *prev;
} HeapBlock;

extern HeapBlock data_020a3088;
extern HeapBlock data_020a30a0;

extern void *OS_GetArenaHi(s32 id);
extern void *OS_GetArenaLo(s32 id);
extern void *OS_InitAlloc(s32 id, void *arenaStart, void *arenaEnd, s32 maxHeaps);
extern void OS_SetArenaLo(s32 id, void *lo);
extern void *OS_AllocFromArenaLo(s32 id, u32 size, u32 align);
extern s32 OS_CreateHeap(s32 id, void *start, void *end);
extern s32 OS_SetCurrentHeap(s32 id, s32 heap);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Heap_Init(void) {
    u16 magic = 0x564D;

    data_020a3088.size = 0x14;
    data_020a3088.magic = magic;
    data_020a3088.used = 1;
    data_020a3088.prev = &data_020a30a0;
    data_020a3088.next = &data_020a30a0;

    data_020a30a0.size = 0x10000;
    data_020a30a0.magic = magic;
    data_020a30a0.used = 0;
    data_020a30a0.prev = &data_020a3088;
    data_020a30a0.next = data_020a30a0.prev;
}

void *Heap_Alloc(u32 size) {
    HeapBlock *cur;
    u32 alignedSize = (size + 0x13) & ~3U;

    for (cur = data_020a3088.next; cur != &data_020a3088; cur = cur->next) {
        if (!cur->used && cur->size >= alignedSize) {
            u32 rem = cur->size - alignedSize;
            if (rem > 0x100) {
                HeapBlock *split = (HeapBlock *)((u8 *)cur + alignedSize);
                split->size = rem;
                split->magic = 0x564D;
                split->used = 0;
                cur->next->prev = split;
                split->next = cur->next;
                cur->next = split;
                split->prev = cur;
                cur->size = alignedSize;
                cur->used = 1;
            } else {
                cur->used = 1;
            }
            return (u8 *)cur + 0x10;
        }
    }
    return NULL;
}

void Heap_Free(void *ptr) {
    HeapBlock *block = (HeapBlock *)((u8 *)ptr - 0x10);

    if (block->magic != 0x564D) {
        block->used = 0;
        return;
    }
    if (!block->prev->used) {
        block->next->prev = block->prev;
        block->prev->next = block->next;
        block->prev->size += block->size;
        block = block->prev;
    }
    if (!block->next->used) {
        block->next->next->prev = block;
        block->size += block->next->size;
        block->next = block->next->next;
    }
    block->used = 0;
}

void Arena_InitMainHeap(void) {
    void *arenaHi = OS_GetArenaHi(0);
    void *arenaLo = OS_GetArenaLo(0);
    void *nstart;
    void *heapStart;
    s32 heap;

    nstart = OS_InitAlloc(0, arenaLo, arenaHi, 3);
    OS_SetArenaLo(0, nstart);
    heapStart = OS_AllocFromArenaLo(0, 0x20000, 0x20);
    heap = OS_CreateHeap(0, heapStart, (u8 *)heapStart + 0x20000);
    OS_SetCurrentHeap(0, heap);
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_sce_kernel.h"
#include "tlg_game_gomalloc012fe750.h"

/* derived names: the sizes of all the blocks, of the second list's alone,
 * and the number of blocks */
struct GomallocSizes012fe750 { /* derived name */
    u64 total;
    u64 total80; /* +0x8 */
    u64 count;   /* +0x10 */
};

/* derived name: the allocator's blocks counted and summed under its mutex */
void FUN_012fe750(Gomalloc012fe750 *heap, GomallocSizes012fe750 *sizes) /* derived name */
{
    int rc = scePthreadMutexLock(&heap->mutex);
    if (rc < 0) {
        printf("[Gomalloc] ");
        printf("scePthreadMutexLock(&mutex) failed %08x\n", rc);
    }
    if (heap) {
        u64 total = 0;
        unsigned count = 0;
        for (GomallocBlock012fe750 *block = heap->blocks70; block; block = block->next) {
            total += block->size;
            ++count;
        }
        u64 total80 = 0;
        for (GomallocBlock012fe750 *block = heap->blocks80; block; block = block->next) {
            ++count;
            total80 += block->size;
            total += block->size;
        }
        sizes->total = total;
        sizes->total80 = total80;
        sizes->count = count;
    }
    rc = scePthreadMutexUnlock(&heap->mutex);
    if (rc < 0) {
        printf("[Gomalloc] ");
        printf("scePthreadMutexUnlock has returned %08x\n", rc);
    }
}

/* derived name: `size` bytes aligned to `alignment` taken from the bottom of
 * the first free block, walking on from `block`, with room for them: the
 * entry describing them is returned and the free block shrinks, is removed
 * when used up or leaves its padding below them as a block of its own; null
 * when no block has room or the pool has no entry */
GomallocBlock012fe750 *FUN_012fe840(Gomalloc012fe750 *heap, GomallocBlock012fe750 *block, u64 size,
                                    u64 alignment) /* derived name */
{
    for (; block; block = block->next) {
        const u32 pad = block->padding(alignment);
        const u64 need = pad + size;
        if (block->size < need)
            continue;
        GomallocBlock012fe750 *used = heap->takeEntry();
        if (!used)
            return nullptr;
        used->size = size;
        used->base = block->base + pad;
        if (block->size == need) {
            if (pad == 0) {
                block->prev->next = block->next;
                block->next->prev = block->prev;
                memset(block, 0, sizeof(*block));
            } else {
                block->size = pad;
            }
            return used;
        }
        if (pad != 0) {
            GomallocBlock012fe750 *rest = heap->takeEntry();
            if (!rest)
                return nullptr;
            rest->base = block->base;
            rest->size = pad;
            rest->next = block;
            rest->prev = block->prev;
            rest->prev->next = rest;
            block->prev = rest;
        }
        block->size -= need;
        block->base += need;
        return used;
    }
    return nullptr;
}

/* derived name: `size` bytes aligned to `alignment` taken from the top of the
 * first free block, walking back from `block`, with room for them: the entry
 * describing them is returned and the free block shrinks, is removed when
 * used up or is split around them; null when no block has room or the pool
 * has no entry */
GomallocBlock012fe750 *FUN_012fea80(Gomalloc012fe750 *heap, GomallocBlock012fe750 *block, u64 size,
                                    u64 alignment) /* derived name */
{
    for (; block; block = block->prev) {
        const u32 pad = block->padding(alignment);
        const u64 need = pad + size;
        if (block->size < need)
            continue;
        GomallocBlock012fe750 *used = heap->takeEntry();
        if (!used)
            return nullptr;
        used->size = size;
        const u64 above = (block->size - need) & ~(alignment - 1);
        used->base = block->base + pad + above;
        if (block->size == need) {
            if (pad == 0) {
                block->prev->next = block->next;
                block->next->prev = block->prev;
                memset(block, 0, sizeof(*block));
            } else {
                block->size = pad;
            }
            return used;
        }
        if (block->base + block->size != used->base + size) {
            GomallocBlock012fe750 *rest = heap->takeEntry();
            if (!rest)
                return nullptr;
            rest->base = used->base + used->size;
            rest->size = block->base + block->size - rest->base;
            rest->next = block->next;
            rest->prev = block;
            block->next = rest;
            rest->next->prev = rest;
        }
        block->size = used->base - block->base;
        return used;
    }
    return nullptr;
}

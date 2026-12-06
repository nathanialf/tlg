/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_sce_kernel.h"

/* derived names: a block of the allocator whose messages begin
 * "[Gomalloc] " (FUN_012fdf60's): its address, its size at +0x8, the next at
 * +0x10 and the previous at +0x18 (FUN_012fea80 unlinks and inserts); a free
 * entry of the pool has a zero address */
struct GomallocBlock012fe750 { /* derived name */
    u64 base;
    u64 size;                    /* +0x8 */
    GomallocBlock012fe750 *next; /* +0x10 */
    GomallocBlock012fe750 *prev; /* +0x18 */
    u64 unknown20;
};

/* derived names: the allocator: two lists of blocks at +0x70 and +0x80, the
 * pool of block entries at +0x90 (its count at +0x98 and the index the next
 * search starts from at +0x9c) and the mutex at +0xa0 its functions hold */
struct Gomalloc012fe750 { /* derived name */
    u8 unknown0[0x70];
    GomallocBlock012fe750 *blocks70; /* +0x70 */
    u8 unknown78[0x8];
    GomallocBlock012fe750 *blocks80; /* +0x80 */
    u8 unknown88[0x8];
    GomallocBlock012fe750 *pool; /* +0x90 */
    u32 poolCount;               /* +0x98 */
    u32 poolNext;                /* +0x9c */
    pthread_mutex_t mutex;       /* +0xa0 */

    /* derived name: a free entry of the pool, searched from the index the
     * last search left, then from the start */
    GomallocBlock012fe750 *freeEntry()
    {
        GomallocBlock012fe750 *entry = nullptr;
        for (u32 i = poolNext; i < poolCount; ++i) {
            if (pool[i].base == 0) {
                entry = &pool[i];
                poolNext = i;
                break;
            }
        }
        if (!entry) {
            for (u32 i = 0; i < poolNext; ++i) {
                if (pool[i].base == 0) {
                    entry = &pool[i];
                    poolNext = i;
                    break;
                }
            }
        }
        return entry;
    }

    /* derived name: a free entry taken from the pool, the next search moved
     * past it */
    GomallocBlock012fe750 *takeEntry()
    {
        GomallocBlock012fe750 *entry = freeEntry();
        if (!entry) {
            printf("[Gomalloc] ");
            printf("No Gomalloc memory block is available\n");
        }
        poolNext = (poolNext + 1) % poolCount;
        return entry;
    }
};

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

/* derived name: `size` bytes aligned to `alignment` taken from the top of the
 * first free block, walking back from `block`, with room for them: the entry
 * describing them is returned and the free block shrinks, is removed when
 * used up or is split around them; null when no block has room or the pool
 * has no entry */
// NONMATCHING: 624 of 640 bytes, the structure the base's (rounds 990D and 996D):
// the mask taken in 32 bits and the padding kept u64 now give the base's
// `mov eax, 0xffffffff; lea rdx, [rcx + rax]` (InstCombine evaluates the
// zext(add i32) in i64 with the constant zero-extended), but the build hoists it
// above the null test and masks it once in the preheader (`and rax, rdx`), where
// the base masks the padding inside the loop (`and rbx, rax`) after both ands
// used the unmasked sum. Lead: the mask's zext must be used only by the final
// truncation, not by the two ands.
GomallocBlock012fe750 *FUN_012fea80(Gomalloc012fe750 *heap, GomallocBlock012fe750 *block, u64 size,
                                    u64 alignment) /* derived name */
{
    const u32 mask = static_cast<u32>(alignment) - 1;
    for (; block; block = block->prev) {
        const u64 pad = (alignment - (block->base & mask)) & mask;
        const u64 need = pad + size;
        if (block->size < need)
            continue;
        GomallocBlock012fe750 *used = heap->takeEntry();
        if (!used)
            return nullptr;
        used->size = size;
        used->base = block->base + pad + ((block->size - need) & ~(alignment - 1));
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

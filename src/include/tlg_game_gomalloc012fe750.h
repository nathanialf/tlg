/* src/include/tlg_game_gomalloc012fe750.h: the allocator whose messages
 * begin "[Gomalloc] " (game region; docs/TARGETS.md): the render device's
 * two heaps (tlg_game_object05adaaa8.h, +0x100b8 and +0x100e8). Every name
 * here is derived. */
#ifndef TLG_GAME_GOMALLOC012FE750_H
#define TLG_GAME_GOMALLOC012FE750_H

#include "tlg_libc.h"
#include "tlg_sce_kernel.h"
#include "tlg_types.h"

/* derived names: a block of the allocator whose messages begin
 * "[Gomalloc] " (FUN_012fdf60's): its address, its size at +0x8, the next at
 * +0x10 and the previous at +0x18 (FUN_012fea80 unlinks and inserts); a free
 * entry of the pool has a zero address */
struct GomallocBlock012fe750 { /* derived name */
    u64 base;
    u64 size;                    /* +0x8 */
    GomallocBlock012fe750 *next; /* +0x10 */
    GomallocBlock012fe750 *prev; /* +0x18 */
    u32 kind;                    /* +0x20: the allocation's kind (FUN_0131e0c0) */
    u32 unknown24;

    /* derived name: the bytes from the block's address up to the next
     * multiple of `alignment` (a power of two) */
    u32 padding(u64 alignment) const
    {
        const u32 mask = static_cast<u32>(alignment) - 1;
        return (alignment - (base & mask)) & mask;
    }
};

/* derived names: the allocator: two lists of blocks at +0x70 and +0x80, the
 * pool of block entries at +0x90 (its count at +0x98 and the index the next
 * search starts from at +0x9c) and the mutex at +0xa0 its functions hold */
struct Gomalloc012fe750 { /* derived name */
    u8 unknown0[0x4];
    char name[0x5c]; /* +0x4: printed when it runs out */
    u64 threshold60; /* +0x60: smaller requests come from the first list's end */
    u64 start80;     /* +0x68: the second list's blocks lie from this address up (FUN_0131e2d0) */
    GomallocBlock012fe750 *blocks70; /* +0x70 */
    GomallocBlock012fe750 *last70;   /* +0x78 */
    GomallocBlock012fe750 *blocks80; /* +0x80 */
    u8 unknown88[0x8];
    GomallocBlock012fe750 *pool; /* +0x90 */
    u32 poolCount;               /* +0x98 */
    u32 poolNext;                /* +0x9c */
    pthread_mutex_t mutex;       /* +0xa0 */
    u8 unknowna8[0x48];
    GomallocBlock012fe750 *used[0x200]; /* +0xf0: the blocks given out, by address */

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

/* derived name: set while the calling thread's requests are to come from the
 * first list's end whatever their size (FUN_0131e0c0 reads it) */
extern __thread bool D_16dc0c8;

GomallocBlock012fe750 *FUN_012fe840(Gomalloc012fe750 *heap, GomallocBlock012fe750 *block, u64 size,
                                    u64 alignment); /* derived name */
GomallocBlock012fe750 *FUN_012fea80(Gomalloc012fe750 *heap, GomallocBlock012fe750 *block, u64 size,
                                    u64 alignment);                             /* derived name */
void FUN_012fdf60(Gomalloc012fe750 *heap, int value);                           /* derived name */
void *FUN_0131e0c0(Gomalloc012fe750 *heap, u64 size, u64 alignment, u32 label); /* derived name */
void FUN_0131e2d0(Gomalloc012fe750 *heap, void *address);                       /* derived name */

#endif

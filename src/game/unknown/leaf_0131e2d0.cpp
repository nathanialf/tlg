/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_sce_kernel.h"
#include "tlg_game_gomalloc012fe750.h"

/* derived name: the block at `address` given back: its entry taken out of
 * the blocks given out and put into the free list its address belongs to,
 * before the first block above it, joined with the block below and the
 * block above where they touch; an address not given out is reported and
 * the allocator dumped */
// NONMATCHING: 47/139 at 488 of 503: the lock, the search of the blocks given out, the unlinking and the four joins are the base's instructions. LEFT, two things in the walk of the free list (0x131e3f9..0x131e42a): (1) the base's walk is the rotated loop: a guard that loads the first `next` through its address (`lea rdx, [rcx + 0x10]; mov rdi, [rdx]`), block->base loaded once before the loop (rsi), the latch's own load of above->next; this build folds the guard's and the latch's loads into one at the loop's head (one load of below->next per turn, block->base read each turn); (2) the layout: the base puts the report and the unlock right after the search and the walk and the joins after the return, each join jumping back to the unlock; here the walk follows the search and the unlock comes last. Three source forms give this same object (the joins inside a for over `above` with a break; the same inside the search loop; a while to the first block above and the joins after it): the difference is not the statement order. Next: the unit's loop passes (LoopRotate, LICM) for what keeps the two loads apart in the base (a write or a block between the first load of below->next and the loop's head stops InstCombine's fold of the two loads).
void FUN_0131e2d0(Gomalloc012fe750 *heap, void *address) /* derived name */
{
    int rc = scePthreadMutexLock(&heap->mutex);
    if (rc < 0) {
        printf("[Gomalloc] ");
        printf("scePthreadMutexLock(&mutex) failed %08x\n", rc);
    }
    if (address) {
        const u64 base = reinterpret_cast<u64>(address);
        const u64 bucket = (base >> 6) & 0x1ff;
        GomallocBlock012fe750 *previous = nullptr;
        GomallocBlock012fe750 *block = heap->used[bucket];
        for (; block; previous = block, block = block->next) {
            if (block->base == base) {
                if (previous)
                    previous->next = block->next;
                else
                    heap->used[bucket] = block->next;
                block->next = nullptr;
                block->prev = nullptr;
                GomallocBlock012fe750 *below = heap->blocks80 && block->base >= heap->start80
                                                   ? heap->blocks80
                                                   : heap->blocks70;
                GomallocBlock012fe750 *above = below->next;
                while (above && !(block->base < above->base)) {
                    below = above;
                    above = above->next;
                }
                if (above) {
                    if (block->base + block->size == above->base) {
                        if (below->base + below->size == block->base) {
                            below->size += block->size + above->size;
                            below->next = above->next;
                            above->next->prev = below;
                            memset(block, 0, sizeof(*block));
                            memset(above, 0, sizeof(*above));
                        } else {
                            above->base = block->base;
                            above->size += block->size;
                            memset(block, 0, sizeof(*block));
                        }
                    } else if (below->base + below->size == block->base) {
                        below->size += block->size;
                        memset(block, 0, sizeof(*block));
                    } else {
                        below->next = block;
                        block->prev = below;
                        block->next = above;
                        above->prev = block;
                    }
                }
                break;
            }
        }
        if (!block) {
            printf("[Gomalloc] ");
            printf("Tried to release non-allocated pointer %p\n", address);
            FUN_012fdf60(heap, 1);
        }
    }
    rc = scePthreadMutexUnlock(&heap->mutex);
    if (rc < 0) {
        printf("[Gomalloc] ");
        printf("scePthreadMutexUnlock has returned %08x\n", rc);
    }
}

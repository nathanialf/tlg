/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_state00c9e680.h"

/* the heap set up over a block of `size` bytes it does not own (+0x30
 * clear: the destructor releases it to its heap) */
// NONMATCHING: 103/106, 460 bytes both: around the attribute's destroy the base keeps the mutex's result
// in r12d and makes the attribute's address again (`lea rdi, [rbp-0x38]`); here the address stays in
// r12 and the result is spilled to the slot the lock's address had (the allocator's choice only)
void FUN_00c9e680(Object016b8bb0 *heap, void *block, unsigned size)
{
    heap->block28 = block;
    heap->fromGame30 = 0;
    setUp(heap, (char *)block, size);
}

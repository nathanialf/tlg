/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_state00c9e680.h"

/* the heap set up over a block of `size` bytes it does not own (+0x30
 * clear: the destructor releases it to its heap) */
void FUN_00c9e680(Object016b8bb0 *heap, void *block, unsigned size)
{
    heap->block28 = block;
    heap->fromGame30 = 0;
    setUp(heap, (char *)block, size);
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_readlock.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00ca2280 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then the lock of the table of heaps and
 * the table itself, 0x400 references, whose destructor is FUN_00ca23f0. */

ReadLock01331c10 D_5945290;

Ref00503fb0<Owner05943280> D_5943280[HEAP_TABLE_SIZE];

Owner05943280 *heapAt(unsigned index) /* derived name */
{
    return D_5943280[index].get();
}

/* a null block has a null header (0xa6dfa8 to 0xa6dfba, FUN_00a6de40; FUN_00ca2510 forms it so) */
Owner05943280 *ownerOfBlock(const void *block) /* derived name */
{
    const BlockHeader05943280 *header =
        block ? static_cast<const BlockHeader05943280 *>(block) - 1 : 0;
    return header->tag == 10 ? D_5943280[header->owner].get() : 0;
}

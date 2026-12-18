/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_pool00d24810.h"

/* derived names: a record's storage given back to the pool: under the
 * pool's lock, linked in front of the free records (the deleting
 * destructors FUN_0081b350 and FUN_00d1ffa0 pass their object's storage) */
void FUN_00d1fd20(void *storage)
{
    PoolRecord00d24810 *record = static_cast<PoolRecord00d24810 *>(storage);
    D_5948194.lock();
    record->nextFree = D_5948198.freeList;
    D_5948198.freeList = record;
    D_5948194.unlock();
}

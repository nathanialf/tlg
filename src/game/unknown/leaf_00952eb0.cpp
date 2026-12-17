/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013752a0.h"

/* derived names: the pool emptied: the table's entries let go of their
 * sessions and put on the free list, each bucket cleared; the held session
 * closed (FUN_009530f0); every group reset, then the groups destroyed
 * (their blocks given back) and their count cleared */
void FUN_00952eb0(Object016ccc70 *pool) /* derived name */
{
    pool->table.clear();
    FUN_009530f0(pool);
    pool->unknown14 = 0;
    const unsigned count = pool->groups.size();
    for (unsigned i = 0; i < count; ++i)
        pool->groups.at(i).reset();
    pool->groups.removeAll();
}

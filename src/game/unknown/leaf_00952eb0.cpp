/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013752a0.h"

/* derived names: the pool emptied: each bucket's entries let go of their
 * sessions and put on the free list, the bucket cleared; the held session
 * closed (FUN_009530f0); every group reset, then the groups destroyed
 * (their blocks given back) and their count cleared */
void FUN_00952eb0(Object00952eb0 *pool) /* derived name */
{
    for (int i = 0; i < 1024; ++i) {
        Entry00952eb0 *entry = pool->buckets[i];
        while (entry) {
            Entry00952eb0 *next = entry->next;
            entry->session.release();
            entry->next = pool->freeList;
            pool->freeList = entry;
            entry = next;
        }
        pool->buckets[i] = 0;
    }
    pool->unknown2050 = 0;
    FUN_009530f0(pool);
    pool->unknown14 = 0;
    const unsigned count = pool->groups.size();
    for (unsigned i = 0; i < count; ++i)
        pool->groups.at(i).reset();
    pool->groups.removeAll();
}

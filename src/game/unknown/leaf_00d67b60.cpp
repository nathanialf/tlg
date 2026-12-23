/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_job00d680b0.h"

/* derived name (tlg_game_job00d680b0.h): a group for jobs: a free entry taken
 * from the scheduler's ring, waited for while there is none (as FUN_00d680b0
 * takes a job), and named by its ids: its index and, in the high half, its
 * count of uses (0xd67e42 to 0xd67e55). Its three callers look the entry up
 * again by them (0x227979, 0xce1d68) */
// NONMATCHING: the class of FUN_00d680b0 (leaf_00d67e70.cpp): of the second take's two constants the base keeps the
// wait's 100000 in a register (0xd67c96, read at 0xd67d63) and makes the exchange's 1 anew (0xd67d29, 0xd67d52); here
// the allocator keeps the 1
u64 FUN_00d67b60()
{
    Element013bb300 *entry = D_5989c08->queued0.pop();
    while (!entry) {
        waitForLock();
        entry = D_5989c08->queued0.pop();
    }
    return static_cast<u32>(entry->index) | u64(static_cast<u32>(entry->unknown1c)) << 32;
}

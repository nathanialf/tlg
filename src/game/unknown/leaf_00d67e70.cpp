/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_job00d680b0.h"

/* derived name: a job held by a group that is still in use: a reference taken
 * for it, then its handle added to the entry's jobs under their lock; each is
 * released when the entry is let go (0xd6baf0) */
// NONMATCHING: 549 bytes for 574 (round 2188E, one compile): the blocks, the lock and the growth are the
// base's; one class left: the base forms the addresses of the jobs' count and capacity before the lock
// (0xd67eff, 0xd67f10, kept in the frame) and the owner index's one block above its load (0xd67fe8), here
// each is formed where it is read
void Object016c8208::hold(u64 group, const JobHandle00d680b0 &handle)
{
    Element013bb300 *entry = D_5989c08->entry(group);
    if (entry && entry->unknown18 != 0) {
        const JobHandle00d680b0 held = handle;
        __sync_fetch_and_add(&held.job->references, 1);
        entry->jobs.lock.lock();
        entry->jobs.add(held);
        entry->jobs.lock.unlock();
    }
}

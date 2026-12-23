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

/* derived name (tlg_game_job00d680b0.h): a job made from its descriptor: the
 * thread's current task is its parent and waits for it unless a flag says
 * otherwise (0xd680d4: bits 0, 2 and 3), its group is used once more, then
 * a free job is taken, waited for while there is none, and filled; the one
 * reference is the creator's */
// NONMATCHING: 903 bytes for 919, 196/208 aligned (8 of the 12 the thread pointer's form before the link). Left: the
// exchange's 1 and the wait's 100000 are both made ahead of the second take's loops, and one register is left for the
// two: the base keeps the 100000 (0xd6823c, read at 0xd68312) and makes the 1 anew (0xd682d9, 0xd68302); here the
// allocator keeps the 1, the heavier by 1.1 per cent. FUN_00d67b60 has the base's choice too (0xd67c96, 0xd67d29)
Job00d680b0 *FUN_00d680b0(const JobDescriptor00d680b0 &descriptor)
{
    Object016c81c0 *parent = 0;
    if (!(descriptor.flags & 0xd)) {
        parent = D_16dc0b8;
        if (parent)
            __sync_fetch_and_add(&parent->waiter.count, 1);
    }
    if (descriptor.group)
        __sync_fetch_and_add(&descriptor.group->unknown18, 1);
    Job00d680b0 *job = D_5989c08->queueb8.pop();
    while (!job) {
        waitForLock();
        job = D_5989c08->queueb8.pop();
    }
    job->parent = parent;
    job->function = descriptor.function;
    job->flags = descriptor.flags;
    job->references = 1;
    job->group = descriptor.group;
    job->unknown18 = descriptor.unknown18;
    job->unknown20 = descriptor.unknown20;
    return job;
}

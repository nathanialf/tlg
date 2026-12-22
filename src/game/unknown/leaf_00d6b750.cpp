/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_job00d680b0.h"
#include "tlg_sce_kernel.h"

extern "C" int scePthreadGetprio(pthread_t thread, int *priority);
extern "C" int scePthreadSetprio(pthread_t thread, int priority);

/* FUN_00d6b750 (tlg_game_object016c8208.h): the job's parent made the
 * thread's current task while the job runs (with flag 0x40 at one priority
 * lower), the job's use of its group dropped and the job given back to the
 * ring of free jobs; then the parent's waiter told: 1 when nothing is left
 * for it to wait for */
int Object016c8208::FUN_00d6b750(Job00d680b0 *job, int)
{
    Object016c81c0 *const parent = job->parent;
    Object016c81c0 *const current = D_16dc0b8;
    int priority = 0;
    D_16dc0b8 = parent;
    if (!(job->flags & 0x40)) {
        job->run();
    } else {
        scePthreadGetprio(scePthreadSelf(), &priority);
        scePthreadSetprio(scePthreadSelf(), priority - 1);
        job->run();
        scePthreadSetprio(scePthreadSelf(), priority);
    }
    D_16dc0b8 = current;
    if (job->group)
        FUN_00d6b9a0(job->group);
    queueb8.push(job);
    if (parent) {
        FUN_013bb3f0(&parent->waiter);
        if (parent->waiter.count <= 0)
            return 1;
    }
    return 0;
}

/* FUN_00d6b9a0 (tlg_game_object016c8208.h): the entry's own count of uses
 * moves on first (never below 1), so that its group's ids name it no more;
 * then every job it holds is released under their lock, their array given
 * back, and the entry put in the ring of free entries */
// NONMATCHING: 198/203 by position, 824 of 824 bytes (rounds 2158S and 2160S): one thing left, the
// first decrement: the constant is made in edx before the guard's value is stored, the base makes it in
// eax after (0xd6b9bf). The allocator gives eax here too; the post-RA scheduler then breaks the
// anti-dependence on the guard's rax. Likely the class of slot 28 in leaf_009250f0.cpp (round 2154C).
void Object016c8208::FUN_00d6b9a0(Element013bb300 *entry)
{
    if (__sync_fetch_and_sub(&entry->unknown18, 1) != 1)
        return;
    int uses, next;
    do {
        uses = entry->unknown1c;
        next = uses + 1;
        if (next <= 0)
            next = 1;
    } while (compareAndSwap(&entry->unknown1c, uses, next) != uses);
    entry->jobs.lock.lock();
    for (const JobHandle00d680b0 *handle = entry->jobs.begin(), *last = entry->jobs.end();
         handle != last; ++handle)
        handle->job->release();
    entry->jobs.release();
    entry->jobs.lock.unlock();
    queued0.push(entry);
}

/* src/include/tlg_game_job00d680b0.h: the jobs FUN_00d680b0 hands out and
 * the way a caller makes one (game region; docs/TARGETS.md). Every name here
 * is derived.
 *
 * A creator (0xcb3c00, 0x13a4b10 and 95 more call sites of FUN_00d680b0):
 *
 *     Job00d680b0 *job = FUN_00d680b0(JobDescriptor00d680b0(function, flags));
 *     Task *task = new (job->space()) Task(arguments...); // a JobTask00d680b0
 *     job->attach(task);
 *     job->release();
 *
 * The descriptor is a stack temporary: the function and the flags stored,
 * the group and the word at +0x18 cleared in one 16-byte store, the word at
 * +0x20 left alone. The task is built in place at +0x30 of the job (its own
 * vptr store, its zero at +0x38, then its fields from +0x40); attach() puts
 * the group's two ids in the task's +0x38 (`mov esi, [rdx+0x20]; mov ecx,
 * [rdx+0x1c]; shl rcx, 0x20; or rcx, rsi`); release() drops the creator's
 * reference (`lock xadd [job+0x28], -1`) and, at the last, hands the job to
 * the scheduler at 0x5989c08: its slot 14, or FUN_00d6b750 with -1 when bit
 * 0 of its +0x100 is set. Each task class has a vtable of its own (two
 * slots, the folded empty destructors 0x1af750 and 0x21a00, for 0x16d1770)
 * that needs its ruling (config/vtables.derived.base.txt) before a creator
 * can claim a row. The function the job runs is given the task. */
#ifndef TLG_GAME_JOB00D680B0_H
#define TLG_GAME_JOB00D680B0_H

#include "new"
#include "tlg_game_object016c8208.h"
#include "tlg_types.h"

/* derived names: what a creator hands FUN_00d680b0, a temporary of its
 * stack. Flags with any of bits 0, 2 and 3 set make a job with no parent;
 * otherwise the calling thread's current task (D_16dc0b8,
 * tlg_game_object016c81c0.h) is its parent, its waiter counted (0xd680f4). */
struct JobDescriptor00d680b0 { /* derived name */

    /* the group and the word at +0x18 cleared first (one 16-byte store
     * before the function's and the flags' at 0xcb3c3a) */
    JobDescriptor00d680b0(JobFunction00d680b0 function, u32 flags) : group(0), unknown18(0)
    {
        this->function = function;
        this->flags = flags;
    }

    /* a function given its own task class */
    template <class Task>
    JobDescriptor00d680b0(void (*function)(Task *task), u32 flags)
        : flags(flags), group(0), unknown18(0)
    {
        this->function = reinterpret_cast<JobFunction00d680b0>(function);
    }

    JobFunction00d680b0 function; /* +0x0 */
    u32 flags;                    /* +0x8 */
    Element013bb300 *group;       /* +0x10: the group it belongs to */
    u64 unknown18;                /* +0x18 */
    u32 unknown20;                /* +0x20: copied, not set by the creators seen */
};

/* the job hand-out (0xd680b0, not written: it takes the ring's lock with the
 * scheduler's wait loop) */
Job00d680b0 *FUN_00d680b0(const JobDescriptor00d680b0 &descriptor); /* derived name */

inline void Job00d680b0::submit(Job00d680b0 *job)
{
    Object016c8208 *scheduler = D_5989c08;
    if (scheduler->getFlags() & 1)
        scheduler->FUN_00d6b750(job, -1);
    else
        scheduler->submit(job);
}

#endif

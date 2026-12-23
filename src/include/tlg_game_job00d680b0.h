/* src/include/tlg_game_job00d680b0.h: the jobs FUN_00d680b0 hands out and
 * the way a caller makes one (game region; docs/TARGETS.md). Every name here
 * is derived.
 *
 * A creator (0xcb3c00, 0x13a4b10 and 95 more call sites of FUN_00d680b0):
 *
 *     Job00d680b0 *job = FUN_00d680b0(JobDescriptor00d680b0(function));
 *     Task *task = new (job->space()) Task(arguments...); // a JobTask00d680b0
 *     job->attach(task);
 *     job->release();
 *
 * The descriptor is a stack temporary: the function and the flags stored,
 * the group and the word at +0x18 cleared in one 16-byte store, the word at
 * +0x20 left alone. Four creators name the descriptor and set the last
 * two after it is made: FUN_00227900 (0x227b45, 0x227b49; the 16-byte store
 * at 0x227aed), FUN_013a3900 (0x13a49c0, 0x13a49c4; 0x13a493c),
 * FUN_00d6c0a0 (0xd6c491, 0xd6c498) and FUN_01337360 (0x1337478,
 * 0x133747c); in the last two only the group's half of the clear is left.
 * The task is built in place at +0x30 of the job (its own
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

    /* flags, group and the word at +0x18 cleared, then the function (26 sites
     * with flags 0: 0x133745a to 0x133746d one, 0xcdfbac to 0xcdfbcd another).
     * What a creator adds it sets after, in its own order: twelve set flags
     * alone (0xcb3c3f the function, 0xcb3c43 the flags), FUN_010eab40 under a
     * test (0x10ebc2c), and FUN_008f2900 sets the flags and then the function
     * (0x8f2983, 0x8f298a), its descriptor made without one */
    JobDescriptor00d680b0(JobFunction00d680b0 function = 0) : flags(0), group(0), unknown18(0)
    {
        this->function = function;
    }

    /* a function given its own task class */
    template <class Task>
    JobDescriptor00d680b0(void (*function)(Task *task)) : flags(0), group(0), unknown18(0)
    {
        this->function = reinterpret_cast<JobFunction00d680b0>(function);
    }

    JobFunction00d680b0 function; /* +0x0 */
    u32 flags;                    /* +0x8 */
    Element013bb300 *group;       /* +0x10: the group it belongs to */
    int *unknown18; /* +0x18: a word of the creator's object (0x227b3a, 0x13a49a8), not traced */
    u32 unknown20;  /* +0x20: 1 or -1 where a creator sets it */
};

/* the group hand-out (0xd67b60, leaf_00d67b60.cpp): a free entry's two ids,
 * its index in the low half, as Object016c8208::entry() takes them */
u64 FUN_00d67b60(); /* derived name */

/* derived name: the descriptor of a job made in a group: the entry the
 * group's ids name, one use of it held until the descriptor goes (its use
 * dropped and the pointer cleared: 0xce1ef8, 0x227c01, 0x227c8c, 0x13a4a70;
 * the other creators' descriptors, 95 call sites, have no such end) */
struct GroupJobDescriptor00d680b0 : JobDescriptor00d680b0 { /* derived name */

    template <class Task>
    GroupJobDescriptor00d680b0(void (*function)(Task *task)) : JobDescriptor00d680b0(function)
    {
    }

    ~GroupJobDescriptor00d680b0()
    {
        if (group) {
            D_5989c08->FUN_00d6b9a0(group);
            group = 0;
        }
    }

    /* after the constructor: FUN_013a3900 sets the flags between the two
     * (0x13a4957, 0x13a4984) */
    void setGroup(u64 id) /* derived name */
    {
        group = D_5989c08->entry(id);
        if (group)
            __sync_fetch_and_add(&group->unknown18, 1);
    }
};

/* the job hand-out (0xd680b0, leaf_00d67e70.cpp) */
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

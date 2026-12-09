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

/* derived names: the group a job may belong to (+0x10 of the descriptor and
 * of the job): counted at +0x18 (FUN_00d680b0 raises it for the job), two
 * ids at +0x1c and +0x20 that a task keeps */
struct Group00d680b0 { /* derived name */
    u8 unknown0[0x18];
    int references;    /* +0x18 */
    volatile u32 id1c; /* +0x1c: 1 when the group's record is made (0xd69ec5); volatile: below */
    volatile u32 id20; /* +0x20: -1 when made, its index when taken (0xd6a7bc); volatile: below */
};

/* The ids are volatile (round 1674E). Evidence, the base's bytes: (1) the
 * record's maker stores its four words one by one, `mov dword [+0x14], 0;
 * mov dword [+0x18], 0; mov dword [+0x1c], 1; mov dword [+0x20], -1`
 * (0xd69eb3 to 0xd69ece); four plain int fields written so come out as ONE
 * 16-byte store of a constant vector (measured: a throwaway unit with the
 * same record and the same statements, both ways); (2) every reader of the
 * pair loads +0x20 then +0x1c, the order attach() below writes them in
 * (0xcb3c7b, 0xd67e42, 0xd6c4c3, 0x845856, 0x8f29c4); two plain loads of
 * one base on one chain are glued in offset order, +0x1c first
 * (ScheduleDAGSDNodes.cpp ClusterNeighboringLoads), a volatile load has a
 * chain of its own (SelectionDAGBuilder::visitLoad) and keeps its place.
 * The words at +0x14 and +0x18 are written the same way and are not
 * modelled here yet. */

/* derived names: the base of the tasks a job holds at +0x30: a vptr (an
 * empty virtual destructor in every vtable seen) and the group's ids at +0x8,
 * zero from the constructor */
class JobTask00d680b0 /* derived name */
{
  public:
    JobTask00d680b0() : group(0) {}

    /* a copy belongs to no group until attach() (FUN_00e9a380's copies of
     * its task: the zero at +0x8 stored before the copy's vptr, 0xe9a4c8) */
    JobTask00d680b0(const JobTask00d680b0 &) : group(0) {}

    virtual ~JobTask00d680b0() {}

    u64 group; /* +0x8: the group's +0x1c (high half) and +0x20 */
};

typedef void (*JobFunction00d680b0)(JobTask00d680b0 *task); /* derived name */

/* derived names: what a creator hands FUN_00d680b0, a temporary of its
 * stack. Flags with any of bits 0, 2 and 3 set make a job with no parent;
 * otherwise the calling thread's current job (the thread-local the GOT slot
 * at 0x16d8130 names) is its parent, counted at +0x78. */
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
    Group00d680b0 *group;         /* +0x10 */
    u64 unknown18;                /* +0x18 */
    u32 unknown20;                /* +0x20: copied, not set by the creators seen */
};

/* derived names: a job, taken by FUN_00d680b0 from the scheduler's ring of
 * free jobs (+0xb8 the ring, +0xc0 its size, +0xc4 and +0xc8 the two ends,
 * +0xcc its spin lock) and filled from the descriptor; one reference, the
 * creator's */
class Job00d680b0 /* derived name */
{
  public:
    /* the room of the task, at +0x30 */
    void *space() /* derived name */
    {
        return task;
    }

    /* the group's ids put in the task built in the room */
    void attach(JobTask00d680b0 *built) /* derived name */
    {
        built->group = group ? group->id20 | u64(group->id1c) << 32 : 0;
    }

    /* the creator's reference dropped; at the last the job goes to the
     * scheduler */
    void release() /* derived name */
    {
        if (__sync_fetch_and_sub(&references, 1) == 1)
            submit(this);
    }

    static void submit(Job00d680b0 *job); /* derived name; below */

    Job00d680b0 *parent;          /* +0x0 */
    JobFunction00d680b0 function; /* +0x8 */
    Group00d680b0 *group;         /* +0x10 */
    u64 unknown18;                /* +0x18 */
    u32 unknown20;                /* +0x20 */
    u32 flags;                    /* +0x24 */
    int references;               /* +0x28: 1 from FUN_00d680b0 */
    u8 unknown2c[0x4];
    u8 task[0x48]; /* +0x30: the task */
    int children;  /* +0x78: raised for each job made with this one current */
};

/* the job hand-out (0xd680b0, not written: it takes the ring's lock with the
 * scheduler's wait loop) */
Job00d680b0 *FUN_00d680b0(const JobDescriptor00d680b0 &descriptor); /* derived name */

/* the scheduler's other way in, with -1 (0xd6b750, not written) */
void FUN_00d6b750(Object016c8208 *scheduler, Job00d680b0 *job, int value); /* derived name */

inline void Job00d680b0::submit(Job00d680b0 *job)
{
    Object016c8208 *scheduler = D_5989c08;
    if (scheduler->getFlags() & 1)
        FUN_00d6b750(scheduler, job, -1);
    else
        scheduler->submit(job);
}

#endif

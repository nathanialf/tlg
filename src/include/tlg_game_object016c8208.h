/* src/include/tlg_game_object016c8208.h: the class whose vtable is at
 * 0x16c8208 (config/vtables.derived.base.txt, stored by its constructor
 * 0xd69070 and its destructor 0xd693d0; slots 13 and 18 are pure) and whose
 * slot 15 the vtable at 0x16b9d90 (config/vtables.base.txt, stored by
 * 0xcffd90) keeps (game region; docs/TARGETS.md). Every name here is
 * derived. Slots 0 to 4 are Object016b9108's (0xcb66f0 at 2, 0x1af750 at 3
 * and 4). */
#ifndef TLG_GAME_OBJECT016C8208_H
#define TLG_GAME_OBJECT016C8208_H

#include "tlg_game_object016b9108.h"
#include "tlg_sce_kernel.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016c81c0.h"

class Job00d680b0; /* below */

/* derived names: what a game thread is started with (FUN_00d004f0 makes
 * it, FUN_00d6db10 runs it): a word cleared when it is made, the thread's
 * function and the argument it takes, and the word set when the function
 * has returned */
struct ThreadStart00d6db10 { /* derived name */

    ThreadStart00d6db10(void (*function)(void *argument), void *argument)
        : unknown0(0), function(function), argument(argument), finished(0)
    {
    }

    void *unknown0;                   /* +0x0: cleared when made, not traced */
    void (*function)(void *argument); /* +0x8 */
    void *argument;                   /* +0x10 */
    int finished;                     /* +0x18 */
};

/* derived names: a worker thread: its handle and its number counted from 1
 * (FUN_00d003b0) */
struct Worker00d003b0 { /* derived name */

    /* both cleared: slot 5 makes seven of them with operator new[]
     * (0xd6a501 to 0xd6a56c: 0x70 bytes, a 64-bit and a 32-bit store each) */
    Worker00d003b0() : thread(0), number(0) {}

    pthread_t thread; /* +0x0 */
    int number;       /* +0x8 */
};

/* derived names: a singly linked list of tasks (Object016c81c0, linked
 * through their `next` at +0x90) with its last; made empty by the owner's constructor
 * (0xd69172 and 0xd6916d: the three lists at +0x58 to +0x88 cleared with
 * the next array's block by two 32-byte stores) */
template <class T> struct List00d6bce0 { /* derived name */

    List00d6bce0() : first(0), last(0) {}

    T *first;
    T *last;

    /* takes `batch` out, `previous` the one before it or null */
    void remove(T *previous, T *batch) /* derived name */
    {
        if (previous)
            previous->next = batch->next;
        else
            first = batch->next;
        if (last == batch)
            last = previous;
        batch->next = 0;
    }

    /* takes the first out (the list not empty) */
    T *takeFirst() /* derived name */
    {
        T *taken = first;
        first = taken->next;
        taken->next = 0;
        if (!first)
            last = 0;
        return taken;
    }

    void append(T *batch) /* derived name */
    {
        if (last)
            last->next = batch;
        else
            first = batch;
        last = batch;
        batch->next = 0;
    }
};

/* derived name: the least power of two not below `size`, 1 for 0 (slot 5
 * of Object016c8208, 0xd69d44 to 0xd69d71: `mov eax, 1; test ebx, ebx; je`
 * before the shifts, and the same test before each queue's block) */
inline unsigned powerOfTwoAtLeast(unsigned size) /* derived name */
{
    if (!size)
        return 1;
    unsigned count = size - 1;
    count |= count >> 1;
    count |= count >> 2;
    count |= count >> 4;
    count |= count >> 8;
    count |= count >> 16;
    return count + 1;
}

/* derived names: a ring of values under its own spin lock (the creation
 * lock's class, tlg_game_creation.h), 0x18 bytes: its block at +0x0, its
 * capacity (a power of two) at +0x8, the read and write positions at +0xc
 * and +0x10, the lock at +0x14. Emptied under the lock, the read position
 * stepped up to the write one and both cleared (0xd69404 to 0xd694f9); its
 * destructor gives the block back (0xd69932). Made empty field by field
 * (0xd691e4 to 0xd6920d: five stores, none merged). The positions and the
 * capacity are signed: a value goes in while the write position less the
 * read one is below the capacity (0xd6a752: `jge` past the store), at the
 * write position masked by the capacity less one, widened signed
 * (`movsxd rax, edx`). */
template <class T>
struct Queue00d693d0 /* derived name */
{
    Queue00d693d0() : block(0), capacity(0), read(0), write(0) {}

    ~Queue00d693d0()
    {
        releaseBlock(block);
    }

    inline void clear() /* derived name */
    {
        lock.lock();
        while (read != write)
            ++read;
        read = 0;
        write = 0;
        lock.unlock();
    }

    /* a block of `size` values rounded up to a power of two, from the
     * thread's heap at 32 bytes; false when the ring has a block already or
     * none could be had (0xd69efc to 0xd69fc2: the block stored before its
     * test, the capacity after) */
    bool allocate(unsigned size) /* derived name */
    {
        if (block)
            return false;
        unsigned count = powerOfTwoAtLeast(size);
        T *values = static_cast<T *>(allocateBlock(count * sizeof(T), 0x20));
        block = values;
        if (!values)
            return false;
        capacity = count;
        return true;
    }

    /* the value put in under the lock where there is room (0xd6a6b2 to
     * 0xd6a79d: the write position read for the test and again for its
     * step) */
    void push(T value) /* derived name */
    {
        lock.lock();
        if (write - read < capacity)
            block[write++ & (capacity - 1)] = value;
        lock.unlock();
    }

    /* the oldest value taken out under the lock, 0 where there is none
     * (the jobs' ring at 0xd681dd to 0xd68229, the entries' at 0xd67c3d to
     * 0xd67c83: the read position read for the test and again for its step);
     * in line at all four of its places, two for each ring, and declared
     * `inline` as clear() is: without the word it stays a call (inferred) */
    inline T pop() /* derived name */
    {
        T value = 0;
        lock.lock();
        if (read != write)
            value = block[read++ & (capacity - 1)];
        lock.unlock();
        return value;
    }

    T *block;     /* +0x0 */
    int capacity; /* +0x8 */
    /* volatile: the positions are moved by the threads that share the
     * queue; the emptying steps the read one up in memory and reads both
     * again at each step (0xd694c0: `inc dword [r13+0xc4]`, then `mov eax,
     * [r13+0xc4]; cmp eax, [r13+0xc8]`) */
    volatile int read;  /* +0xc */
    volatile int write; /* +0x10 */
    Lock059458a4 lock;  /* +0x14 */
};

/* derived names: a job as an entry of the task manager holds it (the
 * element of Element013bb300's array). Its destructor is user-provided and
 * empty: the job's reference is given back by hand when the entry is let go
 * (0xd6baf0 to 0xd6bb20: `lock xadd [job+0x28], -1`, then slot 14 of the
 * scheduler or FUN_00d6b750 at the last), and the emptying of the entries'
 * array stays a call (0xd69e53 and 0xd69ef7 in FUN_00d69cc0, 0xd6b558 in
 * FUN_00d6b0a0, to FUN_013bb300): over an element without one, each
 * entry's array gives its block back through FUN_00ebf3f0 and the emptying
 * is cheap enough to be put in line (measured, round 1844C) */
class JobHandle00d680b0 /* derived name */
{
  public:
    ~JobHandle00d680b0() {}

    Job00d680b0 *job; /* +0x0 */
};

/* derived names: an element of the array at +0xa0 of Object016c8208, 0x28
 * bytes (`lea rax, [rax+rax*4]` over 8-byte steps): a locked array of its
 * own at +0x0 of jobs (its block given back first, 0xd69b10), then three
 * words made 0, 1 and -1 (0xd69e84 to
 * 0xd69ece); slot 5 gives each its index, 16 bits wide (0xd6a7a3: `movzx
 * eax, cx` stored as a word), and sets +0x1c to 1. FUN_013bb300
 * (leaf_013bb300.cpp) is the emptying of the array of them to a given
 * capacity (tlg_game_array.h's clear(size)), out of line (FUN_00d69cc0,
 * FUN_00d6b0a0 call it). The values and the words are not traced. */
struct Element013bb300 { /* derived name */

    Element013bb300() : unknown18(0), unknown1c(1), index(-1) {}

    /* +0x0: the jobs held, each released when the entry is let go
     * (0xd6baf0 to 0xd6bb20: `lock xadd [job+0x28], -1`, Job00d680b0's
     * release()) */
    Array01343a80<JobHandle00d680b0> jobs;
    /* volatile: their own lock-prefixed updates when the entry is let go
     * (0xd6b9c4: `lock xadd dword [rsi+0x18], eax` with -1; 0xd6b9fc: `lock
     * cmpxchg dword [rdx], edi` on +0x1c); made one store each (0xd69eb3 to
     * 0xd69ece, not merged) */
    volatile int unknown18; /* +0x18: the uses held; FUN_00d680b0 raises it for a job */
    volatile int unknown1c; /* +0x1c */
    int index;              /* +0x20: written before the entry is first given out (0xd6a7bc) */
};

/* +0x20 is a plain int: its two writers are the constructor and slot 5,
 * before the entry goes into its ring under the ring's lock (0xd6a7bc,
 * 0xd6a7e4), so no thread sees it change. Every reader of the pair loads
 * +0x20, then +0x1c, the order attach() below writes them in (0xcb3c7b,
 * 0xd67e42, 0x845856, 0x8f29c4). */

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

/* derived names: what a job is made of, the free ones a ring of the task
 * manager's: an element of the array at +0x88 of Object016c8208, 0x100
 * bytes on 128 (slot 5: `shl eax, 8` for the byte count, `mov ecx, 0x80`
 * for the alignment at 0xd69dc6). The part up to +0x28 has a constructor of
 * its own: the base stores +0x24, then +0x0 to +0x18 (`vmovdqu` and the
 * store at +0x10), then +0x28 (0xd69e1f to 0xd69e35); the zero stores of
 * one constructor become one memset placed after the last of them
 * (MemCpyOptimizer.cpp tryMergingIntoMemset, LLVM 3.7.1), so +0x28 in the
 * same constructor comes before the memset (measured, round 1846C, both
 * orders of the statements), where the part's stores leave it after */
struct JobHead00d680b0 { /* derived name */

    JobHead00d680b0() : parent(0), function(0), group(0), flags(0) {}

    /* +0x0: the task current where the job was made, current again while it
     * runs (0xd6b785, 0xd6b792); its waiter is counted for the job */
    Object016c81c0 *parent;
    JobFunction00d680b0 function; /* +0x8 */
    Element013bb300 *group;       /* +0x10 */
    int *unknown18;               /* +0x18 */
    u32 unknown20;                /* +0x20 */
    u32 flags;                    /* +0x24: 0x40 run one priority lower (0xd6b79c) */
};

/* derived names: a job, taken by FUN_00d680b0 from the scheduler's ring of
 * free jobs (+0xb8 the ring, +0xc0 its size, +0xc4 and +0xc8 the two ends,
 * +0xcc its spin lock) and filled from the descriptor; one reference, the
 * creator's. The alignment is a member's, not the struct's: the first 16
 * bytes are cleared by an unaligned store (0xd69e27: `vmovdqu`), so the
 * fields before +0x80 are aligned as their own types are */
class Job00d680b0 : public JobHead00d680b0 /* derived name */
{
  public:
    Job00d680b0() : references(0) {}

    /* the room of the task, at +0x30 */
    void *space() /* derived name */
    {
        return task;
    }

    /* the group's ids put in the task built in the room */
    void attach(JobTask00d680b0 *built) /* derived name */
    {
        built->group =
            group ? static_cast<u32>(group->index) | u64(static_cast<u32>(group->unknown1c)) << 32
                  : 0;
    }

    /* the function given its task, then the task destroyed where it stands
     * (0xd6b7a3 to 0xd6b7b5, and again at 0xd6b7dc in the arm of the lower
     * priority) */
    void run() /* derived name */
    {
        JobTask00d680b0 *built = reinterpret_cast<JobTask00d680b0 *>(task);
        function(built);
        built->~JobTask00d680b0();
    }

    /* the creator's reference dropped; at the last the job goes to the
     * scheduler */
    void release() /* derived name */
    {
        if (__sync_fetch_and_sub(&references, 1) == 1)
            submit(this);
    }

    static void submit(Job00d680b0 *job); /* derived name; tlg_game_job00d680b0.h */

    int references; /* +0x28: 1 from FUN_00d680b0 */
    u8 unknown2c[0x4];
    u8 task[0x50];                   /* +0x30: the task */
    alignas(128) u8 unknown80[0x80]; /* +0x80: not traced */
};

class Object016c8208 : public Object016b9108 /* derived name */
{
  public:
    /* 0xd693d0 (leaf_00d693d0.cpp, the class's key function, so that file
     * emits the vtable): the five queues emptied, the two semaphores
     * deleted, then the members' destructors, last first, and the root's;
     * FUN_00d69ca0, slot 1, is the deleting one */
    /* 0xd69070 (leaf_00d693d0.cpp): the root made under the name "_tasks",
     * then the members in their order and the flag 8 at +0x100 set */
    Object016c8208();
    virtual ~Object016c8208();
    /* slot 5 (0xd69cc0, leaf_00d69cc0.cpp): the manager started for `size`
     * values (at least 16, a power of two): the calling thread's event
     * queue made and the thread pinned, the values, entries and rings made,
     * the semaphores and seven workers, then each value and entry put in
     * its ring; 0 when one is there already or cannot be made */
    virtual int slot5(unsigned size); /* derived name */
    virtual void slot6();             /* derived name; 0xd6a950 */
    virtual void slot7();             /* derived name; not traced */
    virtual void slot8();             /* derived name; not traced */
    /* slot 9 (0x13b3a90): the count at +0x128; FUN_001bd010 makes a heap for
     * each (0x1be011), FUN_00208ba0 does not read it (0x208be8) */
    virtual unsigned slot9(); /* derived name */
    /* slot 10 (0xd6a930): the calling thread's thread-local int at
     * 0x16dc0b0 (FUN_00b34440 indexes with it) */
    virtual int slot10();  /* derived name */
    virtual void slot11(); /* derived name; not traced */
    virtual void slot12(); /* derived name; 0x13b3aa0 */
    /* slot 13 (0xd004f0 in the vtable at 0x16b9d90): a detached thread of
     * the stack size, priority and name made to run the function, its start
     * kept in the array at +0x130; the handle, or 0 when it is not made */
    virtual pthread_t createThread(unsigned stackSize, void (*function)(void *argument),
                                   void *argument, int priority,
                                   const char *name) = 0; /* derived name */
    /* slot 14: a job whose last reference is dropped handed over to run
     * (tlg_game_job00d680b0.h) */
    virtual void submit(Job00d680b0 *job); /* derived name */
    /* slot 15 (0xd6bce0): moves the first task of the pending list whose
     * waits are done to the finished one (the walk stops there); then waits on the semaphore at +0x1b0 when none
     * is finished and the flag at +0x110 is set, else yields */
    virtual void collectFinished(); /* derived name */
    /* slot 16 (0xd6bdd0): takes every finished job out of the list at
     * +0x78, each held for a moment first; yields while jobs are left, then
     * waits on the semaphore at +0x1b0 when the flag at +0x110 is set */
    virtual void reapJobs(); /* derived name */
    /* slot 17 (0xd6c750, leaf_00d6c750.cpp): every task at +0x28 put in
     * order and run; 1 when every run answered nonzero */
    virtual int runTasks(int argument, int resume); /* derived name */
    /* slot 18 (0xd003b0 in the vtable at 0x16b9d90): the next worker
     * thread started on the worker, 1 when it is, 0 when its attributes
     * cannot be made */
    virtual int startWorker(Worker00d003b0 *worker) = 0; /* derived name */

    /* 0xd6c930 (leaf_00d6c930.cpp): the task put with the tasks at +0x28,
     * once, and marked as one of them (bit 31 of its flags) */
    void addTask(Object016c81c0 *task); /* derived name */
    /* 0xd6caf0 (leaf_00d6c930.cpp): the task put with the ones waiting to
     * leave, when there is any task at all */
    void removeTask(Object016c81c0 *task); /* derived name */

    /* the flags at +0x100 (the registered "flags"): bit 0 set, a job is
     * handed to FUN_00d6b750 instead of slot 14 (tlg_game_job00d680b0.h);
     * bit 1 and bit 2 keep a task of flag 8, or of no flag 0x10, from its
     * slot 5 (FUN_00d6c040) */
    u8 getFlags() const /* derived name */
    {
        return flags;
    }

    /* 0xd67e70 (leaf_00d67e70.cpp): the job held for the group (its two ids,
     * tlg_game_job00d680b0.h), nothing when the group is gone or idle */
    static void hold(u64 group, const JobHandle00d680b0 &handle); /* derived name */

    /* the entry a group's ids name: its index in the low half, and the entry's
     * own count of uses in the high half, which moves on when the entry is let
     * go; null when it is another use's (0xd67e88 to 0xd67ebb). The high half is
     * taken first: at its last reader the ids are still copied for it (0xce1f79,
     * 0x13a4aae), so the low half is read after */
    Element013bb300 *entry(u64 group) /* derived name */
    {
        if (!group)
            return 0;
        const int uses = static_cast<int>(group >> 32);
        Element013bb300 &found = entriesa0.at(static_cast<int>(group));
        return found.unknown1c == uses ? &found : 0;
    }

    /* 0xd6b750 (leaf_00d6b750.cpp): a job run in the caller's thread, given
     * back to its ring; whether it was the last its parent waited for. The
     * second argument is not used: -1 from 97 callers, not made by the two of
     * its own file (0xd6bb20, 0xd6da20) */
    int FUN_00d6b750(Job00d680b0 *job, int value); /* derived name */
    /* 0xd6b9a0 (leaf_00d6b750.cpp): one use of an entry dropped; the last
     * lets go of its jobs and gives it back to its ring */
    void FUN_00d6b9a0(Element013bb300 *entry); /* derived name */

  protected:
    /* 0xd6c620 (leaf_00d6c620.cpp): the task put in order after the tasks
     * it waits for, depth first, and appended to `pending` or `finished`;
     * 0 on a cycle */
    int order(Object016c81c0 *task); /* derived name */
    /* 0xd6ae00 (leaf_00d6ae00.cpp): the tasks at +0x40 taken out of the
     * tasks at +0x28 */
    void removeLeaving(); /* derived name */

    /* the arrays here hold a lock each: the constructor makes the word
     * after the owner's index free (+0x3c, +0x54, +0x9c, +0xb4, +0x144) */
    RefArray0134f620<Object016c81c0> references28; /* +0x28: the tasks */
    RefArray0134f620<Object016c81c0> references40; /* +0x40: the ones waiting to leave */
    /* +0x58: the tasks that wait for others, +0x68: the tasks ready to run
     * (FUN_00d6c620 appends each ordered task to one of them) */
    List00d6bce0<Object016c81c0> pending;     /* +0x58 */
    List00d6bce0<Object016c81c0> finished;    /* +0x68 */
    List00d6bce0<Object016c81c0> jobs;        /* +0x78: the tasks run, walked by reapJobs() */
    Array01343a80<Job00d680b0> values88;      /* +0x88: the jobs */
    Array01343a80<Element013bb300> entriesa0; /* +0xa0 */

  public:
    Queue00d693d0<Job00d680b0 *> queueb8;     /* +0xb8: the jobs free; taken from by FUN_00d680b0 */
    Queue00d693d0<Element013bb300 *> queued0; /* +0xd0: the entries free; by FUN_00d67b60 */

  protected:
    pthread_t mainThread; /* +0xe8: the thread that ran slot 5; derived name */

  public:
    /* +0xf0 and +0xf8: called, when set, by each game thread as it starts,
     * with the thread and its thread-local int at 0x16dc0b0, and as it ends,
     * with the thread (FUN_00d6db10); set by Object016be490's slot 4
     * (FUN_00e99a40) */
    void (*threadStarted)(pthread_t thread, int value); /* +0xf0 */
    void (*threadEnded)(pthread_t thread);              /* +0xf8 */

  protected:
    u8 flags; /* +0x100: 8 set by the constructor */
    u8 unknown101[0x3];
    int unknown104; /* +0x104: set to 1 by slot 12 (0x13b3aa0) */
    /* +0x108 and +0x10c: stepped by slot 11 (0xd6c0e5 to 0xd6c113) */
    int unknown108;
    int unknown10c;
    /* +0x110: read once by collectFinished() (0xd6bda1) and once by reapJobs()
     * (0xd6bff8) before each waits on the semaphore at +0x1b0; volatile: its
     * own lock-prefixed update in the worker's run (0xd6d244: `lock inc dword
     * [r12+0x110]`) */
    volatile int waits;
    /* +0x114: the count of the worker threads running, read by startWorker()
     * (0xd003df) and by slot 6's wait (0xd6a9cd, 0xd6aa7e); volatile: its own
     * lock-prefixed update when a worker ends (0xd6dae9: `lock dec dword
     * [r12+0x114]`) */
    volatile int workers;
    /* +0x118: set to 1 by slot 6 (0xd6a9c2) before the wait for the workers,
     * read once per pass of the worker's loop (0xd6da44) */
    int stopping;
    Worker00d003b0 *workerThreads; /* +0x120: seven, made by slot 5; derived name */
    /* +0x128: the count the semaphore at +0x1a8 is signalled for, one by
     * one (0xd6a970), returned by slot 9 (0x13b3a90) */
    unsigned signals;
    Array01343a80<ThreadStart00d6db10 *> threads; /* +0x130: the starts of the threads made */
    Queue00d693d0<void *> queue148;               /* +0x148 */
    Queue00d693d0<void *> queue160;               /* +0x160 */
    Queue00d693d0<void *> queue178;               /* +0x178 */
    Queue00d693d0<void *> queue190;               /* +0x190 */
    SceKernelSema sema1a8;                        /* +0x1a8: deleted by the destructor */
    SceKernelSema sema;                           /* +0x1b0 */
    int unknown1b8;                               /* +0x1b8: cleared by the constructor */
};

/* the task manager (the registered "TaskManager", 0x1c0 bytes, its "flags"
 * at +0x100: the type at 0x5989c00); FUN_00d6b0a0 clears the pointer */
extern Object016c8208 *D_5989c08; /* derived name */

#endif

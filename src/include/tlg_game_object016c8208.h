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

class Job00d680b0; /* tlg_game_job00d680b0.h */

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
    pthread_t thread;   /* +0x0 */
    int number;         /* +0x8 */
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

/* derived names: a queue of values under its own spin lock (the creation
 * lock's class, tlg_game_creation.h), 0x18 bytes: its block at +0x0, the
 * read and write positions at +0xc and +0x10, the lock at +0x14. Emptied
 * under the lock, the read position stepped up to the write one and both
 * cleared (0xd69404 to 0xd694f9); its destructor gives the block back
 * (0xd69932). The word at +0x8 and the values' type are not traced. Made
 * empty field by field (0xd691e4 to 0xd6920d: five stores, none merged). */
template <class T>
struct Queue00d693d0 /* derived name */
{
    Queue00d693d0() : block(0), unknown8(0), read(0), write(0) {}

    ~Queue00d693d0()
    {
        releaseBlock(block);
    }

    void clear() /* derived name */
    {
        lock.lock();
        while (read != write)
            ++read;
        read = 0;
        write = 0;
        lock.unlock();
    }

    T *block;     /* +0x0 */
    u32 unknown8; /* +0x8 */
    /* volatile: the positions are moved by the threads that share the
     * queue; the emptying steps the read one up in memory and reads both
     * again at each step (0xd694c0: `inc dword [r13+0xc4]`, then `mov eax,
     * [r13+0xc4]; cmp eax, [r13+0xc8]`) */
    volatile u32 read;  /* +0xc */
    volatile u32 write; /* +0x10 */
    Lock059458a4 lock;  /* +0x14 */
};

/* derived names: an element of the array at +0xa0 of Object016c8208, 0x28
 * bytes (`lea rax, [rax+rax*4]` over 8-byte steps), an array of its own at
 * +0x0 whose elements have no destructor (its block given back first,
 * 0xd69b10); the rest is not traced */
struct Entry00d693d0 /* derived name */
{
    Array05943280<u32> values; /* +0x0: the element type is not traced */
    u8 unknown18[0x10];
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
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; 0xd6a950 */
    virtual void slot7(); /* derived name; not traced */
    virtual void slot8(); /* derived name; not traced */
    virtual void slot9(); /* derived name; 0x13b3a90 */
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

    /* the flags at +0x100 (the registered "flags"): bit 0 set, a job is
     * handed to FUN_00d6b750 instead of slot 14 (tlg_game_job00d680b0.h);
     * bit 1 and bit 2 keep a task of flag 8, or of no flag 0x10, from its
     * slot 5 (FUN_00d6c040) */
    u8 getFlags() const /* derived name */
    {
        return flags;
    }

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
    Array01343a80<Ref00503fb0<Object016b9108>> references28; /* +0x28 */
    Array01343a80<Ref00503fb0<Object016b9108>> references40; /* +0x40 */
    /* +0x58: the tasks that wait for others, +0x68: the tasks ready to run
     * (FUN_00d6c620 appends each ordered task to one of them) */
    List00d6bce0<Object016c81c0> pending;   /* +0x58 */
    List00d6bce0<Object016c81c0> finished;  /* +0x68 */
    List00d6bce0<Object016c81c0> jobs;      /* +0x78: the tasks run, walked by reapJobs() */
    Array01343a80<u32> values88;            /* +0x88: the element type is not traced */
    Array01343a80<Entry00d693d0> entriesa0; /* +0xa0 */
    Queue00d693d0<u32> queueb8;             /* +0xb8 */
    Queue00d693d0<u32> queued0;             /* +0xd0 */
    u8 unknowne8[0x8];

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
    void *unknown120;
    /* +0x128: the count the semaphore at +0x1a8 is signalled for, one by
     * one (0xd6a970), returned by slot 9 (0x13b3a90) */
    unsigned signals;
    Array01343a80<ThreadStart00d6db10 *> threads; /* +0x130: the starts of the threads made */
    Queue00d693d0<u32> queue148;                  /* +0x148 */
    Queue00d693d0<u32> queue160;                  /* +0x160 */
    Queue00d693d0<u32> queue178;                  /* +0x178 */
    Queue00d693d0<u32> queue190;                  /* +0x190 */
    SceKernelSema sema1a8;                        /* +0x1a8: deleted by the destructor */
    SceKernelSema sema;                           /* +0x1b0 */
    int unknown1b8;                               /* +0x1b8: cleared by the constructor */
};

/* the task manager (the registered "TaskManager", 0x1c0 bytes, its "flags"
 * at +0x100: the type at 0x5989c00); FUN_00d6b0a0 clears the pointer */
extern Object016c8208 *D_5989c08; /* derived name */

#endif

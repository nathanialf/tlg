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
#include "tlg_game_creation.h"
#include "tlg_game_object0134f620.h"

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

/* derived names: what a batch waits on: done when its state at +0x78 is 0,
 * or 1 for the kind 3 at +0x80 */
struct Job00d6bce0 { /* derived name */
    u8 unknown0[0x78];
    int state; /* +0x78 */
    u8 unknown7c[0x4];
    int kind; /* +0x80 */

    bool finished() const /* derived name */
    {
        return kind == 3 ? state == 1 : state == 0;
    }
};

/* derived names: a batch of jobs, linked through +0x90 */
struct Batch00d6bce0 { /* derived name */
    u8 unknown0[0x40];
    Job00d6bce0 **jobs; /* +0x40 */
    u32 count;          /* +0x48 */
    u8 unknown4c[0x44];
    Batch00d6bce0 *next; /* +0x90 */

    bool finished() const /* derived name */
    {
        for (u32 i = 0; i < count; ++i) {
            if (!jobs[i]->finished())
                return false;
        }
        return true;
    }
};

/* derived names: a singly linked list of batches with its last */
struct BatchList00d6bce0 { /* derived name */
    Batch00d6bce0 *first;
    Batch00d6bce0 *last;

    /* takes `batch` out, `previous` the batch before it or null */
    void remove(Batch00d6bce0 *previous, Batch00d6bce0 *batch) /* derived name */
    {
        if (previous)
            previous->next = batch->next;
        else
            first = batch->next;
        if (last == batch)
            last = previous;
        batch->next = 0;
    }

    void append(Batch00d6bce0 *batch) /* derived name */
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
 * (0xd69932). The word at +0x8 and the values' type are not traced. */
template <class T>
struct Queue00d693d0 /* derived name */
{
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

    T *block;          /* +0x0 */
    u32 unknown8;      /* +0x8 */
    u32 read;          /* +0xc */
    u32 write;         /* +0x10 */
    Lock059458a4 lock; /* +0x14 */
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
    virtual ~Object016c8208();
    virtual void slot5();  /* derived name; not traced */
    virtual void slot6();  /* derived name; 0xd6a950 */
    virtual void slot7();  /* derived name; not traced */
    virtual void slot8();  /* derived name; not traced */
    virtual void slot9();  /* derived name; 0x13b3a90 */
    virtual void slot10(); /* derived name; 0xd6a930 */
    virtual void slot11(); /* derived name; not traced */
    virtual void slot12(); /* derived name; 0x13b3aa0 */
    /* slot 13 (0xd004f0 in the vtable at 0x16b9d90): a detached thread of
     * the stack size, priority and name made to run the function, its start
     * kept in the array at +0x130; the handle, or 0 when it is not made */
    virtual pthread_t createThread(unsigned stackSize, void (*function)(void *argument),
                                   void *argument, int priority,
                                   const char *name) = 0; /* derived name */
    virtual void slot14();                                /* derived name; not traced */
    /* slot 15 (0xd6bce0): moves every finished batch from the pending list
     * to the finished one; then waits on the semaphore at +0x1b0 when none
     * is finished and the flag at +0x110 is set, else yields */
    virtual void collectFinished(); /* derived name */
    virtual void slot16();          /* derived name; not traced */
    virtual void slot17();          /* derived name; not traced */
    /* slot 18 (0xd003b0 in the vtable at 0x16b9d90): the next worker
     * thread started on the worker, 1 when it is, 0 when its attributes
     * cannot be made */
    virtual int startWorker(Worker00d003b0 *worker) = 0; /* derived name */

  protected:
    Object0134f620 references28; /* +0x28 */
    Object0134f620 references40; /* +0x40 */
    BatchList00d6bce0 pending;   /* +0x58 */
    BatchList00d6bce0 finished;  /* +0x68 */
    u8 unknown78[0x10];
    Array05943280<u32> values88;            /* +0x88: the element type is not traced */
    Array05943280<Entry00d693d0> entriesa0; /* +0xa0 */
    Queue00d693d0<u32> queueb8;             /* +0xb8 */
    Queue00d693d0<u32> queued0;             /* +0xd0 */
    u8 unknowne8[0x28];
    int waits; /* +0x110 */
    /* +0x114: the count of the worker threads started, raised atomically */
    int workers;
    u8 unknown118[0x18];
    Array05943280<ThreadStart00d6db10 *> threads; /* +0x130: the starts of the threads made */
    Queue00d693d0<u32> queue148;                  /* +0x148 */
    Queue00d693d0<u32> queue160;                  /* +0x160 */
    Array05943280<u32> values178;                 /* +0x178: the element type is not traced */
    Queue00d693d0<u32> queue190;                  /* +0x190 */
    SceKernelSema sema1a8;                        /* +0x1a8: deleted by the destructor */
    SceKernelSema sema;                           /* +0x1b0 */
};

#endif

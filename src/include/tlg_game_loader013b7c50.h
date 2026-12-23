/* The loader's requests (FUN_00e96620, FUN_00e95a80, FUN_013b7c50): the
 * object at +0xf8 of the game's member at +0x38. All names derived. */
#ifndef TLG_GAME_LOADER013B7C50_H
#define TLG_GAME_LOADER013B7C50_H

#include <stddef.h>

#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_holder01384780.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_sce_kernel.h"

/* derived name: the function called when a request is done: what was found,
 * the request's argument and the name (`mov rsi, [r14+0x10]; call [r14+8]`
 * at 0xe964eb) */
typedef void (*RequestDone00e96620)(void *, void *, const Name &);

/* derived names: a request for the resource a name names, 0x40 bytes from
 * operator new (0xe9663b) */
struct Request00e96620 { /* derived name */

    Request00e96620(const Name &name, RequestDone00e96620 done, void *argument, int unknown)
        : name(name), done(done), argument(argument), unknown18(unknown), unknown1c(0)
    {
    }

    Name name;                          /* +0x0 */
    RequestDone00e96620 done;           /* +0x8 */
    void *argument;                     /* +0x10 */
    int unknown18;                      /* +0x18 */
    int unknown1c;                      /* +0x1c */
    Ref00503fb0<Object016b9108> object; /* +0x20: released before the request is freed (0xe95caf) */
    Array01343a80<Ref00503fb0<Object016b9108>>
        objects; /* +0x28: its destructor's call at 0xe95caa */
};

/* derived names: a ring queue of requests, the read and write counts taken
 * modulo 4096 (0x8010 bytes, the loader's two at +0x38 and +0x8048) */
struct Queue013b7c50 { /* derived name */

    Queue013b7c50() : read(0), write(0) {}

    /* a request put in, dropped when the queue is full */
    void push(Request00e96620 *request)
    {
        lock.lock();
        if (write - read < 0x1000)
            requests[write++ & 0xfff] = request;
        lock.unlock();
    }

    /* whether nothing is queued, the counts read under the lock (0xe9536f to
     * 0xe9542b) */
    bool empty() /* derived name */
    {
        lock.lock();
        const bool none = read == write;
        lock.unlock();
        return none;
    }

    /* the oldest request taken out into `request`, which is left alone when
     * there is none; true when there was none (`mov cl, 1` at 0xe955e7 and
     * 0xe95c54, cleared with a request; FUN_00e95a80's loop keeps the last
     * request: 0xe95c62) */
    bool pop(Request00e96620 *&request) /* derived name */
    {
        bool none = true;
        lock.lock();
        if (read != write) {
            request = requests[read & 0xfff];
            ++read;
            none = false;
        }
        lock.unlock();
        return none;
    }

    /* what is queued, under the lock: the write count less the read count */
    int pending()
    {
        lock.lock();
        const int count = write - read;
        lock.unlock();
        return count;
    }

    Request00e96620 *requests[0x1000];
    /* volatile: shared between the threads that put requests in and the
     * loader's threads that take them out; the write count is read again
     * after the test of it with nothing stored between (0xe9688b, 0xe968af),
     * the read count at 0xe95c6b and 0xe95c7d */
    volatile int read;  /* +0x8000 */
    volatile int write; /* +0x8004 */
    Lock059458a4 lock;  /* +0x8008 */
};

/* derived name: the loader's third ring, of 1024 (0x2010 bytes at +0x10058):
 * the requests whose function is still to be called, by another thread than
 * the loader's (0xe9585d to 0xe95957) */
struct Ring013b7c50 { /* derived name */

    Ring013b7c50() : read(0), write(0) {}

    /* a request put in, dropped when the ring is full */
    void push(Request00e96620 *request) /* derived name */
    {
        lock.lock();
        if (write - read < 0x400)
            requests[write++ & 0x3ff] = request;
        lock.unlock();
    }

    Request00e96620 *requests[0x400];
    /* volatile: as the queues' */
    volatile int read;  /* +0x2000 */
    volatile int write; /* +0x2004 */
    Lock059458a4 lock;  /* +0x2008: taken by the loader's threads (0xe9524a) */
};

/* derived name: the loader: two threads, "ResLoader0" and "ResLoader1", that
 * take the requests out of two queues (FUN_00e95140) */
struct Loader013b7c50 { /* derived name */

    /* in line at the one place that makes one (0xc35b1e to 0xc35ba8) */
    Loader013b7c50() /* derived name */
    {
        threads[0] = 0;
        threads[1] = 0;
        busy = 2;
    }

    /* the flag, the semaphores and the threads made (func_00c32940.cpp); 0
     * when a thread could not be made */
    int start(); /* derived name */

    /* what each of the threads does until they are to end, in line in
     * FUN_00e95140 (leaf_00e95140.cpp) */
    void run(); /* derived name */

    /* in line in run() */
    void serve(Request00e96620 *request); /* derived name */

    pthread_t threads[2];         /* +0x0 */
    Holder01384780 event;         /* +0x10 */
    Holder013847b0 semaphores[2]; /* +0x20: one a queue, signalled for each request (0xe968e2) */
    /* +0x30: the threads that do not watch their queues: 2 until they run,
     * then each takes itself off, and is on while it has a request in hand or
     * has slept for long (0xe95218, 0xe9553a, 0xe959e6, 0xe952ad). volatile:
     * the threads change it with locked instructions */
    volatile int busy;       /* derived name */
    Lock059458a4 lock;       /* +0x34: held while a request is put in */
    Queue013b7c50 queues[2]; /* +0x38 */
    Ring013b7c50 ring;       /* +0x10058 */
    /* +0x12068: held as a writer for a moment by each thread before it takes
     * a request, so it waits while the readers hold it (0xe95460 to 0xe95531) */
    ReadLock01331c10 lock12068;
    /* +0x1206c: the threads started. volatile: each takes its number from it
     * with a locked add (0xe9516b) */
    volatile int started; /* derived name */
};

static_assert(offsetof(Loader013b7c50, queues) == 0x38 &&
                  offsetof(Loader013b7c50, ring) == 0x10058 &&
                  offsetof(Loader013b7c50, started) == 0x1206c && sizeof(Loader013b7c50) == 0x12070,
              "Loader013b7c50");

/* derived name: a request for the resource a name names, with the function
 * called for it (leaf_00e96620.cpp) */
Request00e96620 *FUN_00e96620(Loader013b7c50 *loader, const Name &name, RequestDone00e96620 done,
                              void *argument, int unknown, int second);

/* derived names: the body of the loader's two threads, given the loader
 * (leaf_00e95140.cpp) */
void FUN_00e95140(void *argument);

#endif

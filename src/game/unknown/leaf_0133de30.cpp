/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0052de90.h"
#include "tlg_game_readlock.h"
#include "tlg_sce_kernel.h"

/* derived names: the object at +0xb8 of the game, its entries at +0xb8 */
struct Holder0133de30 { /* derived name */
    u8 unknown0[0xb8];
    List0052d3e0 entries; /* +0xb8 */
};

/* derived names: the world, seen from here: its readers' count, taken unless
 * the calling thread is the writer */
struct World0133de30 { /* derived name */

    void lockRead() /* derived name */
    {
        if (scePthreadSelf() != writer)
            FUN_01331c10(&readers);
    }

    void unlockRead() /* derived name */
    {
        if (scePthreadSelf() != writer)
            __sync_fetch_and_sub(&readers.count, 1);
    }

    u8 unknown0[0x23c];
    ReadLock01331c10 readers; /* +0x23c */
    int writers;              /* +0x240 */
    pthread_t writer;         /* +0x248 */
};

struct Object05938c40 { /* derived name: the object, seen from here */
    u8 unknown0[0xb8];
    Holder0133de30 *unknownb8; /* +0xb8 */
    u8 unknownc0[0x48];
    World0133de30 *world; /* +0x108 */
    u8 unknown110[0x8c];
    float unknown19c; /* +0x19c */
};

extern Object05938c40 *D_5938c40;

/* derived name: a job running FUN_0052d3e0 on the shared count (the
 * finished count volatile: read while the jobs raise it) */
static inline void startTaking(const JobDescriptor00d680b0 &descriptor, List0052d3e0 *list,
                               int *remaining,
                               volatile int *finished, /* volatile: the waited-on count */
                               int *started)
{
    Job00d680b0 *job = FUN_00d680b0(descriptor);
    Object0052de90 *task = new (job->space()) Object0052de90(list, remaining, finished, started);
    job->attach(task);
    job->release();
}

/* derived name: this thread's share, FUN_0052d3e0's work (the finished
 * count volatile: read while the jobs raise it) */
static inline void takeEntries(List0052d3e0 *list, int *remaining, volatile int *finished,
                               int *started)
{
    __sync_fetch_and_add(started, 1);
    float value = D_5938c40->unknown19c;
    int count;
    while ((count = __sync_fetch_and_sub(remaining, 1)) > 0) {
        Entry0052d3e0 *entry = list->entries[count - 1];
        if (entry && entry->unknown30)
            entry->slot16(value);
    }
    __sync_fetch_and_add(finished, 1);
}

/* derived name: under the world's read lock, slot 16 of every entry of the
 * game's list at +0xb8 given the value at +0x19c, by three jobs
 * (FUN_0052d3e0) and this thread taking entries from one shared count, then
 * a wait (a yield between looks) until all four have counted themselves
 * finished (the counts start at -1) */
// NONMATCHING: 712 bytes for 728, 172 of 177 aligned, with leaf_00d6b750.cpp in the mini, where the link drops the
// unread -1 for FUN_00d6b750 three times (without leaf_0052d3e0.cpp and leaf_0052de90.cpp
// the function's address is a GOT load): the game pointer's load after the two -1 stores (the base
// loads it first, its +0xb8 after them), and the release's -1 in edx three times
// (leaf_00ce5af0.cpp's residual).
void FUN_0133de30() /* derived name */
{
    D_5938c40->world->lockRead();
    /* volatile: the jobs' threads raise it while this one waits: the base loads it apart from its
     * compare after each fence (`mov eax, [rbp-0x5c]; cmp eax, 3` at 0x133e0b8) */
    volatile int finished = -1;
    int started = -1;
    List0052d3e0 *list = &D_5938c40->unknownb8->entries;
    int remaining = list->count;
    JobDescriptor00d680b0 descriptor(FUN_0052d3e0);
    startTaking(descriptor, list, &remaining, &finished, &started);
    startTaking(descriptor, list, &remaining, &finished, &started);
    startTaking(descriptor, list, &remaining, &finished, &started);
    takeEntries(list, &remaining, &finished, &started);
    __sync_synchronize();
    while (finished != 3) {
        scePthreadYield();
        __sync_synchronize();
    }
    D_5938c40->world->unlockRead();
}

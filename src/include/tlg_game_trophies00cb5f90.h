/* src/include/tlg_game_trophies00cb5f90.h: the trophies' state, what the
 * game object holds at +0xf68 (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_TROPHIES00CB5F90_H
#define TLG_GAME_TROPHIES00CB5F90_H

#include "tlg_types.h"
#include "tlg_game_mutex00bed400.h"
#include "tlg_sce_kernel.h"

/* derived names: a trophy of the table by name, 16 bytes (FUN_00cb5f80
 * compares the names): its name and its id */
struct Trophy00cb5f90 { /* derived name */
    const char *name;   /* +0x0 */
    int id;             /* +0x8 */
};

/* derived names: the trophies sorted by name, their count at +0x8 */
struct TrophyTable00cb5f90 {    /* derived name */
    u32 tag;                    /* +0x0: "TTTT" (0xc36624) */
    int version;                /* +0x4: 1 (0xc3662c) */
    int count;                  /* +0x8 */
    int unknownc;               /* +0xc */
    Trophy00cb5f90 trophies[1]; /* +0x10 */
};

/* derived name: the trophies' unlock flags, a bit for each of 128 */
struct TrophyFlags00cb5f90 { /* derived name */
    u32 bits[4];
};

/* derived names: the trophies' state: whether ids are queued (+0x0), the
 * queue of 80 ids (-1 for a free slot), a bit for each id already unlocked
 * (+0x14c), the thread that unlocks them (+0x160, FUN_00cb5e40), the trophy
 * it is to unlock (+0x15c), the semaphore that wakes it (+0x168), the
 * queue's lock (+0x170), the request's state (+0x178: 2 ends the thread),
 * the table by name (+0x180) and the count of ids (+0x188) */
struct Trophies00cb5f90 { /* derived name */

    /* in line in FUN_00c32940, the stores in this order (0xc339f8 to
     * 0xc33a4f) */
    Trophies00cb5f90()
    {
        sema = 0;
        context = -1;
        handle = -1;
        thread = 0;
        lock170 = 0;
        state = 0;
        count188 = 0;
        queueing0 = false;
        table180 = 0;
    }

    /* the context and the handle made, the table read, the lock, the
     * semaphore and the thread made (func_00c32940.cpp; in line at the one
     * place that calls it, 0xc364d4 to 0xc36784); 0 when it fails */
    int start(); /* derived name */

    bool queueing0;
    u8 unknown1[0x3];
    int queue4[80];            /* +0x4 */
    int context;               /* +0x144: sceNpTrophyCreateContext's (0xc36519); derived name */
    int handle;                /* +0x148: sceNpTrophyCreateHandle's (0xc3652d); derived name */
    TrophyFlags00cb5f90 flags; /* +0x14c: cleared at once by the set-up (0xc3666b) */
    int trophy;                /* +0x15c */
    pthread_t thread;          /* +0x160: "TrophyThread"'s */
    SceKernelSema sema;        /* +0x168 */
    Mutex00bed400 *lock170;    /* +0x170 */
    /* volatile: set by the threads that post a trophy and by the trophy
     * thread itself (FUN_00cb5e40's compare-exchange) */
    volatile int state;            /* +0x178 */
    TrophyTable00cb5f90 *table180; /* +0x180 */
    int count188;                  /* +0x188 */
};

/* derived name: the trophies' thread, handed them (leaf_00cb5e40.cpp) */
void FUN_00cb5e40(void *argument);

static_assert(sizeof(Trophies00cb5f90) == 0x190, "Trophies00cb5f90"); /* 0xc339e2 */

#endif

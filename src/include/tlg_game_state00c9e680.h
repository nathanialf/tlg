/* src/include/tlg_game_state00c9e680.h: the allocator state a heap of
 * the table (tlg_game_object016b8bb0.h) sets up over its block, Doug Lea's
 * malloc's as the stores lay it out (game region; docs/TARGETS.md). Every
 * name here is derived but Doug Lea's malloc's own. */
#ifndef TLG_GAME_STATE00C9E680_H
#define TLG_GAME_STATE00C9E680_H

#include <stdlib.h>

#include "tlg_types.h"
#include "tlg_game_object016b8bb0.h"
#include "tlg_sce_kernel.h"

/* derived names: a chunk of the heap's allocator, as Doug Lea's malloc
 * lays it out (the size and its in-use bits in head) */
struct Chunk00c9e680 { /* derived name */
    size_t prev_foot;  /* +0x0 */
    size_t head;       /* +0x8 */
    Chunk00c9e680 *fd; /* +0x10 */
    Chunk00c9e680 *bk; /* +0x18 */
};

/* derived names: a segment of the allocator's state */
struct Segment00c9e680 {   /* derived name */
    char *base;            /* +0x0 */
    size_t size;           /* +0x8 */
    Segment00c9e680 *next; /* +0x10 */
    unsigned sflags;       /* +0x18 */
};

/* derived names: the allocator's lock: the mutex, its depth and whether
 * it was made (Mutex00bed400's layout, which leaf_00c9e2b0.cpp destroys) */
struct Lock00c9e680 {      /* derived name */
    pthread_mutex_t mutex; /* +0x0 */
    int depth;             /* +0x8 */
    int created;           /* +0xc */
};

/* derived names: the allocator's state at +0x38 of the heap
 * (Owner00c9e2b0 as leaf_00c9e2b0.cpp reads it: the mutex at +0x3a8), Doug
 * Lea's malloc_state as the stores lay it out: 0x3c0 bytes with its chunk's
 * overhead (`mov edx, 0x3c0` to memset, head 0x3c3), the 32 small bins
 * from +0x48, the mutex and whether it was made after the segment and the
 * extension */
struct State00c9e680 {            /* derived name */
    unsigned smallmap;            /* +0x0 */
    unsigned treemap;             /* +0x4 */
    size_t dvsize;                /* +0x8 */
    size_t topsize;               /* +0x10 */
    char *least_addr;             /* +0x18 */
    Chunk00c9e680 *dv;            /* +0x20 */
    Chunk00c9e680 *top;           /* +0x28 */
    size_t trim_check;            /* +0x30 */
    size_t release_checks;        /* +0x38 */
    size_t magic;                 /* +0x40 */
    Chunk00c9e680 *smallbins[66]; /* +0x48 */
    void *treebins[32];           /* +0x258 */
    size_t footprint;             /* +0x358 */
    size_t max_footprint;         /* +0x360 */
    size_t footprint_limit;       /* +0x368 */
    unsigned mflags;              /* +0x370 */
    Segment00c9e680 seg;          /* +0x378 */
    void *extp;                   /* +0x398 */
    size_t exts;                  /* +0x3a0 */
    Lock00c9e680 mutex;           /* +0x3a8 */
};

enum {
    CHUNK_ALIGN_MASK = 0x1f, /* derived name: 32-byte chunks (`and eax, 0x1f`) */
    TOP_FOOT_SIZE = 0x70,    /* derived name: the top's foot (`mov qword [p+psize+8], 0x70`) */
};

/* Doug Lea's malloc's align_offset: the bytes that bring an address to the
 * chunk alignment */
inline size_t align_offset(const void *address)
{
    const size_t low = (size_t)address & CHUNK_ALIGN_MASK;
    return low == 0 ? 0 : (CHUNK_ALIGN_MASK + 1 - low) & CHUNK_ALIGN_MASK;
}

/* derived name: Doug Lea's malloc's INITIAL_LOCK as this allocator makes
 * it: a recursive (type 3) mutex named "critsec", and whether it was made */
inline void createLock(Lock00c9e680 *lock)
{
    pthread_mutexattr_t attr;
    scePthreadMutexattrInit(&attr);
    scePthreadMutexattrSettype(&attr, 3);
    scePthreadMutexattrSetprotocol(&attr, 0);
    const int result = scePthreadMutexInit(&lock->mutex, &attr, "critsec");
    scePthreadMutexattrDestroy(&attr);
    lock->created = result == 0;
}

/* derived name: the heap set up over its block (Doug Lea's malloc's
 * init_user_mstate, the state placed at the block's first aligned chunk
 * and kept at +0x38): the state cleared, its mutex made, the block one
 * segment, the small bins empty
 * and the rest of the block the top chunk */
static inline void setUp(Object016b8bb0 *heap, char *base, unsigned size)
{
    const size_t msize = 0x3c0;
    Chunk00c9e680 *msp = (Chunk00c9e680 *)(base + align_offset(base + 0x10));
    State00c9e680 *m = (State00c9e680 *)((char *)msp + 0x10);
    heap->owner38 = (Owner00c9e2b0 *)m;
    memset(m, 0, msize);
    createLock(&m->mutex);
    msp->head = msize | 3;
    m->seg.base = m->least_addr = base;
    m->seg.size = m->footprint = m->max_footprint = size;
    m->magic = 0xfacade0;
    m->release_checks = (size_t)-1;
    m->mflags = 2;
    m->extp = 0;
    m->exts = 0;
    m->mflags |= 4;
    for (int i = 0; i < 32; ++i) {
        Chunk00c9e680 *bin = (Chunk00c9e680 *)&m->smallbins[i << 1];
        bin->fd = bin->bk = bin;
    }
    Chunk00c9e680 *mc = (Chunk00c9e680 *)((char *)m - 0x10);
    Chunk00c9e680 *mn = (Chunk00c9e680 *)((char *)mc + (mc->head & ~(size_t)7));
    size_t psize = (size_t)(base + size - (char *)mn) - TOP_FOOT_SIZE;
    const size_t offset = align_offset((char *)mn + 0x10);
    Chunk00c9e680 *p = (Chunk00c9e680 *)((char *)mn + offset);
    psize -= offset;
    m->top = p;
    m->topsize = psize;
    p->head = psize | 1;
    ((Chunk00c9e680 *)((char *)p + psize))->head = TOP_FOOT_SIZE;
    m->trim_check = (size_t)-1;
}

#endif

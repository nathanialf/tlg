/* src/include/tlg_game_reftable016bae90.h: the ring of references the world holds at +0x328 (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_REFTABLE016BAE90_H
#define TLG_GAME_REFTABLE016BAE90_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived name: a table of 4096 counted references used as a ring queue:
 * the read index at +0x8000 and the write index at +0x8004, both taken
 * modulo 4096 (`and eax, 0xfff` at 0xd8d39a), under the lock at +0x8008
 * (FUN_00d8c910's drain takes each reference out and drops it, then sets
 * both indices to zero). Made empty: the references null, the indices
 * zero, the lock free, then the whole table cleared again (0xd8b13c to
 * 0xd8b169: a memset of 0x8000 bytes on each side of the three stores).
 * Its destructor releases each reference first to last before the
 * references themselves are torn down, last first */
struct RefTable016bae90 {
    RefTable016bae90() : readIndex(0), writeIndex(0)
    {
        memset(references, 0, sizeof(references));
    }

    ~RefTable016bae90()
    {
        for (unsigned long i = 0; i < 0x1000; ++i)
            references[i].release();
    }

    Ref00503fb0<Object016b9108> references[0x1000];
    /* volatile: the queue's indices, shared between the threads that put
     * references in and take them out; the drain reads the read index again
     * at 0xd8d390 after its test at 0xd8d36e with nothing stored between */
    volatile unsigned readIndex;  /* +0x8000 */
    volatile unsigned writeIndex; /* +0x8004 */
    Lock059458a4 lock;            /* +0x8008 */
};

#endif

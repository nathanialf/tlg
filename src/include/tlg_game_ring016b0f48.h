/* src/include/tlg_game_ring016b0f48.h: the ring of references at +0x21c0
 * of the particle registry (Object016b0f48, leaf_00948ee0.cpp;
 * Member057c9390_a8, tlg_game_member057c9390_a8.h). Every name here is
 * derived. */
#ifndef TLG_GAME_RING016B0F48_H
#define TLG_GAME_RING016B0F48_H

#include <new>

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_creation.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a slot of the ring, 0x10 bytes: a reference and a word,
 * 1 or 0 as FUN_009481a0 or FUN_009483a0 enters the node (0x9482f2); the
 * four bytes after the word are padding (a copy writes the two members
 * alone) */
struct Slot016b0f48 {                         /* derived name */
    AtomicRef0045c470<Object016b9108> object; /* +0x0 */
    int unknown8;                             /* +0x8 */
};

/* derived names: a ring of 2048 references under a lock, read at +0x8000
 * and written at +0x8004 (the slot by the low 11 bits) */
struct Ring016b0f48 { /* derived name */

    /* empty: the slots' references cleared one by one, the counts and the
     * lock, then the slots cleared whole (0x948e5e to 0x948ead) */
    Ring016b0f48() : read(0), write(0)
    {
        memset(slots, 0, sizeof(slots));
    }

    /* every slot's reference released, first to last (0x9498c0 to
     * 0x949966), then the slots' own destructors, last first */
    ~Ring016b0f48()
    {
        for (int i = 0; i < 0x800; ++i)
            slots[i].object.release();
    }

    /* a copy of the slot written when fewer than 2048 are waiting (the
     * difference compared signed, `jg` at 0x9482b8), nothing otherwise; the
     * caller holds the lock */
    void push(const Slot016b0f48 &slot) /* derived name */
    {
        if (int(write - read) < 0x800)
            new (&slots[write++ & 0x7ff]) Slot016b0f48(slot);
    }

    /* under the lock, the references between the read and the write
     * released in turn, then both cleared (0x94971e to 0x949813) */
    void clear()
    {
        lock.lock();
        while (read != write)
            slots[read++ & 0x7ff].object.release();
        read = 0;
        write = 0;
        lock.unlock();
    }

    Slot016b0f48 slots[0x800]; /* +0x0 */
    /* the counts are volatile: the ring is filled by the slots' callers
     * (FUN_009481a0, FUN_009483a0) and drained by the registry's update
     * (FUN_0094d420, lock taken at 0x94d492), each under the lock, and every function reads them
     * afresh each time with nothing written between: the write count read
     * again for the slot after the comparison (0x94829f, 0x9482ba), the read
     * count after its comparison by the drain (0x94d537, 0x94d54b) and by
     * clear() (0x94971f, 0x949740), as the queue at 0x581bdd0 (its counts
     * readCount / writeCount, tlg_game_queue0581bdd0.h) */
    volatile u32 read;  /* +0x8000 */
    volatile u32 write; /* +0x8004 */
    Lock059458a4 lock;  /* +0x8008 */
};

#endif

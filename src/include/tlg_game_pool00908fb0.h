/* src/include/tlg_game_pool00908fb0.h: the pool of elements FUN_00908fb0 and
 * FUN_009090d0 list, its lock and its owner (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_POOL00908FB0_H
#define TLG_GAME_POOL00908FB0_H

#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: an element's point, three floats */
struct Point00908fb0 { /* derived name */
    float x;
    float y;
    float z;
};

/* derived names: one element of the pool, 0x68 bytes (the handle's index is
 * the element's distance from the block over 0x68: `shr rsi, 3; imul esi,
 * 0xc4ec4ec5`): a point and two floats at its start, the element's
 * generation at +0x54 (kept over the clear and the high half of a handle),
 * a flag at +0x56 set while it is in use and the next free element at
 * +0x60 */
struct Element00908fb0 { /* derived name */
    Point00908fb0 point; /* +0x0 */
    float unknownc;      /* +0xc */
    float unknown10;     /* +0x10 */
    u8 unknown14[0x40];
    u16 generation; /* +0x54 */
    u8 used;        /* +0x56 */
    u8 unknown57[0x9];
    Element00908fb0 *next; /* +0x60 */
};

/* derived names: a used element's place in the pool's list of 64: a word
 * cleared and the element's handle */
struct Entry00908fb0 { /* derived name */
    u32 unknown0;
    u32 handle;
};

struct Pool00908fb0 { /* derived name */
    /* derived name: an element's handle: its generation in the high half, its
     * index in the low, 0 for none. Out of line (pool00908fb0_handleof.cpp),
     * put in line by the link in the unit's functions: the null test stands
     * after the element is read (0x90911b), and the index is the distance
     * from the block over 0x68 again (0x90912b, 0x9125b0) */
    u32 handleOf(const Element00908fb0 *element) const; /* derived name */

    /* derived name: a handle listed with its word, while fewer than 64 are */
    void list(u32 word, u32 handle) /* derived name */
    {
        if (count < 64) {
            Entry00908fb0 &entry = entries[count++];
            entry = Entry00908fb0();
            entry.unknown0 = word;
            entry.handle = handle;
        }
    }

    u8 unknown0[0x58];
    int capacity; /* +0x58: the elements in the block */
    u8 unknown5c[0x1c];
    Element00908fb0 *elements; /* +0x78 */
    Element00908fb0 *free;     /* +0x80 */
    Entry00908fb0 entries[64]; /* +0x88 */
    int count;                 /* +0x288 */
};

/* derived names: the lock at +0x240 of the owner: slot 9 takes it, slot 10
 * gives it back */
class Lock00908fb0
{ /* derived name */
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void lock();   /* derived name; slot 9 */
    virtual void unlock(); /* derived name; slot 10 */
};

/* derived name: the lock held for a scope: taken by slot 9, given back by
 * slot 10, both called through the lock's vtable */
class ScopedLock00908fb0 /* derived name */
{
  public:
    explicit ScopedLock00908fb0(Lock00908fb0 &lock) : lock(lock)
    {
        lock.lock();
    }

    ~ScopedLock00908fb0()
    {
        lock.unlock();
    }

  private:
    Lock00908fb0 &lock;
};

struct Owner00908fb0 { /* derived name */
    u8 unknown0[0x240];
    Lock00908fb0 lock; /* +0x240 */
    u8 unknown248[0x168];
    Pool00908fb0 *pool; /* +0x3b0 */
};

/* leaf_00908fb0.cpp: a new element at the point with its radius and its
 * height: its handle, 0 when none was taken */
u32 FUN_00908fb0(Owner00908fb0 *owner, const Float4Data &point, float radius,
                 float height); /* derived name */

#endif

/* The pool of sessions (the class whose vtable is at 0x16ccc70) and the
 * session it holds (the class whose vtable is at 0x16ccc98) (game region;
 * docs/TARGETS.md). All names derived. */
#ifndef TLG_GAME_HOLDER009530F0_H
#define TLG_GAME_HOLDER009530F0_H

#include "tlg_game_node.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_nametable.h"

/* derived names: a block of `size` bytes from the allocator at 0x5821088
 * under the spin lock at 0x5821084 (leaf_009515f0.cpp), and its release
 * under the same lock (FUN_00951740 takes it at 0x951767: `lock cmpxchg
 * dword [rip+0x4ecf914]`, 0x5821084) */
void *FUN_009515f0(unsigned size); /* derived name */
void FUN_00951740(void *block);    /* derived name */

/* derived names: the class whose vtable is at 0x16ccc98
 * (config/vtables.derived.base.txt): a counted object with a block at +0x10
 * and a second place in it at +0x18, the block released and both cleared by
 * close() and by the destructor (leaf_0137cf20.cpp, the key function).
 * 0x20 bytes (`mov edi, 0x20` before operator new at 0x953241). */
class Object0137cf20 : public Counted00c14bc0 /* derived name */
{
  public:
    /* the count, then the two pointers in one 16-byte store (0x953262) */
    Object0137cf20() : block(0), back(0) {}

    virtual ~Object0137cf20();

    /* the block released and the two pointers cleared */
    void close() /* derived name */
    {
        if (block) {
            FUN_00951740(block);
            block = 0;
            back = 0;
        }
    }

    /* a new block of `size` bytes, twice that for a kind of 2 or more with
     * the second half at +0x18, else +0x18 the block itself; false when
     * there is none (0x9532a3 to 0x9532dd) */
    bool open(unsigned size, unsigned kind) /* derived name */
    {
        close();
        if (kind >= 2) {
            block = static_cast<u8 *>(FUN_009515f0(size * 2));
            if (!block)
                return false;
            back = block + size;
        } else {
            block = back = static_cast<u8 *>(FUN_009515f0(size));
            if (!block)
                return false;
        }
        return true;
    }

    u8 *block; /* +0x10 */
    u8 *back;  /* +0x18 */
};

/* derived names: a group of the pool, 0x40 bytes: two buffers of record
 * indexes (each element an index of a 0x360-byte record, 0x137ada0), each
 * with an int beside it, chosen by the pool's +0x10 (0x137ac9d to 0x137acd7
 * clear the other buffer: `xor r10, 1`, its count at `[rdx + rdi*8 + 8]`
 * with rdi = 3 * r10, its int at `[rdx + r10*4 + 0x30]`), and a cursor into
 * a buffer (0x13776c6: `cmp ebx, edi; jae` against a buffer's count) */
struct Group00952eb0 { /* derived name */

    /* the counts and the ints cleared, the blocks kept (FUN_00952eb0's
     * first loop over the groups) */
    void reset() /* derived name */
    {
        buffers[0].removeAll();
        buffers[1].removeAll();
        cursor = 0;
        unknown30[1] = 0;
        unknown30[0] = 0;
    }

    Array05943280<u32> buffers[2]; /* +0x0 */
    int unknown30[2];              /* +0x30 */
    unsigned cursor;               /* +0x38 */
    u8 unknown3c[0x4];
};

/* derived names: an entry of the pool's table, 0x20 bytes: its key, two
 * addresses (the first the hash: its low bits pick the bucket), the session
 * it holds, the next entry of its bucket or of the free list */
struct Entry016ccc70 {                 /* derived name */
    const void *hash;                  /* +0x0 */
    const void *name;                  /* +0x8 */
    Ref00503fb0<Object0137cf20> value; /* +0x10 */
    Entry016ccc70 *next;               /* +0x18 */
};

/* derived names: the class whose vtable is at 0x16ccc70
 * (config/vtables.derived.base.txt, stored by FUN_0092cec0 and
 * FUN_0137cfc0): the counted object at +0x20 of Object016cc6c0 that
 * FUN_00b3d280 hands to FUN_00952eb0: its groups at +0x20 and a table of
 * 1024 buckets of sessions from +0x38, an entry for each object keyed by its
 * address (FUN_00953730 and 0x9531c0 find it); it holds a session at +0x18
 * (FUN_009530f0), its own member: the destructor stores no vptr of a base
 * before releasing it (FUN_0137cfc0, round 1924S). Its destructor
 * (leaf_0137cf90.cpp, the key function) tears the members down, the last
 * first. */
class Object016ccc70 : public Counted00c14bc0 /* derived name */
{
  public:
    /* inlined where an entry of a "ParticleInstanceSet" makes its own
     * (0x92cf28 to 0x92cf8c) */
    Object016ccc70() : unknownc(0), unknown10(0), unknown14(0) {}

    virtual ~Object016ccc70();

    int unknownc;                              /* +0xc: a session's size is its multiple */
    int unknown10;                             /* +0x10 */
    int unknown14;                             /* +0x14: cleared by FUN_00952eb0 */
    AtomicRef0045c470<Object0137cf20> session; /* +0x18 */
    Array01343a80<Group00952eb0> groups;       /* +0x20: its lock word made free at 0x92cf69 */
    NameTable<Entry016ccc70, 1024> table;      /* +0x38 */
};

/* a held session is closed and the reference emptied (leaf_009530f0.cpp) */
void FUN_009530f0(Object016ccc70 *pool); /* derived name */

void FUN_00952eb0(Object016ccc70 *pool); /* derived name */

#endif

/* src/include/tlg_game_object016bdb18.h: the object FUN_00c63220 makes to
 * hold an object's links, as its destructor (FUN_00e5b150) tears it down
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BDB18_H
#define TLG_GAME_OBJECT016BDB18_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a ring of counted references, its slots a power of two
 * (FUN_00c63220 rounds the capacity up and clears the block), read and
 * written at two counters masked by the capacity less one, under its own
 * spin lock: the block at +0x0, the capacity at +0x8, the counter read at
 * +0xc and the one written at +0x10, the lock at +0x14 (0x18 bytes) */
struct RefRing00e5b150 { /* derived name */

    /* every slot released, then the block (0xe5b519 to 0xe5b60b: the
     * block and the capacity read once before the slots, `mov ecx,
     * [r13+0x18]; mov r14, [r13+0x10]`, the block read again for its
     * release) */
    ~RefRing00e5b150()
    {
        Ref00503fb0<Counted00c14bc0> *block = slots;
        int count = capacity;
        for (int i = 0; i != count; ++i)
            block[i].release();
        releaseBlock(slots);
    }

    /* every slot and the block given back, the ring left empty with no
     * block (0xe5b31e to 0xe5b433) */
    void reset() /* derived name */
    {
        Ref00503fb0<Counted00c14bc0> *block = slots;
        int count = capacity;
        for (int i = 0; i != count; ++i)
            block[i].release();
        releaseBlock(slots);
        slots = 0;
        capacity = 0;
        read = 0;
        written = 0;
    }

    Ref00503fb0<Counted00c14bc0> *slots; /* +0x0 */
    int capacity;                        /* +0x8 */
    int read;                            /* +0xc */
    int written;                         /* +0x10 */
    Lock059458a4 lock;                   /* +0x14 */
};

/* derived names: the class of the vtable 0x16bdb18 (stored by FUN_00c63220
 * and FUN_00e5b150): a counted object (its vtable holds the two destructors
 * and the counted base's release, 0x69a0), not a root object: FUN_00c63220
 * clears the count at +0x8 and stores its vtable with no root constructor,
 * and the destructor calls none. Its references are held as root objects
 * (tlg_game_links00c63970.h's Linked00c63970 reads it that way). The
 * destructor empties the ring and gives its block back, then the members
 * go: the links, then the ring's own destructor. 0x50 bytes. */
class Object016bdb18 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual ~Object016bdb18();

  private:
    RefRing00e5b150 queued10;          /* +0x10 */
    Array01343a80<Link00c63970> links; /* +0x28 */
    u64 unknown40;                     /* +0x40: 1 from FUN_00c63220; not traced */
    int unknown48;                     /* +0x48: 0 from FUN_00c63220; not traced */
};

#endif

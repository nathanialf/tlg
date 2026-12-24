/* src/include/tlg_game_object016bdb18.h: the object FUN_00c63220 makes to
 * hold an object's links, as its destructor (FUN_00e5b150) tears it down
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BDB18_H
#define TLG_GAME_OBJECT016BDB18_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a7620.h"
#include "tlg_game_object016b9108.h"

/* derived names: a ring of references to messages (FUN_0134d990 assigns a
 * slot to the item of its callers, whose load the base keeps apart from the
 * item's release, 0xab9780 and 0xab97a0: a class over the counted base, and
 * what slot 7 of 0x16a79e8 reads in it is a message), its slots a power of two
 * (FUN_00c63220 rounds the capacity up and clears the block), read and
 * written at two counters masked by the capacity less one, under its own
 * spin lock: the block at +0x0, the capacity at +0x8, the counter read at
 * +0xc and the one written at +0x10, the lock at +0x14 (0x18 bytes) */
struct RefRing00e5b150 { /* derived name */

    /* empty, with no block: five stores of their own (0xc63261 to
     * 0xc6327e) */
    RefRing00e5b150() : slots(0), capacity(0), read(0), written(0) {}

    /* a block of `size` slots rounded up to a power of two, from the
     * thread's heap at 32 bytes, each slot made empty; false when the ring
     * has a block already or none could be had (0xc632c0 to 0xc63377: the
     * byte count 32-bit, `lea r14d, [r12*8+8]`, the slots cleared in one
     * memset when the capacity stored is not zero) */
    bool allocate(unsigned size) /* derived name */
    {
        if (slots)
            return false;
        unsigned count = size - 1;
        count |= count >> 1;
        count |= count >> 2;
        count |= count >> 4;
        count |= count >> 8;
        count |= count >> 16;
        ++count;
        Ref00503fb0<Object016a7620> *block = static_cast<Ref00503fb0<Object016a7620> *>(
            allocateBlock(count * sizeof(Ref00503fb0<Object016a7620>), 0x20));
        slots = block;
        if (!block)
            return false;
        capacity = count;
        for (unsigned i = 0; i != count; ++i)
            new (&block[i]) Ref00503fb0<Object016a7620>;
        return true;
    }

    /* every slot released, then the block (0xe5b519 to 0xe5b60b: the
     * block and the capacity read once before the slots, `mov ecx,
     * [r13+0x18]; mov r14, [r13+0x10]`, the block read again for its
     * release) */
    ~RefRing00e5b150()
    {
        Ref00503fb0<Object016a7620> *block = slots;
        int count = capacity;
        for (int i = 0; i != count; ++i)
            block[i].release();
        releaseBlock(slots);
    }

    /* every slot and the block given back, the ring left empty with no
     * block (0xe5b31e to 0xe5b433) */
    void reset() /* derived name */
    {
        Ref00503fb0<Object016a7620> *block = slots;
        int count = capacity;
        for (int i = 0; i != count; ++i)
            block[i].release();
        releaseBlock(slots);
        slots = 0;
        capacity = 0;
        read = 0;
        written = 0;
    }

    Ref00503fb0<Object016a7620> *slots; /* +0x0 */
    int capacity;                       /* +0x8 */
    /* the counters volatile: the threads that queue and the one that drains
     * move them, and the program reads them as such: FUN_0134d990 reads the
     * counter read at 0x134da79, compares it with the one written and reads
     * it again at 0x134da87 with nothing between that could change it (the
     * ring's lock already held), and FUN_01367fa0 the same at 0x136807e and
     * 0x13680a0 */
    volatile int read;    /* +0xc */
    volatile int written; /* +0x10 */
    Lock059458a4 lock;    /* +0x14 */
};

/* derived names: one link of a linked object: two names, whose addresses
 * FUN_00c63970 takes, and how many times the pair is linked (the u32 at
 * +0x8 read once for the inner loop: `mov r14d, [rax+rcx*4+8]`). 12 bytes
 * (`lea rcx, [rcx+rcx*2]` over four-byte words). */
struct Link00c63970 { /* derived name */
    Name first;       /* +0x0 */
    Name second;      /* +0x4 */
    unsigned count;   /* +0x8 */
};

/* derived names: the class of the vtable 0x16bdb18 (stored by FUN_00c63220
 * and FUN_00e5b150): a counted object (its vtable holds the two destructors
 * and the counted base's release, 0x69a0), not a root object: FUN_00c63220
 * clears the count at +0x8 and stores its vtable with no root constructor,
 * and the destructor calls none. It is what the dispatcher's routes receive
 * (tlg_game_dispatcher00c644d0.h): a message handed to a key's receivers is
 * queued in the ring, which FUN_01367fa0 drains under the ring's lock (its
 * `lock cmpxchg [rdi+0x24]` and the counters at +0x1c and +0x20); the links
 * record the pairs it is linked under (tlg_game_links00c63970.h). The
 * destructor empties the ring and gives its block back, then the members
 * go: the links, then the ring's own destructor. 0x50 bytes. */
class Object016bdb18 : public Counted00c14bc0 /* derived name */
{
  public:
    /* the count cleared, the ring and the links empty, then +0x40 and +0x48
     * (0xc63257 to 0xc632b9; made only by FUN_00c63220) */
    Object016bdb18() : active(1), unknown44(0), unknown48(0) {}

    virtual ~Object016bdb18();

    RefRing00e5b150 queued10;          /* +0x10 */
    Array01343a80<Link00c63970> links; /* +0x28 */

    /* +0x40: 1 from FUN_00c63220 (with the int after it one 8-byte store);
     * a controller's is set and cleared by slot 11 of the class at 0x16a9ba8
     * (`mov dword [rax+0x40], 0` at 0x471a6c) */
    int active; /* derived name */

    /* +0x44: 0 from FUN_00c63220; FUN_007204d0 keeps it in its step's record (0x720af1); its
     * writer is not traced */
    int unknown44;

  private:
    int unknown48; /* +0x48: 0 from FUN_00c63220; not traced */
};

/* derived name: the queued messages handed to the receiver, drained under
 * the ring's lock (0x1367fa0) */
void FUN_01367fa0(Object016bdb18 *receiver);

#endif

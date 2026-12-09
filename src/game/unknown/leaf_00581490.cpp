/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_device_thunk.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"

/* derived names: the member at +0x28 of the object the pointer at 0x5938c40
 * holds, seen from here: slot 18 given the record's +0x0, its block at
 * +0x138 and the int at +0x144, slot 4 given the record's +0x0 alone
 * (FUN_005817c0). The arguments' types and the returns are not traced. */
class Member05938c40_28 /* derived name */
{
  public:
    virtual void slot0();                                     /* derived name; not traced */
    virtual void slot1();                                     /* derived name; not traced */
    virtual void slot2();                                     /* derived name; not traced */
    virtual void slot3();                                     /* derived name; not traced */
    virtual void slot4(void *object);                         /* derived name */
    virtual void slot5();                                     /* derived name; not traced */
    virtual void slot6();                                     /* derived name; not traced */
    virtual void slot7();                                     /* derived name; not traced */
    virtual void slot8();                                     /* derived name; not traced */
    virtual void slot9();                                     /* derived name; not traced */
    virtual void slot10();                                    /* derived name; not traced */
    virtual void slot11();                                    /* derived name; not traced */
    virtual void slot12();                                    /* derived name; not traced */
    virtual void slot13();                                    /* derived name; not traced */
    virtual void slot14();                                    /* derived name; not traced */
    virtual void slot15();                                    /* derived name; not traced */
    virtual void slot16();                                    /* derived name; not traced */
    virtual void slot17();                                    /* derived name; not traced */
    virtual void slot18(void *object, void *block, int size); /* derived name */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x28];
    Member05938c40_28 *unknown28;
};

extern Object05938c40 *D_5938c40;

/* derived names: the block at +0x138 of Record581490 with the fields
 * around it: its destructor gives the block back, then clears the four
 * fields through its own address (`lea r14, [r13+0x130]`, `vmovups [r14]`,
 * `mov qword [r14+0x10], 0`). The fields beside the block are not traced. */
struct Block581490 { /* derived name */

    Block581490() : unknown0(0), block(0), unknown10(0), size(0) {}

    ~Block581490()
    {
        releaseBlock(block);
        unknown0 = 0;
        block = 0;
        unknown10 = 0;
        size = 0;
    }

    void *unknown0;
    void *block;   /* +0x8 */
    int unknown10; /* +0x10 */
    int size;      /* +0x14 */
};

/* derived names: the record FUN_00581490 builds in its slot: two eight-byte
 * fields and two names cleared, a lock word, eleven locked arrays of names
 * (nine, then two: FUN_005817c0 destroys the last two, then the nine in a
 * loop), an int and the fields from +0x130 cleared, 0x148 bytes. Its
 * destructor (FUN_005817c0) hands +0x0 with the block at +0x138 and the
 * int at +0x144 to slots 18 and 4 of the member at +0x28 of the object at
 * 0x5938c40 when +0x0 is set; then the members' destructors run, last
 * first. */
struct Record581490 { /* derived name */

    Record581490() : unknown0(0), unknown8(0), unknown128(0)
    {
        __sync_lock_release(&lock);
    }

    ~Record581490()
    {
        if (unknown0) {
            Member05938c40_28 *device = D_5938c40->unknown28;
            device->slot18(unknown0, block130.block, block130.size);
            device->slot4(unknown0);
        }
    }

    void *unknown0;
    void *unknown8; /* +0x8 */
    Name unknown10; /* +0x10 */
    Name unknown14; /* +0x14 */
    /* +0x18: a lock word, made free last by a release (an atomic store, which
     * the clears of +0x130 to +0x148 do not pass: `mov qword [rbx+0x18], 0`
     * after them) */
    s64 lock;
    Array01343a80<Name> unknown20[9]; /* +0x20 */
    Array01343a80<Name> unknownf8;    /* +0xf8 */
    Array01343a80<Name> unknown110;   /* +0x110 */
    int unknown128;                   /* +0x128 */
    Block581490 block130;             /* +0x130 */
};

/* derived names: a handler whose address FUN_00525530 takes: asks the device
 * at +0xf0 for a slot for its node (method 0, the record's size) and builds
 * a Record581490 in it (placement new, the slot tested first), then hands
 * the node's child at +0x28 to the handler of its kind; returns 0. Handler
 * unknown. */
int FUN_00581490(DeviceOwner583950 *self, Node583950 *node) /* derived name */
{
    void *slot = self->device->vtable->method0(self->device, node, sizeof(Record581490));
    if (slot)
        new (slot) Record581490();
    self->dispatch(node->child);
    return 0;
}

/* derived names: a handler whose address FUN_00525530 takes, FUN_00581490's
 * undoing: a node found in the owner's list is made the current one and the
 * record in its storage torn down; then the node's child at +0x28 is handed
 * to the handler of its kind. Returns 0. Handler unknown. */
// NONMATCHING: 261/263 in a probe with leaf_0139e0d0.cpp, 999 bytes for 999: before the loop
// over the nine arrays the base spills the record (`mov [rbp-0x48], r13`) ahead of the name
// table's `lea r15`; the build puts the lea first. Scheduling only, two compiles.
// Round 1657E (machine dumps of the two-unit module, no source compile): the block is four
// instructions and the allocation is the base's. Before the post-RA list scheduler the order
// is `lea rax, [r13+0x20]`, the two spill stores, `lea r15`; the scheduler lifts the lea
// (height 1: r15 is live into the loop) above both leaf stores (height 0). The base has the
// record's store above that lea, which no order of the same four nodes gives under
// latency_sort (height, nodes solely blocked, node number): the same answer for every
// pre-scheduling order, so this is not a source-order question. Held with the post-RA
// tie class (tools/patches/proposed/llvm-3.7.1-lockinc-01): a leaf spill store taken above a
// live-out lea is a case that patch's two tests do not cover; it belongs in that decision.
int FUN_005817c0(DeviceOwner583950 *self, Node583950 *node) /* derived name */
{
    unsigned found;
    if (self->find(node, found)) {
        self->cursor.current = found;
        Record581490 *record = reinterpret_cast<Record581490 *>(self->currentValue());
        if (record)
            record->~Record581490();
    }
    self->dispatch(node->child);
    return 0;
}

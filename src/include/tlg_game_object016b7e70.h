/* src/include/tlg_game_object016b7e70.h: the class whose vtable is at
 * 0x16b7e70 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B7E70_H
#define TLG_GAME_OBJECT016B7E70_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_joints0148a5e0.h"

struct Entry00c14000; /* tlg_game_object00c14000.h */
class Object016b7e70;

/* derived name: a copy of `source` made in `copy` with the heap given (leaf_00c136f0.cpp) */
void FUN_00c136f0(Object016b7e70 *copy, Owner05943280 *heap, Object016b7e70 *source);

/* derived names: the class whose vtable is at 0x16b7e70 (two slots: the
 * complete destructor 0xc13c70 and the deleting one 0xc13dc0), 0x58 bytes:
 * its objects live on their users' stacks (FUN_0059e8d0 at -0xe0 and -0x88)
 * and in other objects (FUN_0059d8f0). An object of entries with a mark
 * byte each and two passes over the marked entries, each run once
 * (FUN_00c13de0, FUN_00c14000, FUN_00c14720, FUN_00c13b80, called directly;
 * the class's methods unknown): flag 2 at +0x8 says the block at +0x38 is
 * its own (FUN_00c13de0 sets it with the block it makes for the two tables
 * and the marks); the heap at +0x10 and the parents' array with its lock at
 * +0x18 its members. */
class Object016b7e70 /* derived name */
{
  public:
    /* an empty object (inlined twice in FUN_0059d7d0): the vptr, the flags
     * and the reference with the array's block cleared, the array made
     * (its owner's index at +0x28, the lock word's own store at +0x2c), then
     * the count at +0x30 and the 32 bytes from +0x38 cleared. Out of line in the
     * destructor's unit (leaf_00c13c70.cpp), inlined by the link: in RagdollDriver's
     * (FUN_00d11e80) its stores are not among the 16 the vectoriser groups before the
     * eight floats at +0x10c (one 32-byte store, 0xd120cf) */
    Object016b7e70();

    /* FUN_00c13820 (leaf_00c13820.cpp): an object over a model's joints:
     * the empty object's stores in line, the parents taken from the model
     * (FUN_00c139d0), the model's own transforms as the entries of mode 1
     * when none are given (and then run), the tables made from the heap
     * (FUN_00c13de0), then the entries copied in and the passes run as
     * FUN_00c13b80 does; FUN_0059ddc0 makes two in place */
    Object016b7e70(Owner05943280 *heap, Model0148a5e0 *model, int mode,
                   const Entry00c14000 *entries, int keep);

    virtual ~Object016b7e70();

    /* the fields emptied, in the destructor's file (leaf_00c13c70.cpp): the
     * pair FUN_0059d8f0 destroys empties both of its objects first, the
     * second's fields read from its own address (`mov rax, [r14+0x38]`,
     * 0x59d9e3) */
    void reset(); /* derived name */

    /* the fields emptied and a copy of the other made in their place from the other's heap, unless
     * it is the object itself (in line twice in FUN_0059da80, 0x59dc54 and 0x59dcf3). The other is
     * not const: FUN_00c136f0 runs its first pass when that is still to run */
    Object016b7e70 &operator=(Object016b7e70 &other)
    {
        if (this != &other) {
            reset();
            FUN_00c136f0(this, other.heap10.get(), &other);
        }
        return *this;
    }

    unsigned flags8; /* +0x8: 2 from FUN_00c13de0 */
    /* +0x10: the heap the tables come from, the calling thread's when
     * empty (FUN_00c13de0) */
    AtomicRef0045c470<Owner05943280> heap10;
    /* +0x18: each entry's parent, an earlier entry (FUN_00c14720 marks an
     * entry after the given one when its parent is marked); its block given
     * back by the destructor */
    Array01343a80<unsigned> parents;
    unsigned count; /* +0x30 */
    Entry00c14000 *
        entries38; /* +0x38: copied in by FUN_00c13b80 in mode 1; released by reset() when flag 2 is set */
    Entry00c14000 *entries40; /* +0x40: copied in by FUN_00c13b80 in mode 2 */
    u8 *marks;                /* +0x48 */
    int first;                /* +0x50: the first pass is done */
    int second;               /* +0x54: the second pass is done */
};

#endif

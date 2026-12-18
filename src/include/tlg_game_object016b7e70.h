/* src/include/tlg_game_object016b7e70.h: the class whose vtable is at
 * 0x16b7e70 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B7E70_H
#define TLG_GAME_OBJECT016B7E70_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_joints0148a5e0.h"

struct Entry00c14000; /* tlg_game_object00c14000.h */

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
     * the count at +0x30 and the 32 bytes from +0x38 cleared */
    Object016b7e70()
        : flags8(0), count(0), entries38(0), entries40(0), marks(0), first(0), second(0)
    {
    }

    /* FUN_00c13820 (leaf_00c13820.cpp): an object over a model's joints:
     * the empty object's stores in line, the parents taken from the model
     * (FUN_00c139d0), the model's own transforms as the entries of mode 1
     * when none are given (and then run), the tables made from the heap
     * (FUN_00c13de0), then the entries copied in and the passes run as
     * FUN_00c13b80 does; FUN_0059ddc0 makes two in place */
    Object016b7e70(Owner05943280 *heap, Model0148a5e0 *model, int mode,
                   const Entry00c14000 *entries, int keep);

    virtual ~Object016b7e70();

    /* the fields emptied (0xc13c84 to 0xc13cee): the own block given back
     * first, then the sizes, the flags and the words from +0x40; the
     * pair FUN_0059d8f0 destroys empties both of its objects first */
    void reset() /* derived name */
    {
        if ((flags8 & 2) && entries38) {
            FUN_00ebf3f0(entries38);
            entries38 = 0;
        }
        parents.removeAll();
        count = 0;
        flags8 = 0;
        entries40 = 0;
        marks = 0;
        first = 0;
        second = 0;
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

/* src/include/tlg_game_object016c7498.h: a class holding a fixed list of 9
 * names with an int each (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016C7498_H
#define TLG_GAME_OBJECT016C7498_H

#include "tlg_game_namelist.h"

/* derived names: the class whose vtable is at 0x016c7498
 * (config/vtables.derived.base.txt): a list of 9 named values from +0x14,
 * its count at +0x10, as the class's own members (Object016c73a8's form);
 * its slot 2 is FUN_013883d0's append, the class's key function. The other
 * fields are not traced. */
class Object016c7498 /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store
     * ({0, 4, 0, 0} from 0x15450d0 at 0xceb28c), then the other eight names
     * cleared (0xceb294 to 0xceb2da), in FUN_00ceb0b0's guarded static
     * 0x5946618 */
    Object016c7498() : unknown8(0), unknownC(4), count(0) {}

    /* inline (D45): the base-object destructor FUN_0134c7d0 releases the
     * names from the last entry down, the loop unrolled; the complete one
     * FUN_0134c600 is its own function, a jump to it; the deleting one
     * FUN_0134c9b0 calls it */
    virtual ~Object016c7498() {}

    /* slot 2: appends a name and its int (the body FUN_013883d0's; the
     * linker folded the classes' copies) */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled (0xceb2f5) */
    unsigned size() const
    {
        return count;
    } /* derived name */

  private:
    int unknown8;                  /* +0x8 */
    int unknownC;                  /* +0xc */
    unsigned count;                /* +0x10 */
    NamedValue013883d0 entries[9]; /* +0x14 */
};

#endif

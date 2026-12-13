/* src/include/tlg_game_object016cb0c0.h: a class holding a fixed list of 7
 * names with an int each (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016CB0C0_H
#define TLG_GAME_OBJECT016CB0C0_H

#include "tlg_game_namelist.h"

/* derived names: the class whose vtable is at 0x016cb0c0
 * (config/vtables.derived.base.txt): a list of 7 named values from +0x14,
 * its count at +0x10, as the class's own members (Object016c73a8's form);
 * its slot 2 is FUN_013883d0's append, the class's key function. The other
 * fields are not traced. */
class Object016cb0c0 /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store
     * ({0, 4, 0, 0} from 0x15307d0 at 0x530cfd), then the other six names
     * cleared (0x530d05 to 0x530d37), in FUN_0052e170's guarded static
     * 0x57db518 */
    Object016cb0c0() : unknown8(0), unknownC(4), count(0) {}

    /* inline (D45): the base-object destructor FUN_01358510 releases the
     * names from the last entry down, the loop unrolled; the complete one
     * FUN_01358430 is its own function, a jump to it; the deleting one
     * FUN_01358690 calls it */
    virtual ~Object016cb0c0() {}

    /* slot 2: appends a name and its int (the body FUN_013883d0's; the
     * linker folded the classes' copies) */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled (0x530d52) */
    unsigned size() const
    {
        return count;
    } /* derived name */

  private:
    int unknown8;                  /* +0x8 */
    int unknownC;                  /* +0xc */
    unsigned count;                /* +0x10 */
    NamedValue013883d0 entries[7]; /* +0x14 */
};

#endif

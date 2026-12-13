/* src/include/tlg_game_object016cac28.h: a class holding a fixed list of 8
 * names with an int each (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016CAC28_H
#define TLG_GAME_OBJECT016CAC28_H

#include "tlg_game_namelist.h"

/* derived names: the class whose vtable is at 0x016cac28
 * (config/vtables.derived.base.txt): a list of 8 named values from +0x14,
 * its count at +0x10, as the class's own members (Object016c73a8's form);
 * its slot 2 is FUN_013883d0's append, the class's key function. The other
 * fields are not traced. */
class Object016cac28 /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store
     * ({0, 4, 0, 0} from 0x152ca50 at 0x4088c3), then the other seven names
     * cleared (0x4088cb to 0x408907), in FUN_004080d0's guarded static
     * 0x57d3c00 */
    Object016cac28() : unknown8(0), unknownC(4), count(0) {}

    /* inline (D45): the base-object destructor FUN_013506c0 releases the
     * names from the last entry down, the loop unrolled; the complete one
     * FUN_01350310 is its own function, a jump to it; the deleting one
     * FUN_01350870 calls it */
    virtual ~Object016cac28() {}

    /* slot 2: appends a name and its int (the body FUN_013883d0's; the
     * linker folded the classes' copies) */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled (0x408922) */
    unsigned size() const
    {
        return count;
    } /* derived name */

  private:
    int unknown8;                  /* +0x8 */
    int unknownC;                  /* +0xc */
    unsigned count;                /* +0x10 */
    NamedValue013883d0 entries[8]; /* +0x14 */
};

#endif

/* src/include/tlg_game_object016cb6d0.h: a class holding a fixed list of 26
 * names with an int each (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016CB6D0_H
#define TLG_GAME_OBJECT016CB6D0_H

#include "tlg_game_namelist.h"

/* derived names: the class whose vtable is at 0x16cb6d0
 * (config/vtables.derived.base.txt, stored by FUN_006e1f00): two ints at
 * +0x8, a list of 26 named values from +0x14, its count at +0x10, held in a
 * NamedValueList013883d0; its slot 2 is FUN_013883d0's append. The other
 * fields are not traced. */
class Object016cb6d0 /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store
     * ({0, 4, 0, 0} from 0x15349f0 at 0x6e5cc7), then the other 25 names
     * cleared (0x6e5ccf to 0x6e5dbf), in FUN_006e1f00's guarded static
     * 0x5815630 */
    Object016cb6d0() : unknown8(0), unknownC(4) {}

    /* the complete destructor FUN_01366560 (the body empty, the names
     * released from the last entry down, in a loop); FUN_0136a400, slot 1,
     * is the deleting one. The class's key function. */
    virtual ~Object016cb6d0();

    /* slot 2: appends a name and its int (the body FUN_013883d0's; the
     * linker folded the classes' copies) */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled (0x6e5dda) */
    unsigned size() const
    {
        return list.count;
    } /* derived name */

  private:
    int unknown8;                    /* +0x8 */
    int unknownC;                    /* +0xc */
    NamedValueList013883d0<26> list; /* +0x10 */
};

#endif

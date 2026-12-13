/* src/include/tlg_game_object016cb468.h: a class holding a fixed list of 14
 * names with an int each (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016CB468_H
#define TLG_GAME_OBJECT016CB468_H

#include "tlg_game_namelist.h"

/* derived names: the class whose vtable is at 0x16cb468
 * (config/vtables.derived.base.txt, stored by FUN_00657410): two ints at
 * +0x8, a list of 14 named values from +0x14, its count at +0x10, held in a
 * NamedValueList013883d0; its slot 2 is FUN_013883d0's append. The other
 * fields are not traced. */
class Object016cb468 /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store
     * ({0, 4, 0, 0} from 0x1533660 at 0x6575cc), then the other 13 names
     * cleared (0x6575d4 to 0x65764c), in FUN_00657410's guarded static
     * 0x5811618 */
    Object016cb468() : unknown8(0), unknownC(4) {}

    /* the complete destructor FUN_01360270 (the body empty, the names
     * released from the last entry down, in a loop); FUN_013602f0, slot 1,
     * is the deleting one. The class's key function. */
    virtual ~Object016cb468();

    /* slot 2: appends a name and its int (the body FUN_013883d0's; the
     * linker folded the classes' copies) */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled (0x657667) */
    unsigned size() const
    {
        return list.count;
    } /* derived name */

  private:
    int unknown8;                    /* +0x8 */
    int unknownC;                    /* +0xc */
    NamedValueList013883d0<14> list; /* +0x10 */
};

#endif

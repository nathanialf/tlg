/* src/include/tlg_game_object016ccc28.h: a class holding a fixed list of 20
 * names with an int each (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016CCC28_H
#define TLG_GAME_OBJECT016CCC28_H

#include "tlg_game_namelist.h"

/* derived names: the class whose vtable is at 0x16ccc28
 * (config/vtables.derived.base.txt, stored by FUN_00925b30): two ints at
 * +0x8, a list of 20 named values from +0x14, its count at +0x10, held in a
 * NamedValueList013883d0; its slot 2 is FUN_013883d0's append. The other
 * fields are not traced. */
class Object016ccc28 /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store
     * ({0, 4, 0, 0} from 0x153a1e0 at 0x92744d), then the other 19 names
     * cleared (0x927455 to 0x927509), in FUN_00925b30's guarded static
     * 0x5820d88 */
    Object016ccc28() : unknown8(0), unknownC(4) {}

    /* the complete destructor FUN_0137c980 (the body empty, the names
     * released from the last entry down, in a loop); FUN_0137ca00, slot 1,
     * is the deleting one. The class's key function. */
    virtual ~Object016ccc28();

    /* slot 2: appends a name and its int (the body FUN_013883d0's; the
     * linker folded the classes' copies) */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled (0x927524) */
    unsigned size() const
    {
        return list.count;
    } /* derived name */

  private:
    int unknown8;                    /* +0x8 */
    int unknownC;                    /* +0xc */
    NamedValueList013883d0<20> list; /* +0x10 */
};

#endif

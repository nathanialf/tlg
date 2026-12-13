/* src/include/tlg_game_object016c73f0.h: a class holding a fixed list of 3
 * names with an int each (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016C73F0_H
#define TLG_GAME_OBJECT016C73F0_H

#include "tlg_game_namelist.h"

/* derived names: the class whose vtable is at 0x016c73f0
 * (config/vtables.derived.base.txt): a list of 3 named values from +0x14,
 * its count at +0x10, as the class's own members (Object016c73a8's form);
 * its slot 2 is FUN_013883d0's append. Its complete destructor is
 * FUN_0134b170, the deleting one FUN_0134b430. The other fields are not
 * traced. */
class Object016c73f0 /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store
     * ({0, 4, 0, 0} from 0x153b8e0 at 0x9f612b), then the other two names
     * cleared (0x9f6133, 0x9f613d), in FUN_009f5f50's guarded static
     * 0x5823940 */
    Object016c73f0() : unknown8(0), unknownC(4), count(0) {}

    virtual ~Object016c73f0();

    /* slot 2: appends a name and its int (the body FUN_013883d0's; the
     * linker folded the classes' copies) */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled (0x9f6158) */
    unsigned size() const
    {
        return count;
    } /* derived name */

  private:
    int unknown8;                  /* +0x8 */
    int unknownC;                  /* +0xc */
    unsigned count;                /* +0x10 */
    NamedValue013883d0 entries[3]; /* +0x14 */
};

#endif

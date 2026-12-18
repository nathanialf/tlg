/* src/include/tlg_game_object016d14a0.h: a class holding a fixed list of 24
 * named values (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D14A0_H
#define TLG_GAME_OBJECT016D14A0_H

#include "tlg_game_namelist.h"

/* derived names: the class whose vtable is at 0x16d14a0
 * (config/vtables.derived.base.txt, stored by FUN_00c5a380): a list of 24
 * named values from +0x14, its count at +0x10; its slot 2 is FUN_013883d0's
 * append. The other fields are not traced. */
class Object016d14a0 /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store
     * ({0, 4, 0, 0} from 0x1543d30 at 0xc5cc7e), then the other 23 names
     * cleared (0xc5ccb1 to 0xc5cd8d), in FUN_00c5a380's guarded static
     * 0x59393c8 */
    Object016d14a0() : unknown8(0), unknownC(4), count(0) {}

    /* the key function: defined in leaf_013a6e60.cpp */
    virtual ~Object016d14a0();

    /* slot 2: appends a name and its int (the body FUN_013883d0's; the
     * linker folded the classes' copies) */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled (0xc5cda8) */
    unsigned size() const
    {
        return count;
    } /* derived name */

  private:
    int unknown8;                   /* +0x8 */
    int unknownC;                   /* +0xc */
    unsigned count;                 /* +0x10 */
    NamedValue013883d0 entries[24]; /* +0x14 */
};

#endif

/* src/include/tlg_game_object016cb8b0.h: a class holding a fixed list of 15
 * names with an int each (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016CB8B0_H
#define TLG_GAME_OBJECT016CB8B0_H

#include "tlg_game_namelist.h"

/* derived names: the class whose vtable is at 0x16cb8b0
 * (config/vtables.derived.base.txt, stored by FUN_0077c7f0): two ints at
 * +0x8, a list of 15 named values from +0x14, its count at +0x10, held in a
 * NamedValueList013883d0; its slot 2 is FUN_013883d0's append. The other
 * fields are not traced. */
class Object016cb8b0 /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store
     * ({0, 4, 0, 0} from 0x1536420 at 0x781ae4), then the other 14 names
     * cleared (0x781aec to 0x781b6e), in FUN_0077c7f0's guarded static
     * 0x5818238 */
    Object016cb8b0() : unknown8(0), unknownC(4) {}

    /* the complete destructor FUN_0136b940 (the body empty, the names
     * released from the last entry down, in a loop); FUN_0136bba0, slot 1,
     * is the deleting one. The class's key function. */
    virtual ~Object016cb8b0();

    /* slot 2: appends a name and its int (the body FUN_013883d0's; the
     * linker folded the classes' copies) */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled (0x781b89) */
    unsigned size() const
    {
        return list.count;
    } /* derived name */

  private:
    int unknown8;                    /* +0x8 */
    int unknownC;                    /* +0xc */
    NamedValueList013883d0<15> list; /* +0x10 */
};

#endif

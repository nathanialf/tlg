/* src/include/tlg_game_object016c72e0.h: a class holding a fixed list of 2
 * names with an int each (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016C72E0_H
#define TLG_GAME_OBJECT016C72E0_H

#include "tlg_game_namelist.h"

/* derived names: the class whose vtable is at 0x016c72e0
 * (config/vtables.derived.base.txt, stored by FUN_001bd010 and 42 other
 * functions): a list of 2 named values from +0x14, its count at +0x10, as
 * the class's own members (Object016c73a8's form); its slot 2 is
 * FUN_013883d0's append, slots 3 to 6 FUN_013884a0, FUN_013884b0,
 * FUN_01388460 and FUN_013884c0 (not declared; their parameters are not
 * traced). Its complete destructor is FUN_0134a310, the deleting one
 * FUN_0134a6f0. The other fields are not traced. */
class Object016c72e0 /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store
     * ({0, 4, 0, 0} from 0x153b8e0 at 0x9f6455), then the other name
     * cleared (0x9f645d), in FUN_009f5f50's guarded static 0x5823978 */
    Object016c72e0() : unknown8(0), unknownC(4), count(0) {}

    virtual ~Object016c72e0();

    /* slot 2: appends a name and its int (the body FUN_013883d0's; the
     * linker folded the classes' copies) */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled (0x9f6478) */
    unsigned size() const
    {
        return count;
    } /* derived name */

  private:
    int unknown8;                  /* +0x8 */
    int unknownC;                  /* +0xc */
    unsigned count;                /* +0x10 */
    NamedValue013883d0 entries[2]; /* +0x14 */
};

#endif

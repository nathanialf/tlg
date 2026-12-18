/* src/include/tlg_game_object016cad60.h: a table of 16 named values, the
 * class of a guarded static of FUN_0085eb50 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CAD60_H
#define TLG_GAME_OBJECT016CAD60_H

#include "tlg_game_namelist.h"

/* derived names: the class whose vtable is at 0x16cad60
 * (config/vtables.derived.base.txt, stored by FUN_0085eb50 at 0x8675e2 into
 * its static 0x581d7b0, and by FUN_002370b0): a list of 16 named values
 * from +0x14, its count at +0x10, held in a NamedValueList013883d0. Its
 * slot 2 is FUN_013883d0's append; its destructor is defined in
 * leaf_01350b60.cpp. */
class Object016cad60 /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store
     * ({0, 4, 0, 0} from 0x1538a90 at 0x8675e9), then the other 15 names
     * cleared (0x8675f1 to 0x86767d) */
    Object016cad60() : unknown8(0), unknownC(4) {}

    /* the key function (leaf_01350b60.cpp) */
    virtual ~Object016cad60();

    /* slot 2: appends a name and its int (the body FUN_013883d0's; the
     * linker folded the classes' copies) */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled (0x867698) */
    unsigned size() const
    {
        return list.count;
    } /* derived name */

  private:
    int unknown8;                    /* +0x8 */
    int unknownC;                    /* +0xc */
    NamedValueList013883d0<16> list; /* +0x10 */
};

#endif

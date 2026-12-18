/* src/include/tlg_game_object016cc170.h: a table of 12 named values, the
 * class of two guarded statics of FUN_0085eb50 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CC170_H
#define TLG_GAME_OBJECT016CC170_H

#include "tlg_game_namelist.h"

/* derived names: the class whose vtable is at 0x16cc170
 * (config/vtables.derived.base.txt, stored by FUN_0085eb50 at 0x862e7f into
 * its static 0x581de20 and at 0x864b36 into 0x581e2e8): a list of 12 named
 * values from +0x14, its count at +0x10, held in a NamedValueList013883d0.
 * Its slot 2 is FUN_013883d0's append; its destructor is defined in
 * leaf_01371ad0.cpp. */
class Object016cc170 /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store
     * ({0, 4, 0, 0} from 0x1538a90 at 0x862e86), then the other 11 names
     * cleared (0x862e8e to 0x862ef2) */
    Object016cc170() : unknown8(0), unknownC(4) {}

    /* the key function (leaf_01371ad0.cpp) */
    virtual ~Object016cc170();

    /* slot 2: appends a name and its int (the body FUN_013883d0's; the
     * linker folded the classes' copies) */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled (0x862f0d) */
    unsigned size() const
    {
        return list.count;
    } /* derived name */

  private:
    int unknown8;                    /* +0x8 */
    int unknownC;                    /* +0xc */
    NamedValueList013883d0<12> list; /* +0x10 */
};

#endif

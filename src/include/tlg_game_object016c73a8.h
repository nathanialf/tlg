/* src/include/tlg_game_object016c73a8.h: a class holding a fixed list of 4
 * names with an int each, and the base of another game class (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C73A8_H
#define TLG_GAME_OBJECT016C73A8_H

#include "tlg_game_namelist.h"

/* derived names: the class whose vtable is at 0x016c73a8
 * (config/vtables.derived.base.txt): a list of 4 named values from +0x14,
 * its count at +0x10, as the class's own members (the short lists' form, as
 * Object016c74e0's); its slot 2 is FUN_013883d0's append. Its base-object
 * destructor is FUN_0134ae30; slots 0 and 1 hold the complete and deleting
 * destructors at 0xcf5c20 and 0xcf5c30, the same bytes as those of
 * Object00cf5c20 (vtable 0x16b9a90), which derives from it. The other
 * fields are not traced. */
class Object016c73a8 /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store
     * ({0, 4, 0, 0} from 0x1547950 at 0xdfeb74), then the other three names
     * cleared (0xdfeb7c to 0xdfeb90), in FUN_00dfe9a0's guarded static
     * 0x598c638; the ints as NamedValueTable's */
    Object016c73a8() : unknown8(0), unknownC(4), count(0) {}

    /* inline (D45): the base-object destructor FUN_0134ae30 releases the 4
     * names; the complete one is its own `jmp` (slot 0, 0xcf5c20, folded
     * with Object00cf5c20's), which the guarded statics register with
     * __cxa_atexit (0x2aa95d) */
    virtual ~Object016c73a8() {}

    /* slot 2: appends a name and its int (the body FUN_013883d0's; the
     * linker folded the classes' copies) */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled (0xdfebab) */
    unsigned size() const
    {
        return count;
    } /* derived name */

  private:
    int unknown8;                  /* +0x8 */
    int unknownC;                  /* +0xc */
    unsigned count;                /* +0x10 */
    NamedValue013883d0 entries[4]; /* +0x14 */
};

#endif

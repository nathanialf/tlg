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
    virtual ~Object016c73a8();

  private:
    u8 unknown8[8];
    unsigned count;                /* +0x10 */
    NamedValue013883d0 entries[4]; /* +0x14 */
};

#endif

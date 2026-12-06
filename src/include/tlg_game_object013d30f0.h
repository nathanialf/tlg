/* Game-region class whose vtable is at 0x16d3750 and its holders' shared
 * types (all names derived). */
#ifndef TLG_GAME_OBJECT013D30F0_H
#define TLG_GAME_OBJECT013D30F0_H

#include "tlg_game_array.h"

/* derived names: the class whose vtable is at 0x16d3750
 * (config/vtables.derived.base.txt): an array of ints at +0x18
 * (tlg_game_array.h: the count at +0x20, the capacity at +0x24, the owner's
 * index at +0x28), which its destructor releases. The destructor is the
 * class's key function (leaf_013d30f0.cpp emits the vtable). It is the member
 * at +0x260 of the classes whose vtables are at 0x16bef30 and 0x16c1d50
 * (their destructors FUN_013d2cb0 and FUN_01478390 hold its destructor in
 * line). The other members are not traced. */
class Object013d30f0 /* derived name */
{
  public:
    virtual ~Object013d30f0();
    virtual void reset(); /* derived name */

  private:
    u8 unknown8[0x10];
    Array05943280<u32> values; /* +0x18 */
};

#endif

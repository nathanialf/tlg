/* src/include/tlg_game_object013d2ee0.h: the class whose vtable is at
 * 0x16d3950 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013D2EE0_H
#define TLG_GAME_OBJECT013D2EE0_H

#include "tlg_types.h"
#include "tlg_game_array.h"

/* derived names: the class whose vtable is at 0x16d3950
 * (config/vtables.derived.base.txt): its complete destructor FUN_013d2ee0
 * stores the vtable and releases the array at +0x18 (its block,
 * tlg_game_block.h). The destructor is the class's key function
 * (leaf_013d2ee0.cpp, which emits the vtable); the deleting one is the
 * compiler's. Object016bf260 holds one at +0x6a8. The other members are not
 * traced. */
class Object013d2ee0 /* derived name */
{
  public:
    virtual ~Object013d2ee0();

    /* slot 2 (FUN_013d23a0): the values made 84 zeros, the block reallocated
     * to exactly 84 when the capacity differs */
    virtual void reset(); /* derived name */

  private:
    u8 unknown8[0x10];
    Array05943280<u32> values18; /* +0x18: owned by the object, released by the destructor */
};

#endif

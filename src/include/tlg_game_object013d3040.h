/* src/include/tlg_game_object013d3040.h: the class whose vtable is at 0x16d3840
 * (game region; docs/TARGETS.md). Every name here is derived. Its destructor and
 * reset() are in leaf_013d3040.cpp. */
#ifndef TLG_GAME_OBJECT013D3040_H
#define TLG_GAME_OBJECT013D3040_H

#include "tlg_game_array.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16d3840 (config/vtables.derived.base.txt): it stores the vtable and releases
 * the array at +0x18 (its block, tlg_game_block.h). The destructor is
 * the class's key function, so leaf_013d3040.cpp emits the vtable; the deleting one
 * is the compiler's. The other members are not traced. */
class Object013d3040 /* derived name */
{
  public:
    virtual ~Object013d3040();

    /* slot 2 (FUN_013cf3b0): the values made 112 zeros, the block reallocated
     * to exactly 112 when the capacity differs */
    virtual void reset(); /* derived name */

  private:
    u8 unknown8[0x10];
    Array05943280<u32> values18; /* +0x18: owned by the object, released by the destructor */
};

#endif

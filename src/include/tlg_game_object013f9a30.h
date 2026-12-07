/* src/include/tlg_game_object013f9a30.h: the class whose vtable is at
 * 0x16d5548 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013F9A30_H
#define TLG_GAME_OBJECT013F9A30_H

#include "tlg_types.h"
#include "tlg_game_array.h"

/* derived names: the class whose vtable is at 0x16d5548
 * (config/vtables.derived.base.txt). Its complete destructor (FUN_013f9a30,
 * leaf_013f9a30.cpp) stores the vtable and releases the array at +0x18 (its
 * block, tlg_game_block.h). The destructor is the class's key function, so
 * that file emits the vtable; the deleting one is the compiler's. 0x48
 * bytes: Object01052d30 holds one at +0x470, before its Name at +0x4b8
 * (FUN_01052d30). The other members are not traced. */
class Object013f9a30 /* derived name */
{
  public:
    virtual ~Object013f9a30();

    /* slot 2 (FUN_013f6fd0): the values made 472 zeros, the block reallocated
     * to exactly 472 when the capacity differs */
    virtual void reset(); /* derived name */

  private:
    u8 unknown8[0x10];
    Array05943280<u32> values18; /* +0x18: owned by the object, released by the destructor */
    u8 unknown30[0x18];
};

#endif

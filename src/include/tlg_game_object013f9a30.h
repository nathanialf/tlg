/* src/include/tlg_game_object013f9a30.h: the class whose vtable is at
 * 0x16d5548 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013F9A30_H
#define TLG_GAME_OBJECT013F9A30_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_blend013d43c0.h"

/* derived names: the class whose vtable is at 0x16d5548
 * (config/vtables.derived.base.txt). Its complete destructor (FUN_013f9a30,
 * leaf_013f9a30.cpp) stores the vtable and releases the array at +0x18 (its
 * block, tlg_game_block.h). The destructor is the class's key function, so
 * that file emits the vtable; the deleting one is the compiler's. 0x48
 * bytes: Object01052d30 holds one at +0x470, before its Name at +0x4b8
 * (FUN_01052d30). The other members are not traced. */
/* derived names: the values a step moves, each kept with the one it leaves from
 * (FUN_010532f0, 0x105434a to 0x1054839) */
struct Blends013f9a30 { /* derived name */
    u8 unknown0[0x60];
    Blend013d43c0<float> height; /* +0x60 */
    u8 unknown68[0x18];
    Blend013d43c0<float> sway; /* +0x80 */
    u8 unknown88[0x58];
    Blend013d43c0<Vector4Loop> offset; /* +0xe0 */
    u8 unknown100[0x20];
    Blend013d43c0<Vector4Loop> heights; /* +0x120: one a cut */
    u8 unknown140[0x20];
    Blend013d43c0<Vector4Loop> angles; /* +0x160: one a cut, in degrees */
};

/* derived names: the values they move toward */
struct Target013f9a30 { /* derived name */
    u8 unknown0[0x30];
    float height; /* +0x30 */
    u8 unknown34[0xc];
    float sway; /* +0x40 */
    u8 unknown44[0x2c];
    Vector4Loop offset; /* +0x70 */
    u8 unknown80[0x10];
    Vector4Loop heights; /* +0x90 */
    u8 unknowna0[0x10];
    Vector4Loop angles; /* +0xb0 */
};

class Object013f9a30 /* derived name */
{
  public:
    virtual ~Object013f9a30();

    /* slot 2 (FUN_013f6fd0): the values made 472 zeros, the block reallocated
     * to exactly 472 when the capacity differs */
    virtual void reset(); /* derived name */

    Blends013f9a30 &blends() const /* derived name */
    {
        return **blends8;
    }

    float time() const /* derived name */
    {
        return time30;
    }

    const Target013f9a30 *target() const /* derived name */
    {
        return target40;
    }

  private:
    Blends013f9a30 **blends8; /* +0x8 */
    u8 unknown10[0x8];
    Array05943280<u32> values18; /* +0x18: owned by the object, released by the destructor */
    float time30;                /* +0x30: 0 to 1 */
    u8 unknown34[0xc];
    const Target013f9a30 *target40; /* +0x40 */
};

#endif

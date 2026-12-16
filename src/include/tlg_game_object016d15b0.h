/* src/include/tlg_game_object016d15b0.h: the class whose vtable is at
 * 0x16d15b0, a base of game classes (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016D15B0_H
#define TLG_GAME_OBJECT016D15B0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_math.h"
#include "tlg_game_object00d30550.h"

/* derived names: the class of the vtable at 0x16d15b0
 * (config/vtables.derived.base.txt; made by FUN_00c688c0), derived from
 * Object016ba268 (its destructor 0xd30550, its row named for it, D15;
 * leaf_013a9fb0.cpp): arrays at +0x70 and +0x88. Its destructor is
 * the members' and is declared inline below: the base's deleting destructor
 * 0x13a9f00 and the destructors of the classes at 0x16bac50 and 0x16bad98
 * over it (leaf_00d81bf0.cpp, leaf_00d86290.cpp) inline it, and the
 * complete destructor 0x13a9e60 (the vtable's slot 0, emitted with the
 * vtable where a unit uses it) releases the block at +0x88, then the one
 * at +0x70, then runs the base's as a tail call. The other members are not
 * traced. */
class Object016d15b0 : public Object016ba268 /* derived name */
{
  public:
    /* inlined in the creator FUN_00c688c0 after the root's (0xcb6310):
     * RenderResource's part (its vptr, the list), the vptr, flags, the
     * empty bounds (localMin and localMax from one 32-byte constant,
     * 0xc689fc), the two arrays with their heaps and free locks, and the
     * sixteen bytes from +0xa0 */
    Object016d15b0(const Name &name)
        : Object016ba268(name), flags(0),
          localMin(1000000000.0f, 1000000000.0f, 1000000000.0f, 1.0f),
          localMax(-1000000000.0f, -1000000000.0f, -1000000000.0f, 1.0f), unknowna0()
    {
    }

    virtual ~Object016d15b0();

  private:
    /* the field names are the registration's ("InstanceBuffer2", 0x593a188,
     * FUN_00e10cd0 0xe21fbf: 0xb0 bytes, parent "RenderResource") */
    u32 flags; /* +0x40 */
    u8 unknown44[0xc];
    Float4 localMin; /* +0x50 */
    Float4 localMax; /* +0x60 */
    /* +0x70 and +0x88: arrays of plain values, their blocks given back by
     * the destructor (FUN_00ebf3f0); the elements are not traced */
    Array01343a80<u32> unknown70;
    Array01343a80<u32> unknown88;
    u32 unknowna0[4]; /* +0xa0: zero from the constructor; not traced */
};

static_assert(sizeof(Object016d15b0) == 0xb0, "Object016d15b0: the registered size");

inline Object016d15b0::~Object016d15b0() {}

#endif

/* src/include/tlg_game_object016d1fa8.h: the class whose vtable is at
 * 0x16d1fa8 (game region; docs/TARGETS.md). The names in quotes are the
 * registration's; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016D1FA8_H
#define TLG_GAME_OBJECT016D1FA8_H

#include "tlg_math.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_object00cf7fb0.h"

/* derived names: the class whose vtable is at 0x16d1fa8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00cf9e30),
 * the type registered "PhysicsShapeConvex" under "PhysicsShape" (0xe0 bytes,
 * FUN_00cfa050 0xcfa499) with the field record "vertexList" at +0xc8 (kind
 * 6, flags 0x10001: the record constant 0x15454c0 read at 0xcfa252; kind 6
 * the three-float vector, flags 0x10000 an array of them). The destructor
 * (leaf_013b3660.cpp) is the class's key function, so that file emits the
 * vtable. */
class Object016d1fa8 : public Object016b9ba0 /* derived name */
{
  public:
    /* defined in the class's unit (object016d1fa8.cpp): the creator
     * FUN_00cf9e30 calls it at the unit stage and the link inlines it there */
    Object016d1fa8(const Name &name);

    /* the array's block released (FUN_00ebf3f0 in line), then the base's
     * destructor (0xcf7fb0) */
    virtual ~Object016d1fa8();

  private:
    /* +0xc8: "vertexList": empty from the constructor (the 16 bytes from
     * +0xc8 zero, the heap index at +0xd8, the lock at +0xdc: 0xcf9fd4 to
     * 0xcfa009) */
    Array01343a80<Float3Data> vertexList;
};

#endif

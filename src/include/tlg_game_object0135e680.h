/* src/include/tlg_game_object0135e680.h: the class whose destructor is
 * 0x135e680 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT0135E680_H
#define TLG_GAME_OBJECT0135E680_H

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_node.h"
#include "tlg_game_physicsshape.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_state0134b090.h"

/* derived name: the class whose vtable is at 0x16cb318
 * (config/vtables.derived.base.txt, stored by FUN_00615670, FUN_007204d0
 * and FUN_0135e680): two slots, the destructors (the vtable at 0x16cb358
 * holds the same two). A member at +0x120 of Object016adec8
 * (leaf_007af0d0.cpp), destroyed there by a call of the destructor, and an
 * element of the array of three at +0x530 of PointingCamera
 * (leaf_006910d0.cpp, destroyed last first, the array's start kept for the
 * last call). 0x1f0 bytes: the array's stride. Its fields are traced only
 * where the destructor (leaf_0135f4d0.cpp) tears them down, the last
 * first: three counted references at +0x1e0, +0x1c8 and +0x1a8, an array
 * of 64-byte entries at +0xe0 (its destructor FUN_0135f4e0 out of line)
 * and the state at +0x10 (tlg_game_state0134b090.h; its part's counted
 * reference at +0x88), built by FUN_00615670's call of its constructor.
 * The rest is not traced. */
class Object016cb318 /* derived name */
{
  public:
    virtual ~Object016cb318();

    /* derived names: whether the object has a point now: with its entries
     * in use (+0x1c4) when one is picked (+0x1d8), else when its state's
     * part holds one (PointingCamera's FUN_00691620, 0x69178e: the answer
     * an int, `movzx ecx, cl` in each of the part's arms before the test) */
    int hasPoint() const /* derived name */
    {
        if (unknown1c4)
            return unknown1d8 >= 0;
        return state10.part().holdsPoint();
    }

    /* derived names: that point: from +0xb0 to +0xc0 as far as the picked
     * entry's value, else the part's own (0x6917ed) */
    Float4 point() const /* derived name */
    {
        if (unknown1c4)
            return lerpPoint(unknownb0, unknownc0, entriese0.at(unknown1d8).unknown20);
        return state10.part().point();
    }

    /* derived name: the sphere's radius (FUN_00725f00 pulls a segment's
     * ends in by it) */
    float radius() const /* derived name */
    {
        return held1e0.get()->radius;
    }

    /* derived names: the sphere's radius set when it differs by more than
     * 0.0001, the sphere then marked (bit 0 of its flags, 0x691729) */
    void setRadius(float radius) /* derived name */
    {
        PhysicsShapeSphere *sphere = held1e0.get();
        if (fabsf(sphere->radius - radius) > 0.0001f) {
            sphere->radius = radius;
            sphere->flags |= 1;
        }
    }

  private:
    u8 unknown8[0x8];
    State0134b090 state10; /* +0x10: its part's reference at +0x88 */
    u8 unknowna0[0x10];
    Float4A unknownb0; /* +0xb0 */
    Float4A unknownc0; /* +0xc0 */
    u8 unknownd0[0x10];
    Object0135f4e0 entriese0; /* +0xe0 */
    u8 unknownf8[0xb0];
    Ref00503fb0<Object016b9108> held1a8; /* +0x1a8 */
    u8 unknown1b0[0x14];
    int unknown1c4;                      /* +0x1c4: the entries are in use */
    Ref00503fb0<Object016b9108> held1c8; /* +0x1c8 */
    u8 unknown1d0[0x8];
    int unknown1d8; /* +0x1d8: the entry picked, none when negative */
    u8 unknown1dc[0x4];
    Ref00503fb0<PhysicsShapeSphere> held1e0; /* +0x1e0: the sphere */
    u8 unknown1e8[0x8];
};

static_assert(sizeof(Object016cb318) == 0x1f0, "Object016cb318");

/* derived name: the class whose vtable is at 0x16cb358, over
 * Object016cb318: its constructor FUN_00615670 builds the base (storing
 * 0x16cb318 first, `lea rcx, [rip+0x10b5c98]` at 0x615689) and stores
 * its own vtable after (0x6157d6); its vtable holds the base's two
 * destructors, so it has no members of its own that need one. The fifteen
 * objects from +0x31e0 of GameCamera are built by it, one call each. */
class Object016cb358 : public Object016cb318 /* derived name */
{
  public:
    Object016cb358(); /* FUN_00615670 */
};

/* derived name: the class whose vtable is at 0x16cb7b0
 * (config/vtables.derived.base.txt, stored by FUN_007204d0 and by its
 * destructor 0x1368710, whose row is named for the address, D15): the
 * destructor is Object016cb318's instruction for instruction but for the
 * vtable, so the members it tears down are the same at the same offsets.
 * The class of vtable 0x16cb718 is built on it (leaf_01369c70.cpp). What
 * the two classes share beyond these members is not traced. */
class Object016cb7b0 /* derived name */
{
  public:
    virtual ~Object016cb7b0();

  private:
    u8 unknown8[0x80];
    Ref00503fb0<Object016b9108> held88; /* +0x88 */
    u8 unknown90[0x50];
    Object0135f4e0 entriese0; /* +0xe0 */
    u8 unknownf8[0xb0];
    Ref00503fb0<Object016b9108> held1a8; /* +0x1a8 */
    u8 unknown1b0[0x18];
    Ref00503fb0<Object016b9108> held1c8; /* +0x1c8 */
    u8 unknown1d0[0x10];
    Ref00503fb0<Object016b9108> held1e0; /* +0x1e0 */
    u8 unknown1e8[0x8];
};

#endif

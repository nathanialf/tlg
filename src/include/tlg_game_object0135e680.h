/* src/include/tlg_game_object0135e680.h: the class whose destructor is
 * 0x135e680 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT0135E680_H
#define TLG_GAME_OBJECT0135E680_H

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_node.h"
#include "tlg_game_object01345900.h"
#include "tlg_game_physicsshape.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_state0134b090.h"
#include "tlg_game_part0134af20.h"

/* derived name: a path's entries, 64 bytes each, aligned 16, the reference at +0x38 (0x135f4e0: `shl rax,
 * 6; mov r15, [rcx+rax+0x38]`; the block made with alignment 16 in FUN_0135f390). An entry is what a part's
 * query fills in: FUN_007204d0 reads the normal, the fraction, the int, the 16 bytes and the object at one
 * set of offsets, whichever of the two it goes by (0x722271, 0x7222f7, 0x7226c5, 0x72271f) */
typedef Array05943280<Result0134af20> Object0135f4e0;

/* derived names: the part of Object016cb318 from +0xb0 (FUN_0135f390 is
 * called with its address: 0x6156ff, 0x723484, 0x723609, 0x7238b1,
 * 0x135ec83): two points the entries' values are taken between (+0x0 and
 * +0x10), the entries at +0x30 and a pointer at +0x48; the rest not traced */
struct Object0135f390 /* derived name */
{
    Float4A unknown0;  /* +0x0 */
    Float4A unknown10; /* +0x10 */
    u8 unknown20[0x10];
    /* +0x30: with its lock (+0x44, cleared at 0x6156de) */
    Array01343a80<Result0134af20> entries30;
    void *unknown48; /* +0x48 */
};

/* FUN_0135f390 (leaf_0135f390.cpp): the path's pointer cleared and its
 * entries emptied to no capacity */
void FUN_0135f390(Object0135f390 *object);

/* derived names: the state of a path's query, State0134b090's shape over
 * the path: an int, a pointer and the path at +0x10, reset by the
 * constructor (0x6156e9 to 0x6156ff). 0x60 bytes. */
struct PathState016cb318 { /* derived name */

    PathState016cb318()
    {
        unknown0 = 0;
        unknown8 = 0;
        FUN_0135f390(&path10);
    }

    int unknown0;          /* +0x0 */
    void *unknown8;        /* +0x8 */
    Object0135f390 path10; /* +0x10: its entries at +0x40 */
};

static_assert(sizeof(PathState016cb318) == 0x60, "PathState016cb318");

/* derived names: a choice made once: whether it was made, and the index of
 * the entry chosen, -1 for none */
struct Pick0135f640 { /* derived name */

    Pick0135f640() : state(0) {}

    /* 0x135f640 (leaf_0135f640.cpp): the entry with the smallest value in
     * [0, 1] whose object is set, is not `except`, has its int at +0x30 set
     * and none of `mask`'s bits; each entry's object referenced while it is
     * looked at */
    void choose(const Object0135f390 *path, const Object016b9108 *except,
                int mask); /* derived name */

    int state; /* +0x0 */
    int index; /* +0x4 */
};

/* derived name: the class whose vtable is at 0x16cb318
 * (config/vtables.derived.base.txt, stored by FUN_00615670, FUN_007204d0
 * and FUN_0135e680): two slots, the destructors (the vtable at 0x16cb358
 * holds the same two). A member at +0x120 of Object016adec8
 * (leaf_007af0d0.cpp), destroyed there by a call of the destructor, and an
 * element of the array of three at +0x530 of PointingCamera
 * (leaf_006910d0.cpp, destroyed last first, the array's start kept for the
 * last call). 0x1f0 bytes: the array's stride. Its fields are traced only
 * where the destructor (leaf_0135f4d0.cpp) tears them down, the last
 * first: counted references at +0x1e0 and +0x1c8, the query at +0x100 (its
 * reference at +0x1a8), an array
 * of 64-byte entries at +0xe0 (its destructor FUN_0135f4e0 out of line)
 * and the state at +0x10 (tlg_game_state0134b090.h; its part's counted
 * reference at +0x88), built by FUN_00615670's call of its constructor.
 * The rest is not traced. */
class Object016cb318 /* derived name */
{
  public:
    /* inlined in the constructor of the class over it (0x615670): the three
     * queries built, the references empty, the state's part reset again */
    Object016cb318()
    {
        state10.part10.reset();
    }

    virtual ~Object016cb318();

    /* derived names: whether the object has a point now: with its entries
     * in use (+0x1c4) when one is picked (+0x1d8), else when its state's
     * part holds one (PointingCamera's FUN_00691620, 0x69178e: the answer
     * an int, `movzx ecx, cl` in each of the part's arms before the test;
     * the part's answer stands first: its null arm has a `movzx` of its own at
     * every site, 0x6917de, 0x614efd in FUN_00614eb0) */
    int hasPoint() const /* derived name */
    {
        if (!unknown1c4)
            return state10.part().holdsPoint();
        return pick1d4.index >= 0;
    }

    /* derived names: that point: from +0xb0 to +0xc0 as far as the picked
     * entry's value, else the part's own (0x6917ed) */
    Float4 point() const /* derived name */
    {
        if (unknown1c4)
            return lerpPoint(statea0.path10.unknown0, statea0.path10.unknown10,
                             statea0.path10.entries30.at(pick1d4.index).fraction);
        return state10.part().point();
    }

    /* derived name: what it goes by: with its entries in use the picked one, else its part's result
     * (0x72224b to 0x72226a and six more in FUN_007204d0). In the class's own unit
     * (leaf_0135f4d0.cpp), INFERRED: three reads in a row each load the index and the entries' start
     * anew (0x722640, 0x722665, 0x722685), so the link put them in line, past its last pass that joins
     * equal loads; the executable keeps no copy */
    const Result0134af20 &result() const;
    Result0134af20 &result();

    /* derived name: that result's normal as four plain floats, by value: both of its readers load the
     * aligned member unaligned (0x7222f7, 0x72271f) where the one that writes it stores it aligned (0x7222cd) */
    Float4 normal() const
    {
        return result().unknown10.unaligned();
    }

    /* that point moved on along the way by the sphere's radius: where the
     * shape stands then (leaf_01368450.cpp; called four times by
     * FUN_007204d0: 0x722055, 0x72237a, 0x7226e5, 0x72294a) */
    Float4 FUN_01368450() const; /* derived name */

    /* derived name: what the drawer looks for, handed on as the first int of
     * a query of the world (0x72213f in FUN_007204d0) */
    int filter() const /* derived name */
    {
        return unknown1c0;
    }

    /* derived names: the entry picked, once, passing over the object it is
     * for and those of its mask (0x721c0f to 0x721c35 and 0x721c3f to
     * 0x721c69 in FUN_007204d0) */
    void pick() /* derived name */
    {
        if (!pick1d4.state)
            pick1d4.choose(&statea0.path10, held1c8.get(), mask1d0);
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
        held1e0.get()->setRadius(radius);
    }

  private:
    u8 unknown8[0x8];
    State0134b090 state10;               /* +0x10: its part's reference at +0x88 */
    PathState016cb318 statea0;           /* +0xa0: its path's entries at +0xe0 */
    Object01345900 query100;             /* +0x100: its member's reference at +0x1a8 */
    int unknown1c0;                      /* +0x1c0: not traced */
    int unknown1c4;                      /* +0x1c4: the entries are in use */
    Ref00503fb0<Object016b9108> held1c8; /* +0x1c8 */
    int mask1d0;          /* +0x1d0: the bits an entry's object may not have (0x721c20) */
    Pick0135f640 pick1d4; /* +0x1d4: not made yet from the constructor; none when negative */
    u8 unknown1dc[0x4];

  protected:
    Ref00503fb0<PhysicsShapeSphere> held1e0; /* +0x1e0: the sphere */

  private:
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
    Object016cb358(); /* 0x615670 (leaf_00615670.cpp) */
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

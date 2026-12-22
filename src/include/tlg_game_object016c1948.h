/* src/include/tlg_game_object016c1948.h: the class whose vtable is at
 * 0x016c1948 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1948_H
#define TLG_GAME_OBJECT016C1948_H

#include "tlg_game_frame.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object0143e060.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */

/* derived names: what a limb's record is driven by, as far as FUN_011af3f0
 * reads it: a scale, and a model that holds one weight for each record's index */
struct Weights011af3f0 { /* derived name */
    u8 unknown0[0x2d0];
    float weights[4]; /* +0x2d0: indexed by a record's int; the count not traced */
};

struct Model011af3f0 { /* derived name */
    u8 unknown0[0x308];
    Weights011af3f0 *weights; /* +0x308 */
};

struct Drive011af3f0 { /* derived name */
    u8 unknown0[0x8];
    Model011af3f0 *model; /* +0x8 */
    u8 unknown10[0x50];
    float scale; /* +0x60 */
};

/* derived names: a limb's record, 0x250 bytes, four of them (FUN_01198010:
 * 0x940 bytes at 0x119889b), not traced past what FUN_011af3f0 reads */
struct Limb011af3f0 { /* derived name */

    /* its movement by the drive's scale and its own weight, w kept: the scale
     * the first term (the weight, read after it, is the one in the register:
     * 0x11af43f and 0x11af44e, 0x11af4c6 and 0x11af4d5) */
    Float4A weighted() const /* derived name */
    {
        const float weight = drive->scale * drive->model->weights->weights[index];
        return Float4A(weight * movement.x, weight * movement.y, weight * movement.z, movement.w);
    }

    Drive011af3f0 *drive; /* +0x0 (0x1198b4d) */
    u8 unknown8[0x20];
    int index; /* +0x28 */
    u8 unknown2c[0x84];
    Float4A movement; /* +0xb0 */
    u8 unknownc0[0x190];
};

static_assert(sizeof(Limb011af3f0) == 0x250, "Limb011af3f0");

/* derived names: the class whose vtable is at 0x016c1948
 * (config/vtables.derived.base.txt, stored by FUN_011965f0), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_01197560 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_011915f0 takes the
 * first type of the pair at 0x5ad5580. Traced only where
 * FUN_011a79f0 and FUN_011af3f0 read it. */
class Object016c1948 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    Object016c1948(const Name &name); /* FUN_011965f0, not written */
    virtual ~Object016c1948();

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    u8 unknown1c0[0x118];

  public:
    Registry00f516f0 *registry; /* +0x2d8: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x2e0: the object whose slot 5 made it (FUN_011a7650) */
    /* +0x2e8: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

    /* called by its maker's slot 5 with the context (FUN_011a7650); not traced */
    void FUN_01198010(Context016b4560 *context); /* derived name */

    /* the four limbs solved from their frames, and those frames made the ones
     * they end in (func_011af640.cpp; called twice by FUN_0119aa00) */
    void FUN_011af3f0(); /* derived name */

  private:
    u8 unknown2f0[0xe10];
    Array01343a80<Limb011af3f0> limbs1100; /* +0x1100: four (FUN_01198010) */
    u8 unknown1118[0x128];
    Array01343a80<Frame016c1128> targets1240; /* +0x1240: one for each limb */
    u8 unknown1258[0x48];
    Array01343a80<Frame016c1128> frames12a0; /* +0x12a0: one for each limb */
    u8 unknown12b8[0x8];
    Frame016c1128 frame12c0; /* +0x12c0: what the first two limbs hang from */
    Frame016c1128 frame12e0; /* +0x12e0: what the last two hang from */
    u8 unknown1300[0x4a0];
    Track016d64d8 track17a0; /* +0x17a0 */
    Track016d64d8 track18f0; /* +0x18f0 */
    Track016d6468 track1a40; /* +0x1a40 */
    Track016d6468 track1bb0; /* +0x1bb0 */
    u8 unknown1d20[0x10];
};

/* the registered size ("condorA_postureControl_Instance") */
static_assert(sizeof(Object016c1948) == 0x1d30, "Object016c1948");

#endif

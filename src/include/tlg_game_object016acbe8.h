/* src/include/tlg_game_object016acbe8.h: the class whose vtable is at 0x16acbe8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016ACBE8_H
#define TLG_GAME_OBJECT016ACBE8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_clamp.h"
#include "tlg_game_constraint.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016ce0b0.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

/* derived names: the state at +0x230 of the class below, as its constructor
 * leaves it: a vector of VECTOR_W's lanes and five floats of zero, the
 * vector and the float at +0x18 set again in the class's own body. A value
 * eased from one to another over a time, by a cubic curve whose two inner
 * points are the vector's (x, y) and (z, w) (FUN_0076d6d0, 0x76d82d to
 * 0x76d8f0 and 0x76d993 to 0x76da49). FUN_00759ff0 holds two in each of its entries, at +0x30 and
 * +0x60 (0x75ae43 to 0x75af7a, 0x75b3c1 to 0x75b447) */
struct Follow016acbe8 { /* derived name */

    Follow016acbe8()
    {
        setLanes(unknown0, VECTOR_W);
        unknown10 = 0.0f;
        unknown14 = 0.0f;
        unknown18 = 0.0f;
        unknown1c = 0.0f;
        unknown20 = 0.0f;
    }

    /* derived name: a lane of the curve from 0 to 1 with the two inner points' given, at t */
    static float curve(float first, float second, float t) /* derived name */
    {
        const float t2 = t * t;
        /* the cube stands ahead of the inner points' products (0x76d878, 0x76d8b0, 0x76d9d5,
         * 0x76da11) */
        const float t3 = t2 * t;
        /* behind the square (0x76d9c6, 0x76d9ca) */
        const float left = 1.0f - t;
        return 3.0f * (left * t * first + t2 * second) * left + t3;
    }

    /* derived name: the value at the time reached */
    /* derived name: how much of the way is made at a share of the time (FUN_00759ff0 asks it of a share it has, 0x75adac) */
    float eased(float share) const /* derived name */
    {
        return curve(lane(unknown0, 1), lane(unknown0, 3),
                     curve(lane(unknown0, 0), lane(unknown0, 2), share));
    }

    /* derived name: the value at the time reached. Defined in a .cpp (leaf_0076cd70.cpp, the file is
     * inferred) and brought in line at the link: the end is read in the arm that asks for no value
     * too (0x76d81c, 0x76d8e0) and not again behind the new start (0x76da41), which a unit that
     * holds the body does not give */
    float value() const; /* derived name */

    Vec4 unknown0;   /* +0x0: the two inner points */
    float unknown10; /* +0x10: the time it takes */
    float unknown14; /* +0x14: the time so far */
    float
        unknown18; /* +0x18: how far the end may be from the one asked before it is started again */
    float unknown1c; /* +0x1c: the value it starts at */
    float unknown20; /* +0x20: the value it ends at */
};

/* derived names: the class whose vtable is at 0x16acbe8
 * (config/vtables.derived.base.txt, stored by FUN_00767b40 FUN_00768000), 0x280 bytes
 * (`mov edi, 0x280` before operator new in its creator FUN_007679e0),
 * derived from Object00774560 (its constructor 0x767b40 first calls 0x774370, that
 * class's constructor). Its constructor is not written, and its fields are
 * not traced. */
class Object016acbe8 : public Object00774560 /* derived name */
{
  public:
    Object016acbe8(const Name &name); /* 0x767b40, its row named after it (D15) */
    virtual ~Object016acbe8();
    virtual void slot9(const Start00774760 *start); /* FUN_0076c070 (func_0076e0c0.cpp) */
    virtual void slot14(Pose0077bac0 *pose);        /* FUN_0076c940 (func_0076e0c0.cpp) */
    virtual void slot15(Pose0077bac0 *pose);        /* FUN_0076cd70 */
    virtual void slot19(Pose0077bac0 *pose);        /* FUN_0076d6d0 (func_0076e0c0.cpp) */

  private:
    Name namefc;  /* +0xfc */
    Name name100; /* +0x100 */
    u8 unknown104[0x4];
    Ref00503fb0<Object016b85e0>
        held108; /* +0x108: a node (its matrix and its parent, 0x76db30, 0x76dbea) */
    Ref00503fb0<Object016b9108> held110; /* +0x110 */
    Ref00503fb0<Object016b9108> held118; /* +0x118 */
    int unknown120;                      /* +0x120: 0 from slot 9 */
    u8 unknown124[0xc];
    Float4A unknown130; /* +0x130: a point in the node's frame (0x76db37) */
    Float4A unknown140; /* +0x140: a direction in the same frame (0x76caca to 0x76cb1e) */
    int unknown150;     /* +0x150: -1 from the constructor */
    float posDeltaBiasValidRangeStart; /* +0x154: "posDeltaBiasValidRangeStart" */
    float posDeltaBiasValidRangeEnd;   /* +0x158: "posDeltaBiasValidRangeEnd" */
    u8 unknown15c[0x14];
    Vec4 unknown170; /* +0x170: VECTOR_W from the constructor */
    /* +0x180: the extra attributes of what is held: its +0x24, +0x8c, +0x90 and +0xc8 are read as
     * that class registers them (0x76d7e1, 0x76dfe5, 0x76dbdb, 0x76df51) */
    Ref00503fb0<Object016ce0b0> held180;
    int unknown188; /* +0x188 */
    u8 unknown18c[0x24];
    /* +0x1b0: the data of each constraint (slot 9 takes each one's
     * "ConstraintBallSocket"), +0x1c8: the constraints themselves */
    Array01343a80<Ref00503fb0<ConstraintData>> constraintData; /* derived name */
    RefArray0134f620<Constraint> constraints;                  /* derived name */
    unsigned ConstraintType; /* +0x1e0: "ConstraintType"; 0, 1 and 2 have constraints */
    int both1e4;             /* +0x1e4: two constraints, not one */
    int AutoSelectMethod;    /* +0x1e8: "AutoSelectMethod" */
    int unknown1ec;          /* +0x1ec */
    float unknown1f0;        /* +0x1f0 */
    float PivotSpace;        /* +0x1f4: "PivotSpace"; read as a float (0x76ac90) */
    u8 unknown1f8[0x8];
    Float4A unknown200; /* +0x200 */
    /* +0x210: a counted reference to an object that holds links
     * (tlg_game_links00c63970.h), emptied by slot 15 */
    AtomicRef0045c470<Object016bdb18> held210;
    void *unknown218; /* +0x218 */
    int unknown220;   /* +0x220 */
    u8 unknown224[0xc];
    Follow016acbe8 follow230;      /* +0x230 */
    float ImpulseRatio;            /* +0x260: "ImpulseRatio" */
    int unknown264;                /* +0x264 */
    Array01343a80<u32> unknown268; /* +0x268: element type not traced */
};

#endif

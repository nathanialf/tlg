/* src/include/tlg_game_axis01353470.h: a rotation's axes as the game's units
 * take them from FUN_01353470 and FUN_013533f0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_AXIS01353470_H
#define TLG_GAME_AXIS01353470_H

#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the x, y and z axes of a rotation (x, y, z, w), each written
 * to four floats at the first argument (rdi, never handed back in rax: not a
 * hidden return pointer, 0x13534ea; its w the unit vector's, stored as a
 * word), the rotation read from the second (rsi). The first two are defined
 * in func_004cd040.cpp, the third in func_00315310.cpp: its out is a slot
 * at a multiple of 16 at every one of its calls that hands it the stack
 * (0x1447544, 0x1447994), its rotation likewise. */
void FUN_01353470(Float4A *axis, const Float4A &rotation); /* derived name: the rotation's x axis */
void FUN_013533f0(Float4A *axis, const Float4A &rotation); /* derived name: the rotation's y axis */
void FUN_0134b910(Float4A *axis, const Float4A &rotation); /* derived name: the rotation's z axis */

/* derived name: an axis by value, copied lane by lane (Float4A's own copy
 * constructor) out of the getter's 16-aligned Float4A (its slot a multiple
 * of 16 at every site handing one to FUN_01353470 or FUN_013533f0, 604
 * sites; FUN_0128cf70's at [rbp-0x40], 8 bytes clear of the canary at
 * -0x28, 0x128cfb4), and returned in memory. Where the caller's object is
 * the one returned, the lanes go straight into it and its second qword is
 * read after the first two stores (34 sites: 0x1403ca9, 0xf8fa1a); where the
 * value is used after, the returned object is not kept and both qwords are
 * read first (210 sites, 0x13e8519). The getter's own Float4A is a local of
 * the inlined getter, its slot shared from statement to statement
 * (FUN_013e84b0's -0x40); a returned temporary passed on keeps a slot of
 * its own (FUN_00f8f970's -0xa0, -0xb0, -0xc0: clang 3.7.1 marks the
 * lifetime of a returned temporary only when the value is unused,
 * CGCall.cpp:3143) */
struct AxisValue01353470 : Float4A { /* derived name */

    AxisValue01353470(const Float4A &o) : Float4A(o) {}
};

static inline AxisValue01353470 axisX(const Float4A &rotation) /* derived name */
{
    Float4A axis;
    FUN_01353470(&axis, rotation);
    return axis;
}

static inline AxisValue01353470 axisY(const Float4A &rotation) /* derived name */
{
    Float4A axis;
    FUN_013533f0(&axis, rotation);
    return axis;
}

static inline AxisValue01353470 axisZ(const Float4A &rotation) /* derived name */
{
    Float4A axis;
    FUN_0134b910(&axis, rotation);
    return axis;
}

/* derived name: the four floats stored one by one */
static inline void setAxis(Float4 &out, AxisValue01353470 axis)
{
    out.x = axis.x;
    out.y = axis.y;
    out.z = axis.z;
    out.w = axis.w;
}

#endif

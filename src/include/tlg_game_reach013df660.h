/* src/include/tlg_game_reach013df660.h: what the solver of a limb of two
 * bones is told (game region; docs/TARGETS.md), as FUN_013df660 reads it and
 * its four callers fill it (0xfa5de8, 0xfb06c4, 0xfb46b7, 0xfbceee), and its
 * copy FUN_0147b470 (func_01249ca0.cpp). Every name here is derived. */
#ifndef TLG_GAME_REACH013DF660_H
#define TLG_GAME_REACH013DF660_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_debug_axis.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_frame.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include <functional>

/* derived names: the axis a limb bends about, its four floats held one level down: where the solver
 * is in line its call takes their address by an expression of its own, made behind the last joint
 * (0xf6a99c, 0x1010e9a, 0x106339f), not the constructor's kept over the joints. FUN_00f53f00 scales
 * its x, y and z: an axis, not a rotation. No registration names the class */
struct LimbAxis013df660 { /* derived name */

    explicit LimbAxis013df660(const Float4A &o) : direction(o) {}

    Float4A direction; /* +0x0 */
};

/* derived names: the point to reach, the frames of the limb's root and end
 * as they stand, the bones' lengths with the distance to be reached, the
 * axis the limb bends about, the skeleton (tested only, 0x13df892) and what
 * moves the solved middle point, called with this record and the point
 * (0x13df90d, 0x13df914). The constructor's stores in member order: 0xfa5afd
 * to 0xfa5b8f, 0xfbca23 to 0xfbca6f. */
struct Reach013df660 { /* derived name */

    /* each frame from the zero vector and VECTOR_W, both copied whole for each: the constant is read
     * twice (0xfa5aba and 0xfa5b45 in FUN_00fa5620, 0xfbc9f8 and 0xfbca00 in FUN_00fbc9b0, 0xfb441a
     * and 0xfb448a in FUN_00fb3fb0), and the zero is stored at the frame's own address, which the
     * frame's assignment uses again (FUN_00fbc9b0: 0xfbcb61 before 0xfbcb68, as root's 0xfbcb42
     * before 0xfbcb49). The axis from a plain copy of VECTOR_Z: both halves read before a
     * lane is stored (0xfa5adc and 0xfa5b35 before 0xfa5b5f; 0xfbca08 and 0xfbca1c before 0xfbca4b).
     * The lengths cleared whole, not lane by lane: the clear and the later copy of a file's lengths
     * go through one address, the member's own (0xf39217 and 0xf394d9 in FUN_00f385a0, which builds
     * the record in a loop; 0xf52c1b in FUN_00f52950). unknown60's clear is one store with it in
     * every copy (0xf52a0c, 0xfbca43, 0xfa5b56, 0xf6a64b): whole or by lanes, the bytes do not say */
    Reach013df660()
        : target(0.0f, 0.0f, 0.0f, 0.0f), root(Vector4().floats(), VECTOR_W.floats()),
          end(Vector4().floats(), VECTOR_W.floats()), lengths(), unknown60(),
          axis(Float4A(VECTOR_Z)), skeleton(0)
    {
    }

    Float4A target;                 /* +0x0 */
    Frame016c1128 root;             /* +0x10 */
    Frame016c1128 end;              /* +0x30 */
    Float4Data lengths;             /* +0x50: x and y the bones', z the distance reached */
    Float4Data unknown60;           /* +0x60 */
    LimbAxis013df660 axis;          /* +0x70 */
    const Object013cd320 *skeleton; /* +0x80 */
    /* +0x90: empty for the middle point as it is solved (0x13df8fe) */
    std::function<Float4A(const Reach013df660 &, const Float4A &)> move;
};

/* derived names: the turns of the limb's two bones */
struct Turns013df660 { /* derived name */
    Float4A root;      /* +0x0 */
    Float4A middle;    /* +0x10 */
};

/* derived name: a point less an origin handed over by value, the point's w kept: the origin is
 * copied before the point's lanes are read, the point's address before the origin's (both edges in
 * slot 2 of FUN_00fa5620's lambda: 0xfbdbd0 to 0xfbdc1a; the solver, 0x13df6e6 to 0x13df718) */
static inline Float4A less(const Float4A &point, Float4A origin) /* derived name */
{
    return Float4A(point.x - origin.x, point.y - origin.y, point.z - origin.z, point.w);
}

/* derived name: the unit direction from one point to another, the second's w kept; nothing where
 * they are one point (0x13df6e6 to 0x13df821, twice). Beside tlg_game_directionto.h's directionTo():
 * the start is handed over by value and read ahead of the end here */
static inline Float4A limbDirection(const Float4A &from, const Float4A &to) /* derived name */
{
    const Float4A way = less(to, from);
    const float square = way.x * way.x + way.y * way.y + way.z * way.z;
    const float scale = square - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(square) : 0.0f;
    return Float4A(scale * way.x, scale * way.y, scale * way.z, way.w);
}

const Float4Data &FUN_013d0100(Float4A &result, const void *object,
                               const Float4 &value);                     /* derived name */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */
int FUN_00f53f00(float a, float b, float c, const Float4 &axis, Float4A &first, Float4A &second);

/* derived names: the solver of a limb of two bones: the turns of its root and its middle that take
 * its end to the target; 0 when it cannot be reached (0x13df6d0), else 1. The base holds one text
 * in seven copies, each over its own file's constants: FUN_013df660, FUN_013ce8a0, FUN_01475a20 and
 * FUN_0147b470 (the same 263 instructions and registers), and in line where its file calls it once
 * (FUN_00f6a330, 0xf6aa80 to 0xf6b00a; FUN_01010750; FUN_01062fb0). The four stand in the tail of
 * the text with the inline and template members, not in their files' own ranges as local functions
 * do: an instance a file, named for the file's fade. What the parameter carries is not in the
 * bytes: neither FUN_013df660 nor a copy in line (0xf6aa80 to 0xf6b00a, 0x101100d to 0x10114a1,
 * 0x1063505 to 0x1063999) reads through a fade, calls one or holds a size or an offset of one; they
 * read the record and the file's constants alone. Not excluded: a member function of a class
 * template, or an argument of the fade's type that the retail build does not use */
template <class Fade>
int solveLimb(Turns013df660 *turns, const Reach013df660 *reach) /* derived name */
{
    Float4A first;
    first = VECTOR_W.floats();
    Float4A second;
    second = VECTOR_W.floats();
    if (!FUN_00f53f00(reach->lengths.x, reach->lengths.y, reach->lengths.z,
                      reach->axis.direction.unaligned(), first, second))
        return 0;
    Float4A middle(0.0f, 0.0f, 0.0f, 0.0f);
    /* where the middle is to lie: the root's place moved along its z axis, turned as the limb's
     * end is toward the target, then as the record's function says. A step of its own: its
     * vectors' slots are the rotation's and the second product's after it (-0xc0 and -0xd0:
     * 0x13df7fc and 0x13df9c6, 0x13df7f1 and 0x13dfae7; -0x180 and -0x190 in FUN_00f6a330,
     * 0xf6ac80 and 0xf6ae6e, 0xf6ac6a and 0xf6afa6), below `middle`, which it sets. Not a
     * function of its own: its vectors would stand above `first`, where normalizeRotation()'s one
     * does (-0x80 above -0x90, 0x13dfa65). Not a loop: the address of the root's rotation is made
     * behind both directions (0xf6acc0), a loop makes it between them. No test guards it in any
     * copy (0x13df6e6 to 0x13df934 and 0xf6ab2d to 0xf6add7 hold the record's skeleton and
     * function alone; FUN_01062fb0 goes from the test of FUN_00f53f00's answer, 0x106350e, to the
     * first direction, 0x1063514). A condition the retail build folds would give the same code and
     * cannot be told apart */
    {
        const Float4A toEnd = limbDirection(reach->root.unknown0, reach->end.unknown0);
        const Float4 toTarget(limbDirection(reach->root.unknown0, reach->target));
        Float4A turn;
        turn = VECTOR_W.floats();
        FUN_013d0100(turn, &toEnd, toTarget);
        Float4A across = axisZ(reach->root.unknown10.xyzw);
        Float4A turned;
        FUN_01343bb0(&turned, across, turn);
        across = turned;
        if (reach->skeleton)
            debugDrawAxis(reach->skeleton, reach->root.unknown0, axisZ(reach->root.unknown10.xyzw));
        middle.set(reach->root.unknown0.x + across.x, reach->root.unknown0.y + across.y,
                   reach->root.unknown0.z + across.z, reach->root.unknown0.w);
        if (reach->move)
            middle = reach->move(*reach, middle);
    }
    const Float4A unit(VECTOR_W);
    Float4A rotation(unit.x, unit.y, unit.z, unit.w);
    Matrix010c25d0 matrix;
    matrix.rows[0] = VECTOR_X.v;
    matrix.rows[1] = VECTOR_Y.v;
    matrix.rows[2] = VECTOR_Z.v;
    matrix.rows[3] = VECTOR_W.v;
    if (FUN_00f52470(&matrix, &middle, reach->root.unknown0.x, reach->root.unknown0.y,
                     reach->root.unknown0.z, reach->target.x, reach->target.y, reach->target.z,
                     2)) {
        FUN_013cee80(&rotation.x, &matrix);
        normalizeRotation(rotation);
    }
    /* the root's lanes are read before the second product's call and stored after it (0x13dfadf to
     * 0x13dfb1c; 0xf6af98 to 0xf6affc in FUN_00f6a330), the call's operand the product itself */
    const Float4A upper = product(rotation, first);
    const Float4A root = upper;
    const Float4A lower = product(upper, second);
    turns->root = root;
    turns->middle = lower;
    return 1;
}

#endif

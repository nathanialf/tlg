/* src/include/tlg_game_reach013df660.h: what the solver of a limb of two
 * bones is told (game region; docs/TARGETS.md), as FUN_013df660 reads it and
 * its four callers fill it (0xfa5de8, 0xfb06c4, 0xfb46b7, 0xfbceee), and its
 * copy FUN_0147b470 (func_01249ca0.cpp). Every name here is derived. */
#ifndef TLG_GAME_REACH013DF660_H
#define TLG_GAME_REACH013DF660_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_frame.h"
#include "tlg_game_vector.h"
#include <functional>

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
     * lane is stored (0xfa5adc and 0xfa5b35 before 0xfa5b5f; 0xfbca08 and 0xfbca1c before 0xfbca4b) */
    Reach013df660()
        : target(0.0f, 0.0f, 0.0f, 0.0f), root(Vector4().floats(), VECTOR_W.floats()),
          end(Vector4().floats(), VECTOR_W.floats()), lengths(0.0f, 0.0f, 0.0f, 0.0f),
          unknown60(0.0f, 0.0f, 0.0f, 0.0f), axis(Float4A(VECTOR_Z)), skeleton(0)
    {
    }

    Float4A target;     /* +0x0 */
    Frame016c1128 root; /* +0x10 */
    Frame016c1128 end;  /* +0x30 */
    Float4A lengths;    /* +0x50: x and y the bones', z the distance reached */
    Float4A unknown60;  /* +0x60 */
    /* +0x70: four floats held one level down, as a frame's rotation holds its own: where the solver
     * is in line its call takes their address by an expression of its own, made behind the last
     * joint (0xf6a99c, 0x1010e9a, 0x106339f), not the constructor's kept over the joints. An axis,
     * not a rotation (FUN_00f53f00 scales its x, y and z); the class is the one of that shape here */
    Quaternion axis;
    const Object013cd320 *skeleton; /* +0x80 */
    /* +0x90: empty for the middle point as it is solved (0x13df8fe) */
    std::function<Float4A(const Reach013df660 &, const Float4A &)> move;
};

/* derived names: the turns of the limb's two bones that take its end to the
 * target; 0 when it cannot be reached (0x13df6d0), else 1 */
struct Turns013df660 { /* derived name */
    Float4A root;      /* +0x0 */
    Float4A middle;    /* +0x10 */
};

int FUN_013df660(Turns013df660 *turns, const Reach013df660 *reach); /* derived name */

#endif

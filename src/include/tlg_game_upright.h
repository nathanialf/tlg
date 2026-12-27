/* src/include/tlg_game_upright.h: a rotation turned upright (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_UPRIGHT_H
#define TLG_GAME_UPRIGHT_H

#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived name: a rotation turned upright: the turn from VECTOR_Y to VECTOR_Y
 * seen from the rotation put behind it. Its five objects are the frame's first
 * in this order (the turned axis, the axis, the opposite, the copy of the
 * turn, the turn: -0x40 to -0x80) and their slots are used again after it.
 * Object00774560::trackMember() makes the same turn for its angle. Two
 * sites: 0x762e20's unit and FUN_007786b0 (0x778709 to 0x7787ef, the same five slots) */
static inline Float4A uprighted(const Float4A &rotation)
{
    const Float4A turned =
        turnedPoint(Float4A(VECTOR_Y), Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w));
    const Float4A upright(Object0020d4b0(VECTOR_Y.floats(), turned).rotation.xyzw);
    return product(rotation, upright);
}

#endif

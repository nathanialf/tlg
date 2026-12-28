/* src/include/tlg_game_aimaxes.h: the two axes a plane's aim takes from a
 * rotation (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_AIMAXES_H
#define TLG_GAME_AIMAXES_H

#include "tlg_game_axis01353470.h"
#include "tlg_game_axisangle.h"
#include "tlg_game_direction.h"
#include "tlg_game_rotation.h"

/* derived name: a direction turned in place by a rotation the caller makes for
 * it: each such rotation lies in a slot of its own to the end of the function
 * (0x10d3a0b, 0x10d3ab9: rbp-0x60 and -0x70, neither the axis's nor the unit
 * vector's), so it is a value of the caller's expression, no local */
static inline void turnBy(Float4A &direction, const Object00206a90 &turn)
{
    FUN_0134b990(&turn.rotation, &direction);
}

/* derived name: the rotation's x axis laid in the plane of `normal` (its part
 * along the normal taken out, 0x10d3900 to 0x10d3965) and made of unit length,
 * `forward` as it was where nothing is left of it (0x10d3a22), then turned
 * `angle` degrees about the normal; `side` is that a quarter turn back. The
 * same instructions stand in FUN_010d3880 (func_010d4060.cpp) and FUN_012df6f0
 * (func_012dfed0.cpp), each with its own unit's vector constants */
static inline void aimAxes(float angle, const Float4A &normal, const Float4A &rotation,
                           Float4A &forward, Float4A &side)
{
    const Float4A axis = axisX(rotation);
    const float along = normal.x * axis.x + normal.y * axis.y + normal.z * axis.z;
    const Float4A flat =
        axis - (normal * along) *
                   (1.0f / (normal.x * normal.x + normal.y * normal.y + normal.z * normal.z));
    forward = normalizedOr(flat, forward);
    turnBy(forward, Object00206a90(normal.x, normal.y, normal.z, angle));
    side = forward;
    turnBy(side, Object00206a90(normal.x, normal.y, normal.z, -90.0f));
}

#endif

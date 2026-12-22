/* src/include/tlg_game_directionto.h: the unit direction between two points
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_DIRECTIONTO_H
#define TLG_GAME_DIRECTIONTO_H

#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: the unit direction from one point of a path to the next
 * (none for two points closer than 1e-5: its square the product 1e-5f * 1e-5f
 * folded in float, 0xaedbe6fe negated at 0x14d3874, one unit below 1e-10f's
 * 0x2edbe6ff), the next point's w: along a path (FUN_002d6fc0,
 * leaf_002d6fc0.cpp) and of a line's segment (FUN_0029e080,
 * leaf_0029dd30.cpp: 0xaedbe6fe at 0x14d35f4, the w moved as an int) */
inline Float4A directionTo(const Float4A &from, const Float4A &to)
{
    const Float4A step(to.x - from.x, to.y - from.y, to.z - from.z, to.w);
    const float lengthSquared = step.x * step.x + step.y * step.y + step.z * step.z;
    const float scale = lengthSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    return Float4A(step.x * scale, step.y * scale, step.z * scale, step.w);
}

#endif

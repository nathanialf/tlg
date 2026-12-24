/* src/include/tlg_game_unitdirection.h: a direction made of unit length by one
 * scale (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_UNITDIRECTION_H
#define TLG_GAME_UNITDIRECTION_H

#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: a vector times what makes its first three lanes of unit
 * length, zero for one within 1e-5 of no length, its own w: twice in the
 * script function "Ai2CalcAngle" (0x2a4b95 to 0x2a4bf1, 0x2a4bf5 to 0x2a4c46)
 * and twice in "CondorCmnPathPathWalkApproachFinish" (0x350a58 to 0x350ab1,
 * 0x350ab1 to 0x350afd). As directionTo() ends (tlg_game_directionto.h) */
inline Float4A unitDirection(const Float4A &v) /* derived name */
{
    const float lengthSquared = v.x * v.x + v.y * v.y + v.z * v.z;
    const float scale = lengthSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    return Float4A(v.x * scale, v.y * scale, v.z * scale, v.w);
}

#endif

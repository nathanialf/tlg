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

/* derived name: a direction made of unit length where it stands, zero for one
 * within 1e-5 of no length. Written on a copy: the three lanes are read
 * together ahead of their squares and the first of two directions is made unit
 * before the second is read, at three sites: FUN_0083ede0 (0x83f49b to
 * 0x83f502, 0x83f506 to 0x83f55c), FUN_00978050 (0x9780a5 to 0x978101,
 * 0x97810c to 0x978166) and FUN_00f7d610 (0xf81573 to 0xf815db, 0xf815df to
 * 0xf8164a); the users of unitDirection() read z behind the first two squares */
inline void makeUnit(Float4A &v) /* derived name */
{
    const float lengthSquared = v.x * v.x + v.y * v.y + v.z * v.z;
    const float scale = lengthSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    v.x *= scale;
    v.y *= scale;
    v.z *= scale;
}

/* derived name: the dot product of the first three lanes, at the same three
 * sites of two directions made unit: the sum is x, z, y with the first's scale
 * the left factor (0x83f56f to 0x83f577, 0x978178 to 0x97818c, 0xf8164e to
 * 0xf81670) */
inline float dot(const Float4A &a, const Float4A &b) /* derived name */
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

#endif

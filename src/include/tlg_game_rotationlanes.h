/* src/include/tlg_game_rotationlanes.h: the product of two rotations by value, lane by lane, for the
 * functions that have it in line (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ROTATIONLANES_H
#define TLG_GAME_ROTATIONLANES_H

#include "tlg_math.h"

/* derived name: the product of two rotations, the terms in the order of
 * FUN_013cf1d0's lanes. The second is a copy, as the rotation of rotated()
 * (func_00a104a0.cpp) is: its lanes are read ahead of the first's, so in
 * every sum y's term is added behind z's (0xa0e387; 0xa0e34c, 0xa0e36b,
 * 0xa0e383). FUN_0097a310 has the same product in line twice (0x97a3ca to
 * 0x97a465, 0x97a46a to 0x97a52b) */
inline Float4A rotationProduct(const Float4A &a, const Float4A &rotation)
{
    const Float4A b(rotation);
    return Float4A(a.x * b.w + a.w * b.x - a.z * b.y + a.y * b.z,
                   a.y * b.w + a.z * b.x + a.w * b.y - a.x * b.z,
                   a.z * b.w - a.y * b.x + a.x * b.y + a.w * b.z,
                   a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z);
}

#endif

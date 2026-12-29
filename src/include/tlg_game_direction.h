/* src/include/tlg_game_direction.h: the direction from one point to another
 * made of unit length by the vector divide, and the length between them
 * (game region; docs/TARGETS.md). Every name here is derived.
 * tlg_game_directionto.h holds the other form: the lanes scaled by one over
 * the length, the next point's w kept. */
#ifndef TLG_GAME_DIRECTION_H
#define TLG_GAME_DIRECTION_H

#include "tlg_game_float4a_sums.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_game_vector.h"

/* derived names: two vectors' difference, their sum and a vector scaled, the
 * operands read in place, lane by lane (0x51dfa8 to 0x51dfc7: z loaded behind
 * x's subtraction); w is the left operand's (its int copy at 0x51dfb2). The sum takes its right
 * operand by value, as tlg_game_curve00517a50.h's does: it is read before the left one, which
 * leaves the left one first in the addition (0x43f9ee, 0x43fa1e: +0x2a0 loaded, +0x2b0 added) */
static inline Float4A operator-(const Float4A &a, const Float4A &b)
{
    return Float4A(a.x - b.x, a.y - b.y, a.z - b.z, a.w);
}

/* derived name: v's first three lanes set from the vector chosen, `second`
 * where the answer is true: the address is chosen once and read lane by lane
 * (0x51e057 to 0x51e05e: x and y as one quadword, `or` 8, z; the same three
 * instructions behind a divide in 38 functions of the game), all three before
 * the first is stored (0x79a84f in front of 0x79a851) */
static inline void setXYZ(Float4 &v, const Vec4 &first, const Vec4 &second, bool isSecond)
{
    const Vec4 &chosen = isSecond ? second : first;
    const float x = lane(chosen, 0), y = lane(chosen, 1), z = lane(chosen, 2);
    v.x = x;
    v.y = y;
    v.z = z;
}

/* derived name: a direction made of unit length in place, its w kept; zero
 * where it is shorter than 0.00001. A function of its own: the two vectors it
 * chooses between are an inlined callee's locals (0x79a83a, 0x79a843: they
 * alone ask for the caller's stack guard, 0x79a6a1). Two sites: FUN_0079a690 and
 * FUN_007786b0 (0x778a2f to 0x778b00) */
static inline void makeUnitOrZero(Float4A &direction)
{
    const float length = lengthOf(direction);
    const bool tiny = length < 0.00001f;
    const Vec4 lengths = _mm_set1_ps(length);
    const Vec4 divisor = tiny ? _mm_set1_ps(1.0f) : lengths;
    setXYZ(direction.unaligned(),
           _mm_div_ps(_mm_setr_ps(direction.x, direction.y, direction.z, direction.w), divisor),
           Vector4().v, tiny);
}

/* derived names: the unit direction from one point to another (zero where
 * they are closer than 0.00001, its w the difference's) and the length
 * between them, given back for the caller to keep: FUN_0051de70 (0x51dfa8,
 * 0x51e0c7) stores it behind the direction's reads, FUN_0051e500 (0x51e588)
 * compares with it */
static inline Float4 directionBetween(const Float4A &from, const Float4A &to, float &distance)
{
    const Float4A difference = to - from;
    Float4 direction(difference);
    const float length = lengthOf(difference);
    const bool tiny = length < 0.00001f;
    const Vec4 lengths = _mm_set1_ps(length);
    const Vec4 divisor = tiny ? _mm_set1_ps(1.0f) : lengths;
    setXYZ(direction,
           _mm_div_ps(_mm_setr_ps(difference.x, difference.y, difference.z, difference.w), divisor),
           Vector4().v, tiny);
    distance = length;
    return direction;
}

/* derived name: normalized() (tlg_game_vector.h) with another vector where the
 * length is under the epsilon, w the vector's own. The same body stands in line
 * at 0x416994 (FUN_00416810) and 0x420257 (FUN_004200e0), both with their
 * file's VECTOR_Z handed in, at 0x653b41 and 0x691ac7 with a vector of another
 * file, and at 0x3aa971 with zero: the length is compared with the four limits
 * once, as there: those of lanes 1, 2 and 0 stand in registers together
 * (0x416945 to 0x416955), each tested for the divisor and again for the
 * choice. func_0113d440.cpp holds a copy of its own */
static inline Float4A normalizedOr(const Float4A &v, const Float4A &otherwise)
{
    const float length = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    bool shorter[4]; /* derived name */
    for (int i = 0; i < 4; ++i)
        shorter[i] = length < lane(VECTOR_EPSILON.v, i);
    const Float4A divisor =
        select(Float4A(length, length, length, length), VECTOR_ONE.floats(), shorter);
    const Float4A unit =
        select(Float4A(v[0] / divisor.x, v[1] / divisor.y, v[2] / divisor.z, v[3] / divisor.w),
               otherwise, shorter);
    return Float4A(unit.x, unit.y, unit.z, v[3]);
}

/* the direction from one point to another, laid flat and made of unit length in
 * place, as the script's Ai2GetNormalizeXZ does it (FUN_002a4ed0): w is stored
 * by the difference, ahead of the length (0x43e465, 0x43e5c3 in FUN_0043c7b0;
 * 0x3c8dec in FUN_003c8210), read for its division behind it (0x43e500,
 * 0x43e65d; 0x3c8ec3) and not written again */
static inline Float4A directionXZ(const Float4A &from, const Float4A &to) /* derived name */
{
    Float4A direction = to - from;
    direction.y = 0.0f;
    const Float4A unit = normalized(direction);
    direction.x = unit.x;
    direction.y = unit.y;
    direction.z = unit.z;
    return direction;
}

#endif

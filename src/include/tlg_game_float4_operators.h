/* src/include/tlg_game_float4_operators.h: the vector operators the bird's head moves its settings with
 * (leaf_0112bcd0.cpp, func_009f43e0.cpp). */
#ifndef TLG_GAME_FLOAT4_OPERATORS_H
#define TLG_GAME_FLOAT4_OPERATORS_H

#include "tlg_math.h"

/* derived names: two vectors' difference, their sum and a vector scaled, w the left operand's, both operands read in
 * place. In FUN_0112bcd0 the left operand of the difference is read first (0x112bfed ahead of 0x112bff2, 0x112c21f
 * ahead of the vector's own) and the product stands on the left of each sum (0x112c054 to 0x112c0cf), where
 * tlg_game_curve00517a50.h's, which take the right operand by value, leave the start on the left. */
static inline Float4 operator-(const Float4 &a, const Float4 &b)
{
    return Float4(a.x - b.x, a.y - b.y, a.z - b.z, a.w);
}

static inline Float4 operator+(const Float4 &a, const Float4 &b)
{
    return Float4(a.x + b.x, a.y + b.y, a.z + b.z, a.w);
}

static inline Float4 operator*(const Float4 &a, float scale)
{
    return Float4(a.x * scale, a.y * scale, a.z * scale, a.w);
}

/* derived name: a vector's x, y and z raised by another's, the three sums made before any is stored and w neither read
 * nor written: 0x112c21f, 0x112c29a, 0x112c315 and 0x112c390, and FUN_01408b10 at 0x1408f45 to 0x1408f70. */
static inline Float4 &operator+=(Float4 &sum, const Float4 &by)
{
    const float x = sum.x + by.x;
    const float y = sum.y + by.y;
    const float z = sum.z + by.z;
    sum.x = x;
    sum.y = y;
    sum.z = z;
    return sum;
}

#endif

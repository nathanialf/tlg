/* src/include/tlg_game_float4_operators.h: the vector operators of the plane cuts (func_00f4dbe0.cpp, leaf_01210b70.cpp)
 * and of the bird's head's settings (func_009f43e0.cpp, func_0113d440.cpp). */
#ifndef TLG_GAME_FLOAT4_OPERATORS_H
#define TLG_GAME_FLOAT4_OPERATORS_H

#include "tlg_math.h"

/* derived names: two vectors' difference, their sum and a vector scaled, the operands taken by value; w is the left
 * operand's (0xf52e30, 0x1214aa0). FUN_00f52d40 and FUN_012149b0 show it: the end's lanes are read together before the
 * differences (0xf52d4e, 0x12149be). In Object016cdd18::Param::lerp() the start is then read ahead of the other settings,
 * which gives the order of the six sums in FUN_0112ac60 (0x112b9de to 0x112ba57), the product on the left of each.
 * Not explained: FUN_0112bcd0, a draft, reads the other settings' lane first (0x112bfed ahead of 0x112bff2). */
static inline Float4 operator-(Float4 a, Float4 b)
{
    return Float4(a.x - b.x, a.y - b.y, a.z - b.z, a.w);
}

static inline Float4 operator+(Float4 a, Float4 b)
{
    return Float4(a.x + b.x, a.y + b.y, a.z + b.z, a.w);
}

static inline Float4 operator*(Float4 a, float scale)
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

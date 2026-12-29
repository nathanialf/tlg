/* src/include/tlg_game_normalizeorzero.h: a vector made of unit length in
 * place, or zero (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_NORMALIZEORZERO_H
#define TLG_GAME_NORMALIZEORZERO_H

#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: one of two vectors by one answer, the address chosen (0x753fea,
 * 0x754000): tlg_game_vector.h's select() with a single answer */
static inline Float4A select(const Float4Data &a, const Float4Data &b, bool second)
{
    const Float4Data &chosen = second ? b : a;
    return Float4A(chosen.x, chosen.y, chosen.z, chosen.w);
}

/* derived name: the same over two vectors of one class, that class handed back */
template <class V> static inline V select(const V &a, const V &b, bool second)
{
    const V &chosen = second ? b : a;
    return V(chosen.x, chosen.y, chosen.z, chosen.w);
}

/* derived name: a vector made of unit length in place, zero where it is shorter
 * than 0.00001, its w kept, and the length it had. It squares all three lanes:
 * the sites lay the vector flat first, as directionXZ() of tlg_game_direction.h
 * does ahead of normalized() (FUN_00753b90 at 0x753fa1; FUN_007525d0 twice, 0x7527e3
 * and 0x75287d). The lengths, the quotient and the zero are
 * temporaries of the two choices, as normalized()'s are (rbp-0x40, rbp-0x50 and
 * rbp-0x60, the zero made last: 0x753fe5, 0x754004, 0x75401e). The one chosen is
 * read whole ahead of the first store (0x754023 to 0x75402f) */
template <class V> static inline float normalizeOrZero(V &v)
{
    const float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    const bool tiny = length < 0.00001f;
    const Float4A divisor = select(Float4A(length, length, length, length), FLOAT4_ONE, tiny);
    const V unit = select(V(v.x / divisor.x, v.y / divisor.y, v.z / divisor.z, v.w / divisor.w),
                          V(0.0f, 0.0f, 0.0f, 0.0f), tiny);
    v.x = unit.x;
    v.y = unit.y;
    v.z = unit.z;
    return length;
}

#endif

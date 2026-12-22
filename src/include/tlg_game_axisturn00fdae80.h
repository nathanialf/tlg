/* src/include/tlg_game_axisturn00fdae80.h: a turn about one axis as a
 * quaternion, from the sine and the cosine of its angle (FUN_00fdae80 and
 * FUN_00fbd3b0, the same instructions in both; game region,
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_AXISTURN00FDAE80_H
#define TLG_GAME_AXISTURN00FDAE80_H

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: a value clamped to [low, high] */
static inline float clamp00fdae80(float value, float low, float high)
{
    return value < low ? low : (value < high ? value : high);
}

/* derived name: the size of a value with the sign of another, by their
 * bits */
static inline float copySign00fdae80(float value, float sign)
{
    union {
        float f;
        u32 bits;
    } result, from;

    result.f = value;
    from.f = sign;
    result.bits = (result.bits & 0x7fffffff) | (from.bits & 0x80000000);
    return result.f;
}

/* derived name: the square root of a value held at zero or more */
static inline float rootOfPositive(float value) /* derived name */
{
    return sqrtf(value < 0.0f ? 0.0f : value);
}

/* derived name: w the square root of (1 + cos) / 2, the axis's lane (0 x,
 * 1 y, 2 z) that of (1 - cos) / 2 with the sine's sign (the half angle's),
 * the other lanes zero; the cosine clamped to [-1, 1]. Each root is taken
 * whole before the next sum (the zero they are held at is made while the
 * half is still live: 0xfdaec0 before 0xfdaec8) and w is stored first. */
static inline void setAxisTurn(Float4A &rotation, int axis, float sine,
                               float cosine) /* derived name */
{
    const float half = clamp00fdae80(cosine, -1.0f, 1.0f) * 0.5f;
    const float cosHalf = rootOfPositive(0.5f + half);
    const float sinHalf = rootOfPositive(0.5f - half);
    rotation.w = cosHalf;
    rotation.z = 0.0f;
    rotation.y = 0.0f;
    rotation.x = 0.0f;
    (&rotation.x)[axis] = copySign00fdae80(sinHalf, sine);
}

#endif

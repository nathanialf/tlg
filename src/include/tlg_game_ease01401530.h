/* src/include/tlg_game_ease01401530.h: a distance's excess eased toward a
 * softness (game region; docs/TARGETS.md): written in FUN_01401530
 * (leaf_01401530.cpp) and FUN_010f1150 (func_010ef520.cpp). Every name here
 * is derived. */
#ifndef TLG_GAME_EASE01401530_H
#define TLG_GAME_EASE01401530_H

#include "tlg_libc.h"
#include "tlg_types.h"

/* derived name: a cubic Hermite ease of a distance in two pieces, up to 2.9
 * and from 2.9 to 10, 0.99999 beyond */
static inline float ease01401530(float x)
{
    if (x >= 10.0f)
        return 0.99999f;
    float t, p0, p1, m0, m1;
    if (x < 2.9f) {
        t = x * 0.344828f;
        p0 = 0.0f;
        p1 = 0.76543f;
        m0 = 1.414347f;
        m1 = 0.3402686f;
    } else {
        t = (x - 2.9f) * 0.140845f;
        p0 = 0.76543f;
        p1 = 0.993262f;
        m0 = 0.8330714f;
        m1 = 0.0245305f;
    }
    const float t2 = t * t;
    const float t3 = t2 * t;
    return (2.0f * t3 - 3.0f * t2 + 1.0f) * p0 + (t3 - 2.0f * t2 + t) * m0 +
           (3.0f * t2 - 2.0f * t3) * p1 + (t3 - t2) * m1;
}

/* derived name: a float with the sign of another, its bits joined (the sign
 * bit by `vmovmskps; shl ecx, 0x1f; or`: 0x10f1546) */
static inline float copySign01401530(float value, float sign)
{
    union {
        float f;
        u32 i;
    } v, s;

    v.f = value;
    s.f = sign;
    v.i = (v.i & 0x7fffffffu) | (s.i >> 31) << 31;
    return v.f;
}

/* derived name: an excess past a distance eased by a softness: kept as it is
 * when it is zero, otherwise its size taken as a share of the softness (the
 * size itself for no softness), eased and put back on the softness with the
 * excess's sign */
static inline float soften01401530(float excess, float softness)
{
    const float size = excess > 0.0f ? excess : -excess;
    if (size >= 0.0f && fabsf(size) > 1e-10f) {
        float x = size;
        if (fabsf(softness) > 1e-10f)
            x /= softness;
        excess = copySign01401530(ease01401530(x) * softness, excess);
    }
    return excess;
}

#endif

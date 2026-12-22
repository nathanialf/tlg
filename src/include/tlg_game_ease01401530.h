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
 * size itself for no softness), eased by the cubic Hermite curve in two
 * pieces, up to 2.9 and from 2.9 to 10 (0.99999 beyond; the four terms in
 * one sum), and put back on the softness with the excess's sign */
static inline float soften01401530(float excess, float softness)
{
    const float size = excess > 0.0f ? excess : -excess;
    if (size >= 0.0f && fabsf(size) > 1e-10f) {
        const float share = fabsf(softness) > 1e-10f ? size / softness : size;
        float curve;
        if (share >= 10.0f) {
            curve = 0.99999f;
        } else {
            float t, p0, p1, m0, m1;
            if (share < 2.9f) {
                t = share * 0.344828f;
                p0 = 0.0f;
                m0 = 1.4143474f;
                p1 = 0.76543f;
                m1 = 0.3402686f;
            } else {
                t = (share - 2.9f) * 0.140845f;
                p0 = 0.76543f;
                m0 = 0.8330714f;
                p1 = 0.993262f;
                m1 = 0.0245305f;
            }
            const float start = (t * t * t * 2.0f - t * t * 3.0f + 1.0f) * p0;
            const float finish = t * t * (3.0f - 2.0f * t) * p1;
            const float startSlope = (t * t * t - t * t * 2.0f + t) * m0;
            const float finishSlope = (t * t * t - t * t) * m1;
            curve = start + startSlope + finish + finishSlope;
        }
        excess = copySign01401530(curve * softness, excess);
    }
    return excess;
}

/* derived name: a value held softly to a limit: when its size is at least
 * the limit (and not zero), the size past the limit taken as a share of the
 * span from the limit to an end (the size past it itself for no span),
 * eased by the Hermite curve of the rowed FUN_00f54a10 (leaf_00f54a10.cpp:
 * the end points and the tangents summed apart, as slot 7 has them, 0x13ffc2d;
 * the lower piece first, 0x13e7f0e, the upper after it, 0x13e7f71) and put
 * back past the limit with the value's sign (slot 11 of
 * Object016d5760 and its copies: `vandps` for the size, the span's size a
 * `vblendvps`, 0x1403da4..0x1403f06) */
static inline float softLimit01403bc0(float value, float limit, float end)
{
    const float size = fabsf(value);
    if (size >= limit && size > 1e-10f) {
        const float excess = size - limit;
        const float span = end - limit;
        const float share = (span > 0.0f ? span : -span) > 1e-10f ? excess / span : excess;
        float curve;
        if (share >= 10.0f) {
            curve = 0.99999f;
        } else {
            float t, p0, p1, m0, m1;
            if (share < 2.9f) {
                t = share * 0.344828f;
                p0 = 0.0f;
                m0 = 1.4143474f;
                p1 = 0.76543f;
                m1 = 0.3402686f;
            } else {
                t = (share - 2.9f) * 0.140845f;
                p0 = 0.76543f;
                m0 = 0.8330714f;
                p1 = 0.993262f;
                m1 = 0.0245305f;
            }
            float t2 = t * t;
            float t3 = t2 * t;
            float points = (2.0f * t3 - 3.0f * t2 + 1.0f) * p0 + (3.0f * t2 - 2.0f * t3) * p1;
            float tangents = (t3 - 2.0f * t2 + t) * m0 + (t3 - t2) * m1;
            curve = points + tangents;
        }
        value = copySign01401530(curve * span + limit, value);
    }
    return value;
}

#endif

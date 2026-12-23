/* src/include/tlg_game_curve00517a50.h: the cubic curve of the paths and of the bird's neck, and the vector operators it
 * is written with (leaf_00517a50.cpp, leaf_013304f0.cpp, func_0113d440.cpp). */
#ifndef TLG_GAME_CURVE00517A50_H
#define TLG_GAME_CURVE00517A50_H

#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: two vectors' difference, their sum and a vector scaled, w the left operand's, written for the type as
 * tlg_game_direction.h writes them; the left operand is read in place and the right one taken by value: in
 * `from + (to - from) * t` the start's lanes are read ahead of the end's (0x1405732 to 0x140575a in front of
 * 0x140576e). */
static inline Float4A operator-(const Float4A &a, Float4A b)
{
    return Float4A(a.x - b.x, a.y - b.y, a.z - b.z, a.w);
}

static inline Float4A operator+(const Float4A &a, Float4A b)
{
    return Float4A(a.x + b.x, a.y + b.y, a.z + b.z, a.w);
}

static inline Float4A operator*(const Float4A &a, float scale)
{
    return Float4A(a.x * scale, a.y * scale, a.z * scale, a.w);
}

/* derived names: the point at `t` of the cubic Bezier curve from `from` to `to` whose inner control
 * points are a third of each end's tangent away (the first tangent added at `from`, the second taken
 * off at `to`), and the curve's derivative there; each sum's w is `from`'s (0x517a60, 0x517bac). Both
 * sums name the ends first and the inner points after them, the order of the parameters.
 * A member written in its class's body and without the word `inline` (INFERRED): the base's callers hand
 * on the three lanes read of each tangent in registers (0x517a6d to 0x517a8f; 0x1330cac to 0x1330cdf,
 * 0x14057de to 0x1405816) from vectors they hold whole, which this compiler does for a function local at
 * the link alone, and they stand in three functions (FUN_0112bcd0 is the third). The class and its name are not
 * shown by the base. NOINLINE by D106: the base has seven sites and each is a call (0x112f388, 0x112f58c, 0x112f7cc,
 * 0x112fa2f and 0x112fb7e in FUN_0112bcd0, 0x1330ce3, 0x1405821); no other function reads its 0.3333 (0x14d60b8);
 * without the mark this build takes it in line at 0x112f388. */
struct Curve00517a50 { /* derived name */

    NOINLINE static void FUN_00517a50(Float4 *point, Float4 *tangent, const Float4A &from,
                                      const Float4A &to, const Float4 &fromTangent,
                                      const Float4 &toTangent, float t) /* derived name */
    {
        const float t2 = t * t;
        const float t3 = t2 * t;
        const Float4A first = from + Float4A(fromTangent) * 0.3333f;
        const Float4A second = to - Float4A(toTangent) * 0.3333f;

        const float b0 = -t3 + 3.0f * t2 - 3.0f * t + 1.0f;
        const float b1 = 3.0f * t3 - 6.0f * t2 + 3.0f * t;
        const float b2 = -3.0f * t3 + 3.0f * t2;
        *point = from * b0 + to * t3 + first * b1 + second * b2;

        const float d0 = -3.0f * t2 + 6.0f * t - 3.0f;
        const float d1 = 9.0f * t2 - 12.0f * t + 3.0f;
        const float d2 = -9.0f * t2 + 6.0f * t;
        const float d3 = 3.0f * t2;
        *tangent = from * d0 + to * d3 + first * d1 + second * d2;
    }
};

#endif

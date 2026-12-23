/* src/include/tlg_game_curve00517a50.h: the cubic curve of the paths and the vector operators it is written with
 * (leaf_00517a50.cpp, leaf_013304f0.cpp). */
#ifndef TLG_GAME_CURVE00517A50_H
#define TLG_GAME_CURVE00517A50_H

#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: two vectors' difference, their sum and a vector scaled, w the left operand's, for
 * both four-float types (the path's own vectors are four-byte aligned, `vmovdqu` at 0x1405725); the
 * left operand is read in place and the right one taken by value: in `start + (end - start) * t` the
 * start's lanes are read before the end's (0x140569b, 0x14056ab, 0x14056bb; 0x1405732 to 0x140575a in
 * front of 0x140576e) and once more for the sum, which leaves the start on the left (0x14056e9).
 * Measured on FUN_01405660: both operands in place (tlg_game_direction.h) leave the base at
 * 0x14056a3, both by value (leaf_01210b70.cpp) at 0x14056e9, each with the product on the left. */
template <typename T> static inline T operator-(const T &a, T b)
{
    return T(a.x - b.x, a.y - b.y, a.z - b.z, a.w);
}

template <typename T> static inline T operator+(const T &a, T b)
{
    return T(a.x + b.x, a.y + b.y, a.z + b.z, a.w);
}

template <typename T> static inline T operator*(const T &a, float scale)
{
    return T(a.x * scale, a.y * scale, a.z * scale, a.w);
}

/* derived names: the point at `t` of the cubic Bezier curve from `from` to `to` whose inner control
 * points are a third of each end's tangent away (the first tangent added at `from`, the second taken
 * off at `to`), and the curve's derivative there; each sum's w is `from`'s (0x517a60, 0x517bac).
 * A member written in its class's body and without the word `inline` (INFERRED): the base's callers hand
 * on the three lanes read of each tangent in registers (0x517a6d to 0x517a8f; 0x1330cac to 0x1330cdf,
 * 0x14057de to 0x1405816) from vectors they hold whole, which this compiler does for a function local at
 * the link alone, and they stand in three places (FUN_0112bcd0, not written, is the third). The class and
 * its name are not shown by the base. */
struct Curve00517a50 { /* derived name */

    // NONMATCHING: 461 bytes for 489, 2/104 (rounds 2316F to 2324F): every value, the operand sides and the order of the sums
    // are the base's; the allocation is not: the base copies t to xmm9 (0x517a58) and spills five values (toTangent's x and y
    // scaled at 0x517a85 and 0x517a98, two sums' terms, the second control point's x), this build two. The allocator takes a
    // range longer than 32 instructions first (RegAllocGreedy.cpp:544). Other texts measured: the control points stated ahead
    // of t2: 484 bytes, 6/104, the base's five spills, t2 and t3 in low registers; all seven weights ahead of both sums: 479,
    // 7/104; the weights written inside the sums: 466, 1/104; the point by lanes, as cubicPoint() of leaf_00517c40.cpp: 436,
    // 2/104, and the callers' unit takes it in line, where the base calls it.
    static void FUN_00517a50(Float4 *point, Float4 *tangent, const Float4A &from, const Float4A &to,
                             const Float4A &fromTangent, const Float4A &toTangent,
                             float t) /* derived name */
    {
        const float t2 = t * t;
        const float t3 = t2 * t;
        const Float4A first = from + fromTangent * 0.3333f;
        const Float4A second = to - toTangent * 0.3333f;

        const float b0 = -t3 + 3.0f * t2 - 3.0f * t + 1.0f;
        const float b1 = 3.0f * t3 - 6.0f * t2 + 3.0f * t;
        const float b2 = -3.0f * t3 + 3.0f * t2;
        *point = from * b0 + first * b1 + second * b2 + to * t3;

        const float d0 = -3.0f * t2 + 6.0f * t - 3.0f;
        const float d1 = 9.0f * t2 - 12.0f * t + 3.0f;
        const float d2 = -9.0f * t2 + 6.0f * t;
        const float d3 = 3.0f * t2;
        *tangent = from * d0 + first * d1 + second * d2 + to * d3;
    }
};

/* derived name: what makes a vector of this squared length a unit one, 0 when it is within 1e-5 */
static inline float unitScale(float lengthSquared)
{
    return lengthSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
}

#endif

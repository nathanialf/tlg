/* src/include/tlg_game_curve00517a50.h: the cubic curve of the paths and the vector operators it is written with
 * (leaf_00517a50.cpp, leaf_013304f0.cpp). */
#ifndef TLG_GAME_CURVE00517A50_H
#define TLG_GAME_CURVE00517A50_H

#include "tlg_game_axes_data.h"
#include "tlg_game_path01405660.h"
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

/* derived name: what makes a vector of this squared length a unit one, 0 when it is within 1e-5 */
static inline float unitScale(float lengthSquared)
{
    return lengthSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
}

/* derived name: the squared length of the first three lanes */
template <typename T> static inline float lengthSquared(const T &v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

/* derived name: the direction half way between two, as long as `length`, w the direction's (0x13307c3 to
 * 0x13308ce at the stretch's first key, 0x13308db to 0x1330a09 at its second); the scale is made ahead of the
 * product with the length (0x1330898 and 0x133089c, 0x13309cb and 0x13309cf); each lane takes both factors before
 * the next one starts (0x133089c to 0x13308b6, 0x13309cf to 0x13309ed), where limitLength()'s vector expression takes
 * all three by the first factor first (0x1330c3f to 0x1330c6a): the lanes are written out here */
static inline Float4A tangentBetween(const Float4A &neighbour, const Float4A &direction,
                                     float length)
{
    const Float4A sum = direction + neighbour * unitScale(lengthSquared(neighbour));
    const float scale = unitScale(lengthSquared(sum));
    return Float4A(sum.x * length * scale, sum.y * length * scale, sum.z * length * scale, sum.w);
}

/* derived name: a tangent made no longer than the limit (0x1330bab, 0x1330c15); the three lanes are each multiplied by
 * the limit and then by the scale, and read ahead of the first store (0x1330bd7 to 0x1330c10): one vector expression */
static inline void limitLength(Float4 &tangent, float limit)
{
    const float squared = lengthSquared(tangent);
    if (squared > limit * limit) {
        const float scale = 1.0f / sqrtf(squared);
        tangent = tangent * limit * scale;
    }
}

/* derived names: the point at `t` of the cubic Bezier curve from `from` to `to` whose inner control
 * points are a third of each end's tangent away (the first tangent added at `from`, the second taken
 * off at `to`), and the curve's derivative there; each sum's w is `from`'s (0x517a60, 0x517bac). Both
 * sums name the ends first and the inner points after them, the order of the parameters.
 * A member written in its class's body and without the word `inline` (INFERRED): the base's callers hand
 * on the three lanes read of each tangent in registers (0x517a6d to 0x517a8f; 0x1330cac to 0x1330cdf,
 * 0x14057de to 0x1405816) from vectors they hold whole, which this compiler does for a function local at
 * the link alone, and they stand in three places (FUN_0112bcd0, not written, is the third). The class and
 * its name are not shown by the base. */
struct Curve00517a50 { /* derived name */

    static void FUN_00517a50(Float4 *point, Float4 *tangent, const Float4A &from, const Float4A &to,
                             const Float4 &fromTangent, const Float4 &toTangent,
                             float t) /* derived name */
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

    /* derived name: both tangents scaled and, where there is a limit, made no longer than it. INFERRED: the base
     * has it at no address. Its trace in FUN_013304f0: the first tangent's whole copy is read and put back through
     * addresses joined at 0x1330b32 (0x1330b3b, 0x1330b3d, 0x1330c9b, 0x1330c9d), while the scaling and the limit
     * between them go to the slot itself with float values of their own (0x1330b36 to 0x1330b6c, 0x1330c06 to
     * 0x1330c10), as of a function that is taken in line after the joined addresses are made. Each scaling is one
     * vector expression, as limitLength()'s: the three products ahead of the first lane put back (0x1330b53,
     * 0x1330b71 and 0x1330b7a in front of 0x1330b83). */
    static void scaleTangents(Float4 &fromTangent, Float4 &toTangent, float tangentScale,
                              float limit) /* derived name */
    {
        fromTangent = fromTangent * tangentScale;
        toTangent = toTangent * tangentScale;
        if (limit > 0.0f) {
            limitLength(fromTangent, limit);
            limitLength(toTangent, limit);
        }
    }

    /* derived name: the curve's tangents at the two keys of stretch `i`; each halves the angle between the
     * stretches that meet at its key, at an end of the path it mirrors the other one's; scaled, and no
     * longer than the limit where there is one, but at an end of the path. The last arm has an `if` of its
     * own, `i > 0` asked first (INFERRED: with it the base's blocks 0x1330a87, 0x1330b22 and 0x1330b32 and the
     * joined addresses are made; the base shows the branches, not the text). INFERRED: the base has no such
     * function at an address, one caller takes it in line. Shown by the base in FUN_013304f0: the path's
     * keys, count, limit and scale are read again together (0x13306a5 to 0x13306b3) and the last index is
     * made anew (0x13306d0); both arms at the ends read `from` again behind a store to a tangent (0x1330a27,
     * 0x1330a90), the last one `to` too, and the first one holds `to` from the second key's arm (0x1330a15,
     * 0x1330a36, 0x1330a63): its difference with the tangent is a value made ahead of the tangent's store, no step
     * in the first tangent, and its sum is one chain, whose steps the base takes lane by lane (0x1330a2e to
     * 0x1330a75; with `to - from` as a term of its own the three differences stay together); equal terms are not
     * joined, as through a reference that
     * may alias the keys; the last arm reads `from` ahead of the tangent (the tangent stands on the left, 0x1330ac4)
     * and adds `to` in a step of its own (`to` on the left, 0x1330af0); its step from that point to `to` reads the
     * three lanes of `to` together ahead of the sums (0x1330aa5 to 0x1330ab2) and keeps the point's w (`from`'s,
     * 0x1330b18). It is written with two operators the base shows elsewhere: the unary minus that keeps w
     * (tlg_game_axes_data.h, 0x7a9ed4) and the sum that keeps its left operand's w and takes the right one by value
     * (0x517a60, 0x14056a3). INFERRED: the developer's spelling of the step; the base holds the three subtractions,
     * `to` less the point (0x1330ad0 to 0x1330ada), and no operator known here gives a difference its right operand's w.
     * The tangents move whole as one 32-bit vector (0x1330717, 0x1330ca8), which this compiler does for
     * a four-byte aligned Float4 and not for Float4A. */
    static void tangents(const Key013304f0 *keys, int lastKey, int i, float tangentScale,
                         float limit, Float4 &fromTangent, Float4 &toTangent) /* derived name */
    {
        const Float4A &from = keys[i].position;
        const Float4A &to = keys[i + 1].position;
        const Float4A along = to - from;
        fromTangent = toTangent = along;
        Float4A direction = along;
        float length = 0.0f;
        if (i > 0 || i + 1 < lastKey) {
            const float squared = lengthSquared(along);
            length = sqrtf(squared);
            const float scale = squared - 1e-5f * 1e-5f > 0.0f ? 1.0f / length : 0.0f;
            direction = along * scale;
        }
        if (i > 0)
            fromTangent = tangentBetween(from - keys[i - 1].position, direction, length);
        if (i + 1 < lastKey) {
            const Float4A tangent = tangentBetween(keys[i + 2].position - to, direction, length);
            /* derived name: the point a tangent ahead of `to` */
            const Float4A before = to - tangent;
            toTangent = tangent;
            if (i <= 0)
                fromTangent = before - from + to - from;
        }
        if (i > 0 && i + 1 >= lastKey) {
            toTangent = Float4A(from.x + fromTangent.x, from.y + fromTangent.y,
                                from.z + fromTangent.z, from.w);
            toTangent = -Float4A(toTangent) + to;
            toTangent = Float4A(toTangent) - from;
            toTangent = Float4A(toTangent) + to;
        }

        const Float4 wholeFrom = fromTangent;
        const Float4 wholeTo = toTangent;
        scaleTangents(fromTangent, toTangent, tangentScale, limit);
        if (i <= 0)
            fromTangent = wholeFrom;
        if (i + 1 >= lastKey)
            toTangent = wholeTo;
    }
};

#endif

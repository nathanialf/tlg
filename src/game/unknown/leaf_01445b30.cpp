/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

#include <algorithm>

void FUN_01166900(Float4A *point, const Float4A *a, const Float4A *b); /* derived name */

/* derived names: the lanes of one vector less another's, the first one's w
 * kept. The second is taken by value: its lanes are read first (0x1445b51
 * before 0x1445b55; the foot's before the point's at 0x1445daf) */
template <class A, class B> static inline Float4A difference(const A &a, B b) /* derived name */
{
    return Float4A(a.x - b.x, a.y - b.y, a.z - b.z, a.w);
}

/* derived name: the x, y and z lanes times a factor, the w kept */
static inline Float4A scaled(const Float4A &v, float s) /* derived name */
{
    return Float4A(v.x * s, v.y * s, v.z * s, v.w);
}

/* derived name: the dot product of the x, y and z lanes */
static inline float dot(const Float4A &a, const Float4A &b) /* derived name */
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

/* derived names: a joint between two ends held at their reaches. The ends a
 * and b are reachA and reachB apart at most (less 1e-5): further apart than
 * that the joint is the point itself; otherwise the point is moved off the
 * line a-b, at its projection on that line, along the point's offset from it,
 * by half the two reaches' sines against the line (the cosines from the
 * line's direction against a-to-point and point-to-b). Called three times by
 * FUN_01152ef0. The point and the result are unaligned (`vmovups` for the
 * copy), a and b aligned (FUN_01166900 copies them with `vmovaps`). */
// NONMATCHING: the base's 872 bytes, 129 of 196 aligned (round 2168D: 105/197 at the second compile, then
// the maximum's operand order and the products before the sums, both read in the reading build only). The
// cosines' sums and the foot's loads are settled (dot() and difference() above), and the last 61
// instructions are equal. Left: the scheduler's order after the early return: the base reads the point
// x, y, z (0x1445be1) with b.y - point.y beside point.y - a.y (0x1445c16), z stands second here and
// b's difference beside its square. Refuted there by the reading build: the three lanes read before the
// differences (119), b's differences before the first length (109), both sines' squares before the
// first maximum (no change).
void FUN_01445b30(Float4 *out, const Float4A *a, const Float4 *point, const Float4A *b,
                  float reachA, float reachB) /* derived name */
{
    const Float4A line = difference(*b, *a);
    const float length = sqrtf(dot(line, line));
    if (length > reachA - 1e-5f + reachB) {
        *out = *point;
        return;
    }
    const Float4A to = difference(*point, *a);
    const Float4A toUnit = scaled(to, 1.0f / sqrtf(dot(to, to)));
    const Float4A from = difference(*b, *point);
    const Float4A fromUnit = scaled(from, 1.0f / sqrtf(dot(from, from)));
    const Float4A direction = scaled(line, 1.0f / length);
    const float cosA = dot(direction, toUnit);
    const float cosB = dot(direction, fromUnit);
    const float sineA = sqrtf(std::max(1.0f - cosA * cosA, 0.0f));
    const float sineB = sqrtf(std::max(1.0f - cosB * cosB, 0.0f));
    const float height = (reachA * sineA + reachB * sineB) * 0.5f;

    Float4A foot(*point);
    FUN_01166900(&foot, a, b);
    const Float4A offset = difference(*point, foot);
    const float distance = sqrtf(dot(offset, offset));
    Float4A normal(0.0f, 0.0f, 0.0f, 0.0f);
    if (distance >= 1e-10f)
        normal = scaled(offset, 1.0f / distance);
    const Float4A moved = scaled(normal, height); /* the products before the sums, 0x1445e51 */
    *out = Float4(foot.x + moved.x, foot.y + moved.y, foot.z + moved.z, foot.w);
}

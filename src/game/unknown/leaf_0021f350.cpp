/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"
#include "tlg_game_direction.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_pose0102fae0.h"
#include "tlg_game_triangle0021e060.h"
#include "tlg_libc.h"

/* derived name: made of unit length in place, its w kept, and the length it had (0x21f547 to
 * 0x21f5b8) */
static inline float normalizeInPlace(Float4A &v)
{
    const float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    const float scale = 1.0f / length;
    v.x *= scale;
    v.y *= scale;
    v.z *= scale;
    return length;
}

/* derived name: the angle in degrees of a cosine, kept to [-1, 1] (0x21f64d to 0x21f66e and 0x21f699
 * to 0x21f6cf) */
static inline float degreesOf(float cosine)
{
    return acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.29578f;
}

/* derived name: a vector made of unit length, lane by lane, or the one handed over where it is
 * shorter than 0.00001: unitOrZero() of leaf_0029e4a0.cpp with the caller's fallback. The divisor is
 * the constant ones or the length spread over four lanes, read through the address chosen
 * (0x21f60e to 0x21f626), and so is the answer (0x21f62f to 0x21f655); the lengths and the quotient
 * stand next to the guard (0x21f601, 0x21f637), the fallback below everything (0x21f5bd) */
static inline Float4A unitOr(const Float4A &v, const Float4A &fallback)
{
    const float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    const bool tiny = length < 0.00001f;
    const Float4A lengths(length, length, length, length);
    const Float4Data &divisor = tiny ? FLOAT4_ONE : static_cast<const Float4Data &>(lengths);
    const Float4A quotient(v.x / divisor.x, v.y / divisor.y, v.z / divisor.z, v.w / divisor.w);
    const Float4A &unit = tiny ? fallback : quotient;
    return Float4A(unit.x, unit.y, unit.z, v.w);
}

// NONMATCHING: 1,381 bytes of 1,365. The level angle is tested ahead of the distance in the base (0x21f6e5 to 0x21f717),
// behind it here; the base's compare has the kept distance on the left (0x21f70f).
void Object0021e350::FUN_0021f350(Hit0021f8b0 *hit, const Float4A *rotation,
                                  const Float4A *position, int mask, int, float farthest,
                                  float fromUp, float fromForward) const
{
    /* the answer so far, one record written out member by member at the end: its distance is held as
     * an integer throughout (0x21f3be, 0x21f726, 0x21f817), as a member only copied there is. Both
     * places begin as the origin: their lanes are held and written as integers, as the copy of that
     * constant leaves them (0x21f3c8 to 0x21f425, 0x21f82b to 0x21f881) */
    Hit0021f8b0 best;
    best.distance = FLT_MAX;
    best.index = -1;
    best.point = Float4A(FLOAT4_POINT_ORIGIN);
    best.normal = Float4A(FLOAT4_POINT_ORIGIN);
    best.triangle = -1;
    for (unsigned i = 0; i < results.size(); ++i) {
        const Record00220c10 &found = results.at(i);
        if (!(found.mark.mask & mask))
            continue;
        const int foundIndex = found.mark.index;
        int part = 0; /* above the place in the frame (0x21f461, 0x21f45d) */
        Float4A nearest;
        FUN_0021da40(&nearest, found.corners, position, &part);

        /* the way to it as the rotation sees it */
        Float4A way = turnedPoint(nearest - *position, conjugate(*rotation));
        const float length = normalizeInPlace(way);
        const Float4A level =
            unitOr(Float4A(way.x, 0.0f, way.z, 1.0f), Float4A(0.0f, 0.0f, 1.0f, 0.0f));
        const float turn = degreesOf(level.z);
        if (length > farthest)
            continue;
        if (fabsf(degreesOf(way.y)) > fromUp)
            continue;
        if (fabsf(turn) > fromForward)
            continue;
        if (length < best.distance) {
            best.distance = length;
            best.index = foundIndex;
            best.point = nearest;
            best.normal = Float4A(found.plane.x, found.plane.y, found.plane.z, 0.0f);
            best.triangle = i;
        }
    }
    hit->distance = best.distance;
    hit->index = best.index;
    hit->point = best.point;
    hit->normal = best.normal;
    hit->triangle = best.triangle;
}

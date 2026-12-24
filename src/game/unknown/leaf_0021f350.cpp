/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"
#include "tlg_game_direction.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_pose0102fae0.h"
#include "tlg_game_triangle0021e060.h"
#include "tlg_libc.h"

/* derived name: the square of a vector's length, of its first three lanes (0x21db63 to 0x21db73,
 * 0x21dd42 to 0x21dd53, 0x21de10 to 0x21de20) */
template <class V> static inline float squareOf(const V &v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

/* derived name: the box around two boxes, the first one's side first in each compare (0x21db3f to
 * 0x21db53) */
static inline Box013398d0 boxAround(const Box013398d0 &a, const Box013398d0 &b)
{
    return Box013398d0(Float4A(a.low.x < b.low.x ? a.low.x : b.low.x,
                               a.low.y < b.low.y ? a.low.y : b.low.y,
                               a.low.z < b.low.z ? a.low.z : b.low.z, 1.0f),
                       Float4A(a.high.x > b.high.x ? a.high.x : b.high.x,
                               a.high.y > b.high.y ? a.high.y : b.high.y,
                               a.high.z > b.high.z ? a.high.z : b.high.z, 1.0f));
}

// NONMATCHING: 1,504 bytes of 1,564. The plane's last lane is stored into the way's start ahead of the point's reads in the
// base (0x21dbd7), behind them here; in the walk over the edges the point's x lies in the frame there (0x21dcae), in a
// register here.
void FUN_0021da40(Float4A *nearest, const Record00220c10 *triangle, const Float4A *point, int *part)
{
    /* the longest way there can be between the point and the triangle: the diagonal of the box around
     * both, each with a box of its own first (0x21dac1 to 0x21dadd, 0x21db3f), and a little more */
    Box013398d0 pointBox;
    pointBox.extend(point->x, point->y, point->z);
    Box013398d0 triangleBox;
    for (int i = 0; i < 3; ++i)
        triangleBox.extend(triangle->corners[i].x, triangle->corners[i].y, triangle->corners[i].z);
    const Box013398d0 box = boxAround(pointBox, triangleBox);
    const Float4A diagonal = box.high - box.low;
    const float reach = sqrtf(squareOf(diagonal)) + 0.01f;

    /* written with a float's alignment, where every other write of it has the vector's (0x21dbb8;
     * 0x21dc52, 0x21e024) */
    nearest->unaligned() = FLOAT4_POINT_ORIGIN;

    /* the face: the way through the point along the plane's normal, that far to both sides. Both ends
     * keep the plane's last lane (0x21dbd7, 0x21dbee) */
    const Vector01063ac0 &plane = triangle->plane;
    const Float4A offset(plane.x * reach, plane.y * reach, plane.z * reach, plane.w);
    const Float4A from = offset + *point;
    const Float4A to(point->x - offset.x, point->y - offset.y, point->z - offset.z, offset.w);
    Float4A met;
    if (FUN_0021e060(&triangle->corners[0], &triangle->corners[1], &triangle->corners[2], &plane,
                     &from, &to, &met, 0)) {
        if (nearest) {
            *nearest = met;
            nearest->w = 1.0f;
        }
        if (part)
            *part = 1;
        return;
    }

    /* the edges: the way from the point to each one, its length in the last lane (0x21dede), and the
     * edge with the shortest (0x21deb9 to 0x21dee9) */
    const float reachSquared = reach * reach;
    Float4A ways[3];
    int edge = -1;
    for (int i = 0; i < 3; ++i) {
        const Vector01063ac0 &start = triangle->corners[i];
        const Vector01063ac0 &end = triangle->corners[(i + 1) % 3];
        Vector01063ac0 direction(end.x - start.x, end.y - start.y, end.z - start.z, end.w);
        const float lengthSquared = squareOf(direction);
        direction.normalize();
        const float along = (point->x - start.x) * direction.x +
                            (point->y - start.y) * direction.y + (point->z - start.z) * direction.z;
        if (along < 0.0f) {
            /* ahead of the edge: its first corner, kept only within reach (0x21ddcf to 0x21de40) */
            const Float4A way = wayTo(start, *point);
            const float squared = squareOf(way);
            if (squared >= reachSquared)
                continue;
            ways[i] = way;
            ways[i].w = sqrtf(squared);
        } else if (lengthSquared < along * along) {
            /* past it: its second (0x21ddf0 to 0x21de0b) */
            const Float4A way = wayTo(end, *point);
            const float squared = squareOf(way);
            if (squared >= reachSquared)
                continue;
            ways[i] = way;
            ways[i].w = sqrtf(squared);
        } else {
            /* on it: kept ahead of the test (0x21de76 to 0x21deab). The way to the first corner is
             * written out here: each lane adds the product to that difference (0x21de50 to 0x21de7b),
             * where through wayTo() y and z are added in another order */
            ways[i] = Float4A(start.x - point->x + direction.x * along,
                              start.y - point->y + direction.y * along,
                              start.z - point->z + direction.z * along, direction.w);
            const float squared = squareOf(ways[i]);
            if (squared >= reachSquared)
                continue;
            ways[i].w = sqrtf(squared);
        }
        if (edge == -1 || ways[i].w < ways[edge].w)
            edge = i;
    }
    if (edge >= 0) {
        if (nearest)
            *nearest = Float4A(point->x + ways[edge].x, point->y + ways[edge].y,
                               point->z + ways[edge].z, 1.0f);
        if (part)
            *part = 2;
        return;
    }

    /* the first corner within reach (0x21df8a to 0x21e012) */
    for (int i = 0; i < 3; ++i) {
        const Vector01063ac0 &corner = triangle->corners[i];
        const Float4A way(point->x - corner.x, point->y - corner.y, point->z - corner.z, 0.0f);
        if (squareOf(way) < reachSquared) {
            if (nearest)
                _mm_store_ps(&nearest->x, _mm_load_ps(&corner.x)); /* 0x21e020 */
            if (part)
                *part = 3;
            return;
        }
    }
}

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
// behind it here.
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
        FUN_0021da40(&nearest, &found, position, &part);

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
        if (best.distance > length) {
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

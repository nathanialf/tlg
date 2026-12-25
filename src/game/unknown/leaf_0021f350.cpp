/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"
#include "tlg_game_debug_draw.h"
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

/* derived name: a point's x, y and z set, its w kept: the three values are formed before the first is
 * stored (0x21dc04 to 0x21dc0c, 0x21dc1c; 0x21dc10 to 0x21dc18, 0x21dc26). leaf_007a88e0.cpp's helper
 * of the same name, read there from RagdollNodeConstraint::move (0x7a8ada to 0x7a8afd) */
static inline void setPoint(Float4A &position, float x, float y, float z)
{
    position.x = x;
    position.y = y;
    position.z = z;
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

void FUN_0021da40(Float4A *nearest, const Record00220c10 *triangle, const Float4A *point, int *part)
{
    /* the longest way there can be between the point and the triangle: the diagonal of the box around
     * both, each with a box of its own first (0x21dac1 to 0x21dadd, 0x21db3f), and a little more */
    Box013398d0 pointBox;
    pointBox.extend(point->x, point->y, point->z);
    Box013398d0 triangleBox;
    /* the index of the three loops, declared ahead of the nearest edge's: the walk's -1 is made ahead of
     * its zero (0x21dca2, 0x21dca8). That the three share it is inferred */
    int i;
    for (i = 0; i < 3; ++i)
        triangleBox.extend(triangle->corners[i].x, triangle->corners[i].y, triangle->corners[i].z);
    const Box013398d0 box = boxAround(pointBox, triangleBox);
    const Float4A diagonal = box.high - box.low;
    const float reach = sqrtf(squareOf(diagonal)) + 0.01f;

    /* written with a float's alignment, where every other write of it has the vector's (0x21dbb8;
     * 0x21dc52, 0x21e024) */
    nearest->unaligned() = FLOAT4_POINT_ORIGIN;

    /* the face: the way through the point along the plane's normal, that far to both sides. Both ends
     * begin as the scaled normal and keep the plane's last lane (0x21dbd7, 0x21dbee); the start's is
     * stored ahead of the point's reads (0x21dbda), the end's behind them */
    const Vector01063ac0 &plane = triangle->plane;
    const Float4A offset(plane.x * reach, plane.y * reach, plane.z * reach, plane.w);
    Float4A from = offset;
    setPoint(from, offset.x + point->x, offset.y + point->y, offset.z + point->z);
    Float4A to = offset;
    setPoint(to, point->x - offset.x, point->y - offset.y, point->z - offset.z);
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
    for (i = 0; i < 3; ++i) {
        /* the first corner is a value of its own, its lanes read one by one (0x21dce3, 0x21dce8,
         * 0x21dced), all three ahead of the second's: that order is inferred, from the registers the
         * lanes stand in (z before y: xmm11, xmm12) */
        const Vector01063ac0 &corner = triangle->corners[i];
        const Vector01063ac0 start(corner.x, corner.y, corner.z, corner.w);
        const Vector01063ac0 &end = triangle->corners[(i + 1) % 3];
        Vector01063ac0 direction(end.x - start.x, end.y - start.y, end.z - start.z, end.w);
        const float lengthSquared = squareOf(direction);
        direction.normalize();
        /* the way from the edge's first corner, made whole ahead of its products (0x21dd9e, 0x21dda7,
         * 0x21ddac; 0x21ddb1 to 0x21ddb9) */
        const Float4A past(point->x - start.x, point->y - start.y, point->z - start.z, 0.0f);
        const float along = past.x * direction.x + past.y * direction.y + past.z * direction.z;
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
            /* on it: the foot on the edge, and the way to it kept ahead of the test (0x21de76 to
             * 0x21deab). The three products are made ahead of the differences: each sum stands in its
             * product's register (0x21de5d to 0x21de65; 0x21de69, 0x21de6d, 0x21de7b) */
            const Float4A foot(start.x + direction.x * along, start.y + direction.y * along,
                               start.z + direction.z * along, direction.w);
            ways[i] = foot - *point;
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
    for (i = 0; i < 3; ++i) {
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
 * 0x21f5b8). The three products are made ahead of the stores: y's is still in its register, not
 * stored, where z's is made (0x21f597, 0x21f59b, 0x21f59f) */
static inline float normalizeInPlace(Float4A &v)
{
    const float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    const float scale = 1.0f / length;
    setPoint(v, v.x * scale, v.y * scale, v.z * scale);
    return length;
}

/* derived name: the angle in degrees of a cosine, kept to [-1, 1] (0x21f64d to 0x21f66e and 0x21f699
 * to 0x21f6cf) */
static inline float degreesOf(float cosine)
{
    return acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * (180.0f / 3.14159265f);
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

/* derived name: one triangle of the grid against the nearest so far. INFERRED, no second site known: a
 * function of its own, taken in line, that is handed the answers by reference. Its witness is the
 * frame: the answers' first values stand first lane first (0x21f3be to 0x21f425, 0x21f7a5 to 0x21f809)
 * though the walk is a `for`, whose exit stands ahead of its body (the zero at 0x21f40b, written
 * without the flags). Measured: with it FUN_0021f350 is equal, 256 of 256 instructions; with the same
 * statements in place in the loop's body 205 of 256, 1,397 bytes for 1,365 */
static inline void takeIfNearer(const Record00220c10 &found, unsigned number,
                                const Float4A *rotation, const Float4A *position, float farthest,
                                float fromUp, float fromForward, int mask, const void *shown,
                                float &distance, int &index, Float4A &point, Float4A &normal,
                                int &triangle)
{
    if (!(found.mark.mask & mask))
        return;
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
        return;
    if (fabsf(degreesOf(way.y)) > fromUp)
        return;
    if (fabsf(turn) > fromForward)
        return;
    /* INFERRED: a debug draw, empty here, takes the length and the number of each that passes
     * and the object it is shown with (tlg_game_debug_draw.h). Its traces: the angle's test
     * stands ahead of the distance's (0x21f6f1, 0x21f70f); the number becomes a register
     * behind the five values (0x21f3d2 and 0x21f3dc against 0x21f7b9 and 0x21f7c3); the
     * callers set the object (0x747e15, 0x747ea0, 0x133cc0e) */
    debugDrawFound(length, number, shown);
    if (distance > length) {
        distance = length;
        index = foundIndex;
        point = nearest;
        /* the plane's lanes one by one, 4 bytes each, and a zero of its own (0x21f71d, 0x21f750,
         * 0x21f767); the point is copied whole (0x21f719 to 0x21f760) */
        normal.x = found.plane.x;
        normal.y = found.plane.y;
        normal.z = found.plane.z;
        normal.w = 0.0f;
        triangle = number;
    }
}

void Object0021e350::FUN_0021f350(Hit0021f8b0 *hit, const Float4A *rotation,
                                  const Float4A *position, float farthest, float fromUp,
                                  float fromForward, int mask, const void *shown) const
{
    /* the answer so far, as FUN_0021f8b0 keeps it. Both places begin as the origin: their lanes are
     * held and written as integers, as the copy of that constant leaves them (0x21f3c8 to 0x21f425,
     * 0x21f82b to 0x21f881) */
    float distance = FLT_MAX;
    int index = -1;
    Float4A point(FLOAT4_POINT_ORIGIN);
    Float4A normal(FLOAT4_POINT_ORIGIN);
    int triangle = -1;
    for (unsigned i = 0; i < results.size(); ++i)
        takeIfNearer(results.at(i), i, rotation, position, farthest, fromUp, fromForward, mask,
                     shown, distance, index, point, normal, triangle);
    hit->distance = distance;
    hit->index = index;
    hit->point = point;
    hit->normal = normal;
    hit->triangle = triangle;
}

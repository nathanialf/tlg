/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: the value held between two bounds, all three by reference */
template <class T>
inline const T &clampValue(const T &value, const T &low, const T &high) /* derived name */
{
    return value < low ? low : (value < high ? value : high);
}

/* derived name: makes a point the one a part of the way along a direction
 * from a start, the fourth word the start's */
template <class T>
inline void setAlong(Float4A &point, const Float4A &start, const T &dx, const T &dy, const T &dz,
                     const T &part) /* derived name */
{
    point.x = start.x + dx * part;
    point.y = start.y + dy * part;
    point.z = start.z + dz * part;
    point.w = start.w;
}

/* derived name: puts the point on another and returns how far it moved */
static inline float moveTo(Float4A &point, const Float4A &to) /* derived name */
{
    const float x = point.x - to.x;
    const float y = point.y - to.y;
    const float z = point.z - to.z;
    point = to;
    return sqrtf(x * x + y * y + z * z);
}

/* derived names: moves point to the nearest point of the segment from start
 * to the end (ex, ey, ez), the fourth word start's, and returns how far it
 * moved; a segment whose squared length is not above 1e-10 puts point on
 * start. The part of the way is the negated projection of start - point,
 * clamped to 0..1. A copy of FUN_00f51880's bytes over this unit's own
 * constants. */
// NONMATCHING: 31/95, 414 bytes against 402 (round 890C). The frame, the
// guard, the three slots, both selects of addresses, the load after them, the
// fourth word's late copy and every instruction's kind and order to the first
// guard check are the base's: the factor goes by reference to setAlong, whose
// second and third reads follow a store (SROA's isSafePHIToSpeculate refuses
// the phi of addresses; the fourth word set last puts its load after the
// factor's). Left: registers only. The base has dx, dy, dz in xmm6, xmm7, xmm1
// and the factor in xmm0; the build xmm0, xmm7, xmm6 and xmm1, so the two
// arms' differences do not meet in xmm0, xmm1, xmm2 and the tails merge three
// instructions later. One operand order differs with it: the base adds
// start.y + dy * part, the build dy * part + start.y. The family (0xf91360,
// 0x1002940, 0x1212f60, 0x126de60, leaf_00f51880.cpp's draft) waits on this.
float FUN_00f85810(Float4A &point, const Float4A &start, float ex, float ey,
                   float ez) /* derived name */
{
    const Float4A from(start);
    const float dx = ex - from.x;
    const float dy = ey - from.y;
    const float dz = ez - from.z;
    const float length2 = dx * dx + dy * dy + dz * dz;
    if (fabsf(length2) > 1e-10f) {
        const Float4A old(point);
        const float px = from.x - old.x;
        const float py = from.y - old.y;
        const float pz = from.z - old.z;
        const float dot = px * dx + py * dy + pz * dz;
        const float t = -(dot / length2);
        Float4A r;
        setAlong(r, start, dx, dy, dz, clampValue(t, 0.0f, 1.0f));
        return moveTo(point, r);
    }
    return moveTo(point, start);
}

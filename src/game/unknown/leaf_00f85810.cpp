/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: the value held between two bounds, all three by reference */
template <class T>
inline const T &clampValue(const T &value, const T &low, const T &high) /* derived name */
{
    return value < low ? low : (value < high ? value : high);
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
// NONMATCHING: 43/96, 418 bytes against 402. Landed: the clamp's two selects of
// stack addresses with the guard (cookbook 16183), the two returns, point.x
// hoisted to the entry, the entry's and the projection's order. Left: the y and z
// of the old point in xmm9/xmm8 (base xmm8/xmm9), the fourth word read before
// the part (base after it, in ecx), the new point in xmm2/xmm4/xmm1 (base
// xmm1/xmm2/xmm3), so the two tails do not merge (16 bytes). Next lead: where the
// copy of start into the new point stands against the part's load (the base's
// order says after it: then what is written between the clamp and the load).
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
        const float &part = clampValue(t, 0.0f, 1.0f);
        Float4A r(start);
        r.x = from.x + dx * part;
        r.y = from.y + dy * part;
        r.z = from.z + dz * part;
        return moveTo(point, r);
    }
    return moveTo(point, start);
}

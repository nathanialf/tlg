/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

/* derived name: a point of three floats (the twelve bytes read) */
struct Point00758090 { /* derived name */
    float x;
    float y;
    float z;
};

/* The magnitude written out, not fabsf (as leaf_01166300.cpp). */
static inline float absolute(float x) /* derived name */
{
    return x > 0.0f ? x : -x;
}

static inline float distance(const Point00758090 &a, float x, float y, float z) /* derived name */
{
    const float dx = a.x - x;
    const float dy = a.y - y;
    const float dz = a.z - z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

/* derived name: the signed distance of a point to the segment a b, measured
 * at the segment's crossing of the height of c (or at whichever end is the
 * nearer to c when it does not cross it), negative when that point lies
 * behind the point as seen from a, and kept between minus the distance to b
 * and the distance to a */
// NONMATCHING: the SLP vectorizer pairs the two heights above c (`vinsertps; vsubps` of a.y and b.y less a broadcast c.y) where the base keeps them scalar; the register assignment before it follows; the rest (the lerp, the nearer end's vector distances, the clamp) is the base's
float FUN_00758090(const Point00758090 *a, const Point00758090 *b, const Point00758090 *c, float x,
                   float y, float z)
{
    const float toAx = a->x - x;
    const float toAy = a->y - y;
    const float toAz = a->z - z;
    const float distanceA = sqrtf(toAx * toAx + toAy * toAy + toAz * toAz);
    const float distanceB = distance(*b, x, y, z);

    float px, py, pz;
    const float aboveA = a->y - c->y;
    const float aboveB = b->y - c->y;
    if (aboveA * aboveB > 0.0f || !(absolute(aboveB - aboveA) > 1e-5f)) {
        const Point00758090 &nearer =
            distance(*b, c->x, c->y, c->z) > distance(*a, c->x, c->y, c->z) ? *a : *b;
        px = nearer.x;
        py = nearer.y;
        pz = nearer.z;
    } else {
        float t = -aboveA / (aboveB - aboveA);
        t = t < 0.0f ? 0.0f : (t < 1.0f ? t : 1.0f);
        px = (b->x - a->x) * t + a->x;
        py = (b->y - a->y) * t + a->y;
        pz = (b->z - a->z) * t + a->z;
    }

    const float dx = px - x;
    const float dy = py - y;
    const float dz = pz - z;
    float result = sqrtf(dx * dx + dy * dy + dz * dz);
    if (dx * toAx + dy * toAy + dz * toAz < 0.0f)
        result = -result;
    if (result < -distanceB)
        return -distanceB;
    return result < distanceA ? result : distanceA;
}

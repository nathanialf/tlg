/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_point007560c0.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: the signed distance of a point to the segment a b, measured
 * at the segment's crossing of the height of c (or at whichever end is the
 * nearer to c when it does not cross it), negative when that point lies
 * behind the point as seen from a, and kept between minus the distance to b
 * and the distance to a */
float FUN_00758090(const Float4 *a, const Float4 *b, const Float4 *c, float x, float y, float z)
{
    const float toAx = a->x - x;
    const float toAy = a->y - y;
    const float toAz = a->z - z;
    const float distanceA = sqrtf(toAx * toAx + toAy * toAy + toAz * toAz);
    const float distanceB = distance(*b, x, y, z);

    Float4 point;
    const float aboveA = a->y - c->y;
    const float aboveB = b->y - c->y;
    if (aboveB * aboveA > 0.0f || !(absolute(aboveB - aboveA) > 1e-5f)) {
        point = nearer(*a, *b, *c);
    } else {
        float t = -aboveA / (aboveB - aboveA);
        t = t < 0.0f ? 0.0f : (t < 1.0f ? t : 1.0f);
        between(&point, *a, *b, t);
    }

    const float dx = point.x - x;
    const float dy = point.y - y;
    const float dz = point.z - z;
    float result = sqrtf(dx * dx + dy * dy + dz * dz);
    if (dx * toAx + dy * toAy + dz * toAz < 0.0f)
        result = -result;
    if (result < -distanceB)
        return -distanceB;
    return result < distanceA ? result : distanceA;
}

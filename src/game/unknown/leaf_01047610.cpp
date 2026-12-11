/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"

/* The magnitude written out, as leaf_01166300.cpp's: the two differences'
 * select (`vcmpltss; vblendvps`), not fabsf's mask. */
static inline float absolute(float x) /* derived name */
{
    return x > 0.0f ? x : -x;
}

/* derived names: the point projected onto the line through a and b, in
 * place (a + (b - a) * t, t the projection of point - a on b - a over its
 * squared length), its w taken from b; point set to a when a and b are
 * closer than 1e-10 in every axis: leaf_01166900.cpp's body, another unit's
 * copy (eight other units hold these bytes: 0x108d650, 0x10f2450, 0x1100240,
 * 0x113e080, 0x1166900, 0x11914d0, 0x11b1710, 0x11ca600). Called four and
 * more times in a row from 0x103d1f0's neighbourhood. */
void FUN_01047610(Float4A *point, const Float4A *a, const Float4A *b) /* derived name */
{
    if (absolute(a->x - b->x) < 1e-10f && absolute(a->y - b->y) < 1e-10f &&
        absolute(a->z - b->z) < 1e-10f) {
        *point = *a;
        return;
    }
    const float ax = a->x;
    const float ay = a->y;
    const float az = a->z;
    const float dx = b->x - ax;
    const float dy = b->y - ay;
    const float dz = b->z - az;
    const float ox = point->x - ax;
    const float oy = point->y - ay;
    const float oz = point->z - az;
    point->set(dx, dy, dz, b->w);
    const float t = (ox * dx + oy * dy + oz * dz) / (dx * dx + dy * dy + dz * dz);
    point->x *= t;
    point->y *= t;
    point->z *= t;
    const float x = point->x + a->x;
    const float y = point->y + a->y;
    const float z = point->z + a->z;
    point->x = x;
    point->y = y;
    point->z = z;
}

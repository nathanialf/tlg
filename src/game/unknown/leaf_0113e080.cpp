/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"

/* The magnitude written out, as leaf_01166300.cpp's: the two differences'
 * select (`vcmpltss; vblendvps`), not fabsf's mask. */
static inline float absolute(float x) /* derived name */
{
    return x > 0.0f ? x : -x;
}

/* derived names: the point projected onto the line through a and b, in
 * place: leaf_01166900.cpp's body, another unit's copy. */
void FUN_0113e080(Float4A *point, const Float4A *a, const Float4A *b) /* derived name */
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

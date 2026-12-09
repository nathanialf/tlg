/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"

/* The magnitude written out, as leaf_01166300.cpp's: the two differences'
 * select (`vcmpltss; vblendvps`), not fabsf's mask. */
static inline float absolute(float x) /* derived name */
{
    return x > 0.0f ? x : -x;
}

/* derived names: the point projected onto the line through a and b, in
 * place: a itself when a and b are the same point (each coordinate within
 * 1e-10), else the direction b - a (with b's w) scaled by the point's
 * projection on it over the direction's squared length, then a added. The
 * point takes the direction before the scale is computed and is scaled and
 * moved in place (the base multiplies the direction by the quotient, lane
 * first, and reads a again for the sums). Called by FUN_014407f0,
 * FUN_01445b30 and FUN_01445ff0. The same body in seven other units:
 * leaf_0108d650.cpp, leaf_010f2450.cpp, leaf_01100240.cpp, leaf_0113e080.cpp,
 * leaf_011914d0.cpp, leaf_011b1710.cpp, leaf_011ca600.cpp. */
void FUN_01166900(Float4A *point, const Float4A *a, const Float4A *b) /* derived name */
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

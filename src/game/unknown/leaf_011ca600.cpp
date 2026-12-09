/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"

/* The magnitude written out, as leaf_01166300.cpp's: the two differences'
 * select (`vcmpltss; vblendvps`), not fabsf's mask. */
static inline float absolute(float x) /* derived name */
{
    return x > 0.0f ? x : -x;
}

/* derived names: the result projected onto the line through the centre and
 * the point, in place: leaf_01166900.cpp's body, this unit's copy (declared
 * by its caller FUN_011ca3e0 with the two ends by reference). */
void FUN_011ca600(Float4A *result, const Float4A &centre, const Float4A &point) /* derived name */
{
    if (absolute(centre.x - point.x) < 1e-10f && absolute(centre.y - point.y) < 1e-10f &&
        absolute(centre.z - point.z) < 1e-10f) {
        *result = centre;
        return;
    }
    const float ax = centre.x;
    const float ay = centre.y;
    const float az = centre.z;
    const float dx = point.x - ax;
    const float dy = point.y - ay;
    const float dz = point.z - az;
    const float ox = result->x - ax;
    const float oy = result->y - ay;
    const float oz = result->z - az;
    result->set(dx, dy, dz, point.w);
    const float t = (ox * dx + oy * dy + oz * dz) / (dx * dx + dy * dy + dz * dz);
    result->x *= t;
    result->y *= t;
    result->z *= t;
    const float x = result->x + centre.x;
    const float y = result->y + centre.y;
    const float z = result->z + centre.z;
    result->x = x;
    result->y = y;
    result->z = z;
}

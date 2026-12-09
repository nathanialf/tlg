/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: the point moved onto the plane through the origin given
 * with the normal given (normalized first by the reciprocal of its length),
 * unless every component of the normal is under 1e-10: FUN_0114d2b0's body
 * with the normal taken by pointer. Called by FUN_0119aa00 (four calls),
 * FUN_011a7d40 (six) and FUN_011afd20; FUN_00fe1a70 is another unit's copy. */
void FUN_011b0490(Float4 *point, const Float4 *normal, const Float4 *origin) /* derived name */
{
    if (fabsf(normal->x) < 1e-10f && fabsf(normal->y) < 1e-10f && fabsf(normal->z) < 1e-10f) {
        return;
    }
    const float scale =
        1.0f / sqrtf(normal->x * normal->x + normal->y * normal->y + normal->z * normal->z);
    const float x = normal->x * scale;
    const float y = normal->y * scale;
    const float z = normal->z * scale;
    const float d = -(point->x * x + point->y * y + point->z * z);
    const float distance = (x * origin->x + y * origin->y + z * origin->z) + d;
    *point =
        Float4(point->x + distance * x, point->y + distance * y, point->z + distance * z, point->w);
}

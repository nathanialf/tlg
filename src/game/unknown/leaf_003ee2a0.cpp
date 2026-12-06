/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: `point` turned by three angles in degrees, about x, then
 * y, then z, written to `out` with the point's w (called by FUN_003edc10
 * and FUN_003f4c10) */
// NONMATCHING: 50/80, 321 bytes both (three compiles; landed: the result built whole before its
// stores, so every load of the point, w too, comes before them; the y term written both ways,
// `z * sx - y * cx` into x and `y * cx - z * sx` into y, as the base computes both). Left: the
// order of the final arithmetic (the base takes y and z times cx, then times sx, then x times cy
// and sy, before the sums; this build interleaves them).
void FUN_003ee2a0(Float4 *out, const Float4 *point, float x, float y, float z) /* derived name */
{
    const float ax = x * 0.0174532924f;
    const float ay = y * 0.0174532924f;
    const float az = z * 0.0174532924f;
    const float cx = cosf(ax);
    const float sx = sinf(ax);
    const float cy = cosf(ay);
    const float sy = sinf(ay);
    const float cz = cosf(az);
    const float sz = sinf(az);
    const float z1 = point->y * sx + point->z * cx;
    const float x2 = point->x * cy + z1 * sy;
    const float z2 = z1 * cy - point->x * sy;
    *out = Float4(x2 * cz + (point->z * sx - point->y * cx) * sz,
                  x2 * sz + (point->y * cx - point->z * sx) * cz, z2, point->w);
}

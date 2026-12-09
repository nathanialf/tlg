/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: point moved along the plane's normal (made unit length)
 * onto the plane through origin; nothing when every component of the
 * normal is below 1e-10 in size. 0xfbd2c0's body over three vectors by
 * address; the base holds it once per unit that uses it (0xf85580,
 * 0xfe1a70, 0x11b0490). */
void FUN_00f85580(Float4 &point, const Float4 &normal, const Float4 &origin) /* derived name */
{
    if (fabsf(normal.x) < 1e-10f && fabsf(normal.y) < 1e-10f && fabsf(normal.z) < 1e-10f)
        return;
    const float scale =
        1.0f / sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
    const float x = normal.x * scale;
    const float y = normal.y * scale;
    const float z = normal.z * scale;
    const float d = -(point.x * x + point.y * y + point.z * z);
    const float distance = (x * origin.x + y * origin.y + z * origin.z) + d;
    point = Float4(point.x + distance * x, point.y + distance * y, point.z + distance * z, point.w);
}

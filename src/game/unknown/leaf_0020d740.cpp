/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: the rotation of three angles in degrees about the axes:
 * half of each in radians (the angle times pi/360), y's sine and cosine
 * taken first, then z's, then x's, and the product of the three rotations.
 * Reached through FUN_0020c3b0 only; the rotation is a quaternion, x, y, z
 * and w. */
NOINLINE void FUN_0020d740(Float4A *self, float x, float y, float z) /* derived name */
{
    const float halfY = y * 0.0087266462f;
    const float sy = sinf(halfY);
    const float cy = cosf(halfY);
    const float halfZ = z * 0.0087266462f;
    const float sz = sinf(halfZ);
    const float cz = cosf(halfZ);
    const float halfX = x * 0.0087266462f;
    const float sx = sinf(halfX);
    const float cx = cosf(halfX);
    const float cc = cz * cy;
    const float ss = sz * sy;
    const float cs = cz * sy;
    const float sc = sz * cy;
    const float qx = sx * cc + cx * ss;
    const float qy = cx * cs + sx * sc;
    const float qz = cx * sc - sx * cs;
    const float qw = cx * cc - sx * ss;
    self->x = qx;
    self->y = qy;
    self->z = qz;
    self->w = qw;
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: the sine and the cosine of each of four angles in radians,
 * lane by lane, the sine first (`xor edi, edi`, then `mov edi, 1` for the
 * cosine, at each of the four pairs of calls of _FSin in FUN_01142240) */
static inline void sinCos(Float4A &sines, Float4A &cosines,
                          const Float4A &angles) /* derived name */
{
    sines.x = sinf(angles.x);
    cosines.x = cosf(angles.x);
    sines.y = sinf(angles.y);
    cosines.y = cosf(angles.y);
    sines.z = sinf(angles.z);
    cosines.z = cosf(angles.z);
    sines.w = sinf(angles.w);
    cosines.w = cosf(angles.w);
}

/* derived names: the rotation of three angles in degrees about x, y and z
 * as a quaternion: each angle halved into radians (pi / 360, the fourth
 * lane's too, whose sine and cosine go unused), then the products of the
 * halves' sines and cosines (called twice by FUN_014270b0) */
void FUN_01142240(Float4A *rotation, const Float4A &degrees) /* derived name */
{
    const float toHalfRadians = 3.14159265f / 360.0f;
    const Float4A half(degrees.x * toHalfRadians, degrees.y * toHalfRadians,
                       degrees.z * toHalfRadians, degrees.w * toHalfRadians);
    Float4A s, c;
    sinCos(s, c, half);
    *rotation = Float4A(c.y * s.x * c.z + s.y * c.x * s.z, s.y * c.x * c.z - c.y * s.x * s.z,
                        s.y * s.x * c.z + c.y * c.x * s.z, c.y * c.x * c.z - s.y * s.x * s.z);
}

/* src/include/tlg_game_rotationaxis.h: an axis of a rotation of any length
 * (game region; docs/TARGETS.md). Every name here is derived.
 * frontOf(Float4A) takes it by value: its four lanes are read ahead of the first
 * square (inferred from the registers they take, xmm0 to xmm3 at 0x41685a to
 * 0x416869 and at 0x416b0a to 0x416b19, the squares in the ones behind), as
 * tlg_game_direction.h's sum reads its right operand. */
#ifndef TLG_GAME_ROTATIONAXIS_H
#define TLG_GAME_ROTATIONAXIS_H

#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived name: what is beside a rotation, its x axis (0x756d32 to 0x756dc6,
 * FUN_00756a10; 0x7978c8 to 0x797959, FUN_00797500) */
static inline Float4A rightOf(Float4A q) /* derived name */
{
    const float inverse = 1.0f / (q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    return Float4A((q.x * q.x - q.y * q.y - q.z * q.z + q.w * q.w) * inverse,
                   (q.x * q.y + q.z * q.w) * (2.0f * inverse),
                   (q.x * q.z - q.y * q.w) * (2.0f * inverse), 1.0f);
}

/* derived name: what is in front for a rotation, its z axis. In line at
 * 0x41685a to 0x4168e5 and at 0x416b0a to 0x416b9a (FUN_00416810) */
static inline Float4A frontOf(Float4A q)
{
    const float inverse = 1.0f / (q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    return Float4A(2.0f * (q.x * q.z + q.y * q.w) * inverse,
                   2.0f * (q.y * q.z - q.x * q.w) * inverse,
                   (q.z * q.z - q.x * q.x - q.y * q.y + q.w * q.w) * inverse, 1.0f);
}

/* derived name: the same for a rotation held as a Quaternion, taken by
 * reference: in line at 0x797935 to 0x7979c0 (FUN_00797500), where the lanes
 * are read among the side's sums, y and z first, and in FUN_00427e80 */
static inline Float4A frontOf(const Quaternion &rotation)
{
    const Float4A &q = rotation.xyzw;
    const float inverse = 1.0f / (q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    return Float4A(2.0f * (q.x * q.z + q.y * q.w) * inverse,
                   2.0f * (q.y * q.z - q.x * q.w) * inverse,
                   (q.z * q.z - q.x * q.x - q.y * q.y + q.w * q.w) * inverse, 1.0f);
}

/* derived name: what is up for a rotation, its y axis. In line at 0x41a704 to
 * 0x41a793 (FUN_00416db0), and at 0x1339e47 to 0x1339eec and 0x133c3d3 to
 * 0x133c47e (FUN_013398d0).
 * FUN_013533f0's formula is another, without the division */
static inline Float4A upOf(Float4A q)
{
    const float xx = q.x * q.x;
    const float yy = q.y * q.y;
    const float zz = q.z * q.z;
    const float ww = q.w * q.w;
    const float inverse = 1.0f / (xx + yy + zz + ww);
    return Float4A(2.0f * (q.x * q.y - q.z * q.w) * inverse, (yy - xx - zz + ww) * inverse,
                   2.0f * (q.y * q.z + q.x * q.w) * inverse, 1.0f);
}

#endif

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_pose0102fae0.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: a point turned by a rotation (leaf_01343bb0.cpp) */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */

/* derived name: -1 for a float whose sign bit is set, else 1 (as
 * leaf_0079a690.cpp has it: the two base sites are 0x79a900 and 0x1368273) */
static inline int signOf(float value)
{
    union {
        float f;
        int i;
    } bits;

    bits.f = value;
    return (bits.i >> 31) | 1;
}

/* derived names: a sphere's centre kept inside a capsule that stands along
 * the y axis of a rotation about `centre`: the point is taken into the
 * capsule's space, its height kept under the half height and the radius
 * together, its distance from the axis under the radius, and, where it is
 * past either end of the axis, its distance from that end under the radius,
 * each less the sphere's own radius `margin`; then it is taken back. The
 * capsule's centre where the sphere is the wider. Called twice, by
 * FUN_0071f220 (0x71fc3c, 0x71fd04). */
// NONMATCHING: 690 bytes for 695, 87/163 by position, 151 of 162 aligned (round 2272S, one compile). Left:
// the reach is made ahead of the sign (0x1368277), the radius less the margin ahead of each guarded
// division (0x13682fc, 0x13683a0), w is read and stored back (0x136839d, 0x13683e2), and the last
// sums take the turned point first (0x13683f5); registers behind them
void FUN_01368190(Float4 *out, const Float4A &rotation, const Float4 &centre, const Float4 &point,
                  float radius, float halfHeight, float margin) /* derived name */
{
    Float4A local;
    FUN_01343bb0(&local,
                 Float4A(point.x - centre.x, point.y - centre.y, point.z - centre.z, point.w),
                 conjugate(rotation));
    if (margin > radius) {
        *out = centre;
        return;
    }
    const float sign = signOf(local.y);
    const float reach = halfHeight + radius;
    if (fabsf(local.y) + margin > reach)
        local.y = sign * (reach - margin);
    const float across = sqrtf(local.x * local.x + local.z * local.z);
    if (across + margin > radius) {
        const float scale = across > VECTOR_EPSILON_VALUE ? 1.0f / across : 0.0f;
        local.x = local.x * (radius - margin) * scale;
        local.z = local.z * (radius - margin) * scale;
    }
    if (fabsf(local.y) > halfHeight) {
        const float end = sign * halfHeight;
        const Float4A offset(local.x, local.y - end, local.z, local.w);
        const float square = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
        const float length = sqrtf(square);
        if (length + margin > radius) {
            const float scale = square - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / length : 0.0f;
            const float limit = radius - margin;
            local.set(offset.x * limit * scale, offset.y * limit * scale + end,
                      offset.z * limit * scale, offset.w);
        }
    }
    Float4A turned;
    FUN_01343bb0(&turned, local, rotation);
    *out = Float4(turned.x + centre.x, turned.y + centre.y, turned.z + centre.z, turned.w);
}

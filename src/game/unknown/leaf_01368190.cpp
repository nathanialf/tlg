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
    const float reach = halfHeight + radius;
    const float sign = signOf(local.y);
    if (fabsf(local.y) + margin > reach)
        local.y = sign * (reach - margin);
    const float across = sqrtf(local.x * local.x + local.z * local.z);
    if (across + margin > radius) {
        const float limit = radius - margin;
        const float scale = across > VECTOR_EPSILON_VALUE ? 1.0f / across : 0.0f;
        local.x = local.x * limit * scale;
        local.z = local.z * limit * scale;
    }
    /* the whole point, w with it (read at 0x136839d, stored back at 0x13683e2),
     * assigned where it is first needed, as FUN_01408960's position and
     * FUN_013da3f0's point are (func_010c30a0.cpp, func_00f909f0.cpp) */
    Float4A offset;
    offset = local;
    if (fabsf(offset.y) > halfHeight) {
        const float end = sign * halfHeight;
        offset.y -= end;
        const float square = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
        const float length = sqrtf(square);
        if (length + margin > radius) {
            const float limit = radius - margin;
            const float scale = square - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / length : 0.0f;
            offset.x = offset.x * limit * scale;
            offset.y = offset.y * limit * scale + end;
            offset.z = offset.z * limit * scale;
            local = offset;
        }
    }
    Float4A turned;
    FUN_01343bb0(&turned, local, rotation);
    *out = Float4(centre.x + turned.x, centre.y + turned.y, centre.z + turned.z, turned.w);
}

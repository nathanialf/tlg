/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: FUN_003d1bb0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_156814d[17];
extern const char D_15ca420[7];

Name D_57d1bf0(D_15ca420, false);
/* derived name: a vector of the file's own (pool 0x152b810) */
static const Vector4 D_57d1c00(0.01f, 1e+01f, 0.01f, 1.0f);
Name D_57d1ad0(D_156814d);

/* derived name: lane by lane, `a`'s where `value` is under the limit's lane,
 * else `b`'s (func_00470450.cpp's) */
static inline Vector4 selectBelow(float value, const Vector4 &limit, const Vector4 &a,
                                  const Vector4 &b)
{
    Vector4 result;
    for (int i = 0; i < 4; ++i)
        lane(result.v, i) = value < lane(limit.v, i) ? lane(a.v, i) : lane(b.v, i);
    return result;
}

/* derived names: where a walker at `point` heading along `direction` (x and
 * z) reaches the line through a path point along the point's direction, in
 * the ground plane: the walker's nearest place to the path point, the
 * offset from the path point to it made unit over this file's constants
 * (divided lane by lane by its length, or by VECTOR_ONE's lane and then zero
 * where the length is under VECTOR_EPSILON's), the reach along the path
 * point's flattened unit direction that covers the offset's length; with a
 * reach ahead and `travelled` plus it within `limit`, the place reached
 * written to `hit` (the path point's y and w), and 1 returned when the place
 * is not behind the walker or is within `radius` of it; else 0. Called by
 * FUN_003ccba0 (five sites). */
// NONMATCHING: 702 bytes for 678 (one compile): the blocks, the calls and both selects are the
// base's; left: (1) the facing product is SLP-vectorised with the axis's scaling (vinsertps,
// vmulps; the base keeps both scalar, the scaled axis made right after the scale's join); (2) the
// nearest point's difference reassociated ((p - origin) + along * d where the base keeps
// (along * d + p) - origin); (3) the second select's tests reuse the first's compare
// (`vucomiss eps, len; cmova`, func_002a8350.cpp's open class); (4) the hit's y copied as an
// integer (the base loads it as a float); (5) the radius spilled (0x50 frame for 0x40).
int FUN_003cc8f0(const Float4 *point, const Float4 *direction, const PathPoint0051b980 *path,
                 Float4 *hit, float travelled, float limit, float radius) /* derived name */
{
    const Float4 &axis = path->direction30;
    const float axisSquared = axis.x * axis.x + axis.z * axis.z;
    float scale = 0.0f;
    if (axisSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f)
        scale = 1.0f / sqrtf(axisSquared);
    const float axisX = axis.x * scale;
    const float axisZ = axis.z * scale;

    const Float4 &origin = path->point;
    const float along = direction->x * (origin.x - point->x) + direction->z * (origin.z - point->z);
    const float x = point->x + along * direction->x - origin.x;
    const float z = point->z + along * direction->z - origin.z;
    const Vector4 difference(x, 0.0f, z, point->w);
    const float length = sqrtf(x * x + z * z);
    const Vector4 divisor =
        selectBelow(length, VECTOR_EPSILON, VECTOR_ONE, Vector4(length, length, length, length));
    Vector4 quotient;
    for (int i = 0; i < 4; ++i)
        lane(quotient.v, i) = lane(difference.v, i) / lane(divisor.v, i);
    const Vector4 unit = selectBelow(length, VECTOR_EPSILON, Vector4(), quotient);

    const float facing = axisX * lane(unit.v, 0) + axisZ * lane(unit.v, 2);
    if (facing > 0.0f) {
        const float reach = length / facing;
        if (travelled + reach <= limit) {
            *hit = Float4(origin.x + reach * axisX, origin.y, origin.z + reach * axisZ, origin.w);
            if (direction->x * (hit->x - point->x) + direction->z * (hit->z - point->z) >= 0.0f)
                return 1;
            const float dx = point->x - hit->x;
            const float dy = point->y - hit->y;
            const float dz = point->z - hit->z;
            if (sqrtf(dx * dx + dy * dy + dz * dz) <= radius)
                return 1;
        }
    }
    return 0;
}

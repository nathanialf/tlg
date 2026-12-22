/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_ground003cc8f0.h"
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

/* derived names: where a walker at `point` heading along `direction` (x and
 * z) reaches the line through a path point along the point's direction, in
 * the ground plane: the walker's nearest place to the path point, the
 * offset from the path point to it made unit over this file's constants
 * (divided lane by lane by its length, or by VECTOR_ONE's lane and then zero
 * where the length is under VECTOR_EPSILON's), the reach along the path
 * point's flattened unit direction that covers the offset's length; with a
 * reach ahead and `travelled` plus it within `limit`, the place reached
 * written to `hit` (the path point's y and w), and 1 returned when the place
 * is not behind the walker or is within `radius` of it; else 0. The path
 * point's flat direction and the nearest place are two functions of other
 * units, in line here by the link (tlg_game_ground003cc8f0.h). Called by
 * FUN_003ccba0 (five sites). */
int FUN_003cc8f0(const Float4 *point, const Float4 *direction, const PathPoint0051b980 *path,
                 Float4 *hit, float travelled, float limit, float radius) /* derived name */
{
    const Float4A axis = groundDirection(path->direction30);

    const Float4A &origin = path->point;
    const Float4A nearest = nearestOnGround(*point, *direction, origin);
    const float x = nearest.x - origin.x;
    const float z = nearest.z - origin.z;
    const Float4A difference(x, 0.0f, z, nearest.w);
    const Float4A unit = normalized(difference);
    const float length = sqrtf(x * x + z * z);

    int reached = 0; /* derived name */
    const float facing = axis.x * unit.x + axis.y * unit.y + axis.z * unit.z;
    if (facing > 0.0f) {
        const float reach = length / facing;
        if (travelled + reach <= limit) {
            const Float4A ahead(axis.x * reach, axis.y * reach, axis.z * reach, axis.w);
            const Float4 place(origin.x + ahead.x, origin.y + ahead.y, origin.z + ahead.z,
                               origin.w);
            *hit = place;
            const float dx = point->x - place.x;
            const float dy = point->y - place.y;
            const float dz = point->z - place.z;
            if (direction->x * (place.x - point->x) + direction->z * (place.z - point->z) >= 0.0f ||
                sqrtf(dx * dx + dy * dy + dz * dz) <= radius)
                reached = 1;
        }
    }
    return reached;
}

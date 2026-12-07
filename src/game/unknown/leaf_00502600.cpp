/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_query01345900.h"
#include "tlg_libc.h"

/* derived names: one query of the world's scene along a ray (from the
 * point, along the direction, under the mask; the scene's reader count
 * held around it): the distance to what it hits, FLT_MAX for no hit (the
 * fraction negative); the hit's surface when it has an index, and the
 * whole hit record when asked. Called by FUN_004c1050 and FUN_004c1910. */
float FUN_00502600(Record00503860 *hit, Surface00502600 *surface, int mask, const Float4A *from,
                   const Float4A *direction) /* derived name */
{
    surface->unknown2 = 0;
    surface->unknown0 = 0;
    Object01345900 query;
    query.member10.rotation0 = *from;
    query.member10.rotation10 =
        Float4A(direction->x + from->x, direction->y + from->y, direction->z + from->z, from->w);
    query.unknown0 = mask;
    query.unknown4 = 0;
    Scene05938c40 *scene = D_5938c40->scene;
    FUN_01331c10(&scene->readers);
    scene->query(&query);
    __sync_fetch_and_sub(&scene->readers.count, 1);
    float distance;
    const float fraction = query.member10.record20.unknown10;
    if (fraction < 0.0f) {
        distance = FLT_MAX;
    } else {
        const float x = query.member10.rotation10.x - query.member10.rotation0.x;
        const float y = query.member10.rotation10.y - query.member10.rotation0.y;
        const float z = query.member10.rotation10.z - query.member10.rotation0.z;
        distance = sqrtf(x * x + y * y + z * z) * fraction;
    }
    if (query.member10.record20.unknown68.index >= 0)
        *surface = query.member10.record20.unknown68.surface;
    if (hit)
        *hit = query.member10.record20;
    return distance;
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ad7a0.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: the first link and its distance kept as the second, the
 * first set to the point's support (both read before the count is raised,
 * 0x797b54), the distance from the point to the given place kept (the square
 * root's estimate under -ffast-math: `vrsqrtss`, zero for zero) and the place
 * whole. Object016ad548::FUN_0078ecf0 is the same without the second link */
void Object016ad7a0::FUN_00797b10(const PathPoint00b0bbf0 *point,
                                  const Float4A &place) /* derived name */
{
    FUN_00777d30(&link130, &link100);
    link130.distance = link100.distance;
    link100.setTarget(point->support.value, point->support.object);
    const float dx = place.x - point->position.x;
    const float dy = place.y - point->position.y;
    const float dz = place.z - point->position.z;
    link100.distance = sqrtf(dx * dx + dy * dy + dz * dz);
    link100.unknown20 = place;
}

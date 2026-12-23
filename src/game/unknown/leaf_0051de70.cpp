/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_direction.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_libc.h"

/* derived names: the script's "Ai2RelaxPath" (FUN_00ab7dc0): from the
 * path's tail, each point that has a neighbour on both sides and is not the
 * current one is drawn toward their midpoint by `strength`, and its segment
 * and the next one's measured again; the walk ends where the lengths passed
 * exceed `distance`, and the point it ended at is returned (0 when the
 * walk ran out first) */
PathPoint0051b980 *FUN_0051de70(Object016ab1d8 *path, float distance,
                                float strength) /* derived name */
{
    if (!(distance > 0.0f) || !(strength > 0.0f))
        return 0;
    PathPoint0051b980 *point = path->tail288;
    if (!point)
        return 0;
    PathPoint0051b980 *previous = 0;
    do {
        PathPoint0051b980 *next = static_cast<PathPoint0051b980 *>(point->previous8);
        if (previous && next) {
            if (point != path->unknown270) {
                const Float4A middle = (next->point + previous->point) * 0.5f;
                const Float4A &at = point->point;
                const float x = at.x + (middle.x - at.x) * strength;
                const float y = at.y + (middle.y - at.y) * strength;
                const float z = at.z + (middle.z - at.z) * strength;
                point->point.x = x;
                point->point.y = y;
                point->point.z = z;
                if (point->next0) {
                    float length;
                    const Float4 direction = directionBetween(
                        point->point, static_cast<PathPoint0051b980 *>(point->next0)->point,
                        length);
                    point->length10 = length;
                    point->direction30 = direction;
                    point->step14 = sqrtf(direction.x * direction.x + direction.z * direction.z) *
                                    point->length10;
                }
                if (next->next0) {
                    float length;
                    const Float4 direction = directionBetween(
                        next->point, static_cast<PathPoint0051b980 *>(next->next0)->point, length);
                    next->length10 = length;
                    next->direction30 = direction;
                    next->step14 = sqrtf(direction.x * direction.x + direction.z * direction.z) *
                                   next->length10;
                }
            }
            distance -= next->length10;
            if (distance < 0.0f)
                return next;
        }
        previous = point;
        point = next;
    } while (point);
    return 0;
}

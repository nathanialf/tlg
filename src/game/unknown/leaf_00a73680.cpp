/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_direction.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_unitorzero.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: where a path crosses the circle of `radius` round a place, over the level: the path
 * is walked from its current point by its Interval, ahead or behind, to its rest on that side, 128
 * steps at most (0xa738ae, 0xa73b1e). The answer is 1 with the place on the circle, the level
 * direction and the length walked added to `crossLen`, or 0 (FUN_00a78640, FUN_00a78980 call it) */
// NONMATCHING: 2405 bytes for 2407, 433 of 488 instructions in the base's order with registers and frame masked: the
// outer place's w is a float here, in the base an integer (0xa73dbd, 0xa73ef3, 0xa73f17), its y is read behind the root
// where the base reads it ahead (0xa73dc0), and the path's z is taken behind the x, not ahead of it (0xa736cd)
int FUN_00a73680(Object016ab1d8 *path, int ahead, const Float4A *position, Float4A *crossPos,
                 Float4A *crossDir, float *crossLen, float radius) /* derived name */
{
    const float step = path->Interval;
    if (step <= 0.0f)
        return 0;
    /* taken ahead of the first pose (0xa73703, 0xa73707), measured behind it (0xa73821) */
    const float baseX = path->BasePos.x - position->x;
    const float baseZ = path->BasePos.z - position->z;
    float offset;
    PathPoint0051b980 *point = path->pointAtLength(0.0f, offset);
    PathPoint0051b980 previous = FUN_0051e210(path, point, offset, 1);
    PathPoint0051b980 current(previous);
    const float rest = ahead ? path->FrontRest : path->BackRest;
    u32 count = 0;
    for (float distance = step; distance < rest; distance += step) {
        previous = current;
        if (ahead)
            point = path->pointAtLength(distance, offset);
        else
            point = path->pointAtLength(-distance, offset);
        current = FUN_0051e210(path, point, offset, (ahead ? distance : -distance) >= 0.0f);

        /* which of the step's two poses is asked to be out of the circle, and which in it: the way
         * ahead, or from a path whose base is out of it, goes in. Asked in the walk: its value is
         * made behind the walk's own first test (0xa737ea ahead of 0xa7381e, 0xa7386c to
         * 0xa7387c) */
        const float baseOut = sqrtf(baseX * baseX + baseZ * baseZ) - radius;
        const bool isGoingIn = ahead || baseOut >= 0.0f;
        const PathPoint0051b980 *const outer = isGoingIn ? &previous : &current;
        const PathPoint0051b980 *const inner = isGoingIn ? &current : &previous;
        const float outerX = outer->point.x - position->x;
        const float outerZ = outer->point.z - position->z;
        const float outerSquared = outerX * outerX + outerZ * outerZ;
        if (sqrtf(outerSquared) >= radius) {
            const float innerX = inner->point.x - position->x;
            const float innerZ = inner->point.z - position->z;
            if (!(sqrtf(innerX * innerX + innerZ * innerZ) > radius)) {
                /* the direction from the inner to the outer, its w the outer place's (0xa73dbd, stored
                 * at 0xa73ef3 and 0xa73f17), made level (0xa73e45) */
                Float4A direction = outer->point - inner->point;
                direction.y = 0.0f;
                const Float4A unit = unitOrZero(direction);
                direction.x = unit.x;
                direction.y = unit.y;
                direction.z = unit.z;
                /* the length to the circle by the root of the ray and the circle (0xa73e78 to
                 * 0xa73ebe). It is put on along the direction, not against it (0xa73ece) */
                const float dot = direction.x * outerX + direction.z * outerZ;
                const float length = dot - sqrtf(radius * radius - outerSquared + dot * dot);
                *crossPos = Float4A(outer->point.x + direction.x * length,
                                    outer->point.y + direction.y * length,
                                    outer->point.z + direction.z * length, outer->point.w);
                *crossDir = Float4A(-direction.x, -direction.y, -direction.z, direction.w);
                *crossLen += length;
                return 1;
            }
        }
        *crossLen += step;
        if (++count > 127)
            break;
    }
    return 0;
}

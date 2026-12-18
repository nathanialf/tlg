/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_math.h"

/* derived name: FUN_003787b0's twin: the direction of the condor's path at
 * `distance` along it (FUN_0051e210's pose at the point the lengths walk
 * finds), or at the path's FrontRest when that pose's +0x10 is below 0; 0
 * without a path, else 1. Called twice by FUN_00373310. */
int FUN_00378ab0(Object016a8430 *self, float distance, Float4A *direction) /* derived name */
{
    Object016ab1d8 *path = self->path570().get();
    if (!path)
        return 0;
    float offset;
    PathPoint0051b980 *point = path->pointAtLength(distance, offset);
    PathPoint0051b980 pose = FUN_0051e210(path, point, offset, distance >= 0.0f);
    if (pose.length10 < 0.0f) {
        const float rest = path->FrontRest;
        point = path->pointAtLength(rest, offset);
        pose = FUN_0051e210(path, point, offset, rest >= 0.0f);
    }
    *direction = pose.direction30;
    return 1;
}
